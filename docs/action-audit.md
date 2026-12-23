# Class and job action audit for 3.3

The first pass added seven shared actions and three Dragoon actions. The second added twelve actions for Paladin, Warrior and White Mage. The third added eight actions for Arcanist, Scholar and Summoner and shared [Aetherflow and barrier logic](../src/world/Action/Job/Arcanist.h). The fourth added the remaining eight pet-dependent actions. [PartyTests](../tests/xiv_offline/PartyTests.cpp) covers all seven summons, healing, the three Enkindle effects and Dissipation. The fifth added nine actions for Thaumaturge, Black Mage and Archer and revised Bard song and weaponskill handling. The sixth added 18 actions across Pugilist, Monk, Rogue and Ninja. [Monk](../src/world/Action/Job/Monk.h) handles forms, Greased Lightning and Chakra. [Ninja](../src/world/Action/Job/Ninja.h) resolves mudras, failed combinations and transformed actions. [Trait checks](../src/world/Action/Job/Traits.h) use the class or its job and the effective level after sync. [Dragoon](../src/world/Action/Job/Dragoon.h) handles jumps, follow-ups and Blood of the Dragon timers.

[Filter the 802-row inventory](action-audit-ranged.csv) by owner, level, finding or action ID. To review a job, include its base class. For example, select both LNC and DRG. Select ACN with either SCH or SMN. IDs are unique within each sheet.

## What the counts mean

All **339 leveled PvE combat actions** now have an effect route. The inventory groups 263 under table data, 29 under scripts, 18 under both and 29 under native handlers. Native code also augments table entries. These counts establish dispatch coverage. Verify movement, timing, conditions and secondary effects separately.

This is a static review of the local 3.3 sheets and the server source. Deploy the [action table](../data/actions/player.json) together with its matching server and scripts. [ActionTests](../tests/xiv_offline/ActionTests.cpp) covers selected behaviors.

| Class and job | Actions | No effect route | Traits | First gaps to address |
|---|---:|---:|---:|---|
| Gladiator / Paladin | 27 | 0 | 11 | Verify Cover range and mitigation ordering, Divine Veil barriers and simultaneous hits against Sheltron. Shield Oath uses the existing 20% Defiance enmity bonus. Sheltron returns 10% of maximum MP. Both values need capture verification. |
| Marauder / Warrior | 27 | 0 | 11 | Verify Wrath and Abandon conversion under rapid stance changes. Test Holmgang and Hallowed Ground against special damage. Both currently exclude untyped fixed damage and scripted deaths. Check Vengeance retaliation and confirm repeated Maim timing against a capture. |
| Conjurer / White Mage | 28 | 0 | 11 | Verify Holy target order, Assize with mixed targets and whether Medica permits casting below full MP cost. Periodic healing uses modifiers at each tick. Verify whether each effect should snapshot these on application. |
| Lancer / Dragoon | 27 | 0 | 11 | Verify dive placement against obstacles, jumps while bound, combo branches at 56 and 58, and the timing of follow-up expiry. |
| Thaumaturge / Black Mage | 27 | 0 | 11 | Verify Ley Lines placement, Aetherial Manipulation, spell queues during procs, and Blizzard IV duration changes in the client. |
| Archer / Bard | 27 | 0 | 11 | Verify Barrage hit visuals, River of Blood cooldown UI, Repelling Shot, song range and recovery, Minuet timing and Iron Jaws ownership. |
| Arcanist | 18 | 0 | 13 | [Summoned pets](../src/world/Actor/SummonedPet.cpp) handle Carbuncles, fairies and egis. Verify the pet bar, command packets, summon visuals and stat scaling in the client. |
| Scholar | 10 | 0 | inherited | Check fairy positioning, Embrace, Dissipation lockout, Deployment Tactics and Sacred Soil in a moving party. |
| Summoner | 10 | 0 | inherited | Check Spur scaling, all three Enkindle effects, Aethertrail duration, reduced Ruin III cost and Deathflare timing. |
| Pugilist / Monk | 27 | 0 | 11 | Verify Fists of Wind speed, Haymaker readiness, Shoulder Tackle landing and Perfect Balance form display. Haymaker currently allows five seconds after an evasion. |
| Rogue / Ninja | 29 | 0 | 11 | Verify mudra display and recasts, Shukuchi movement, Doton visuals and Hide detection. Confirm estimates for Goad (20 or 30 TP per tick), Smoke Screen (50%), and Mug (one extra monster loot roll). |
| Dark Knight | 27 | 0 | 11 | Check Darkside MP drain and refunds, Dark Arts enmity and the Walking Dead timeout. |
| Astrologian | 27 | 0 | 11 | Check Draw and Spread cooldowns in the client, the Wheel of Fortune radius, Synastry and extensions. |
| Machinist | 28 | 0 | 11 | Check Promotion resource ticks and Wildfire attribution. The two Hypercharge tooltips disagree. The server uses the player values of 160/120 potency and 10% vulnerability. |
| **Total** | **339** | **0** | **134** | Each base class is counted once. |

