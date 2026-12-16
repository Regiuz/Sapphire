# Central Shroud FATEs

The server discovers version 31 encounters under `data/encounterTimelines/fates/<territory internal name>/`. Central Shroud is territory 148, folder `f1f1`. Reconfigure CMake after changing data so the runtime copy is up to date.

## Authoring

- Put one definition per FATE in the zone folder. Use a cylinder in world units. Its height is measured from the center in each direction. The FATE ID, level, sync ceiling and range layout ID come from the 3.3 Fate sheet. The centers and extents come from matching the range IDs to the zone's planevent layers.
- The director is a timeline actor with no entity, position or controller. Use its phases and schedules for opening spawns, cadence and population limits. An ordinary actor timeline can drive individual combat mechanics. Leave lockout disabled.
- Use `bNpcSpawn` for a named dormant layout. `engageActor` starts combat with an already present actor. See [Training Day](../data/encounterTimelines/fates/f1f1/136.json) for a protected recruit and an officer.
- A director's `bNpcSpawner` uses one absolute XYZ position per slot. Each wave borrows a layout's data and has independent entity IDs, without claiming normal world spawns. Optional `baseId` and `nameId` select another monster for that template. See [Sleep Tight](../data/encounterTimelines/fates/f1f1/139.json) for two concurrent enemy groups. Ordinary BNpc-owned spawners still use relative offsets and optional emitters.
- `completion.type` is `defeatCount`. The count includes only event enemies. `targetLayout` restricts the objective to a particular boss and displays its missing HP percentage. `protectLayout` ends the event in failure if that actor falls. Timing and cooldowns in the `fate` block are seconds. Timeline offsets and intervals are milliseconds.

The territory manages registration, timeouts, contribution, rewards and cleanup. Each active FATE owns a separate encounter. No dungeon director or territory script drives the waves.

## 3.3 client evidence

Local IDA input MD5s were `d1250f062d15c36a1449d46b9bacf63b` (DX9) and `719d9a64ab7f9630ad6d4e631383dbd5` (DX11). Addresses are virtual addresses in those databases.

| Operation | DX9 | DX11 |
| --- | --- | --- |
| Actor control dispatch | E53E70 | 140CC9600 |
| Register ID, control 120 | E91980 | 140D0C500 |
| Remove ID, control 121 | E90740 | 140D0AEB0 |
| State, control 116 | E90180 | 140D0A6F0 |
| Progress, control 155 | E8F650 | 140D09B50 |

DX9 E8FFC0 acknowledges loaded data with command 0x32A. E93370 requests context with 0x32C. E8DDA0 requests sync with 0x32D and arguments for ID and enable. The server validates current territory, announcement, range and level. The player and their called companions share participation. Leaving the range drops event enmity and releases a level cap applied by the FATE.

| Zone IPC | DX9 evidence |
| --- | --- |
| 0x2DA | E8F2D0 reads the ID, reference, radius, height and signed XYZ. All five spatial values are centimeters. The static range uses the invalid actor sentinel. |
| 0x2D5 | E8F280 stores 64-bit start and duration at payload offsets 8 and 16. E8F4B0 sums them. A578A3 subtracts the clock and divides by 60 to display minutes and seconds. |
| 0x2D9 | E903C0 copies 13 work bytes after the ID. The first is progress. |
| 0x2EB | E92180 passes ID, result bit, rank, two summed EXP fields, gil, an optional amount and item pairs to the UI. LogMessage 1258 confirms gil. 9765FB through 976619 register ranks 0, 1 and 2 as gold, silver and bronze. The success bit interpretation and seal display still need a live client check. |

## Coverage and tuning

The 22 timelines include 13 wave events, eight bosses and one defense. Sprig Cleaning and Tastes Like Chick are included because the 3.3 client contains their records and ranges. The [community list](https://ffxiv.consolegameswiki.com/wiki/The_Black_Shroud_FATEs) marks them retired and does not establish their historical availability. It also supplies provisional maximum rewards. Enemy references include [Lethe on My Mind](https://ffxiv.consolegameswiki.com/wiki/Lethe_on_My_Mind), [A Mother Scorned](https://ffxiv.consolegameswiki.com/wiki/A_Mother_Scorned) and [Sleep Tight](https://ffxiv.consolegameswiki.com/wiki/Sleep_Tight).

The offline tuning allows three non-overlapping events, filling one slot every 20 seconds. The first draw prefers events within five levels of a player in the zone. Waves refill every 12 seconds. Active events last up to 15 minutes. A completed or timed-out event waits five minutes for waves and eight for bosses or defense. Emptying the zone clears the active encounters. No timers are persisted across server restarts.

Each eligible player gets one credit per kill if they or an eligible party member were on that enemy's hate list. Success grants 100%, 60% or 30% of base rewards for at least half the objective, at least a quarter or any smaller positive contribution. A player must still be participating at completion. Nearby living companions receive the corresponding EXP through their regular progression path. Failure grants no completion payout. Normal kill rewards are separate.

These rates, rotation, enemy mixes, wave locations, HP and contribution thresholds are estimates. Bosses use Sapphire combat AI. Additional boss abilities, supporting actors, rare drops, special events and cross-zone Steel Reign remain outside this pass. What's Your Poison (601) and If I Only Had a Soul (603) need collection work and hand-ins.

## Verification

Run the offline launcher session smoke test with `-Smoke`. It loads the real territory and exercises timeline spawning, refill limits, objectives, cleanup and cooldowns. A temporary player exercises registration, sync, boss progress and EXP. Currency writes are disabled for that player.

For client verification, enter Central Shroud, inspect the map and countdown, then cross an event boundary above the sync ceiling. Accept sync and check companion levels. Defeat an enemy, leave and re-enter the range, and complete the objective. Check the results panel, currency deltas and removal of the marker and level cap.
