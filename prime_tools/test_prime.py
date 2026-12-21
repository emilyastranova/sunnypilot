"""Offline checks for prime tuning v2. Run inside a copy of the device install."""
import types, numpy as np
from unittest import mock
from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.selfdrive.controls.lib import longitudinal_planner as lpsp
SP = lpsp.LongitudinalPlannerSP
MPH = CV.MPH_TO_MS

def fake_sm(plan_speeds, should_stop=False, pitch=0.0):
  model = types.SimpleNamespace(action=types.SimpleNamespace(shouldStop=should_stop), velocity=types.SimpleNamespace(x=plan_speeds))
  cc = types.SimpleNamespace(orientationNED=[0.0, pitch, 0.0])
  return {'modelV2': model, 'carControl': cc}

def planner_stub(mode, hwy_mph=35.0, tol_mph=0.0):
  o = types.SimpleNamespace(autospeed_mode=mode, autospeed_highway_speed=hwy_mph*MPH, autospeed_weight=1.0, cruise_speed_tolerance=tol_mph*MPH)
  o.model_plans_slowdown = lambda sm, v: SP.model_plans_slowdown(o, sm, v)
  return o

# ---------- 1. Autospeed Highway ----------
v = 44*MPH; e2e, others = -0.05, 0.3   # model mildly holding back, cruise wants to accelerate
o = planner_stub(lpsp.AUTOSPEED_FULL)
assert SP.apply_autospeed_mode(o, fake_sm([v*0.95]*33), v, 50*MPH, e2e, others) == e2e
o = planner_stub(lpsp.AUTOSPEED_HIGHWAY)
out = [SP.apply_autospeed_mode(o, fake_sm([v*0.95]*33), v, 50*MPH, e2e, others) for _ in range(int(3/DT_MDL))]
assert abs(out[-1] - others) < 1e-6 and out[0] < out[-1], "released smoothly to cruise"
print(f"highway, open road: model released over {sum(1 for x in out if x < others - 1e-6)*DT_MDL:.1f}s -> {out[-1]:.2f}")
for name, plan, stop in [("stop ahead", [v, 10, 2, 0], False), ("roundabout 0.36x", [v, v*0.36], False), ("15mph drop", [v, v-7.5], False), ("shouldStop", [v], True)]:
  got = SP.apply_autospeed_mode(o, fake_sm(plan, stop), v, 50*MPH, -0.8, others)
  assert got == -0.8, (name, got)
print("highway: stops, roundabouts, big drops and shouldStop hand control back to the model immediately")
o = planner_stub(lpsp.AUTOSPEED_HIGHWAY)
assert SP.apply_autospeed_mode(o, fake_sm([v*0.95]*33), 30*MPH, 30*MPH, e2e, others) == e2e
print("highway: set speed at/below threshold behaves like Full")
o = planner_stub(lpsp.AUTOSPEED_HIGHWAY)
assert SP.apply_autospeed_mode(o, fake_sm([v*0.95]*33), 20*MPH, 57*MPH, e2e, others) == e2e
print("highway: driving slowly with a high set speed behaves like Full")
o = planner_stub(lpsp.AUTOSPEED_HIGHWAY)
assert SP.apply_autospeed_mode(o, fake_sm([v*0.95]*33), v, 50*MPH, -0.7, others) == -0.7
print("highway: firm model braking always counts")

# ---------- 2. Cruise tolerance ----------
o = planner_stub(lpsp.AUTOSPEED_FULL, tol_mph=2.0); vc = 45*MPH
assert SP.apply_cruise_tolerance(o, fake_sm([]), vc, vc) == vc
assert abs(SP.apply_cruise_tolerance(o, fake_sm([]), vc, vc + 3*MPH) - (vc + 2*MPH)) < 1e-6
assert abs(SP.apply_cruise_tolerance(o, fake_sm([]), vc, vc - 2*MPH) - (vc - 1*MPH)) < 1e-6
down = SP.apply_cruise_tolerance(o, fake_sm([], pitch=-0.05), vc, vc + 0.5*MPH) - (vc + 0.5*MPH)
up = SP.apply_cruise_tolerance(o, fake_sm([], pitch=0.05), vc, vc) - vc
assert down > 0 and up < 0
o0 = planner_stub(lpsp.AUTOSPEED_FULL, tol_mph=0.0)
assert SP.apply_cruise_tolerance(o0, fake_sm([], pitch=-0.05), vc, vc + 1) == vc
print(f"cruise tolerance ok: 3% downhill adds {down:.2f} m/s^2, 3% uphill {up:.2f} m/s^2; 0 mph is stock")

# ---------- 3. MPC stop distance: same braking start, closer final gap ----------
from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import LongitudinalMpc, STOP_DISTANCE
def stop_run(stop_distance, v0=15.6, lead_x=90.0):
  mpc = LongitudinalMpc(); mpc.stop_distance = stop_distance
  lead = types.SimpleNamespace(present=True, dRel=lead_x, vLead=0.0, aLeadK=0.0, aLeadTau=1.5, modelProb=0.0)
  radar = types.SimpleNamespace(leadOne=lead, leadTwo=types.SimpleNamespace(present=False))
  x, v, a, dt, brake_start = 0.0, v0, 0.0, 0.05, None
  for i in range(2000):
    lead.dRel = lead_x - x
    mpc.set_cur_state(v, a); mpc.update(None, radar)
    a = float(np.interp(0.1, [0, 0.2], mpc.a_solution[:2]))
    if brake_start is None and a < -0.3: brake_start = lead_x - x
    v = max(0.0, v + a*dt); x += v*dt
    if v < 0.02 and i > 50: break
  return lead_x - x, brake_start
