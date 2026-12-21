#!/usr/bin/env python3
"""Extract longitudinal driving events from qlogs, labelled by who was driving.

Usage (on the device): driver_profile_extract.py <route> [<route> ...] > events.jsonl

Each output line is one event: a stop, a launch, a slowdown that did not end in a stop, or a stretch of steady
following. "driver" is "you" when openpilot was not controlling speed, "op" when it was. Accelerations are grade
corrected (a + g*sin(pitch)), so hills do not count as braking or coasting.
"""
import glob
import json
import math
import os
import sys

from openpilot.tools.lib.logreader import LogReader

BASE = '/data/media/0/realdata'
G = 9.81
MPH = 2.237


def samples(route):
  segs = sorted(glob.glob(f'{BASE}/{route}--*'), key=lambda p: int(p.rsplit('--', 1)[1]))
  st = dict(la=False, pitch=0.0, lead=False, d=0.0, vl=0.0, bl=False, br=False)
  out = []
  t0 = None
  for sp in segs:
    p = sp + '/qlog.zst'
    if not os.path.exists(p):
      continue
    try:
      for m in LogReader(p):
        w = m.which()
        if t0 is None:
          t0 = m.logMonoTime
        if w == 'carControl':
          st['la'] = m.carControl.longActive
          if len(m.carControl.orientationNED) == 3:
            st['pitch'] = m.carControl.orientationNED[1]
        elif w == 'radarState':
          lead = m.radarState.leadOne
          st.update(lead=lead.present, d=lead.dRel, vl=lead.vLead)
        elif w == 'carState':
          cs = m.carState
          out.append(dict(t=(m.logMonoTime - t0) / 1e9, v=cs.vEgo, a=cs.aEgo + G * math.sin(st['pitch']),
                          gas=cs.gasPressed, brk=cs.brakePressed, la=st['la'], lead=st['lead'], d=st['d'], vl=st['vl'],
                          blink=cs.leftBlinker or cs.rightBlinker))
    except Exception as e:  # corrupt segment: keep what was read
      print(f"warn {sp}: {e}", file=sys.stderr)
  return out


def who(rows):
  la = sum(r['la'] for r in rows) / len(rows)
  return 'op' if la > 0.9 else ('you' if la < 0.05 else None)


def band_time(rows, lo, hi):
  ts = [b['t'] - a['t'] for a, b in zip(rows, rows[1:]) if lo <= a['a'] < hi]
  return sum(ts)


def stop_event(rows, i_peak, i_stop):
  seg = rows[i_peak:i_stop + 1]
  d = who(seg)
  if d is None or len(seg) < 10:
    return None
  t_stop = seg[-1]['t']
  # distance travelled backwards from the stop
  dist = [0.0] * len(seg)
  for k in range(len(seg) - 2, -1, -1):
    dist[k] = dist[k + 1] + seg[k]['v'] * (seg[k + 1]['t'] - seg[k]['t'])
  ev = dict(kind='stop', driver=d, t=round(t_stop, 1), v0=round(seg[0]['v'] * MPH, 1), dur=round(t_stop - seg[0]['t'], 1),
            dist=round(dist[0], 1))
  ev['peak_decel'] = round(min(r['a'] for r in seg), 2)
  # decel onset: first sample slowing at least 0.3 m/s^2
  k_on = next((k for k, r in enumerate(seg) if r['a'] < -0.3), 0)
  ev['onset_dist'] = round(dist[k_on], 1)
  ev['onset_v'] = round(seg[k_on]['v'] * MPH, 1)
  ev['gentle_s'] = round(band_time(seg, -0.8, -0.2), 1)
  ev['firm_s'] = round(band_time(seg, -9, -0.8), 1)
  brake_rows = [r for r in seg if r['a'] < -0.2]
  ev['mean_decel'] = round(sum(r['a'] for r in brake_rows) / len(brake_rows), 2) if brake_rows else 0.0
  fin = [r['a'] for r in seg if 0.3 <= r['v'] <= 1.5]
  ev['final_decel'] = round(sum(fin) / len(fin), 2) if fin else None
  if d == 'you':
    # pedal truth: last gas release, first brake press
    k_lift = max((k for k, r in enumerate(seg) if r['gas']), default=-1) + 1
    k_brake = next((k for k, r in enumerate(seg) if r['brk'] and k >= k_lift), None)
    ev['coast_before_brake_s'] = round(seg[k_brake]['t'] - seg[k_lift]['t'], 1) if k_brake is not None else None
    ev['coast_before_brake_dist'] = round(dist[k_lift] - dist[k_brake], 1) if k_brake is not None else None
    ev['brake_onset_v'] = round(seg[k_brake]['v'] * MPH, 1) if k_brake is not None else None
  last = seg[-1]
  ev['lead_gap'] = round(last['d'], 1) if last['lead'] and last['d'] < 20 else None
  ev['blinker'] = any(r['blink'] for r in seg)
  return ev