## Heavensward job checks

The seventh pass added the remaining 36 routes across 82 actions and reviewed 33 traits. The client also supplies 24 transformed card actions and four turret attacks outside the leveled action count.

| Job | Server regression checks | Still needs capture or client comparison |
|---|---|---|
| [Dark Knight](../src/world/Action/Job/DarkKnight.h) | Grit and Blood Weapon exclusion, enhanced Dark Mind, lethal damage and cumulative recovery from Walking Dead | MP drain and refunds, Power Slash enmity and Salted Earth visuals. The current Darkside drain is 3% of maximum MP per tick. |
| [Astrologian](../src/world/Action/Job/Astrologian.h) | Sect-specific healing, interruption of Collective Unconscious by movement, Draw and Spread independence, Redraw, Royal Road and rejection of an unowned card | Card button replacements and countdowns, Spire TP restoration, sect enmity, Synastry range and the wheel's effect timing on exit. |
| [Machinist](../src/world/Action/Job/Machinist.h) | Ammunition cap and use on area attacks, guaranteed shot procs, Gauss Barrel, Rapid Fire, Wildfire expiry and [both turrets](../src/world/Actor/SummonedPet.cpp) | Promotion currently drains 3% of maximum MP per tick. Compare the chosen Hypercharge values with charged attacks 3588 and 3589. The pet action descriptions instead list 120/90 potency and 5% vulnerability. |

## Why some actions that appear implemented still fail

- **Script registration.** [Mug](../src/scripts/action/DoW/ROG/ActionMug.cpp) now uses 2248 and [Jugulate](../src/scripts/action/DoW/ROG/ActionJugulate.cpp) uses 2256. [NativeScriptMgr](../src/world/Script/NativeScriptMgr.cpp) logs and skips duplicate action registrations. Verify silence versus Enhanced Wasp stun and Enhanced Viper drain. Mug's additional loot roll remains open.
- **Resource costs.** [Arcanist](../src/world/Action/Job/Arcanist.h) handles Aetherflow capacity, one-stack consumption, and the three Aethertrail stacks needed for Dreadwyrm Trance. For mudras and Greased Lightning, check that each skill that spends a status also has a working way to acquire it.
- **Missing conditions and costs.** The generic secondary cost check returns true. Convert and Flare handle their own HP and MP costs. The client also has 68 leveled combat rows with a nonzero condition field. Some conditions are checked elsewhere. Verify each meaning independently, especially forms, reactive skills, target HP and stance requirements. A client button lighting up is insufficient evidence of server validation.
- **Direct and periodic damage.** Thunder deals 30 potency on impact. Each tick contributes 40 potency. Thundercloud adds the full periodic potency to the initial hit and reapplies the damage over time.
- **Incomplete rotations can pass damage tests.** Test the stance, which combo grants a follow-up, the permitted follow-up at levels 56 and 58, and the time added or spent. For NIN, include the derived actions 2265–2272. For MNK, include The Forbidden Chakra 3547. These derived rows are outside the 339.

## Trait work

The 3.3 client lists **134 leveled combat traits**. All 134 now have implementations in the [inventory](action-audit-ranged.csv). Filter by `Sheet = Trait`. Action and trait IDs belong to separate sheets. The last 18 source-only entries passed focused server tests. The earlier 116 entries were outside the scope of this verification pass.

### Gladiator and Paladin

[ActionTests](../tests/xiv_offline/ActionTests.cpp) checks effective levels, both mitigation orders, critical protection, physical damage and repeated combos.

| Trait ID | Action | Base effect | Enhanced effect |
|---|---|---|---|
| 2 | Rampart | 10% mitigation | 20% at 14 |
| 11 | Fight or Flight | 30% physical damage bonus for 20s | 30s at 28 |
| 9 | Rage of Halone | Successful combo lowers STR by 5% for 20s | 10% at 40 |
| 4 | Awareness | Prevents critical hits for 15s | 25s at 44 |
| 8 | Sentinel | 30% mitigation | 40% at 48 |

