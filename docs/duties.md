# Duty Finder and instance progression

## Adding a duty

1. Check the 3.3 sheet links. A registration carries a territory type. Look up `TerritoryType.ContentFinderConditionId`, then `ContentFinderCondition.InstanceContentId`. Check the reverse link through `InstanceContent.TerritoryType`. Using the condition row as the instance ID happens to work for some dungeons, but fails for trials.
2. Add the full quest row ID, instance content ID, unlock sequence and post-clear sequence to [dutyQuests.json](../data/dutyQuests.json). Quest storage uses the low 16 bits. A post-clear sequence of 255 makes a quest ready for turn-in. The quest script still owns dialogue and turn-in.
3. Implement encounter mechanics in [timelines](encounters.md). Set the instance state to `DutyFinished` on actual success. Only bound participants receive credit. Never give completion for an exit or a wipe. First-clear rewards use the beginner bonus fields. The sheet totals include other sources of experience and gil.
4. Extend [the duty suite](../tests/xiv_offline/DutyFinderTests.cpp). Check eligibility before the unlock, after reaching the objective, after a clear and after loading saved flags. Exercise an interrupted transfer and return to the original zone.

| Duty | Territory | Finder condition | Instance | Quest | Unlock → clear |
| --- | ---: | ---: | ---: | --- | --- |
| Sastasha | 157 | 4 | 4 | 66211, legacy 65781 | 3 → 255 |
| Tam-Tara | 164 | 2 | 2 | 66213 | 2 → 255 |
| Copperbell | 161 | 3 | 3 | 66196 | 3 → 4 |
| Bowl of Embers | 202 | 56 | 20001 | 65879 | 4 → 5 |

Each row uses ContentMemberType 2, one party of four. The four duties have no item level cap. The initial scope excludes alliance matchmaking, roulette bonuses, backfill, minimum item level mode and loot rule overrides.

## Dungeon progression

`data/encounterTimelines/dungeons/<dungeon>/route.json` lists the objectives in order. A step can wait for one encounter, several independent encounters, or every named instance object in any order. Layouts are reserved when the instance loads. Each fight starts when its step becomes available. Completed objectives and shortcuts survive a party wipe. The exit and clear credit become available after the last step. Sastasha keeps its existing director script and uses the treasure section alone.

Version 31 encounters can declare ordered `waves`. A wave without a source waits for the current required group to fall. An HP wave lists an initial source, a percentage and dormant actors. Only the listed protectors grant immunity. A device wave spawns a charge followed by any guards. The source must be in range when the detonation cast finishes. Required fragments count toward completion. Resets clear timers, adds and protection.

* In Tam-Tara, defeat the ritual groups and soulcounters, collect the rosary, open the barrier and disable all four orbs. During Galvanth's fight, kill the imps to break immunity.
* In Copperbell, pick up the first tiny key where the spriggan copper copper dies. The coblyns do not carry it. Kottos drops the second key where he falls. Use each key on the next sealed blasting door.
* Board the lift and pull the lever inside. The gates reopen after about ten seconds. The outside lever calls the lift if it is on the other floor. If it is already there, the outside lever boards you and lets you off beyond the opposite gate.
* In shaft B4, collect the two ground pickups near (10.8, 8.0) and (12.3, 8.2). The Stonehauler can be alive. Load the powder chamber, then use the blasting device.
* After the second lift, each side shaft's blasting cap drops one pinch where it dies. Collect each drop separately. The last two pinches are ground pickups before and after the Ichorous Ire fight.
* Clear the sifters and flambeaux to bring out Kottos. At Ichorous Ire, keep the slime near the blasting cap and kill the spriggan quencher before it destroys the cap. A missed or destroyed cap can be replaced. After three successful blasts, kill the fragments.
* Gyges breaks the first wall with three strikes. Intercept the stone servants as they cross to the other wall, or focus on defeating Gyges to finish the duty.

The offline equipment pools live in `data/lootTables/dungeons`. Each equipment coffer rolls its pool once. Both Ire coffers currently use the same pool. Pending rolls belong to the instance. The player chooses Need, Greed or Pass through `!loot`. The offline roster contributes only eligible upgrades. The server and launcher share the automatic equipment ranking. This implementation assumes a single connected owner.

The server tests exercise route progression with simulated kills, object events, missed blasts, resets, completion and treasure. Live verification should cover lift landing positions, door collision, combat pacing, visual effects and director objectives. HP, action timings and drop weights are tuning data.

## Early guildhests

The three regional versions of Simply the Hest (65594–65596) open 10001. Each clear through 10007 opens the next entry. Duty Finder still applies its usual level and party checks. The independent quest unlocks for 10004 and 10009 remain intact.