g6, b6 = stop_run(STOP_DISTANCE); g4, b4 = stop_run(4.0); g35, b35 = stop_run(3.5)
print(f"from 35 mph: stock stop {g6:.2f} m (braking from {b6:.1f} m) | 4.0: {g4:.2f} m (from {b4:.1f} m) | 3.5: {g35:.2f} m (from {b35:.1f} m)")
assert g35 < g4 < g6 and g35 > 3.2 and abs(b4 - b6) < 1.0 and abs(b35 - b6) < 1.0, "braking must start where stock does"
# ---------- 7. Follow distance ----------
o = types.SimpleNamespace(mpc=types.SimpleNamespace(stop_distance=6.0, follow_time=None))
vals = {"CustomFollowDistance": True, "FollowDistance": 1.0}
o.params = types.SimpleNamespace(get=lambda k, return_default=False: {"AutospeedMode": 0, "AutospeedHighwaySpeed": 35.0, "LeadStopDistance": 6.0, "CruiseSpeedTolerance": 0.0, "FollowDistance": vals["FollowDistance"]}[k],
                                 get_bool=lambda k: vals.get(k, False))
SP._read_long_tuning_params(o); assert o.mpc.follow_time == 1.25, "floored at Aggressive"
vals["FollowDistance"] = 1.6; SP._read_long_tuning_params(o); assert o.mpc.follow_time == 1.6
vals["CustomFollowDistance"] = False; SP._read_long_tuning_params(o); assert o.mpc.follow_time is None
print("follow distance ok: floored at 1.25 s, off keeps the personality")

# ---------- 4. Smooth final stop ----------
def sm_lead(present=False, d=0.0):
  sm = fake_sm([])
  sm['radarState'] = types.SimpleNamespace(leadOne=types.SimpleNamespace(present=present, dRel=d))
  return sm
o = types.SimpleNamespace(smooth_final_stop=True, mpc=types.SimpleNamespace(stop_distance=4.0))
f = lambda sm, v, a: SP.apply_smooth_final_stop(o, sm, v, a)
eased = f(sm_lead(), 1.0, -1.0); assert -1.0 < eased < -0.45, eased
assert f(sm_lead(), 1.0, -2.0) == -2.0, "urgent braking untouched"
assert f(sm_lead(), 5.0, -1.0) == -1.0, "only in the last few mph"
assert f(sm_lead(True, 4.3), 1.5, -1.0) == -1.0, "no easing without room behind a lead"
assert f(sm_lead(True, 12.0), 1.5, -1.0) > -1.0, "eases with room behind a lead"
o.smooth_final_stop = False; assert f(sm_lead(), 1.0, -1.0) == -1.0
print(f"smooth final stop ok: -1.0 at 1 m/s eases to {eased:.2f}; urgent, close-lead and higher-speed braking untouched")

# ---------- 5. Coast into stops ----------
o = types.SimpleNamespace(coast_to_stops=True, coasting=False)
c = lambda sm, v: SP.coast_candidate(o, sm, v)
coast35 = c(fake_sm([15, 9, 3, 0.5]), 15.6); assert -0.65 < coast35 < -0.55, coast35
assert c(fake_sm([30, 9, 0]), 29.0) < c(fake_sm([8, 3, 0]), 8.0) < 0, 'lift-off decel grows with speed'
assert c(fake_sm([15, 14, 13]), 15.0) is None
assert c(fake_sm([4, 1, 0]), 4.0) is None
assert c(fake_sm([15, 15], should_stop=True), 15.0) is not None
o.coast_to_stops = False; assert c(fake_sm([15, 3, 0]), 15.0) is None
print(f"coast into stops ok: {coast35:.2f} m/s^2 at 35 mph")

# ---------- 6. Stopping ramp while rolling ----------
from openpilot.common.params import Params
from openpilot.selfdrive.controls.lib import longcontrol as lcm
from opendbc.car import structs as cs_structs
for smooth in (False, True):
  with mock.patch.object(Params, 'get_bool', lambda self, k, *a, **kw: smooth if k == "SmoothFinalStop" else False):
    CP = cs_structs.CarParams(); CP.stopAccel = -2.0; CP.longitudinalTuning.kiBP = [0.]; CP.longitudinalTuning.kiV = [0.]
    lc = lcm.LongControl(CP, cs_structs.CarParamsSP())
  CS = types.SimpleNamespace(aEgo=-0.5, vEgo=0.2, standstill=False, brakePressed=False, cruiseState=types.SimpleNamespace(standstill=False))
  out = [lc.update(True, CS, -0.5, False, (-3.5, 2.0))]
  for _ in range(50): out.append(lc.update(True, CS, -0.5, True, (-3.5, 2.0)))  # 0.5 s rolling in stopping
  CS.standstill = True
  for _ in range(200): out.append(lc.update(True, CS, -0.5, True, (-3.5, 2.0)))
  print(f"smooth={smooth}: accel after 0.5 s rolling {out[50]:.2f}, after stopping 2 s {out[-1]:.2f}")
  assert abs(out[-1] + 2.0) < 1e-6 and (out[50] > -0.7 if smooth else out[50] < -0.95)
print("ALL OK")