Enhanced Rampart and Sentinel together leave 48% of incoming damage before other reductions. Rage of Halone uses Strength Down 724. The 3.3 client also lists 51 with the same description. Verify the status ID against a capture.

### Shared bonuses

[Player::calculateStats](../src/world/Actor/Player.cpp) adds +2, +4 and +6 cumulatively at the listed effective levels. Level sync removes tiers above the cap.

| Classes and jobs | Attribute | Levels | Trait IDs |
|---|---|---|---|
| GLA / PLD | VIT | 8, 16, 24 | 1, 3, 5 |
| MRD / WAR | VIT | 8, 16, 24 | 12, 13, 16 |
| LNC / DRG | STR | 8, 16, 24 | 34, 37, 38 |
| CNJ / WHM | MND | 8, 14, 24 | 56, 57, 60 |
| ACN / SMN / SCH | INT | 14, 16, 32 | 116, 117, 122 |

[CalcStats](../src/world/Math/CalcStats.cpp) applies Maim and Mend (CNJ 59 and 64, ACN 118 and 124) to damage and healing, including periodic effects. The 1.30× tier at 40 replaces the 1.10× tier at 20. [PartyTests](../tests/xiv_offline/PartyTests.cpp) checks the owner's bonus on Carbuncle, Garuda and Eos. Chocobos use their own training bonuses.

### Marauder and Warrior

[ActionTests](../tests/xiv_offline/ActionTests.cpp) checks class, job and borrowed action values across the level thresholds. [PartyTests](../tests/xiv_offline/PartyTests.cpp) checks Mercy Stroke against a separate enemy so the test can resolve a killing blow.

| Trait ID | Action | Base effect | Enhanced effect |
|---|---|---|---|
| 15 | Foresight | 120s recast | 90s at 14 |
| 21 | Fracture | 18s bleed | 30s at 28 |
| 18 | Berserk | +50% attack power for 15s | 20s at 36 |
| 20 | Mercy Stroke | 90s recast | 40s at 40 |
| 22 | Thrill of Battle | +10% max HP | +20% at 44 |
| 17 | Maim | Heavy Swing combo gives +20% damage for 18s | 24s at 48 |

Berserk applies five seconds of Pacification on natural expiry. Thrill of Battle restores the actual increase in max HP once. Mercy Stroke requires a living hostile target below 20% HP and heals up to 20% max HP on a killing blow. Fracture refreshes the same caster's bleed and Maim refreshes on a successful combo.

### Conjurer and White Mage

| Trait ID | Level | Effect |
|---|---|---|
| 58 | 16 | Enhanced Medica rolls once when charging MP. The implementation requires the full cost to start and gives a 20% chance to pay half. |
| 62 | 32 | Cure has a 15% chance to grant Freecure (155) for 15s. The next Cure II costs zero MP. |
| 65 | 36 | Quick Stoneskin shortens the base cast from 3s to 2.5s before spell speed. |
| 63 | 44 | Cure II has a 15% chance to grant Overcure (156) for 15s. The next Cure III costs half MP. |

The proc tests exercise both sides of the probability thresholds, repeated MP checks, interruption, expiry and consumption. A failed resource check preserves the proc.

### Focused verification of the remaining 18 traits

[ActionTests](../tests/xiv_offline/ActionTests.cpp) checks effective levels on both sides of each unlock. The tests use the registered scripts, action data, hit results and timers. For selected shared actions they also check that the borrowing class gets only the base effect.

| Class and job | Trait IDs | What the tests check |
|---|---|---|
| GLA / PLD | 6, 7, 10 | Flash range and Blind, spell recovery versus ability healing, Shield Bash duration and stun resistance |
| MRD / WAR | 14, 19 | Bloodbath duration and physical versus magical recovery, Brutal Swing stun and action lock |
| LNC / DRG | 35–36, 39–44 | Slow, parry, Leg Sweep and Life Surge recasts, Invigorate TP cap, Heavy Thrust, both Blood for Blood modifiers and the Disembowel combo |
| ARC / BRD | 47, 49 | Heavy Shot proc and miss, Straight Shot critical damage and instant cast under Minuet, Venomous Bite duration and tick damage |
| CNJ / WHM | 61, 66 | Raise eligibility in and out of combat, Shroud of Saints duration, potency and MP restored |
| THM / BLM | 69 | Surecast rolls of 15 and 16, cooldown slot and a White Mage borrower |

