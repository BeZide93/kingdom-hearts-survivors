# Kingdom Hearts Survivors

Experimental KingdomAPI v2 plugin for KH2FM on Windows x64, Steam profile only. Start in an existing Great Maw room. Dynamic enemy creation, native damage and cleanup are unverified in-game. Use a disposable save and a quiet, open area. Normal game rewards, deaths and story behavior remain possible. Do not save afterwards.

## Diagnostic and single-enemy test

1. Install [KingdomAPI](https://github.com/TopazTK/KingdomAPI) in the mod root's `dll` folder via OpenKH. This repo does not redistribute the host, game assets or a save. Test this plugin alone first.
2. Extract [the Windows CI artifact](../../actions) into the same mod root. Keep `dll/kingdomapi/Survivors.dll` and `Survivors.ini` together. Back up the INI before updating.
3. Keep `EnableGameplay=0` for the first boot. In The Great Maw, press F8. Check `dll/kingdomapi/Survivors.log` for arena profile 1, state 3, room 0204 or 1104, mission 0, positive capacity and at least 21 free sheets. No log usually means the host did not load the DLL or the folder is unwritable. Do not proceed on a mismatch.
4. Set `EnableGameplay=1`, `Minutes=1` and `MaxEnemies=1`, restart, and return after the story battle. Clear the area first. Stand on level ground with space around you. F8 opens the lobby. Press R to request **one** enemy. Fight manually. The probe stops after a confirmed KO or 30 seconds. Verify movement, AI, HP, KO and disappearance. Check for an unconfirmed spawn, file timeout or callback fault.
5. Repeat the probe, then start a short run with F8 and Enter. Inspect free sheets and budget after the run and after a room change. Increase to 4, then 8 only after stable results. The intended full run is 20 minutes. The plugin cannot skip a failed profile check through configuration.
6. Disable by setting `EnableGameplay=0` and restarting or removing this DLL. Keep `Survivors.sav` for meta progress. It is separate from the game's save. The same Windows DLL is intended for Proton, including ARM translation, but is untested there.

## Controls

| Action | Keyboard | XInput controller 1 |
|---|---|---|
| Lobby / stop current run | F8 | Hold R3 and tap Up |
| Cycle gear / change upgrade | Left or Right | Hold R3 and tap Left or Right |
| Start / select / choose Endless | Enter | Hold R3 and tap Down |
| Spawn probe in lobby / reroll in run | R | Hold R3 and tap X |
| Banish highlighted perk | B | Hold R3 and tap Y |
| Show stats | F7 | Hold R3 and tap A |
| Cancel | Esc | Hold R3 and tap B |

Keys are observed and can also activate game actions. The native INFORMATION bar shows one option at a time. Three candidates are drawn when available. Choose within eight seconds or the highlighted upgrade is taken automatically. Enemies can keep moving while the mod's clock is paused.

## Rules

- Spawn from a ring centered on the starting position. Stay near it. New spawns require loaded files, available room capacity and a reserve of 20 stat sheets. The configured cap is 1–24, default 8. The game can refuse any request.
- Start with Chain Lightning. Earn XP for confirmed kills of tracked enemies. Choose among six automatic skills, Reach, Haste and Insight. Rarity increases a perk by one, two or three ranks up to eight. Three rerolls and two banishes per run.
- Elite requests at five-minute intervals use a stronger Large Body. The current version ends at the timer rather than requiring a final boss. Choose Endless during the ten-second victory window. Endless adds 10 percentage points of base HP per minute up to the configured code limit.
- Results and immediate HP deltas go to the log. Victory or death banks progress. Aborting does not. One and three elite kills in one run unlock Clock and Star. Crystal boosts range, Clock boosts haste and Star boosts XP. Meta rank increases every 100 banked points, up to 30. Gear selection is saved on a rewarded result.
- Owned enemies are requested to leave on a normal stop or victory. Forced transitions discard tracking without calling stale actors. If a probe fails, leave the room and restart before testing again.

## Development

MSVC x64 and CMake 3.20+. [Workflow](.github/workflows/build.yml) contains build and packaging commands. Portable simulation via `g++ -std=c++20 tests/test.cpp -o test && ./test`. [Roadmap and evidence](ROADMAP.md).

The [separate KingdomAPI host build](https://github.com/BeZide93/kh2-magic-plus/actions/workflows/host.yml) is shared with Magic Plus. Use a single host DLL. Test the host alone first. Upstream patches menus, file handling and save checks even when this plugin is in diagnostic mode.
