# prime: RAV4 Prime longitudinal tuning on sunnypilot

`prime` is sunnypilot's `staging` source plus a few longitudinal patches. CI builds it into `prime-prebuilt`,
which is the branch the device installs.

## Settings (sunnylink and `/data/params/d`)

| Param | Page | Values | What it does |
|---|---|---|---|
| `AutospeedMode` | Cruise | 0 Full (stock), 1 Highway | Highway: when the set speed is above `AutospeedHighwaySpeed` and the car is within 5 mph of it, cruise holds the set speed. The model takes over immediately when it brakes at -0.6 m/s^2 or harder, or when its plan shows a stop or a drop below 0.6x the current speed (or more than 15 mph) |
| `AutospeedHighwaySpeed` | Cruise | 25-80 mph, default 35 | Threshold for Highway mode |
| `LeadStopDistance` | Cruise | 3.0-8.0 m, default 6.0 | Radar distance kept to a stopped lead car. Fades in below 45 mph and applies fully below 17 mph, so braking starts within ~1 m of where stock starts |
| `CruiseSpeedTolerance` | Cruise | 0-5 mph, default 0 | Lets speed drift up to this much over the set speed and half as much under, with part of the grade acting on the car inside that band |
| `SmoothFinalStop` | Cruise | on/off | Below 7 mph, eases braking toward -0.45 m/s^2 when there is room (urgent braking and close leads untouched), and ramps the standstill hold at 0.3 m/s^3 while still rolling |
| `CoastToStops` | Cruise | on/off | When the model plans a stop ahead (plan under 2 m/s or shouldStop) above 11 mph, adds a lift-off candidate at 85% of the RAV4 Prime's measured lift-off decel (-0.61 at 15 mph to -0.79 m/s^2 at 75 mph), so slowing starts before the model brakes |
| `CustomFollowDistance` / `FollowDistance` | Cruise | on/off, 1.25-2.0 s | Replaces the personality's follow time (Standard 1.45, Aggressive 1.25). Floored at 1.25 s: in `follow_sim.py`, a lead braking at -3 m/s^2 from 60 mph collides at 1.1 s |
| `ToyotaQuickLaunch` | Vehicle > Toyota | on/off | Hybrids: start the gas request at zero when pulling away instead of first unwinding the standstill brake hold |

Everything takes effect within 3 s, except `ToyotaQuickLaunch` and the standstill-hold part of `SmoothFinalStop`, which take effect on the next drive.

## Testing

Run these on the device against a copy of the install, with the changed files copied in:
`PYTHONPATH=<copy>:<copy>/openpilot python3 prime_tools/<script>`.

- `test_prime.py`: unit checks for Autospeed, cruise tolerance and stop distance.
- `test_quick_launch.py`: the Toyota launch timing.
- `follow_sim.py`: steady-state gaps and hard lead braking at several follow times.
- `driver_profile_extract.py` (device) and `driver_profile_compare.py` (anywhere): compare your driving with openpilot's.
- `replay_planner.py <route> <mode> [extras 0/1]`: runs a drive's rlogs back through the planner, so two modes can be compared
  frame by frame. Use it before shipping any planner change.

## Layout

- Commits on top of the upstream base: the openpilot and sunnylink changes.
- `patches/opendbc/*.patch`: changes to the opendbc submodule. They are applied during the CI build, so the
  submodule pin stays upstream's. The source for these patches is the `prime` branch of `emilyastranova/opendbc`.
- `.github/workflows/prime-sync.yaml`: runs daily. It rebases `prime` onto the master commit that upstream
  `staging` was built from, checks that the patches still apply, and starts the build.
- `.github/workflows/sunnypilot-build-prebuilt.yaml`: upstream's build workflow, changed to publish to this fork.

## When sync fails

The upstream changes conflicted with a patch.

1. Find the `master commit:` line in `git log -1 upstream/staging`.
2. Run `git rebase --onto <that sha> $(git merge-base prime upstream/master) prime`.
3. Fix the conflicts and force-push.

For an opendbc patch, rebase `emilyastranova/opendbc@prime` onto the new submodule pin and regenerate it with
`git format-patch`.