### Base actions checked alongside the traits

- **Borrowed Raise.** [Resurrection](../src/world/Action/Resurrection.cpp) checks the selected spell at cast and impact. Eligible borrowers need a learned Raise and an active [additional action slot](../src/world/Action/AdditionalActions.cpp). Only Conjurer and White Mage can cast Raise in combat from level 28. The tests cover Paladin and Arcanist, including a change to combat before impact and Arcanist's separate Resurrection spell.
- **Flash.** [ActionFlash](../src/scripts/action/DoW/GLA/ActionFlash.cpp) filters for living, hostile battle NPCs within five yalms. The regression places an event object beside the enemy and checks enmity, Blind, range and borrowed Flash.

### Gathering traits

All 47 leveled gathering traits lack a complete server path in the reviewed source. These appear separately as **Gathering gap**. [Workshop::gather](../src/xiv_offline/Workshop.cpp) checks class, distance, level, attempts and depletion. It awards one item per successful request. [Triangulate](../src/scripts/action/DoH/ActionTriangulate.cpp) supplies a manual status toggle.

| Group | Rows | Needed work |
|---|---:|---|
| Auto Prospect and Auto Triangulate | 2 | Activate the appropriate detection status once on a qualifying class change. |
| Enhanced Stealth I–VI | 18 | Apply the enemy level caps 30, 40, 50, 54, 57 and 60 for MIN, BTN and FSH. Check enemy detection one level above each cap. |
| Stone and Tree Whisperer I–V | 10 | Evaluate node conditions for gathering chance, attempts, HQ chance, yield and the final enhancement tier. |
| Ward of the Twelve and Nymeia's Ward | 6 | Distinguish crystals and clusters. Handle conditional extra yield for items without HQ versions. |
| Fishing | 11 | Five Gulleye tiers, five environment unlocks and Double Mooching require the fishing hole, bait and catch workflow. |

## Recommended implementation order

The order favors shared mechanics, early-level impact and the player's Lancer progression. Temporary coverage for a single action should not bypass the normal player and virtual-party execution path.

| Order | Work | Evidence required to finish |
|---|---|---|
| 1 | Correct the Mug registration, detect duplicate action IDs at load or in tests, and add a single effective-level and class ownership check for traits. Start with Awareness and Mantra. | Both Rogue IDs resolve independently. Check Awareness at 43, 44 and synced below 44. Verify a level 48 PGL/MNK, a synced MNK and a borrower receive the right Mantra. |
| 2 | Shared low-level actions. Start with Invigorate and Blood for Blood, then Second Wind, Internal Release, Bloodbath, Swiftcast and Surecast. Handle resource caps, one-use effects, cast interruption and trait upgrades. | Check native LNC at 35/36 for Invigorate and 43/44 for Blood for Blood, then repeat on a legal borrower. Verify damage received as well as dealt. Test Swiftcast with a canceled spell, a successful Raise and a second cast. |
| 3 | Finish LNC / DRG. Start with Feint, Leg Sweep, Life Surge, Heavy Thrust and Disembowel. Follow with jumps and the 54–60 rotation. Implement reusable condition and timed-status checks as needed. | Compare combo and non-combo hits, rear and flank, misses and resisted debuffs. Verify Jump returns, dives land, Elusive Jump changes position and hate, follow-ups expire, and sync removes invalid effects. |
| 4 | Stabilize ARR parties. Pair PLD oaths and WAR stances with WHM emergency healing, enmity and recovery tools. Add the common barrier, mitigation and survival rules required by later tanks and healers. | Repeat one pull with both tank jobs and a virtual healer. Test damage prevented, healing, hate ownership, death prevention, expiry and stance swaps. Verify tank invulnerability against eligible and excluded damage. |
| 5 | ACN / SCH / SMN. Verify summon timing and scaling, the pet hotbar, Heel, Place, Stay, Guard, Steady, Sic, Obey and Away in the client. | Check pet and chocobo coexistence, zone transfer, duty sync, command targeting, and healing under Rouse. Confirm that enemies can enter and leave Razed Earth. |
| 6 | THM / BLM and ARC / BRD. Use the same proc and periodic-effect tests for Thundercloud, Firestarter, River of Blood and Barrage. Complete MP handling, Enochian, songs and Minuet. | Force a proc and a non-proc. Check cooldown resets, expiry, MP exhaustion, stance transitions, DoT refresh, interruption and spell availability. |
| 7 | PGL / MNK and ROG / NIN. Complete forms and Greased Lightning before Chakra spenders. Complete mudra input and failure before Huton, Suiton, positional vulnerability and enmity tools. | Test wrong form, Perfect Balance, stack decay and spending. Cover each valid mudra order, duplicate input, delay, Rabbit Medium, Kassatsu and Trick Attack from front and rear. |
| 8 | Heavensward jobs. DRK first on the tank work, AST next on barriers and timed statuses, MCH after proc and pet support. Start each job with its stance or resource producer. | DRK spends MP and Dark Arts once and handles Living Dead. AST switches sects safely and draws, stores, modifies and consumes cards. MCH consumes ammunition predictably, deploys one turret, and counts only eligible hits for Wildfire. |

