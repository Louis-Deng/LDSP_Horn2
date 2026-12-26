# Shared room processing updates

The [consumer workflow](../.github/workflows/update-reverb.yml) checks HybridReverb2 main daily at 05:23 UTC. To check sooner, run **Update shared room processing** from Actions on main. Enable Actions, allow the listed actions and enable **Allow GitHub Actions to create and approve pull requests** in repository settings. The workflow only opens or updates a PR. Review and merge it manually.

Each consumer compares its pin with upstream HEAD across the paths in [the updater](../scripts/update_reverb.py). Changes outside those paths alone have no effect. A changed dependency advances the pin, the last version component and the README together. Pending updates share one automation branch and one bump relative to main. An already merged revision causes no change. A rewritten upstream history or inconsistent README stops the update for review.

Before opening the PR the workflow builds the Linux Release VST3 against the candidate and runs SpatializerTest. If main moves during validation, rerun on the new main. Review the upstream diff and expand the generated release note for audible or compatibility changes. Check required CI separately because PRs created by the default GitHub token may not trigger other workflows.

## Register another consumer

Copy the workflow, updater and [fixture test](../tests/test_update_reverb.py) into the consumer. Use a full SHA in `cmake/HybridReverb2.cmake` under `LDSP_REVERB_REVISION`, one numeric `*_VERSION` setting in `ProjectVersion.cmake`, and the README markers `Current version **0.6.0**` and `### 0.6.0` with the consumer's actual version. Adapt the monitored paths and fixture to the components used. Replace Horn2’s build preset, source override, targets and test filter with the consumer’s equivalents. Run the fixture locally with `python3 tests/test_update_reverb.py`, then enable the workflow in that repository. No upstream write token is needed for public sources.