| Instance | Objective |
| --- | --- |
| 10001 | Clear both patrols and defeat the elder goobbue. |
| 10002 | Defeat [Bockman](https://ffxiv.consolegameswiki.com/wiki/Under_the_Armor). Avoid the frontal attack. Surviving skeletons and the mage leave when he dies. |
| 10003 | Clear the hatchlings, hog and rear ambush, then operate the first lever. Defeat the spriggans and use the second lever to reach [Ledgeleaper](https://ffxiv.consolegameswiki.com/wiki/Basic_Training:_Enemy_Strongholds). |
| 10004 | Weaken the gil turtle, kill the sprite and lure the turtle to the herb patch. |
| 10005 | Pull the [Toxic Battrap](https://ffxiv.consolegameswiki.com/wiki/Pulling_Poison_Posies) out of poison. The pool stays in place until the next one appears. |
| 10006 | Separate the [Redbelly patrols](https://ffxiv.consolegameswiki.com/wiki/Stinging_Back) before attacking Swarmpoint. He calls surviving enemies and summons reinforcements. Interrupt staff-wielding Chanters to prevent heals. |
| 10007 | [All's Well that Ends in the Well](https://ffxiv.consolegameswiki.com/wiki/All%27s_Well_that_Ends_in_the_Well) uses the four linked packs in go007. Briaxio calls five reinforcements as HP falls. Defeating Briaxio ends the fight even if the creatures survive. Watch for Silence, Pacification and Paralysis. |
| 10008 | [Flicking Sticks and Taking Names](https://ffxiv.consolegameswiki.com/wiki/Flicking_Sticks_and_Taking_Names) uses the go008 path, three breakable barricades and fixed bomb positions. Defeat each group to advance. Stikflix increases the number of simultaneous circles as HP falls and throws one larger bomb at low HP. |

Neither level 25 fight appears in the supplied captures. The client layouts supply levels, linked groups and positions. The route order, debuff actions, reinforcement order, bomb selection and combat tuning are approximations. Check the bomb warnings, barricade targeting, companion movement and first-clear rewards in the client.

The guildhest capture covers the approach to Swarmpoint. Other HP values, skill choices, wave thresholds, Cure potency and poison timing are estimates. Ledgeleaper releases the four local yarzons in two groups at HP thresholds. Boulder destruction is not animated. The poison pool uses an existing ground effect. These duties use the shared first-clear reward system. There are no new chests or roulette rewards.

## Client evidence

Static inspection of the local 3.3 IDA databases. Addresses are virtual addresses in the analyzed builds. The DX9 executable has MD5 `d1250f062d15c36a1449d46b9bacf63b` and DX11 has MD5 `719d9a64ab7f9630ad6d4e631383dbd5`.

| Query | DX9 entry → reader | DX11 entry → reader |
| --- | --- | --- |
| IsInstanceContentUnlocked | 8FFE30 → E31320 | 14062DAE0 → 140C9DF10 |
| IsInstanceContentCompleted | 8FFEC0 → E2CAD0 | 14062DB80 → 140C98940 |
| IsContentFinderUnlocked | 901230 → E2B3C0 | 14062F2B0 → 140C96B20 |
| Bit lookup | E27DF0 | 140C92A70 |

DX9 E27F00 reads unlocks at CharaPc +2360 and E27F90 reads clears at +2294 (decimal). Each array occupies 66 bytes. The general finder check scans the unlock banks. For an ID in a bank, subtract its first ID and use the low bit first within each byte. The banks have padding between the used ranges.

| Instance IDs | Byte offset | Bank size in bytes |
| --- | ---: | ---: |
| 30001–30038 | 0 | 28 |
| 1–46 | 28 | 18 |
| 10001–10014 | 46 | 10 |
| 20001–20042 | 56 | 6 |
| 40001–40012 | 62 | 2 |
| 50001–50005 | 64 | 2 |

DX9 F3EDAC and F3EDDE dispatch 0x2E2 to E4DE30 (clears) and 0x2E3 to E4DF10 (unlocks). The incremental actor controls at E5D939 and E5D9A6 use 0x82 and 0x83 respectively, with the instance content ID and a value of 1 to set the bit. The migration stores both arrays on each character. Login also reconstructs flags from active and completed quests for older saves.

| DX9 routine | Packet or lookup |
| --- | --- |
| ADB670, 85F890, E25E60 | InstanceContent +104 gives the territory. TerritoryType +36 gives the finder condition. |
| 860770, E9FA20 | 0x1F9 carries a 16-bit territory at payload offset 0. For 0x1FD the five 16-bit territories begin at offset 10. Options occupy bytes 4–8, including undersized at byte 6. |
| E9FBA0 | 0x1FE carries a random content type in byte 0. |
| E9FCE0, E9FC60 | 0x1FB carries a single response byte. Zero accepts, 1 or 2 declines. 0x1FC cancels registration. |
| E9FDE0, E9F930 | Registration update kind 0 uses value 2 for class and value 3 for flags. Status includes tank, damage and healer counts. |
| EA0160 | 0x339 reads the party size, territory and match flags at offset 12. Bits 0x20 and 0x40 identify undersized and own request. |
| EA03A0 | 0x2E4 uses update kind 0 for entry and 5 for departure. |

## Offline policy and verification

Only the owner has a connection. The match reserves one place per selected combatant and waits for a single director acknowledgement. The owner counts toward the role limits. Called companions qualify using the owner's level and their own job. The server rechecks the owner, territory and selected slots before entry. The local invitation expires after 45 seconds. Undersized parties keep level sync in this implementation.

Run `test.cmd` from XIV Offline for the server checks. For a live client check, reach the Sastasha objective, relog and inspect the unlocked entry. Decline once, then accept with a full roster. Verify the four party frames, entrance barrier, level sync, a wipe and the return point. Clear the duty and relog before turn-in. Confirm the quest objective and completed marker survive, then repeat the duty and compare rewards. Check the Bowl of Embers separately because its three ID values differ.

## Offline progression after Ifrit

The recruitment, Sylph, Laurentius, Little Ala Mhigo and boulder encounters use version 31 quest battle timelines. The scripts handle entry and quest credit. The current waves are simplified, especially allied NPC behavior and the boulder race.

| Duty | Content ID | Route | Progress |
| --- | --- | --- | --- |
| The Thousand Maws of Toto-Rak | 1 | totorak | Two fields, photocells, sticky webs, pods, Warden's Whip, Comesmites and Graffias's tail |
| Haukke Manor | 6 | haukke | Keys, gates, Claviger, Steward and Jester, Amandine, candles, handmaidens and sentry |
| Brayflox's Longstop | 8 | brayflox | Gates, Pelican, Inferno Drake, Tempest Biast, Hellbender, Queer Bubble and Aiatar |
| The Navel | 20002 | navel | Landslide, Geocrush, heart deadline, Earthen Fury and gaol rescue |

These are initial encounter routes. Boss health and action timing are estimates. Titan uses estimated 25 and 20 yalm server boundaries after Geocrush. The client floor animation, fall presentation and exact phase timings need verification. The heart and tail use the normal-mode BNpcParts references from 3.3 (246 to parts row 3 to base 1507, 259 to row 1 to base 266). They use separate targetable actors and do not animate as attached model parts. The gaol and bubble select a living non-primary target on the enmity list. With no eligible target the object spawns without trapping anyone. Tests force defeats, exercise objective order, reset encounters and check completion. A client run is still needed to check door collision, pacing, cutscenes and the full quest sequence.


### Little Solace to Toto-Rak

The quest tests follow Dance Dance Diplomacy and Forest Friend through Buscarron's Druthers, Teteroon, Laurentius, Into the Beast's Maw and the return to the Waking Sands in Back from the Wood. The nearby side quests remain optional. The quest battle tests cover the wins in Brotherly Love and Nouveau Riche separately. Never Forget uses the chicken egg from Druthers House Rules. Its successful exchange runs with the inventory tests.

The [first terminal in the tank guide](https://www.youtube.com/watch?v=vk96OQZ9MU0&t=349s) shows a photocell still available after Coeurl dies. Each field takes four cells at activation. The [other run](https://www.youtube.com/watch?v=TO0Ov_JvBao&t=284s) shows the first field opening, and the [Graffias pull](https://www.youtube.com/watch?v=vk96OQZ9MU0&t=1084s) shows the pod ring and sealing warning. The [ARR guide](https://ffxivguild.com/ffxiv-arr-the-thousand-maws-of-toto-rak-dungeon-guide-a-realm-reborn/) describes the two Comesmites and the tail phase. The 3.3 sheets and layouts supply the actor identities, barrier states, action shapes and recasts. Carrier assignments, HP, damage, floor boundaries and trigger timings are estimates.

The route test checks canceling an interaction, duplicate use, enemy drops, opening both fields, web collision, pod timing, wipe cleanup and treasure. The party test runs all three arenas at level 24 with three random seeds. It skips corridor travel and supplies the second set of cells. The Lancer focuses on the boss while the Gladiator, Archer and Conjurer handle secondary targets. For a client check, pick up the last cell after the first fight, watch the duty counter at each terminal, break a web from both sides and wipe during the tail phase. Check the shortcut and confirm that the South Shroud return scene plays only after victory.

A side coffer can use `availableOnEntry` instead of an encounter key. It requires a valid territory layout, a nearby player and exactly one reward source. A `table` produces loot rolls. A `directItem` gives one item to the opener and leaves the coffer usable if inventory insertion fails. In Tam-Tara, layout 2350008 gives a potion directly. The three unopened side coffers use an estimated shared equipment pool from the [open area listing](https://www.ffxivinfo.com/dungeons/the-tam-tara-deepcroft).

The six dungeon routes reference equipment by named encounter. See [the reference fixture](../tests/xiv_offline/chestReferences.json) for the item lists and their sources. Repeated encounters may share a list. This preserves the existing single equal-weight equipment draw. The references do not establish original 3.3 item weights, multiple simultaneous drops or side coffer contents.
