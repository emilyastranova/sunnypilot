"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import numpy as np

from openpilot.cereal import messaging, custom
from opendbc.car import structs
from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from opendbc.car import ACCELERATION_DUE_TO_GRAVITY
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD
from openpilot.selfdrive.car.cruise import V_CRUISE_MAX
from openpilot.selfdrive.controls.lib.curve_speed import CurveSpeed
from openpilot.sunnypilot.selfdrive.controls.lib.e2e_alerts_helper import E2EAlertsHelper
from openpilot.sunnypilot.selfdrive.controls.lib.smart_cruise_control.smart_cruise_control import SmartCruiseControl
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_assist import SpeedLimitAssist
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver
from openpilot.sunnypilot.selfdrive.controls.lib.stop_hold import StopHold
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.sunnypilot.models.helpers import get_active_bundle

LongitudinalPlanSource = custom.LongitudinalPlanSP.LongitudinalPlanSource

# AutospeedMode param values
AUTOSPEED_FULL = 0     # stock 1.0: the driving model's speed choice always competes with cruise and lead
AUTOSPEED_HIGHWAY = 1  # above AutospeedHighwaySpeed, the model only takes over for a real slowdown ahead

# A real slowdown: the model's planned speed over its horizon falls below this fraction of the current speed,
# or by more than this much. From logs, stops and roundabouts plan 0.15-0.5x, cruising at a preferred speed ~0.95x.
AUTOSPEED_SLOWDOWN_RATIO = 0.6
AUTOSPEED_SLOWDOWN_DROP = 7.0  # m/s (~15 mph)
AUTOSPEED_RELEASE_TIME = 2.0   # s to hand speed back to cruise after a slowdown clears; taking over is immediate
AUTOSPEED_TAKEOVER_ACCEL = -0.6  # m/s^2: model braking at least this hard always counts, whatever its plan shows
AUTOSPEED_HIGHWAY_EGO_MARGIN = 5.0 * CV.MPH_TO_MS  # also require the car itself to be near highway speed
AUTOSPEED_HIGHWAY_SPEED_RANGE = (25.0, 80.0)  # mph

LEAD_STOP_DISTANCE_RANGE = (3.0, 8.0)  # m, radar distance to the lead when stopped behind it

# SmoothFinalStop: in the last few mph, limit braking so the car eases into the stop like a driver releasing the
# brake, as long as there is room to stop behind a lead
FINAL_STOP_SPEEDS = [0.3, 3.0]        # m/s
FINAL_STOP_MAX_BRAKE = [-0.45, -1.2]  # m/s^2 braking limit at those speeds
FINAL_STOP_LEAD_MARGIN = 0.8          # use the limit only if stopping behind the lead needs under 80% of it
FINAL_STOP_URGENT = -1.5              # m/s^2: a firmer request is urgent (pedestrian, cut-in) and is never eased

# CoastToStops: when the model's plan shows a stop ahead, start slowing at a lift-off rate before it brakes.
# The rate follows the car's own lift-off decel, measured on a RAV4 Prime from 12 h of driving with no pedals
# (grade corrected), a little gentler so it still reads as letting off rather than braking.
COAST_SPEEDS_MPH = [15., 25., 35., 45., 55., 65., 75.]
COAST_LIFTOFF_DECEL = [-0.61, -0.66, -0.71, -0.72, -0.76, -0.78, -0.79]  # m/s^2
COAST_FRACTION = 0.85

# s: custom follow time. The floor is stock Aggressive: in simulation, a lead braking at -3 m/s^2 from 60 mph left
# 0.2 m at 1.25 s and collided at 1.1 s, against 3.6 m at stock Standard.
FOLLOW_DISTANCE_RANGE = (1.25, 2.0)
COAST_PLAN_STOP_SPEED = 2.0   # m/s: the plan counts as a stop ahead when it falls below this
COAST_MIN_SPEED = 5.0         # m/s: below this the stop itself is close, leave it to the planner
CRUISE_SPEED_TOLERANCE_RANGE = (0.0, 5.0)  # mph
CRUISE_UNDER_TOLERANCE_FACTOR = 0.5  # drift under the set speed (uphill) by half the tolerance
CRUISE_GRADE_FEEL = 0.4  # inside the tolerance band, let this fraction of the grade act on the car
CRUISE_GRADE_ACCEL_LIMIT = 0.4  # m/s^2


