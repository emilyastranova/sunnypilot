"""Offline checks for the prime tuning patches. Run inside a copy of the device install."""
import types, numpy as np
from unittest import mock

# ---------- 1. Autospeed mode blend ----------
from openpilot.sunnypilot.selfdrive.controls.lib import longitudinal_planner as lpsp
from opendbc.car.interfaces import ACCEL_MAX
obj = types.SimpleNamespace(autospeed_mode=lpsp.AUTOSPEED_FULL)
f = lpsp.LongitudinalPlannerSP.apply_autospeed_mode
assert f(obj, 0.05, False) == 0.05
obj.autospeed_mode = lpsp.AUTOSPEED_STOPS_ONLY
for a, stop, exp in [(0.05, False, ACCEL_MAX), (-0.3, False, ACCEL_MAX), (-1.0, False, -1.0), (-2.0, False, -2.0), (0.05, True, 0.05)]:
  got = f(obj, a, stop); assert abs(got-exp) < 1e-6, (a, stop, got, exp)
mid = f(obj, -0.7, False); assert -0.7 < mid < ACCEL_MAX
print("autospeed blend ok; -0.7 ->", round(mid, 3))

# ---------- 2. MPC stop distance ----------
from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import LongitudinalMpc, STOP_DISTANCE
def stop_gap(stop_distance, v0=13.0, lead_x=70.0):
  mpc = LongitudinalMpc(); mpc.stop_distance = stop_distance
  lead = types.SimpleNamespace(present=True, dRel=lead_x, vLead=0.0, aLeadK=0.0, aLeadTau=1.5, modelProb=0.0)
  radar = types.SimpleNamespace(leadOne=lead, leadTwo=types.SimpleNamespace(present=False))
  x, v, a, dt, fcw = 0.0, v0, 0.0, 0.05, 0
  for _ in range(1200):
    lead.dRel = lead_x - x
    mpc.set_cur_state(v, a); mpc.update(None, radar)
    a = float(np.interp(0.1, [0, 0.2], mpc.a_solution[:2]))  # small actuator lead
    fcw = max(fcw, mpc.crash_cnt)
    v = max(0.0, v + a*dt); x += v*dt
    if v < 0.02 and _ > 50: break
  return lead_x - x, fcw
g6, f6 = stop_gap(STOP_DISTANCE); g35, f35 = stop_gap(3.5); g8, f8 = stop_gap(8.0)
print(f"stop gap: 6.0m->{g6:.2f}  3.5m->{g35:.2f}  8.0m->{g8:.2f}  fcw={f6},{f35},{f8}")
assert g35 < g6 < g8 and abs((g6-g35) - 2.5) < 1.0 and f35 == 0

# ---------- 3. Toyota quick launch ----------
from opendbc.car import structs
from opendbc.car.toyota.interface import CarInterface
from opendbc.car.toyota.values import ToyotaFlags
from opendbc.sunnypilot.car.toyota.values import ToyotaFlagsSP
def launch_trace(quick):
  CP = CarInterface.get_non_essential_params("TOYOTA_RAV4_TSS2")  # non-SecOC so no key is needed
  CP.flags |= ToyotaFlags.HYBRID.value
  CP_SP = CarInterface.get_non_essential_params_sp(CP, "TOYOTA_RAV4_TSS2")
  if quick: CP_SP.flags |= ToyotaFlagsSP.QUICK_LAUNCH.value
  ci = CarInterface(CP, CP_SP)
  CC, CC_SP = structs.CarControl(), structs.CarControlSP()
  CC.enabled = CC.longActive = True
  out = []
  for i in range(150):
    ci.update([])
    st = structs.CarControl.Actuators.LongControlState
    CC.actuators.longControlState = st.stopping if i < 60 else st.pid
    CC.actuators.accel = -2.0 if i < 60 else 0.8
    ci.apply(CC.as_reader(), CC_SP, i * 10_000_000)
    out.append(ci.CC.accel)
  return out
slow, quick = launch_trace(False), launch_trace(True)
def first_positive(tr): return next(i for i, a in enumerate(tr) if i >= 60 and a > 0.0) - 60
print("frames from release to positive accel cmd: stock", first_positive(slow), "quick", first_positive(quick))
assert first_positive(quick) < first_positive(slow)
print("ALL OK")
