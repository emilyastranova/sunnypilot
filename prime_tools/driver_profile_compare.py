#!/usr/bin/env python3
"""Compare your driving with openpilot's from driver_profile_extract.py output.

Usage: driver_profile_compare.py events.jsonl
Runs anywhere with Python 3 (no openpilot needed): copy events.jsonl off the device first.
"""
import collections
import json
import statistics as st
import sys


def ver(route):
  n = int(route.split('--')[0], 16)
  return 'starpilot' if n <= 0x24d else ('staging' if n <= 0x24f else ('v1' if n == 0x250 else 'v2+'))


def med(xs):
  xs = [x for x in xs if x is not None]
  return round(st.median(xs), 2) if xs else None


def q(xs, p):
  xs = sorted(x for x in xs if x is not None)
  return round(xs[int(p * (len(xs) - 1))], 2) if xs else None


def main():
  E = [json.loads(line) for line in open(sys.argv[1])]
  for e in E:
    e['ver'] = ver(e['route'])
  groups = {'you': lambda e: e['driver'] == 'you', 'openpilot': lambda e: e['driver'] == 'op'}
  print("events:", dict(collections.Counter((e['kind'], e['driver']) for e in E if e['kind'] != 'coast')))
  for lead in (False, True):
    print(f"\nSTOPS {'behind a car' if lead else 'with no car ahead'}")
    for g, f in groups.items():
      S = [e for e in E if e['kind'] == 'stop' and f(e) and (e['lead_gap'] is not None) == lead]
      if S:
        print(f"  {g:10s} n={len(S):3d} from {med([e['v0'] for e in S])} mph, slowing starts {med([e['onset_dist'] for e in S])} m out,"
              f" {med([e['dur'] for e in S])} s long, gentle {med([e['gentle_s'] for e in S])} s, firm {med([e['firm_s'] for e in S])} s,"
              f" mean {med([e['mean_decel'] for e in S])}, peak {med([e['peak_decel'] for e in S])}, last mph {med([e['final_decel'] for e in S])}"
              + (f", gap {med([e['lead_gap'] for e in S])} m" if lead else ""))
    Y = [e for e in E if e['kind'] == 'stop' and e['driver'] == 'you' and (e['lead_gap'] is not None) == lead]
    print(f"  you lift off {med([e.get('coast_before_brake_s') for e in Y])} s ({med([e.get('coast_before_brake_dist') for e in Y])} m)"
          f" before braking, braking from {med([e.get('brake_onset_v') for e in Y])} mph")
  print("\nLAUNCHES 0-15 mph")
  for g, f in groups.items():
    L = [e for e in E if e['kind'] == 'launch' and f(e)]
    if L:
      print(f"  {g:10s} n={len(L):3d} {med([e['time_to_15'] for e in L])} s (p25 {q([e['time_to_15'] for e in L], .25)}, p75 {q([e['time_to_15'] for e in L], .75)}),"
            f" peak {med([e['peak_accel'] for e in L])} m/s^2")
  print("\nSLOWDOWNS that do not end in a stop")
  for g, f in groups.items():
    S = [e for e in E if e['kind'] == 'slowdown' and f(e)]
    if S:
      print(f"  {g:10s} n={len(S):3d} drop {med([e['v0'] - e['v1'] for e in S])} mph, gentle {med([e['gentle_s'] for e in S])} s,"
            f" firm {med([e['firm_s'] for e in S])} s, peak {med([e['peak_decel'] for e in S])}")
  print("\nFOLLOWING time gap")
  for g, f in groups.items():
    for lo, hi in ((15, 30), (30, 45), (45, 90)):
      F = [e['time_gap'] for e in E if e['kind'] == 'follow' and f(e) and lo <= e['v'] < hi]
      if F:
        print(f"  {g:10s} {lo}-{hi} mph: {med(F)} s (n={len(F)}, p25 {q(F, .25)}, p75 {q(F, .75)})")
  print("\nCOAST: the car's own lift-off decel")
  C = [e for e in E if e['kind'] == 'coast']
  for lo in range(10, 80, 10):
    Cb = [e['a'] for e in C if lo <= e['v'] < lo + 10]
    if len(Cb) > 20:
      print(f"  {lo}-{lo + 10} mph: {med(Cb)} m/s^2 (n={len(Cb)})")


if __name__ == '__main__':
  main()
