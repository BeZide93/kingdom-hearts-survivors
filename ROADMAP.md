# Survivors roadmap

## 0.2.0 preview · Original KingdomAPI v2

- [x] Retire the Steam address map, actor factory calls, VM traps and XInput polling. Use priority 1, non-rerouting imports and a distinct binary label.
- [x] Log field transitions, probe four candidate object IDs through YS::OBJENTRY::Get and connect the run timer to the optional lobby preview.
- [x] Test plugin load, missing bindings, input edges, blocked frames and room changes with a test host. Compare requested export names with the pinned upstream DLL in Windows CI.
- [ ] Verify on KH2FM. Check both Great Maw room IDs, object results, timer start, pause, cancellation, completion, event and room transitions and death.
- [ ] Verify coexistence with Magic Plus and test Panacea under ARM64 Proton.

## Arena integration

- [ ] Validate an idle, mission-free arena and establish a supported preload, creation and cleanup path. Investigate game area scripts if the host lacks a factory. A table entry does not establish spawn support.
- [ ] Prove one enemy can move, attack, die and award exactly one KO. Check ownership and handle reuse before touching other enemies. Inspect YS::ENEMY::_OVR__dead as a potential event source only.
- [ ] Repeat 10 times and verify resource recovery. Profile caps 1, 4 and 8 before raising limits. Test interruptions and failure cleanup.
- [ ] Connect a verified targeting and damage path with Magic Plus. Test party interference, terrain, collision and delayed hit attribution.

## Run and progression

- [x] Keep portable timers, six automatic patterns, simulated XP, levels, rarity, reroll, banish, elite schedule, meta rewards and Endless logic. Offline tests cover a 20-minute simulation and seeded choices.
- [ ] Connect real combat to the run. Implement persistent HUD, card selection, game pause, victory and defeat cleanup.
- [ ] Restore profile persistence after verifying save isolation. Add bosses, chests, inventory and multiple arenas. Stress test extended sessions.

## References

The previous 0.1.0 Steam adapter was unverified in-game. Its raw calls are retired in this preview. Follow the [Windows checks](https://github.com/BeZide93/kingdom-hearts-survivors/actions/workflows/build.yml), [pinned host](https://github.com/TopazTK/KingdomAPI/tree/2215153e9cc47ec079c0bba9efc508abb26da9bb/include/kingdom2) and [OpenKH object list](https://openkh.dev/kh2/dictionary/obj.html). Keep the shared combat and import helpers aligned with [Magic Plus](https://github.com/BeZide93/kh2-magic-plus).