At each stage extend [ActionTests](../tests/xiv_offline/ActionTests.cpp) and [PartyTests](../tests/xiv_offline/PartyTests.cpp). Check actual HP, MP, TP, enmity, status owner, cooldown and action results on both successful and rejected casts. Add selection rules in [CompanionCombat](../src/xiv_offline/CompanionCombat.h) and [OfflineParty](../src/xiv_offline/OfflineParty.cpp) once the action works. Recheck a synced duty, job swap, zone change and logout. For movement, timing, ground effects and pets, verify in the isolated client.

## Crafting and gathering

These can proceed independently after the trait and registration work. The inventory includes **282 actions and 47 traits** outside combat. [Workshop](../src/xiv_offline/Workshop.cpp) handles material consumption, crafting outcomes, quick synthesis and nearby gathering points. [AdditionalActions](../src/world/Action/AdditionalActions.cpp) has assignment logic. These paths need separate behavior tests from combat.

1. **Miner and Botanist** each have 33 actions and 15 traits. Build on existing gathering points. Verify detection and stealth, GP costs, hit chance, attempts, yield, HQ and collectability. Triangulate has a status toggle. Check whether it reveals and tracks eligible nodes. Test gathering success, failure and depletion with and without a skill.
2. **Carpenter, Blacksmith, Armorer, Goldsmith, Leatherworker, Weaver, Alchemist and Culinarian** each have 25 leveled actions across the two sheets. Implement one shared step-based synthesis system with CP, durability, progress, quality, condition and buff duration. Verify class-specific and borrowed actions, failed synthesis, cancellation, material accounting and completion. Preserve quick synthesis separately.
3. **Fisher** has 16 actions and 17 traits. I found no equivalent cast-to-catch path in Workshop. Start with bait, Cast, Hook, timeout, catch and inventory. Follow with release, Mooch, Patience, hooksets and trait-gated fishing locations.

## Audit method and boundaries

- Read the local PC 3.3 English Action, Trait, CraftAction and ClassJob sheets. Keep named, leveled entries assigned to classes or jobs 1–33. Exclude PvP and unassigned rows. Use the owner field for CraftAction. This yields 469 Action rows, 152 CraftAction rows and 181 Trait rows. Combat totals exclude crafters and gatherers. General actions, limit breaks, NPC actions, companion traits, derived actions and pet-only commands are outside the counts.
- For combat, compare action IDs to [ActionEntry::isValid](../src/world/Action/ActionLut.cpp). Empty placeholders, combo links, enmity and targeting metadata alone do not qualify. Resolve numeric and named script IDs from constructors and templates, including [CommonAction](../src/world/Action/CommonAction.h) and [Resurrection](../src/world/Action/Resurrection.h), then check loader order. [Action::onStart](../src/world/Action/Action.cpp) interrupts an ordinary unsupported cast if it reaches that point. Eligibility or cost checks can reject it earlier.
- In the inventory, **Script + table** records both sources. A script can replace generic execution. **CostType/Value** and **Cond/Arg** are raw sheet pairs, with zero types left blank. **TraitParam** is the raw nonzero parameter. Avoid inferring units from it. **Review** gives selected findings and proposed checks. Blank review cells make no claim of correctness. Noncombat findings identify the system to test.
- This is a snapshot. Recheck the relevant row after changes, including [script registration](../src/world/Script/NativeScriptMgr.cpp), [casting](../src/world/Manager/ActionMgr.cpp), status handlers and [combat math](../src/world/Math/CalcStats.cpp). See [action implementation notes](actions.md) for the existing extension points.
