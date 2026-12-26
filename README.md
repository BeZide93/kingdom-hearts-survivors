# Kingdom Hearts Survivors

KingdomAPI v2 migration preview for KH2FM on Windows x64. The first step checks field state, enemy table lookups and a room-bound timer. It cannot create enemies, award XP or run automatic attacks yet. Existing Survivors.sav files are left untouched.

## First test

1. Use the original [KingdomAPI](https://github.com/TopazTK/KingdomAPI/tree/2215153e9cc47ec079c0bba9efc508abb26da9bb) in the active OpenKH mod root at `dll/KingdomAPI.dll`. Close KH2 and back up your old plugin, INI and profile outside the plugin directory.
2. Extract the Survivors-KAPI-preview-x64 artifact into that root. Keep exactly one copy of `dll/kingdomapi/Survivors.dll` beside `Survivors.ini`. Leave `Preview=0` for the first run. Old EnableGameplay and MaxEnemies keys are ignored.
3. Enter a field with Sora on a test save. Hold R3 and tap D-pad Up once. Inspect `dll/kingdomapi/Survivors.log` for the latest session, eight symbol results, `mode=diagnostic`, world and room and entries for 301, 302, 303 and 120. An entry of 1 only confirms a non-null lookup. It says nothing about loaded models, available memory or spawn safety.
4. Test room changes and opening a menu. Check the log for blocked state and room changes. If a symbol is missing, a fault appears or field state looks wrong, stop here and keep the log. If no log appears, check the active mod path, permissions and plugin loading.
5. For a short test set `Preview=1` and `Minutes=1` under `[Mod]` and restart. The timer accepts 1–20 minutes and defaults to 20. Visit The Great Maw and check the candidate gate (world 4, room 2 or 17, decimal) against your log.
6. Hold R3 and tap Up to open the lobby, then Down to start. Tap Down again while holding R3 for remaining time and the next planned object. Up with R3 cancels. Menu and event gates suspend the timer. Leaving the field or changing room or player resets the preview. Check that the timer finishes with no rewards or save changes.

The timer caps elapsed time at 100 ms per callback to limit jumps after stalls. The preview uses the game's pad state and Western message encoding. It does not consume input, so normal game actions can also fire. There are no F-key or XInput shortcuts. Set Preview back to 0 and restart for diagnostics, or remove the plugin DLL to unload it on next launch.

## Runtime and tests

The plugin links symbols through the [KingdomAPI non-rerouting interface](https://codeberg.org/TopazTK/KingdomAPI/wiki/Getting-Started) during initialization. There is no Steam address fallback. Missing core imports leave the callback inactive. A missing information window only disables the preview. Initialization keeps the module loaded because the pinned host can retain callbacks after unloading a rejected binary.

Use MSVC x64 and CMake 3.20+ with C++20. Run these commands from the repository root.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --verbose
cmake --install build --config Release --prefix out
```

Only install from `out/`. The build directory contains a test double named KingdomAPI.dll that must never go into the game. CI builds the pinned upstream separately and checks its export table without executing its initialization code. For that check locally, add `-DKAPI_REFERENCE=C:/path/to/KingdomAPI.dll` while configuring. Other compilers build the portable mechanics tests only.

See [ROADMAP.md](ROADMAP.md) for what still needs testing inside KH2, including Proton.
