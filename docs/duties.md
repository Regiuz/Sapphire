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

The three regional versions of Simply the Hest (65594–65596) open 10001. Each clear through 10013 opens the next entry. Duty Finder still applies its usual level and party checks. The independent quest unlocks for 10004 and 10009 remain intact.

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
| 10009 | [More than a Feeler](https://ffxiv.consolegameswiki.com/wiki/More_than_a_Feeler) ends on Toxic Tamlyn's defeat. Destroy stale bubbles before they hatch into Rotten Jams. Acid bubbles burst on a timer in place of terrain collision. |
| 10010 | [Annoy the Void](https://ffxiv.consolegameswiki.com/wiki/Annoy_the_Void) starts with three blue flames. Each dead hound leaves another at its position. Extinguish every flame to remove Buso's single Damage Up effect. Defeat Buso and the hounds to finish. |
| 10011 | [Shadow and Claw](https://ffxiv.consolegameswiki.com/wiki/Shadow_and_Claw) brings in an invulnerable eye and reinforcements as Shadowclaw loses health. |
| 10012 | [Long Live the Queen](https://ffxiv.consolegameswiki.com/wiki/Long_Live_the_Queen) has two opening groups and two waves during the last fight. Watch for Self-destruct. |
| 10013 | [Ward Up](https://ffxiv.consolegameswiki.com/wiki/Ward_Up) gives the party 25 seconds from the first Camio death to bring down all five before they revive. Also defeat the gargoyle. |
| 10014 | [Solemn Trinity](https://ffxiv.consolegameswiki.com/wiki/Solemn_Trinity) sends four waves against the relics. Pull the enemies away from them. |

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
| The Sunken Temple of Qarn | 9 | theSunkenTempleofQarn | Doom, bees, Soulstone, seals, scales and Adjudicator |
| Cutter's Cry | 12 | cuttersCry | Shifting sands, Princess, Giant Tunnel Worm and Chimera |
| The Stone Vigil | 11 | stoneVigil | Chudo-Yudo, Koshchei, Bertha cannons and Isgebind |
| Dzemael Darkhold | 13 | dzemaelDarkhold | Terminals, All-seeing Eye, Taulurd and Batraal |
| The Howling Eye | 20003 | howlingEye | Monolith cover, Razor Plumes, Aerial Blast and Eye of the Storm |

### Company of Heroes through Garuda

Lord of Crags opens the Navel at sequence 2. Compare the [first jump](https://www.youtube.com/watch?v=j0P3W9h02zE&t=117s) and [second landing and heart](https://www.youtube.com/watch?v=3_ihK8OyzjU&t=166s). The server uses 80% and 50% HP thresholds and estimates the remaining radii at 25 and 20 yalms. Move away from the center for Geocrush but stay inside the new edge. The heart has a 60-second deadline. Break a gaol before Granite Sepulchre finishes its 15-second cast. The current penalty is 75% of the prisoner's maximum HP.

Only the heart is targetable during the shield phase. After the heart breaks, Titan leaves the platform for about 7.5 seconds and returns at the center for Earthen Fury. The floor stays the same size. The final rotation starts with Landslide, then Weight of the Land, two stomps and a gaol. Compare the [jump and final rotation](https://www.youtube.com/watch?v=3_ihK8OyzjU&t=208s) and the [normal trial guide](https://ffxiv.consolegameswiki.com/wiki/The_Navel). The intervals, HP and potencies are estimates.

Landslide uses action 650 with Knockback row 3, which gives a 20-yalm push in the 3.3 client. The client moves the local player. The server moves companions and checks the landing point before applying navigation. Crossing the live edge kills the actor. A player below the platform cannot be raised during the pull. Companions allow two yalms of steering room and walk across the platform without catch-up teleports.

The heart and Graffias's tail use separate targetable actors based on the 3.3 BNpcParts rows. The client floor animation, attached model parts, knockback and fall presentation still need in-game verification. The party simulations use a Lancer with a Gladiator, Archer and Conjurer. They skip corridor travel. The simulated Lancer switches to the heart and gaols and sidesteps Landslide. A separate hit test holds two companions in the line and checks landings at 23 and 25.2 yalms on the first reduced platform. Companion movement and skill selection run through the normal party AI.

In [Qarn](https://www.youtube.com/watch?v=q4GS1N9pMcI), step on the lit panel for Doom and interrupt Final Sting. Check the [Guardian and Adjudicator fights](https://www.youtube.com/watch?v=DKbGEtRC99k) for Soulstone respawns, heads on panels and Verge attacks. The route tests cover both choices at the scales. In [Cutter's Cry](https://www.icy-veins.com/ffxiv/cutters-cry-dungeon-guide), each sand passage remains usable after the first traveler. Move out for Ram's Voice and into the center for Dragon's Voice.

In the Eyes of Gods and Men, The Heretic among Us and History Repeating use simplified solo waves. Failure keeps the entry sequence. In Pursuit of the Past opens the Stone Vigil at sequence 3. The [cannons](https://www.justpushstart.com/blog/2013/09/09/final-fantasy-xiv-guide-stone-vigil-overview/2/) each target one window. Lady of the Vortex opens the Howling Eye at sequence 2. The return scenes run in Gridania (132) and Ul'dah (130), respectively.

Fort of Fear and Shadows Uncast provide independent paths to [Dzemael](https://ffxiv.consolegameswiki.com/wiki/Dzemael_Darkhold). The client layout lacks stationary boss spawns, so the encounter uses local layout IDs 70001301–70001305 and the 3.3 model rows. Stay on a terminal for four seconds. Bring the Eye into the active light and break Batraal's crystals. [Garuda](https://ffxiv.guide/arr/garuda) uses four fixed cover positions until the transition at half health.

Health, damage and timings are estimates. The worm's underground movement, Isgebind's flight path, the Eye's corridor patrol and individual pillar damage are still simplified. Cutter's Cry, Stone Vigil and Dzemael use the four boss coffer locations from each 3.3 zone with estimated equal-weight gear pools. Side coffers and exact retail drops still need confirmation.


### Haukke Manor and Brayflox's Longstop

Haukke uses a scripted director. Byte 0 is the number of unspent tiny keys. Byte 1 accumulates the green key, yellow key, bloody parchment and Lady Amandine flags (1, 3, 7, 15). The [objective order](https://ffxiv.consolegameswiki.com/wiki/Haukke_Manor#Objectives) differs from the text row order in client sheet `InstanceContentTextData` (1100 through 1103). The byte mapping is inferred from the 3.3 HUD behavior and needs a client check. Pick up two tiny keys, unlock one side door and keep the spare through the first boss. The green key objective should complete on pickup and stay checked when the Ivy Door opens. Verify the count stays at one through the yellow key, the parchment and an Amandine wipe.

The Manor Gate in Skeletons in Her Closet unlocks Haukke. Check that the return scene plays in the Central Shroud after victory. Inside, spend a tiny key per locked side door. The Claviger drops the green key. The last of the [Steward and Jester](https://www.youtube.com/watch?v=n8KhwmjBKII&t=146s) drops the parchment for the [stair barrier](https://www.youtube.com/watch?v=o7Twv-hKEtI&t=842s). The Sentry retreats at half health. In the [final room](https://www.youtube.com/watch?v=n8KhwmjBKII&t=219s), extinguish the lamps, avoid the candles and kill the handmaidens and sentry. The [Manor guide](https://ffxiv.guide/arr/haukke-manor) informed the phase thresholds. Check that a wipe clears all four lamps.

The Things We Do for Cheese unlocks Brayflox. The [Pathfinder and first gate](https://www.youtube.com/watch?v=nk0bvXIbBt4&t=70s) use ENpc 1004346, layout 4000399, ContentNpc 1 and a shared duty key. Talking to the Pathfinder must check the first objective before the gate opens. Repeat the talk and check that opening the gate leaves it checked.

The scripted director accumulates byte 0 as 1, 3, 7, 15 and 31 for the meeting, [Pelican clear](https://www.youtube.com/watch?v=nk0bvXIbBt4&t=249s), [Drake clear](https://www.youtube.com/watch?v=nk0bvXIbBt4&t=521s), [arrival in Dragonsleep](https://www.youtube.com/watch?v=nk0bvXIbBt4&t=1028s) and final kill. The client lists the first four text rows at 2400 through 2403. The byte assignment is inferred from other ARR duties and needs confirmation on a 3.3 HUD. Check that revisiting gates, optional rescues and wiping on Aiatar leave earlier objectives checked.

Between the first two bosses, [four Pathfinder rescues](https://ffxiv.gamerescape.com/wiki/Brayflox%27s_Longstop) each unlock one coffer if the goblin survives. The equipment pools use [listed rewards](https://ffxiv.consolegameswiki.com/wiki/Brayflox%27s_Longstop#Treasure_Coffers) and 3.3 item IDs. Each pool is assigned to a fixed layout for now. Check Whistle reinforcements, the Tempest Biast and Brayflox's Bang Toss. Check the [Frontblock seal](https://www.youtube.com/watch?v=80GF2SCqYcQ&t=157s), break the bubble and watch for [Aiatar joining Hellbender](https://www.youtube.com/watch?v=nk0bvXIbBt4&t=865s). Use the two Longstop gates before the final pull. Move Aiatar off the [poison pools](https://www.youtube.com/watch?v=nk0bvXIbBt4&t=1159s) to [stop the healing](https://forum.square-enix.com/ffxiv/threads/76821). Check that pools disappear on reset and victory.

The party tests stage the group together at each boss, skipping corridor travel. They use a Lancer, Gladiator, Archer and Conjurer at levels 28 and 32. Health, damage, timers and pool sizes are estimates. Check navigation, object targeting and animations with the client.

### Little Solace to Toto-Rak

The quest tests follow Dance Dance Diplomacy and Forest Friend through Buscarron's Druthers, Teteroon, Laurentius, Into the Beast's Maw and the return to the Waking Sands in Back from the Wood. The nearby side quests remain optional. The quest battle tests cover the wins in Brotherly Love and Nouveau Riche separately. Never Forget uses the chicken egg from Druthers House Rules. Its successful exchange runs with the inventory tests.

The [first terminal in the tank guide](https://www.youtube.com/watch?v=vk96OQZ9MU0&t=349s) shows a photocell still available after Coeurl dies. Each field takes four cells at activation. The [other run](https://www.youtube.com/watch?v=TO0Ov_JvBao&t=284s) shows the first field opening, and the [Graffias pull](https://www.youtube.com/watch?v=vk96OQZ9MU0&t=1084s) shows the pod ring and sealing warning. The [ARR guide](https://ffxivguild.com/ffxiv-arr-the-thousand-maws-of-toto-rak-dungeon-guide-a-realm-reborn/) describes the two Comesmites and the tail phase. The 3.3 sheets and layouts supply the actor identities, barrier states, action shapes and recasts. Carrier assignments, HP, damage, floor boundaries and trigger timings are estimates.

Toto-Rak uses a scripted director. Byte 0 holds the photocell count. Byte 1 accumulates the two terminal flags, the Abacination chamber door and the Graffias clear (1, 3, 7, 15). The byte assignments are inferred from the 3.3 HUD, since the local captures lack this duty. Check in the client that the first pickup reads one and leaves both terminals unchecked, then verify the first check remains visible while collecting the next four cells.

The route test checks canceling an interaction, duplicate use, enemy drops, opening both fields, pod timing, wipe cleanup and treasure. A solo player damages each of the nine Sticky Webs, waits three seconds and finishes it off. The test checks that each web retains damage and aggro while the barrier is up and that its collision clears on death.

The test checks that Leaden stays active for six seconds on the slime and clears on dry ground, duty reset or exit. Enemy-applied Leaden keeps its own timer. A separate level 24 lancer runs into hearing range of enemy 1513702 and uses True Thrust. Both must take damage while the floor slow remains active.

The party test runs all three arenas at level 24 with three random seeds. It skips corridor travel and supplies the second set of cells. The Lancer focuses on the boss while the Gladiator, Archer and Conjurer handle secondary targets. For a client check, pick up the last cell after the first fight, watch the duty counter at each terminal, break a web from both sides and wipe during the tail phase. Check the shortcut and confirm that the South Shroud return scene plays only after victory.

A side coffer can use `availableOnEntry` instead of an encounter key. It requires a valid territory layout, a nearby player and exactly one reward source. A `table` produces loot rolls. A `directItem` gives one item to the opener and leaves the coffer usable if inventory insertion fails. In Tam-Tara, layout 2350008 gives a potion directly. The three unopened side coffers use an estimated shared equipment pool from the [open area listing](https://www.ffxivinfo.com/dungeons/the-tam-tara-deepcroft).

The six dungeon routes reference equipment by named encounter. See [the reference fixture](../tests/xiv_offline/chestReferences.json) for the item lists and their sources. Repeated encounters may share a list. This preserves the existing single equal-weight equipment draw. The references do not establish original 3.3 item weights, multiple simultaneous drops or side coffer contents.
