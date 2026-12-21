"""Replay a drive's rlogs through the patched longitudinal planner and compare modes."""
import sys, os, glob, collections
import openpilot.cereal.messaging as messaging
from openpilot.tools.lib.logreader import LogReader
from openpilot.common.params import Params

MODE = int(sys.argv[2]); EXTRA = (sys.argv[3] == "1") if len(sys.argv) > 3 else False
OVERRIDES = {"AutospeedMode": MODE, "AutospeedHighwaySpeed": 35.0, "LeadStopDistance": 4.0, "CruiseSpeedTolerance": 2.0, "SmoothFinalStop": EXTRA, "CoastToStops": EXTRA, "CustomFollowDistance": EXTRA, "FollowDistance": 1.25}
_orig_get = Params.get
def fake_get(self, key, *a, **k):
  key_s = key.decode() if isinstance(key, bytes) else key
  return OVERRIDES[key_s] if key_s in OVERRIDES else _orig_get(self, key, *a, **k)
Params.get = fake_get
_orig_get_bool = Params.get_bool
Params.get_bool = lambda self, key, *a, **k: OVERRIDES[key] if key in OVERRIDES else _orig_get_bool(self, key, *a, **k)

from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner

class FakeSM:
  def __init__(self): self.msgs = {}; self.logMonoTime = collections.defaultdict(int)
  def __getitem__(self, k):
    if k not in self.msgs: self.msgs[k] = getattr(messaging.new_message(k), k)
    return self.msgs[k]
  def __contains__(self, k): return True
  updated = collections.defaultdict(lambda: True); alive = collections.defaultdict(lambda: True); valid = collections.defaultdict(lambda: True)
  recv_frame = collections.defaultdict(int); frame = 0
  def all_checks(self, *a, **k): return True

r = sys.argv[1]; base = '/data/media/0/realdata'
segs = sorted(glob.glob(f'{base}/{r}--*'), key=lambda p: int(p.rsplit('--', 1)[1]))
sm = FakeSM(); planner = None; t0 = None
for sp in segs:
  p = sp + '/rlog.zst'
  if not os.path.exists(p): continue
  for m in LogReader(p):
    w = m.which(); t0 = t0 or m.logMonoTime
    if w == 'carParams' and planner is None:
      CP = m.carParams
    if w == 'carParamsSP' and planner is None and 'CP' in dir():
      planner = LongitudinalPlanner(CP, m.carParamsSP)
    if w in ('carState','controlsState','selfdriveState','radarState','carControl','vehicleParameters','liveMapDataSP','gpsLocationExternal','gpsLocationSP','carStateSP','longitudinalPlanSP'):
      sm.msgs[w] = getattr(m, w); sm.logMonoTime[w] = m.logMonoTime
    elif w == 'modelV2' and planner is not None and 'carState' in sm.msgs:
      sm.msgs['modelV2'] = m.modelV2; sm.logMonoTime['modelV2'] = m.logMonoTime
      planner.update(sm)
      t = (m.logMonoTime - t0) / 1e9
      cc = sm.msgs.get('carControl')
      print(f"{t:.2f} {int(cc.longActive) if cc else 0} {sm['carState'].vEgo*2.237:.1f} {cc.hudControl.setSpeed*2.237 if cc else 0:.0f} {m.modelV2.action.desiredAcceleration:.2f} {planner.output_a_target:.2f} {str(planner.mpc.source)[:6]} {int(planner.output_should_stop)} {planner.autospeed_weight:.2f} {int(getattr(planner, 'coasting', False))}")
