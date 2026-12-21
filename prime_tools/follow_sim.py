import types, numpy as np
import openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc as lm
def run(follow, v_lead=15.6, gap0=60.0, T=60.0, brake_at=None, lead_brake=-3.0):
  mpc = lm.LongitudinalMpc(); mpc.follow_time = follow
  lead = types.SimpleNamespace(present=True, dRel=gap0, vLead=v_lead, aLeadK=0.0, aLeadTau=1.5, modelProb=0.0)
  radar = types.SimpleNamespace(leadOne=lead, leadTwo=types.SimpleNamespace(present=False))
  x, v, a, xl, vl, dt = 0.0, v_lead, 0.0, gap0, v_lead, 0.05
  gaps=[]; fcw=0; amin=0
  for i in range(int(T/dt)):
    al = lead_brake if (brake_at is not None and i*dt >= brake_at and vl > 0) else 0.0
    vl = max(0.0, vl + al*dt); xl += vl*dt
    lead.dRel = xl - x; lead.vLead = vl; lead.aLeadK = al
    mpc.set_cur_state(v, a); mpc.update(None, radar)
    a = float(np.interp(0.15, [0, 0.2], mpc.a_solution[:2])); amin=min(amin,a)
    v = max(0.0, v + a*dt); x += v*dt
    gaps.append(xl - x); fcw = max(fcw, mpc.crash_cnt)
  return gaps, fcw, amin
for v_mph in (25, 35, 55):
  vl = v_mph/2.237; row=[]
  for f in (None, 1.25, 1.1, 1.0):
    g, _, _ = run(f, v_lead=vl, gap0=vl*2.5+6)
    ss = np.mean(g[-200:]); row.append(f"{'stock 1.45' if f is None else f}: {ss:5.1f} m ({ss/vl:.2f} s)")
  print(f"{v_mph} mph steady gap ->", " | ".join(row))
for v_mph in (35, 60):
  vl=v_mph/2.237
  for lb in (-3.0, -3.5):
    row=[]
    for f in (None, 1.25, 1.1, 1.0):
      tf = 1.45 if f is None else f
      g, fcw, amin = run(f, v_lead=vl, gap0=vl*tf+6, T=40, brake_at=10, lead_brake=lb)
      row.append(f"{('stock' if f is None else f)}: min gap {min(g):5.1f} m")
    print(f"lead brakes {lb} from {v_mph} mph ->", " | ".join(row))
