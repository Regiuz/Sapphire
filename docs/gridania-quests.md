# Early Gridania quests on client 3.3

## Regional checks

The server suite checks the prerequisite graph from all eight starting class branches through both Sastasha scripts and each Grand Company to Titan. A passing graph verifies registration and prerequisites. Dialogue choices and individual objectives require separate interaction tests. The secondary class requirement is checked against saved class levels. For Eye of the Dragon the active class is Lancer at level 30 or higher and Marauder must have reached level 15.

Quest crystal entries use item IDs directly. The same inventory capacity check covers normal items and crystal stacks. For example, [Spirithold Broken](https://ffxiv.consolegameswiki.com/wiki/Spirithold_Broken) awards 23 earth shards.

## Melding Materia Muchly

The 3.3 quest records eight successful melds near Mutamix in UI8AL. The script uses the client Level marker and an estimated six-yalm radius. Command 412 at x86 address `0x7F2310` sends zeroes during preparation. Publish credit only after socketing the materia. Use the existing offline meld command for now. Completing the quest grants the general action unlock. The native melding UI and overmelding still need work.

The [pre-Stormblood catalyst requirement](https://na.finalfantasyxiv.com/lodestone/topics/detail/8937c86379b2124393409732025dac57f23839bc) uses the [lowest sufficient grade](https://www.ffxivinfo.com/items/materia-guide) in the bags. The additional gathering positions are approximate. They combine client sheet node bases, collision heights and published locations for [grade 1 carbonized matter](https://ffxiv.consolegameswiki.com/wiki/Grade_1_Carbonized_Matter), [Hammerlea](https://ffxiv.consolegameswiki.com/wiki/Hammerlea), [Horizon's Edge](https://ffxiv.consolegameswiki.com/wiki/Horizon%27s_Edge), [Spineless Basin](https://ffxiv.consolegameswiki.com/wiki/Spineless_Basin) and [Black Brush](https://ffxiv.consolegameswiki.com/wiki/Black_Brush). The supported gathering list does not yet supply every higher catalyst grade.

## Scope

Starting at The Gridanian Envoy (66043), following the three prerequisite
columns of the client Quest sheet reaches 31 records including the envoy
and all three Close to Home variants. Each has a native quest script.
The count includes alternate paths. A single character does not play all 31.

The side quest review covers early Gridania, Central Shroud and North Shroud
scripts. The checks use the client Quest listeners, quest journal text,
scene and event item definitions, zone layouts and Sapphire's BNpc data.
A matching script file alone does not establish that the quest works in game.

## Regression checks

The offline smoke test runs the quest callbacks on an in-memory player.
It declines the final rewards to keep the test independent of character saves.

| Quest | What to check in the client |
| --- | --- |
| Eggs over Queasy (65664) | Gather eight chigoe egg sacs. Monranguin should ask for the items before showing the reward. A save already at delivery should recover the missing stack. |
| A Soldier's Breakfast (65661) | Gather four eggs from different nests and kill six anoles in either order. Report to Pauline, then deliver the eggs to Tsubh Khamazom at the Bannock. |
| You Shall Not Trespass (65912) | Only kills after the briefing count toward the four Qiqirn scramblers. |
| Ruffled Feathers (65692) | Deliver six roselet seeds to Keitha. Extra kills should leave the delivery unchanged. |
| Extending Fences (65693) | After Not a Material Girl, gather six strands of web and return to Luquelot. |
| Drink Your Beans, Dear (65634) | After Death to the Bean Thieves, gather four microchu leaflets and return to Dametta. |
| A Glim Harvest (65731) | Search the glimshroom in Peacegarden and deliver it to Linyeve at Hyrstmill. |

For a live check, cancel a hand-in, change zones, relog and retry. Confirm
that accepting the final reward completes the quest once and unlocks the
next eligible quest. The smoke test does not run the client UI or persist a reward.

## Solo duties

The [quest battle timelines](../data/encounterTimelines/questbattles) start after
the player accepts the duty prompt. Declining or failing should allow another
attempt at the same quest step.

| Quest | What to check in the client |
| --- | --- |
| Chasing Shadows (65981) | Let Yda and Papalymo engage the elm. Check three waves of bulbs, then take the Magicked Blade to Galfrid. |
| Spirithold Broken (65665) | Dodge the golem's cone and circle attacks. Check the return scene after its defeat. |
| Leia's Legacy (65697) | Protect Kuplu Kopo. Defeat Janremi and all three hedge knights, then speak to Kuplu in Central Shroud to collect the egg. Check that losing Kuplu causes failure. |
| To Guard a Guardian (65983) | Defeat Quzal early or clear the Ixal waves and wait for Blanga. Watch the transition, defeat the gargoyle and masked mage, then check the return scene in Central Shroud. |

The smoke test drives actor HP and scene returns in memory. It checks wave
order, failure, a fresh attempt, cleanup and quest callbacks. Live testing is
still needed for the exit warp, cinematic playback, NPC movement and balance.
HP, ability choices and timings are estimates.

## Quest state and diagnostics

The 3.3 DX9 database for client MD5 `d1250f062d15c36a1449d46b9bacf63b`
shows three relevant dispatch cases. Addresses below use the original image base.

| Case | Dispatch | Handler | Client data |
| --- | --- | --- | --- |
| 0x1E0 | 0xF3EC50 | 0xE53800 | 30 active records, stride 12 |
| 0x1E1 | 0xF3EC64 | 0xE52D20 | Slot byte and one record at offset 4 |
| 0x1EE | 0xF3EE32 | 0xE520E0 | Five active flag and slot pairs |

The active record starts with a 16-bit quest ID, sequence and flags. Byte 4
is reserved here. The six objective bytes start at offset 5. Clear a slot
before assigning a different nonzero quest ID. Retain the player's tracker
order and intentional omissions when loading valid slots.

Use the [quest coverage report](../tests/xiv_offline/README.md) to check which
scripts loaded from the current build. Check the requirement operator before
treating a missing predecessor as a blocker. An alternative route can satisfy
an OR requirement. Test interactions, scene cancellation, zoning and relogging
on the client before marking a quest complete.

## Mid-battle warps

To Guard a Guardian uses `ManFst007Btl_00447` scene 6 after the first boss.
The Lua scene suppresses automatic fade-in. The 3.3 QuestBattle sheet gives
`WARP_01` as 3803262 in territory 226. The timeline passes that pop range
through the optional `warpRange` argument of `intermission`.

The same-territory warp keeps the duty instance alive. In the DX9 database
the warp packet (0x194) reaches 0x8A8860, which sends the initial warp reply
(0xCE). Loading completion follows in 0x8B2CE0 with command 0xC9 and the
fade-in path at 0x8B0B10. Only loading completion releases the next wave.
The regression exercises both wipe and victory after a delayed acknowledgement.
For a visual check, watch or skip the scene and confirm the screen returns
at the Guardian Tree before the gargoyle attacks.

The [encounter walkthrough](https://ffxiv.gamerescape.com/wiki/To_Guard_a_Guardian)
places the rescue before the Lesser Gargoyle dies. A [mage-first account](https://www.reddit.com/r/ffxiv/comments/145addn/)
also describes help arriving at 20% mage HP. Both triggers enter the same phase
so Yda and Papalymo arrive once. Yda engages the mage while Papalymo closes
to healing range. Papalymo checks for an ally below 70% HP every 2.5 seconds.
Both enemies must fall for the victory scene.

### Opening defence

The patch 3.3 QuestBattle sheet specifies Cure (120) and Protect (123).
Miraudont opens with Protect. The timeline checks every three seconds for
an injured defender or player below 70% HP. The script selects the lowest
HP percentage among living allies in range. The cast schedule and threshold
are estimates. The combat simulation keeps TP, HP and cooldowns across
scene 6 and uses the duty sheet time limit for the full fight.

### Guardian Tree calibration

The [reference run](https://www.youtube.com/watch?v=uNS9Rk3lEK0&t=821s)
shows a level 18 Archer fighting for about 98 seconds after the transition.
The first few hits remove roughly a tenth of the gargoyle's HP. The timeline
uses an estimated 1,400 HP and calls the allies when either enemy reaches
20% HP. The recording is from 2017, with different gear, movement and player
stats. Treat those observations as timing and behavior checks.

The 3.3 QuestBattle row 12 identifies Corrupted Tail (619) and Poison (18).
The quest text sheet supplies the battle dialogue IDs. The DX9 dispatcher
at `0xF3DEEB` routes packets 0x263 through 0x265 to `0xE4AB50`. The client
resolves the director and passes the row, speaker and duration to the handler
at `0x930560`. The timeline sends the quest director ID, the speaker and the row through
the shared battle talk packet wrapper. The poison line requires the player to have status 18.

Yda cycles Bootshine, True Strike and Snap Punch. Papalymo uses Fire,
Cure and Manaward. The masked mage switches between Fire, Fire II and
Blizzard II by HP. The [Brilliant Conviction role effects](https://ffxiv.gamerescape.com/wiki/Brilliant_Conviction_%28Status_Effect%29)
guide the duty support profile. The 3.3 Status sheet lists the same name
for 1039, 1040 and 1041. Role assignments, damage and regeneration
percentages, shield strength, enemy HP, spell thresholds, Poison potency
and timing remain estimates. Other duties opt in through their own definitions.

Run the [combat simulations](../tests/xiv_offline/README.md) to compare
the quest-level Lancer and the level 18 Archer after changes to gear,
combat, status effects or the encounter. Both start at melee distance.

The five-seed check with the above settings gave these results. The hit
probes pass a raw hit of 100 through the gargoyle's level adjustment,
armour and duty support before block or parry. Opening damage measures HP
lost by the gargoyle in the first 30 seconds after the player's opening delay.

| Fixture | HP | Attack power | Physical / magical defence | Physical / magical hit | Opening damage | Second stage |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 14 Lancer | 242 | 59 | 71 / 71 | 70 / 70 | 418-436 | 137-140 s |
| 18 Archer | 283 | 75 | 94 / 101 | 61 / 60 | 607-653 | 107-109 s |

The recorded Archer had 424 HP. Gear and patch differences prevent a
controlled comparison of base HP or attack power. The simulation uses the
shared combat formulas without a quest-specific player damage multiplier.