class NoCurveSpeed:
  def reset(self):
    pass

  def update(self, model, roll) -> float:
    return 0.0


class LongitudinalPlannerSP:
  dt: float

  def __init__(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP, mpc):
    self.events_sp = EventsSP()
    self.resolver = SpeedLimitResolver()
    self.scc = SmartCruiseControl()
    self.resolver = SpeedLimitResolver()
    self.sla = SpeedLimitAssist(CP, CP_SP)
    self.generation = int(model_bundle.generation) if (model_bundle := get_active_bundle()) else None
    self.source = LongitudinalPlanSource.cruise
    self.e2e_alerts_helper = E2EAlertsHelper()
    self.openpilot_longitudinal = CP.openpilotLongitudinalControl

    self.output_v_target = 0.
    self.output_a_target = 0.
    self.stop_hold = StopHold()

    self.mpc = mpc
    self.params = Params()
    self.params_frame = 0
    self.autospeed_mode = AUTOSPEED_FULL
    self.autospeed_highway_speed = 35.0 * CV.MPH_TO_MS
    self.cruise_speed_tolerance = 0.0
    self.autospeed_weight = 1.0  # 1: the model's accel competes as in stock, 0: it cannot hold the car back
    self.smooth_final_stop = False
    self.coast_to_stops = False
    self.coasting = False
    self._read_long_tuning_params()

  def _read_long_tuning_params(self) -> None:
    self.autospeed_mode = self.params.get("AutospeedMode", return_default=True) or AUTOSPEED_FULL
    highway_speed = self.params.get("AutospeedHighwaySpeed", return_default=True)
    self.autospeed_highway_speed = float(np.clip(highway_speed, *AUTOSPEED_HIGHWAY_SPEED_RANGE)) * CV.MPH_TO_MS
    stop_distance = self.params.get("LeadStopDistance", return_default=True)
    self.mpc.stop_distance = float(np.clip(stop_distance, *LEAD_STOP_DISTANCE_RANGE))
    tolerance = self.params.get("CruiseSpeedTolerance", return_default=True)
    self.cruise_speed_tolerance = float(np.clip(tolerance, *CRUISE_SPEED_TOLERANCE_RANGE)) * CV.MPH_TO_MS
    self.smooth_final_stop = self.params.get_bool("SmoothFinalStop")
    self.coast_to_stops = self.params.get_bool("CoastToStops")
    if self.params.get_bool("CustomFollowDistance"):
      follow = self.params.get("FollowDistance", return_default=True)
      self.mpc.follow_time = float(np.clip(follow, *FOLLOW_DISTANCE_RANGE))
    else:
      self.mpc.follow_time = None

  def coast_candidate(self, sm: messaging.SubMaster, v_ego: float) -> float | None:
    """CoastToStops: a lift-off decel to add to the planner's candidates while the model plans a stop ahead."""
    self.coasting = False
    if not self.coast_to_stops or v_ego < COAST_MIN_SPEED:
      return None
    model = sm['modelV2']
    planned_speeds = model.velocity.x
    stop_ahead = model.action.shouldStop or (len(planned_speeds) and min(planned_speeds) < COAST_PLAN_STOP_SPEED)
    if not stop_ahead:
      return None
    self.coasting = True
    return COAST_FRACTION * float(np.interp(v_ego * CV.MS_TO_MPH, COAST_SPEEDS_MPH, COAST_LIFTOFF_DECEL))

  def apply_smooth_final_stop(self, sm: messaging.SubMaster, v_ego: float, a_target: float) -> float:
    """SmoothFinalStop: ease braking in the last few mph when there is room to stop."""
    if not self.smooth_final_stop or a_target >= 0.0 or a_target < FINAL_STOP_URGENT or v_ego > FINAL_STOP_SPEEDS[-1]:
      return a_target
    max_brake = float(np.interp(v_ego, FINAL_STOP_SPEEDS, FINAL_STOP_MAX_BRAKE))
    lead = sm['radarState'].leadOne
    if lead.present:
      room = lead.dRel - self.mpc.stop_distance
      needed = v_ego ** 2 / (2.0 * max(room, 0.1))
      if needed > FINAL_STOP_LEAD_MARGIN * -max_brake:
        return a_target
    return max(a_target, max_brake)

  def model_plans_slowdown(self, sm: messaging.SubMaster, v_ego: float) -> bool:
    model = sm['modelV2']
    if model.action.shouldStop:
      return True
    planned_speeds = model.velocity.x
    if not len(planned_speeds):
      return True  # no plan: leave the model in charge
    plan_min = min(planned_speeds)
    return bool(plan_min < AUTOSPEED_SLOWDOWN_RATIO * v_ego or v_ego - plan_min > AUTOSPEED_SLOWDOWN_DROP)

  def apply_autospeed_mode(self, sm: messaging.SubMaster, v_ego: float, v_cruise: float,
                           a_target_e2e: float, a_target_others: float) -> float:
    """Highway mode: above the set-speed threshold, keep the model from holding the car below cruise or lead.

    Only applies while both the set speed and the car's speed are near highway speed. The model takes over again
    at once when it brakes firmly or its plan shows a real slowdown (stop, roundabout, sharp drop), and its stop
    decision is always kept by the caller. a_target_others is the lowest of the lead and cruise targets.
    """
    highway = (self.autospeed_mode == AUTOSPEED_HIGHWAY and v_cruise > self.autospeed_highway_speed and
               v_ego > self.autospeed_highway_speed - AUTOSPEED_HIGHWAY_EGO_MARGIN)
    model_takes_over = a_target_e2e < AUTOSPEED_TAKEOVER_ACCEL or self.model_plans_slowdown(sm, v_ego)
    target_weight = 0.0 if highway and not model_takes_over else 1.0
    if target_weight >= self.autospeed_weight:
      self.autospeed_weight = target_weight
    else:
      self.autospeed_weight = max(target_weight, self.autospeed_weight - DT_MDL / AUTOSPEED_RELEASE_TIME)
    w = self.autospeed_weight
    return w * a_target_e2e + (1.0 - w) * max(a_target_e2e, a_target_others)

  def apply_cruise_tolerance(self, sm: messaging.SubMaster, v_cruise: float, v_ref: float) -> float:
    """Let the cruise law drift around the set speed instead of pinning it.

    Returns the speed the cruise law should aim for. Its target accel is (that speed - v_ref), so inside the band
    the car holds its speed, plus part of the grade (gaining speed downhill, losing it uphill). Outside the band the
    nearest band edge is the target, which keeps the law continuous at the edges.
    """
    tol = self.cruise_speed_tolerance
    if tol <= 0.0:
      return v_cruise
    over, under = tol, tol * CRUISE_UNDER_TOLERANCE_FACTOR
    if v_ref > v_cruise + over:
      return v_cruise + over
    if v_ref < v_cruise - under:
      return v_cruise - under
    orientation = sm['carControl'].orientationNED
    pitch = orientation[1] if len(orientation) == 3 else 0.0
    # downhill pitch is negative: allow some of gravity's pull, uphill lets the car slow a little
    grade_accel = float(np.clip(-np.sin(pitch) * ACCELERATION_DUE_TO_GRAVITY * CRUISE_GRADE_FEEL,
                                -CRUISE_GRADE_ACCEL_LIMIT, CRUISE_GRADE_ACCEL_LIMIT))
    # keep the grade from pushing the car past the band edges
    return float(np.clip(v_ref + grade_accel, v_cruise - under, v_cruise + over))

  # LongitudinalPlanner assigns this every frame: a release shorter than the debounce keeps the stop
  @property
  def output_should_stop(self) -> bool:
    return self.stop_hold.should_stop

  @output_should_stop.setter
  def output_should_stop(self, should_stop: bool) -> None:
    self.stop_hold.update(should_stop)

  def update_targets(self, sm: messaging.SubMaster, v_ego: float, a_ego: float, v_cruise: float) -> tuple[float, float]:
    CS = sm['carState']
    v_cruise_cluster_kph = min(CS.vCruiseCluster, V_CRUISE_MAX)
    v_cruise_cluster = v_cruise_cluster_kph * CV.KPH_TO_MS

    long_enabled = sm['carControl'].enabled
    long_override = sm['carControl'].cruiseControl.override

    # Smart Cruise Control
    self.scc.update(sm, long_enabled, long_override, v_ego, a_ego, v_cruise)

    # Speed Limit Resolver
    self.resolver.update(v_ego, sm)

    # Speed Limit Assist
    has_speed_limit = self.resolver.speed_limit_valid or self.resolver.speed_limit_last_valid
    self.sla.update(long_enabled, long_override, v_ego, a_ego, v_cruise_cluster, self.resolver.speed_limit,
                    self.resolver.speed_limit_final_last, has_speed_limit, self.resolver.distance, self.events_sp)

    targets = {
      LongitudinalPlanSource.cruise: (v_cruise, a_ego),
      LongitudinalPlanSource.sccVision: (self.scc.vision.output_v_target, self.scc.vision.output_a_target),
      LongitudinalPlanSource.sccMap: (self.scc.map.output_v_target, self.scc.map.output_a_target),
      LongitudinalPlanSource.speedLimitAssist: (self.sla.output_v_target, self.sla.output_a_target),
    }

    self.source = min(targets, key=lambda k: targets[k][0])
    self.output_v_target, self.output_a_target = targets[self.source]
    return self.output_v_target, self.output_a_target

  def _update_curve_speed(self) -> None:
    # with Smart Cruise Control vision on, curve slowdown is its job, not upstream's e2e curve offset
    scc_curves = self.scc.vision.enabled and self.openpilot_longitudinal
    if scc_curves != isinstance(self.curve_speed, NoCurveSpeed):
      self.curve_speed = NoCurveSpeed() if scc_curves else CurveSpeed(self.dt)

  def update(self, sm: messaging.SubMaster) -> None:
    if self.params_frame % int(PARAMS_UPDATE_PERIOD / DT_MDL) == 0:
      self._read_long_tuning_params()
    self.params_frame += 1

    self._update_curve_speed()

    self.events_sp.clear()
    self.e2e_alerts_helper.update(sm, self.events_sp)

  def publish_longitudinal_plan_sp(self, sm: messaging.SubMaster, pm: messaging.PubMaster) -> None:
    plan_sp_send = messaging.new_message('longitudinalPlanSP')

    plan_sp_send.valid = sm.all_checks(service_list=['carState', 'controlsState'])

    longitudinalPlanSP = plan_sp_send.longitudinalPlanSP
    longitudinalPlanSP.longitudinalPlanSource = self.source
    longitudinalPlanSP.vTarget = float(self.output_v_target)
    longitudinalPlanSP.aTarget = float(self.output_a_target)
    longitudinalPlanSP.events = self.events_sp.to_msg()

    # Smart Cruise Control
    smartCruiseControl = longitudinalPlanSP.smartCruiseControl
    # Vision Control
    sccVision = smartCruiseControl.vision
    sccVision.state = self.scc.vision.state
    sccVision.vTarget = float(self.scc.vision.output_v_target)
    sccVision.aTarget = float(self.scc.vision.output_a_target)
    sccVision.currentLateralAccel = float(self.scc.vision.current_lat_acc)
    sccVision.maxPredictedLateralAccel = float(self.scc.vision.max_pred_lat_acc)
    sccVision.enabled = self.scc.vision.is_enabled
    sccVision.active = self.scc.vision.is_active
    # Map Control
    sccMap = smartCruiseControl.map
    sccMap.state = self.scc.map.state
    sccMap.vTarget = float(self.scc.map.output_v_target)
    sccMap.aTarget = float(self.scc.map.output_a_target)
    sccMap.enabled = self.scc.map.is_enabled
    sccMap.active = self.scc.map.is_active

    # Speed Limit
    speedLimit = longitudinalPlanSP.speedLimit
    resolver = speedLimit.resolver
    resolver.speedLimit = float(self.resolver.speed_limit)
    resolver.speedLimitLast = float(self.resolver.speed_limit_last)
    resolver.speedLimitFinal = float(self.resolver.speed_limit_final)
    resolver.speedLimitFinalLast = float(self.resolver.speed_limit_final_last)
    resolver.speedLimitValid = self.resolver.speed_limit_valid
    resolver.speedLimitLastValid = self.resolver.speed_limit_last_valid
    resolver.speedLimitOffset = float(self.resolver.speed_limit_offset)
    resolver.distToSpeedLimit = float(self.resolver.distance)
    resolver.source = self.resolver.source
    assist = speedLimit.assist
    assist.state = self.sla.state
    assist.enabled = self.sla.is_enabled
    assist.active = self.sla.is_active
    assist.vTarget = float(self.sla.output_v_target)
    assist.aTarget = float(self.sla.output_a_target)

    # E2E Alerts
    e2eAlerts = longitudinalPlanSP.e2eAlerts
    e2eAlerts.greenLightAlert = self.e2e_alerts_helper.green_light_alert
    e2eAlerts.leadDepartAlert = self.e2e_alerts_helper.lead_depart_alert

    pm.send('longitudinalPlanSP', plan_sp_send)
