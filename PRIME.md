# prime: RAV4 Prime longitudinal tuning on sunnypilot

`prime` is sunnypilot's `staging` source plus a few longitudinal patches. CI builds it into `prime-prebuilt`,
which is the branch the device installs.

## Settings (sunnylink and `/data/params/d`)

| Param | Page | Values | What it does |
|---|---|---|---|
| `AutospeedMode` | Cruise | 0 Full (stock), 1 Stops Only | Stops Only: the driving model can still stop the car and make clear slowdowns, but can no longer hold it below the set speed |
| `LeadStopDistance` | Cruise | 3.0–8.0 m, default 6.0 | Radar distance kept to a stopped lead car |
| `ToyotaQuickLaunch` | Vehicle › Toyota | on/off | Hybrids: start the gas request at zero when pulling away instead of first unwinding the standstill brake hold |

`AutospeedMode` and `LeadStopDistance` take effect within 3 s. `ToyotaQuickLaunch` takes effect on the next drive.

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