def launch_event(rows, i0):
  # from standstill to 15 mph
  t0 = rows[i0]['t']
  seg = []
  for r in rows[i0:]:
    if r['t'] - t0 > 20:
      return None
    seg.append(r)
    if r['v'] * MPH >= 15:
      break
  else:
    return None
  d = who(seg)
  if d is None:
    return None
  k_move = next(k for k, r in enumerate(seg) if r['v'] > 0.5)
  return dict(kind='launch', driver=d, t=round(t0, 1), time_to_15=round(seg[-1]['t'] - seg[k_move]['t'], 1),
              peak_accel=round(max(r['a'] for r in seg), 2), lead=seg[0]['lead'] and seg[0]['d'] < 20)


def slowdown_events(rows):
  out = []
  i = 0
  n = len(rows)
  while i < n - 1:
    if rows[i]['v'] > 8:
      j, k_min = i, i
      while j < n and rows[j]['t'] - rows[i]['t'] < 30:
        if rows[j]['v'] < rows[k_min]['v']:
          k_min = j
        if rows[j]['v'] > rows[k_min]['v'] + 2:
          break
        j += 1
      drop = (rows[i]['v'] - rows[k_min]['v']) * MPH
      if drop >= 8 and rows[k_min]['v'] > 2.5:
        seg = rows[i:k_min + 1]
        d = who(seg)
        if d:
          out.append(dict(kind='slowdown', driver=d, t=round(rows[k_min]['t'], 1), v0=round(rows[i]['v'] * MPH, 1),
                          v1=round(rows[k_min]['v'] * MPH, 1), gentle_s=round(band_time(seg, -0.8, -0.2), 1),
                          firm_s=round(band_time(seg, -9, -0.8), 1), peak_decel=round(min(r['a'] for r in seg), 2),
                          brake_pedal=any(r['brk'] for r in seg) if d == 'you' else None))
        i = max(k_min, i + 1)
        continue
    i += 1
  return out


def following_events(rows):
  out = []
  run = []
  for r in rows + [dict(v=0, lead=False, la=None)]:
    steady = r['lead'] and r['v'] > 8 and abs(r['vl'] - r['v']) < 1.0 and 5 < r['d'] < 80
    if steady and (not run or run[-1]['la'] == r['la']):
      run.append(r)
      continue
    if len(run) > 30 and run[-1]['t'] - run[0]['t'] > 5:
      gaps = sorted(x['d'] / x['v'] for x in run)
      d = 'op' if run[0]['la'] else 'you'
      out.append(dict(kind='follow', driver=d, t=round(run[0]['t'], 1), dur=round(run[-1]['t'] - run[0]['t'], 1),
                      v=round(sum(x['v'] for x in run) / len(run) * MPH, 1), time_gap=round(gaps[len(gaps) // 2], 2)))
    run = [r] if steady else []
  return out


def coast_samples(rows):
  # no pedals, not under openpilot speed control, steady for 1.5 s: the car's own lift-off decel
  out = []
  run = []
  for r in rows:
    if not r['la'] and not r['gas'] and not r['brk'] and r['v'] > 3:
      run.append(r)
    else:
      if len(run) > 15:
        out += [dict(kind='coast', driver='car', v=round(x['v'] * MPH, 1), a=round(x['a'], 2)) for x in run[5::5]]
      run = []
  return out


def main():
  for route in sys.argv[1:]:
    rows = samples(route)
    if len(rows) < 50:
      continue
    events = []
    last_stop = -99
    for i, r in enumerate(rows):
      if r['v'] < 0.1 and r['t'] - last_stop > 15 and i > 0 and rows[i - 1]['v'] >= 0.1:
        j = i
        while j > 0 and r['t'] - rows[j]['t'] < 40 and rows[j - 1]['v'] >= rows[j]['v'] - 0.05:
          j -= 1
        if rows[j]['v'] >= 7:
          ev = stop_event(rows, j, i)
          if ev:
            events.append(ev)
        last_stop = r['t']
      if r['v'] < 0.1 and i + 1 < len(rows) and rows[i + 1]['v'] >= 0.1:
        ev = launch_event(rows, i)
        if ev:
          events.append(ev)
    events += slowdown_events(rows) + following_events(rows) + coast_samples(rows)
    for ev in events:
      ev['route'] = route
      print(json.dumps(ev))
    sys.stdout.flush()


if __name__ == '__main__':
  main()
