# Survivors roadmap

Status for 0.1.0. Checked boxes indicate code or simulation, separate from gameplay verification.

## Phase 1 — Runtime

- [x] KingdomAPI v2 DLL, Steam profile checks, read-only diagnostic mode, Windows CI and loader test
- [ ] Verify on the installed host with Steam and ARM64 Proton. Check pause, world transitions and compatibility with other mods

## Phases 3 and 4 — Spawn and stress probes

- [x] Restrict entry to The Great Maw, check missions, preload objects, validate model names, call factory and track ownership
- [x] Probe one enemy, log HP, sheet reserve and capacity. Cap simultaneous spawns, avoid unlimited retries
- [ ] Confirm one active enemy moves, attacks, dies and awards exactly one kill
- [ ] Repeat 10 times. Compare free sheets and budget after cleanup. Profile at caps 1, 4 and 8 before raising limits
- [ ] Verify actor recycling, despawn behavior, cost recovery, room reload and failure cleanup. Confirm PC stat pool size on target build

## Phase 6 — Run

- [x] In-room lobby, timer, six automatic patterns, local XP, levels, randomized rarity, reroll and banish
- [x] Offline 20-minute simulation and 1,000 seeded upgrade sequences
- [ ] Verify damage, targeting, collision, XP, party interference and difficulty over a real run
- [ ] Replace information prompts with persistent HUD, simultaneous cards and proper world pause. Add terrain validation

## Phase 7 — Progression

- [x] Timed elites, HP scaling, three equippable perks, banked meta rank, results and Endless logic
- [ ] Dedicated bosses, final encounter, chests, inventory and multiple arenas
- [ ] Verify cleanup after victory or defeat, save isolation and long-run memory stability
- [ ] Tune speed and damage scaling, complete per-skill damage attribution including delayed hits

## Source references

- [KingdomAPI host](https://github.com/TopazTK/KingdomAPI/blob/mother/main.cpp) and [Magic Plus](https://github.com/BeZide93/kh2-magic-plus) for the corresponding combat snapshot
- OpenKH [worlds](https://openkh.dev/kh2/) and [object IDs](https://openkh.dev/kh2/dictionary/obj.html)
- PC research [actor and sheet layout](https://github.com/TCM-Murray/Kingdom-Hearts-II-Coop-Multiplayer/blob/0bac33afbd8cc2c9d76750a102a52ab0cf9847fb/src/dll/game.hpp), [spawn prerequisites](https://github.com/TCM-Murray/Kingdom-Hearts-II-Coop-Multiplayer/blob/0bac33afbd8cc2c9d76750a102a52ab0cf9847fb/src/dll/spawn_sync.cpp), [VM conventions](https://github.com/TCM-Murray/Kingdom-Hearts-II-Coop-Multiplayer/blob/0bac33afbd8cc2c9d76750a102a52ab0cf9847fb/src/dll/world_census.cpp)
- These Steam-relative addresses and ABI assumptions require in-game confirmation. No PS2 address is used. No change to the executable on disk or the game's capacity limits.

## Verification history

- [x] 2026-12-24 · [Windows x64 build, mechanics and DLL load test](https://github.com/BeZide93/kingdom-hearts-survivors/actions/runs/51592207051). No game was launched by these tests.
- [x] Added a Windows memory fixture for actor handles, field and menu gates, elite HP, one KO per actor and rejection of a recycled handle. See [CI](https://github.com/BeZide93/kingdom-hearts-survivors/actions/workflows/build.yml) for the latest results.
