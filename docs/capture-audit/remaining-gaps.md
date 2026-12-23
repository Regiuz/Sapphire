# Capture gaps after the December fixes

22 December 2026 · [Original inventory](../capture-audit.md) · [Earlier follow-up](project-followup.md)

**Follow-up.** Sohm Al, party Limit Break, the duty and companion systems, EXP chains, currency setup and name replies now have implementations and regression coverage. A Lesson in Humility remains a quest lead.

## Sohm Al, duty 37

The [local definitions](../../data/bnpcs/d2d1/d2d1.json) now select the 3.3 BNpcBase rows from `full_cap_00001_20160703152231.xml`. The [encounters](../../data/encounterTimelines/dungeons/sohmAl/) retain the existing local layout keys. [BNpc.cpp](../../src/world/Actor/BNpc.cpp) resolves the model and scale from those bases.

| Boss | Capture layout | Local layout | Base, model, scale now | Previous base, model, scale |
| --- | ---: | ---: | --- | --- |
| Raskovnik | 5777779 | 70003716 | 3727, 1072, 2.3 | 3941, 1014, 1.0 |
| Myath | 5777981 | 70003733 | 3729, 943, 1.4 | 3942, 1013, 1.2 |
| Tioman | 5778002 | 70003742 | 3734, 977, 1.8 | 3947, 953, 2.0 |

**Tioman's wings.** The two retail Create packets have layout zero, object kind 2, type 1, and ParentId equal to Tioman's entity ID. A scan that requires positive layout IDs misses both. The client maps base 3734 to BNpcParts row 17. [Tioman.json](../../data/encounterTimelines/dungeons/sohmAl/Tioman.json) now exposes two independent parts. Breaking one leaves Tioman protected until both are destroyed.

| Part slot | Base | Name ID | Model | Max HP | Row 17 X, Z offsets | Radius |
| ---: | ---: | ---: | ---: | ---: | --- | ---: |
| 0 | 4276 | 4388 | 1178 | 17,242 | 3.2, 0 | 3 |
| 1 | 4277 | 4389 | 1178 | 17,242 | −3.2, 0.9 | 3 |

In the raw stream, the last boss HP sample before exposure was 77,820 of 172,425 (45.1%). The parent received two `0x1E` state-1 updates, then both children appeared 255 ms later. Slot 1 broke 14.51 seconds after exposure and slot 0 at 36.065 seconds. Each state-2 update referenced the defeated child. This supports the local 45% approximation. The kill times reflect this party's damage. Use the existing [part attachment](../../src/world/Actor/BNpc.cpp) and [wave handling](../../src/world/Encounter/Encounter.cpp) with both slots. Test either kill order, remaining shield, interruption, wipe and rejoin.

**Attack sources.** Helper layout 5778003, base 434, produced 58 Comet results (3816), 6 and 24 Heavensfall results (3817 and 3818), 32 Chaos Blast results (3819) and 7 Meteor Impact results (4999). [DungeonObjectives.cpp](../../src/world/Territory/DungeonObjectives.cpp) schedules these from the parent casts and wing phase. The eight rays share one origin, and each marked Heavensfall has four satellite circles. Comet placement, damage, and repeated rotations are approximations.

**Music.** The instance starts on 301. Director update `0x80000001` selects 257 alongside SetBattle for Raskovnik and Myath, and 301 near each death. Both encounters now set the combat track and restore 301 on victory or reset. No third pair was observed. In Tam-Tara the recorded 37 → 0 cycle occurs three times and the current ritual script already clears the override. Sastasha sends 0 in three unseal clips while the local encounters restore 35. Its territory defaults to 35 by day and night, so the audible impact of that difference is uncertain. No Titan entry was identified in either corpus.

## Shared combat and duty systems

| Finding | Evidence | Current behavior and next check |
| --- | --- | --- |
| Party Limit Break | 565 self controls `0x1F9` in 15 streams. Between updates at the same cap, 397 gains of 75 had a median interval of 3,000 ms and 122 gains of 180 had a median of 2,999 ms. | [PartyLimitBreak](../../src/world/Action/PartyLimitBreak.h) tracks charge and cast ownership per party in a duty. The 10,000 and 20,000 caps come from the captures. The 30,000 cap, 220 passive units per tick and role scaling use the [general Limit Break reference](https://ffxiv.consolegameswiki.com/wiki/Limit_break) as estimates for 3.3. |
| Limit Break use | Server controls `0x47` and `0x48` appeared 12 times each across Braver (200), Skyshard (203) and Big Shot (4238). Each action had a matching result and zero gauge near `0x48`. | [Action.cpp](../../src/world/Action/Action.cpp) selects the valid tier from the 3.3 ClassJob sheet. A successful cast spends all charge. An interruption releases the reservation. [PartyTests](../../tests/xiv_offline/PartyTests.cpp) exercises all five roles. These samples do not establish the exact damage formula, party composition penalties, or client request for the local caster. |
| Enemy-list letters | 368 assignments and 358 clears in 30 consecutive runs. Every clear run starts at slot zero, uses `0xE0000000` for the enemy, and ends immediately before BaseParam. | [Player.cpp](../../src/world/Actor/Player.cpp) rotates A–Z across pulls and skips letters still in use. Zone transfer clears every displayed slot before BaseParam. A 27th simultaneous attacker stays in combat and can acquire a letter on a later enmity update. |
| Duty timer | 15 director updates `0x80000004` include 5,399 seconds at dungeon start, 1,799 at guildhest start and 599 after three clears. | [InstanceContent.cpp](../../src/world/Territory/InstanceContent.cpp) sends the remaining seconds minus one on entry, restart and five-minute boundaries. Completion starts a ten-minute loot window. Its expiry uses a normal exit and preserves the clear. |
| Duty availability and clear | In both full runs, `0x40000007` sent (0,1) after 300 seconds and (1,1) after 900. On three clears, `0x40000003` was followed by (0,0), (1,0), the commendation list and the 599-second update. | Availability is sent separately from votes. The isolated 3.3 client hid objectives on `0x40000003` and displayed the victory banner on `0x40000002` with ClearMusic. The server sends both once. Offline allies have no eligible commendation IDs, so the seven slots are empty. |

## Quests and battles

The offline suite's [quest audit](../../tests/xiv_offline/QuestAudit.cpp) reports seven unloaded scripts among 30 distinct captured completion flags. A missing prior script means the corresponding client PrevQuest row lacks a loaded native script. It does not evaluate every unlock condition.

| Quest | ID | Recorded event starts | Missing prior script |
| --- | ---: | ---: | ---: |
| A Lesson in Humility | 67338 | 15 | None |
| The Defiant Ones | 67219 | 0 | None |
| The Hammer | 66852 | 0 | 66851 |
| Forbidden Knowledge | 67196 | 1 | 67195 |
| Hour of Departure | 67198 | 0 | 67197 |
| Fetters of Lament | 67204 | 0 | 67203 |
| Heavensward | 67205 | 0 | 67204 |

A Lesson in Humility has sequence updates 1 through 6 and 255 in the long recording. The Defiant Ones has a completion in `fire_iv_unlock`, with no event start in the sample. Five other unloaded scripts have event starts without completion flags. They are The Coliseum Conundrum (65740), Gale-force Warning (66731), Something in the Water (67373), Louder than Words (67472) and What the Boat Brought In (67500).

The earlier [actor inventory](actors.csv) now matches 185 positive layout IDs across 13 recorded quest battles against the local quest timelines. 175 have matching explicit HP and 10 use defaults. This check covers layout presence and configured HP only. The older findings about missing layouts in Trial by Water and several other battles are stale.

## Commands, inventory and services

- **Name lookup.** The four `0x191 / 0x132` requests had a 40-byte `0x1A7` response within three packets. The reply echoes the 64-bit target at request offset 24 and carries one 32-byte name field. One reply was populated and three were empty. [PacketCommandHandler.cpp](../../src/world/Network/Handlers/PacketCommandHandler.cpp) looks up preloaded saved characters and the requester’s local visitors and party members. Unresolved IDs receive an empty name.
- **Companion commands.** Three `0x6A4` requests used arguments 2, 4 and 2. Each had a server self control `0x108` within five packets with that argument in its second word. The two requests with 2 also included `0x102` or `0x103`, then `0xFD`. The client BuddyAction sheet identifies 2 as Withdraw and 4 as Free Stance. [BattleBuddy.cpp](../../src/world/Actor/BattleBuddy.cpp) also handles Follow (3), Defender (5), Attacker (6) and Healer (7). Gysahl Greens (4868) call the companion after unlock 18, which the quest grants before the brood ziz hunt.
- **EXP chains.** All 63 recorded `0x0C` controls precede a `0x07` award. In 62 cases `0x2B` follows immediately. All 18 paired awards have the same enemy ID in the player and companion messages and follow the order `0x07`, `0x2B`, `0xFB`, `0xFD`. [ExpChain.h](../../src/world/Actor/ExpChain.h) uses the [recorded windows](project-followup.md#monster-exp-chain-evidence) for counts 0–4. A lower-level kill leaves the current deadline unchanged. Death, changing jobs, logout and zoning clear the chain. [PlayerMgr.cpp](../../src/world/Manager/PlayerMgr.cpp) applies the chain to monster and armoury bonuses before adding rested EXP. The chocobo receives the chain percentage alone.
- **EXP assumptions.** The samples link equal-level kills to chains and lower-level kills to normal awards. Higher-level eligibility and the ten-second window and 50% bonus at count five and above use the [older chain rules](https://forum.square-enix.com/ffxiv/threads/24910-patch1.19-Patch-1.19-Notes) as estimates. The recordings do not establish all modifier combinations or lower-level time limits.
- **Companion progress.** Summons are session-local. Rank, XP, cap and the three learned levels persist per character. Field kill credit sends `0xFB` followed by `0xFD` with unspent points in the sixth parameter. The isolated 3.3 client confirmed `0x6A6` with argument 0 for Defender, 1 for Attacker and 2 for Healer. The server checks costs and unlocks each line’s actions at levels 1, 4, 7 and 10. Follow holds fire, Free can use all trained lines, and the other stances select their own line.
- **Companion limits.** The captures lack a skill purchase reply, so the server refreshes learned levels through PlayerStatus. This can repeat the sanctuary notification when training in town. The client supplies rank thresholds, skill descriptions and trait data. Field XP scaling, decision thresholds and cooldowns are estimates. Choco Guard uses the generic Mighty Guard status. The native client check covered XP rollover, all three first purchases, saving and reloading, a rank 20 reset, and Choco Regen on the owner.
- **Currency setup.** All 69 login groups sent `0x320`, five `0x17A` controls, then `0x17B(0)` and `0x17B(1)` before item data. [ZoneInventoryPackets.h](../../src/world/Network/PacketWrappers/ZoneInventoryPackets.h) maps display slots 0–4 to 10308, 10309, 10310, 10311 and 10307 for blue and red crafters’ scrips, blue and red gatherers’ scrips, and Centurio Seals. This login sequence carries display metadata only. It leaves balances and award rules unchanged.
- **Unconfirmed.** Five `0x1BE` commands had a Condition packet within four messages. No matching identifier proves a request and reply. Keep this separate from the confirmed name lookup. Party Finder, Free Company, commendation, retainer and market limitations are already covered in the earlier audits.

## Reproduce the comparison

Run the offline suite for the build being reviewed, then run this from Sapphire with the XML export directory.

```powershell
python -B tests/xiv_offline/auditCaptureGaps.py "C:\path\to\xml-exports" bin/log/quest-coverage.tsv
```

The [comparison script](../../tests/xiv_offline/auditCaptureGaps.py) uses the existing XML reader and reports counts, duty music sequences, Sohm Al spawns and missing script coverage. It compares identifiers in memory and omits player names and IDs. For boss verification, join Create layout and name IDs to subsequent controls by the source actor within the zone, then join child ParentId to the boss. Use the 3.3 client BNpcBase and BNpcParts rows to check model and slot selection.

The 215 XML exports yielded 202 distinct streams with 411,167 IPC messages. Separately, 221 raw files yielded 203 distinct streams with 412,486 messages. Six contained no usable IPC and two incomplete bundle tails were skipped. These sets overlap. Partial clips can repeat parts of a full run. Timing uses server-to-server bundle timestamps from the [raw comparison procedure](project-followup.md#coverage-and-reproducibility).

The isolated 3.3 client check covered the Sohm Al entry timer, the two clear controls, enemy lettering, Chocobo appearance, following, the Defender icon and withdrawal. The clear was triggered on a test character. Automatic exit and repeat quest credit are covered by [DutyFinderTests](../../tests/xiv_offline/DutyFinderTests.cpp). The packet comparison counts 77 Chocobo spawns and three clear sequences with both availability resets, a 56-byte commendation list and a 599-second timer.
