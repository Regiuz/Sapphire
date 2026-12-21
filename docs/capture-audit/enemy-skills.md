# Ordinary enemy skills

The [catalogue](../../data/enemySkills.json) contains **582 profiles for 505 different enemy names**, with 887 scheduled assignments of 178 distinct actions. The [spawn inventory](enemy-skill-review.csv) covers 17 ARR fields and 14 normal dungeons. The table counts matching default layouts. It excludes summoned adds and dormant groups. Actual casts depend on range, combat duration and encounter ownership.

| Area | Default placements | Ambient skills | Catalogue matches | Auto-attack only | Hazards |
| --- | ---: | ---: | ---: | ---: | ---: |
| 17 ARR fields | 5,868 | 0 | 5,641 | 122 | 0 |
| Sastasha | 59 | 42 | 12 | 5 | 0 |
| Tam-Tara | 43 | 31 | 12 | 0 | 0 |
| Copperbell Mines | 42 | 4 | 38 | 0 | 0 |
| Halatali | 47 | 0 | 47 | 0 | 0 |
| Toto-Rak | 59 | 14 | 23 | 0 | 22 |
| Haukke Manor | 54 | 0 | 54 | 0 | 0 |
| Brayflox's Longstop | 51 | 0 | 51 | 0 | 0 |
| Sunken Temple of Qarn | 38 | 0 | 38 | 0 | 0 |
| Cutter's Cry | 76 | 0 | 49 | 0 | 27 |
| Stone Vigil | 50 | 0 | 50 | 0 | 0 |
| Dzemael Darkhold | 52 | 0 | 52 | 0 | 0 |
| Aurum Vale | 53 | 0 | 44 | 9 | 0 |
| Wanderer's Palace | 36 | 0 | 36 | 0 | 0 |
| Amdapor Keep | 51 | 0 | 51 | 0 | 0 |
| **Dungeons** | **711** | **91** | **557** | **14** | **49** |

The field totals include 80 friendly actors (BNpcBase battalion zero) and 25 striking dummies (name 541) excluded from the three behavior columns. The dungeon audit covers all 711 surveyed layouts. The nine unsealed packs that opt in with `useEnemySkills` own 50 of the catalogue matches. Their encounter definitions still control spawning and completion. Named timeline rules take priority, so four Dragon Aevis in Stone Vigil's Strongroom keep their encounter attack and the other 46 actors can use the catalogue.

### Overworld weapons and spellcasters

The last 81 field groups cover 479 placements. The [mapping tool](../../tests/xiv_offline/mapEnemySkills.py) reports 357 additional placements with scheduled skills and 122 with only a basic attack. The [field coverage test](../../tests/xiv_offline/testEnemySkills.py) checks every eligible layout and level against the catalogue. It excludes friendly bases and striking dummies. The counts apply to default spawns only. Triggered, FATE and encounter actors retain their own logic.

* [Middle La Noscea](https://ffxivguide.akurosia.org/arr/middle-la-noscea.html) and the [East Shroud](https://ffxivguide.akurosia.org/arr/east-shroud.html) list Attack 872 for the small Mandragoras. The 114 Tiny Mandragoras and eight East Shroud Mandragoras use this attack alone.
* [Western La Noscea](https://ffxivguide.akurosia.org/arr/western-la-noscea.html) pools attacks for Rhotano buccaneers. The installed equipment rows distinguish sword base 348 (Fast Blade and Shield Bash) from axe base 349 (Barbaric Surge and Overpower). The [South Shroud](https://ffxivguide.akurosia.org/arr/south-shroud.html) and [Central Thanalan](https://ffxivguide.akurosia.org/arr/central-thanalan.html) give additional examples for bow, fist and spear users. For the [Eastern Thanalan](https://ffxivguide.akurosia.org/arr/eastern-thanalan.html) bandits, the local bow on 353 and staff on 354 determine which gets shots and which gets Blizzard and Ice Spikes.
* [Upper La Noscea](https://ffxivguide.akurosia.org/arr/upper-la-noscea.html) identifies the Mamool Ja attacks. [Western Thanalan](https://ffxivguide.akurosia.org/arr/western-thanalan.html), [Coerthas](https://ffxivguide.akurosia.org/arr/coerthas-central-highlands.html) and [Mor Dhona](https://ffxivguide.akurosia.org/arr/mor-dhona.html) distinguish Moondrip, giant and gigas variants even where they share skeleton d1009.
* The [East Shroud](https://ffxivguide.akurosia.org/arr/east-shroud.html) records distinguish sword-wielding Screeches, healing Sighs and Snarls with Paralyze. Shock Spikes 313 grants status 199 and returns magic damage on melee contact. The spell-only profiles use zero for the auto-attack ID and cast from range.
* The 37 stationary defenses cast on an engaged target's position. Whelk ballistas use Electrocute 2138, [Southern Thanalan](https://ffxivguide.akurosia.org/arr/southern-thanalan.html) beacons use Holy Flame 1783 and [Outer La Noscea](https://ffxivguide.akurosia.org/arr/outer-la-noscea.html) incubators use Bomb Spark 2137. These actors retain normal targeting, damage and aggro checks.

These public logs give action IDs across versions. The local 3.3 sheets determine targeting, animations and minimum recasts. Variants missing from a log use a reviewed match by base, weapon or model. Delays, positioning ranges, HP thresholds and effect strengths are estimates. Cure and Second Wind target the caster. Stoneskin absorbs physical and magic damage up to an estimated 10% of target maximum HP. Recasting replenishes the barrier. Footwork speeds up swings. Shock Spikes has an estimated 10% chance to stun for two seconds when returned damage reduces HP.

### Dungeon attacks and environmental hazards

* [Sastasha](https://ffxivguide.akurosia.org/arr/sastasha.html) lists Attack 872 for Shallowclaw Reaver. Both bases already use this auto-attack in [Reef](../../data/encounterTimelines/dungeons/sastasha/Reef.json).
* The [Aurum Vale guide](https://ffxivguide.akurosia.org/arr/the-aurum-vale.html) identifies the infected swing as 1041 and Burrs as status 303. [Seedlings add stacks on each attack](https://ffxiv.consolegameswiki.com/wiki/The_Aurum_Vale). Seedlings share a single stack on each victim, capped at nine. Each hit refreshes the 60-second duration. The estimated periodic potency is 15 per stack.
* [Amdapor Keep](https://ffxivguide.akurosia.org/arr/amdapor-keep.html) groups several weapons under Lunatic Follower. The installed BNpcBase, NpcEquip and Item rows identify axe 401, fists 301 and spear 501. Bases 1493, 1494 and 1495 use Overpower, Triple Threat and True Thrust respectively. The three active packs each have a linked dormant staff user (1496). The instance activates those mages to attempt Void Call 1082 once per pull, then use Thunder. A [period run report](https://na.finalfantasyxiv.com/lodestone/character/1849108/blog/202461/) describes the interruptible summon. The add uses a Soul Collector template without its original links. These extra spawned actors are outside the table.
* Toto-Rak's Fleshy Pods stay fixed when hit, including Graffias's perimeter and Sticky Web pods. The corridor pods arm within three yalms. The 2.5-second fuse persists if the party moves away. Killing the pod disarms it. Pod Burst 730 resolves at the pod and consumes it. The 3.3 client uses cost type 2 with zero cost for both Pod Burst and Sand Pillar 959.
* [Cutter's Cry](https://ffxivguide.akurosia.org/arr/cutters-cry.html) lists Sand Pillar 956, 957 and 959 and Ceruleum Pillar 953. The assignment of the three variants to worm bases 1565, 1629 and 1630 is an estimate, as are trigger distances, cooldowns and potency. The client supplies cast times and area shapes. These traps stay in place, cannot be targeted, and never count as required kills. Moving out of a telegraphed pillar avoids the hit. Instant pillars check position on activation.

### Checking variants against the client

The [action tests](../../tests/xiv_offline/ActionTests.cpp) resolve each action's timeline. For paths that specify a monster or demihuman skeleton, the test checks that skeleton against the spawn's BNpcBase and ModelChara rows. This covers 624 of the 887 assignments. It catches mistakes such as swapped Blood Drain variants on bats (378) and chigoes (391). A matching skeleton alone cannot establish that an enemy uses the action.

Later dungeon guides supply possible action IDs. For example, [Haukke Manor](https://ffxivguide.akurosia.org/arr/haukke-manor.html) lists Fire 966 for Servitor's Lantern, [Brayflox's Longstop](https://ffxivguide.akurosia.org/arr/brayfloxs-longstop.html) lists Foreburst 920 for Comet Chaser and [Toto-Rak](https://ffxivguide.akurosia.org/arr/the-thousand-maws-of-toto-rak.html) lists Proboscis 390 for Tainted Louse. These IDs exist in the local 3.3 sheets. Historical usage and timing still need capture evidence.

### Direction and weapon effects

* [Temple Croc](https://ffxiv.gamerescape.com/wiki/Temple_Croc) uses Caudal Swipe 935 in a rear cone. Cold Gaze 498, Stone Gaze 499 and Dread Gaze 513 require a target inside the cone facing the caster at resolution. See [Basilisk](https://ffxiv.gamerescape.com/wiki/Basilisk) and [Ahriman](https://ffxiv.gamerescape.com/wiki/Ahriman). The tests check front, side and rear positions and turning away from Stone Gaze.
* [Natalan Boldwing](https://ffxiv.gamerescape.com/wiki/Natalan_Boldwing) uses Enaero and [Zahar'ak Lancer](https://ffxiv.gamerescape.com/wiki/Zahar%27ak_Lancer) uses Enfire. Either buff adds a single magic hit to auto-attacks against players. Estimated damage before mitigation is three plus one third of the enemy's level, rounded down. Scripted Enthunder retains its existing value of 25.

### Draw-in, spikes and shared damage

* [Toxic Toad](https://ffxiv.gamerescape.com/wiki/Toxic_Toad) and [Nix](https://ffxiv.gamerescape.com/wiki/Nix) list a 25-yalm draw-in, Lap and a four-second Labored Leap. Seven field groups and [Aurum Vale's Nether Nix](https://ffxivguide.akurosia.org/arr/the-aurum-vale.html) use 347, 976 and 1006. [Dzemael Darkhold's Bone Nix](https://ffxivguide.akurosia.org/arr/dzemael-darkhold.html) uses the three-second leap 1130 instead of 1006. The optional `minRange` is an inclusive hitbox gap in yalms. Sticky Tongue is ready immediately at 5 to 25 yalms and has an 18-second cooldown. It uses a same-zone position update for players and moves the navigation agent for companions. With navigation loaded, the pull requires visibility and a clear straight path to the landing. The client animation still needs visual verification.
* [Trickster Imp](https://ffxiv.gamerescape.com/wiki/Trickster_Imp) and [Vandalous Imp](https://ffxiv.gamerescape.com/wiki/Vandalous_Imp) use Blizzard 967 and Ice Spikes 312. The 1.5-second cast grants status 198. [Ashdrake](https://ffxiv.gamerescape.com/wiki/Ashdrake) uses Smoldering Scales 632 with Blaze Spikes 197. Both buffs last 15 seconds here. A direct melee hit triggers a single magical return hit. Its base damage is three plus half the defender's level, rounded down, before magic mitigation. The result bypasses the weapon attack builder to prevent recursion.
* [Cactuar](https://ffxiv.gamerescape.com/wiki/Cactuar) uses 100 Needles 502. The nine-second first use gives a low-level party time to move. [Cutter's Cry](https://ffxivguide.akurosia.org/arr/cutters-cry.html) lists 1000 Needles 503 for Sabotender Desertor. Both attacks divide the fixed total among targets hit at resolution, rounding down per target.

Other examples include [Pit Hippocerf](https://ffxiv.gamerescape.com/wiki/Pit_Hippocerf), [Carpet Stain](https://ffxiv.gamerescape.com/wiki/Carpet_Stain), [Surf Eft](https://ffxiv.gamerescape.com/wiki/Surf_Eft) and [Death Claw](https://ffxiv.gamerescape.com/wiki/Death_Claw). Some assignments use related enemies as evidence, including Living Fossil from [Scaphite](https://ffxiv.gamerescape.com/wiki/Scaphite), Prisoner's Delight from [Toadstool](https://ffxiv.gamerescape.com/wiki/Toadstool) and Spriggan Copper Carrier from [Spriggan Copper Copper](https://ffxiv.gamerescape.com/wiki/Spriggan_Copper_Copper). Verify these against matching 3.3 casts when available.

## Running the mapper

Run from the Sapphire root. The [mapper](../../tests/xiv_offline/mapEnemySkills.py) reads local files. It writes review CSVs only when requested and refuses to overwrite an existing output.

```powershell
python -B tests/xiv_offline/mapEnemySkills.py --check
python -B tests/xiv_offline/testEnemySkills.py
python -B tests/xiv_offline/auditStarterDungeons.py

# Optional evidence sources. Use a fresh output filename on each run.
$captures = (Get-ChildItem -LiteralPath 'C:\captures\3.3' -Filter '*.xml' -File).FullName
Invoke-WebRequest -UseBasicParsing -Uri https://ffxivcollect.com/api/spells -OutFile spells.json
python -B tests/xiv_offline/mapEnemySkills.py --xml $captures --collect spells.json --output candidates.csv --events evidence.csv
python -B tests/xiv_offline/mapEnemySkills.py --act network.log --output act-review.csv
```

The existing actor export and research names are always considered. The mapper rechecks current BNpc placements, level and base/name identity in the surveyed territories. Use `review` to investigate candidates. `scheduled` means a matching ambient rule or catalogue assignment exists in that group. The mapper also reports `hazard` and `auto-attack` separately. It checks for required trap kills and route definitions suppressing mapped skills. `missing LUT` identifies a known sheet ID absent from the action JSON. `unknown ID` requires a client sheet check. Blank evidence is normal for manually reviewed rules. The mapper does not apply or download changes to the game.

### What the captures establish

The original [actor export](actors.csv) covered a subset of the recordings. Scanning 215 XML files directly recovered 600 distinct events for default spawns in scope, including 65 starts, 533 results and 2 explicit interrupts. This includes basic attacks. The candidate report filters those attacks out. Ten distinct non-auto enemy/action pairs matched, five of them in the fields.

| Territory | Enemy | Action | Evidence |
| --- | --- | --- | --- |
| Central Shroud | Ground Squirrel | Somersault Slash 373 | 10 results |
| Central Shroud | Forest Funguar | Cap Bump 977 | 5 results |
| Central Shroud | Little Ladybug | Bombardier 370 | 8 results |
| East Shroud | Giant Gnat | Thunderstrike 325 | 1 start |
| Coerthas Central Highlands | Feral Croc | Flatten 937 | 1 start and 1 result |

The other five pairs already had Tam-Tara ambient rules. The 3.3 decoder joins zone, spawn and delete events to the source ID. It uses packet time because SystemMsTime can be identical for consecutive casts during an export. HP is the last observed value, not necessarily the exact HP at the decision. HP and Unix time fields are specific to XML. ACT timestamps retain the network log representation. Do not mix timing samples from different formats, clients or patches. The [ACT parser](https://github.com/OverlayPlugin/cactbot/blob/main/docs/LogGuide.md) expects network lines with decimal BNpcName and BNpcBase, hexadecimal zone and action IDs. Keep captures and logs local as they may contain player identifiers.

### How to extend a profile

1. Confirm the ability, caster and variant. Compare the territory, name ID, base ID, level and layout in the CSV. Prefer repeated results and separate instant actions from interrupted casts. [Collect](https://ffxivcollect.com/spells) gives source names for some later Blue Magic spells. Its spell IDs are not NPC action IDs.
2. Add a profile with an explicit territory, name, base, level range and ordered skills. An optional layout ID takes precedence over a general match. Use an existing effect or define an action under `effects`. Run the mapper check and build with the usual CMake configure step to copy the data into the runtime directory.
3. [StateCombat](../../src/world/AI/Fsm/StateCombat.cpp) asks the [scheduler](../../src/world/AI/EnemySkills.cpp) for the first due skill within the specified range and HP limits. Timers begin on the first combat update with a target. Range allows for both hitboxes. Cast and recast values come from the installed client. Cooldown is at least the sheet recast. The actor waits for the cast time plus two seconds before choosing another special. A rejected action retries after one second. A successful start consumes a once-only rule even if interrupted. Leaving combat cancels an outstanding scheduled cast and resets timers.
4. Special spawns, director actors, quest ownership, FATEs, combat locks and encounter ownership exclude ordinary skills. Existing encounters keep their action data. Ordinary skills use highest enmity, check line of sight and turn before starting. The action pipeline snapshots ground spells at the selected target, uses the usual hit shapes and shares telegraphs with companions.
5. Check the debug log for the layout, action, target or reason a due action was rejected. Verify damage, healing, crowd control, interrupt and disengage behavior in addition to the visual cast. The C++ tests cover simultaneous independent timers, level and HP rules, one-shot reset, Terror damage and a ranged Water Sprite cast through the combat state.

### Limits and provenance

The [initial research below](#research-baseline) identifies some of the source records. Additional dungeon leads came from individual entries such as [Errant Soul](https://ffxiv.gamerescape.com/wiki/Errant_Soul), [Copperbell Coblyn](https://ffxiv.gamerescape.com/wiki/Copperbell_Coblyn), [Prison Pteroc](https://ffxiv.gamerescape.com/wiki/Prison_Pteroc), [Attack Hound](https://ffxiv.gamerescape.com/wiki/Attack_Hound), [Divan Mold](https://ffxiv.gamerescape.com/wiki/Divan_Mold), [Swamp Pugil](https://ffxiv.gamerescape.com/wiki/Swamp_Pugil) and [Temple Bat](https://ffxiv.gamerescape.com/wiki/Temple_Bat). [Wind Sprite](https://ffxiv.gamerescape.com/wiki/Wind_Sprite) and [Water Sprite](https://ffxiv.gamerescape.com/wiki/Water_Sprite) support the elemental spell choices. Some profiles reuse abilities across explicitly selected related enemies and zones. There is no automatic model-wide inheritance.

Assigned skills beyond the capture evidence, action variants, potency, first-use timing, cooldowns and status durations are gameplay estimates. In particular, Temple Bee uses a delayed Final Sting, bombs have a low-HP Self-destruct, and Huge Hornet only uses Sharp Sting. Bad Breath applies a subset of ailments. Blood Drain uses bounded recovery. Test proc frequency, damage and avoidance in the client before using the estimates as a reference.

## Research baseline

Research against Sapphire `079ee690` and the installed 3.3 sheets. [Review queue](enemy-skill-review.csv)

**Recommendation.** Keep one reviewed catalogue of enemy skills for ordinary spawns. Use combat records to establish who used which action, use public databases to find leads, and use the local client to validate the action ID, targeting and telegraph. Leave scripted fights in control of their actors. Add a shared way to execute reviewed rules before filling in large numbers of enemies.

## Why ordinary enemies mostly auto-attack

* [BNpc::init and processGambits](../../src/world/Actor/BNpc.cpp#L1534) leave the example gambits commented out. Initialization hands a null pack to the controller. The update checks a separate BNpc member. [StateCombat](../../src/world/AI/Fsm/StateCombat.cpp#L179) only calls that update inside auto-attack reach and can attempt an auto immediately afterwards. Loading a list into the controller alone would still leave ranged enemies without a working rotation.
* [Territory loading](../../src/world/Territory/Territory.cpp#L1445) reads `Behaviour.normalAI`. There is no mapping from that field to skill lists in this path. Of the field placements below, 5,060 are in groups whose AI values are entirely 0 or 30246. Those values cannot identify an individual monster's abilities.
* [Encounter rules](../../src/world/Encounter/EncounterDefinition.cpp#L155) already support cooldowns, HP conditions, target selection and rotations. Combat profiles can match name and base together. [Encounter::updateActions](../../src/world/Encounter/Encounter.cpp#L1196) selects actions by name ID within an encounter, checks every 500 ms and enforces the larger of the rule cooldown and client recast. Ambient rules can also reach unbound actors. A second scheduler could duplicate attacks or interfere with a boss.

## Measured coverage

Count one default placement per BNpc layout in [spawn data](../../data/bnpcs) with nonpop other than 1, nonzero name and base, positive level and no FATE layout label. Group by territory, BNpcName and BNpcBase. For dungeons, intersect the name IDs with `ambientActions` in the corresponding [dungeon files](../../data/encounterTimelines/dungeons). No group in this sample had a directly bound BNpc layout in the scanned timelines.

| Normal duty | Groups | Placements | Match ambient rule | No match |
| --- | ---: | ---: | ---: | ---: |
| Sastasha | 18 | 59 | 42 | 17 |
| Tam-Tara | 8 | 43 | 31 | 12 |
| Copperbell | 7 | 42 | 4 | 38 |
| Toto-Rak | 8 | 59 | 14 | 45 |
| Haukke | 8 | 54 | 0 | 54 |
| Brayflox | 11 | 51 | 0 | 51 |
| Qarn | 7 | 38 | 0 | 38 |
| **Total** | **67** | **346** | **91** | **255** |

The 17 ARR fields in the CSV contain **5,868 placements, 546 territorial groups and 455 distinct name/base pairs**. I found no general field skill catalogue on the default AI path. Special spawns, quest and FATE logic, and scripted abilities need separate checks. The counts measure static rule matches. They include objects such as 22 fleshy pods in Toto-Rak and do not measure how often live enemies cast. Some low-level enemies may be intended to use only basic attacks.

The CSV has one row per group. Filter on blank `ambient_action_ids` and populated `research_leads` for the pilot. The order of skills separated by / matches the ID lists separated by /. A pipe separates alternatives. Candidate IDs are **all** local English action-name matches, including possible helpers and unrelated variants. A blank lead means unresearched. Use `example_layout` to locate a test spawn. No candidate is enabled by this file.

## What we can recover

1. **3.3 captures** give the strongest assignment. The existing [actor export](actors.csv) covers 358 rows in 19 territories, including none of the 17 fields. The [starter audit](../../tests/xiv_offline/auditStarterDungeons.py) passed for 112 distinct layouts across five duties. It checks recorded results against existing rules, auto-attacks and scheduled casts. For example, Chopper layout 4035011 only shows five uses of 870, yet [his timeline](../../data/encounterTimelines/dungeons/sastasha/Chopper.json) and [BossMod](https://github.com/awgil/ffxiv_bossmod/blob/f078ceb299fa9513e9fea13dd7e705fbdd81cbe6/BossMod.Modules/RealmReborn/Dungeon/D01Sastasha/D011Chopper.cs) both include Charged Whisker 351. A short pull cannot establish that an ability is absent.
2. **More combat logs** can fill the field gap. The [ACT log format](https://github.com/OverlayPlugin/cactbot/blob/main/docs/LogGuide.md) provides actor identity on 03, cast starts on 20 and results on 21/22. Join by territory and actor lifetime. Respect decimal and hexadecimal field formats. Keep patch, source type and evidence counts. With permission, use historical logs first and later logs as leads.
3. **[FFXIV Collect](https://ffxivcollect.com/spells)** has a convenient [JSON endpoint](https://ffxivcollect.com/api/spells). The sample returned 168 sources for 124 spells. I selected 24 records naming a sampled area or normal duty, excluded hard modes, removed coordinates and matched exact area and case-insensitive enemy names. Thirteen matched a default group covering 116 placements. Three also matched a unique local action name, covering 33 placements. Blue Magic sources are from later versions. The spell record ID belongs to Collect. Use the source text and look up the enemy action locally.
4. **Gamer Escape** has enemy action tables for fields and dungeon packs. Review each location, variant and level manually. Pages can pool normal and hard modes. The tests below use selected pages and a Qarn guide. Check site permissions before bulk ingestion. **[Garland Tools](https://www.cyanclay.org/info/garland-tools-api-doc-en/)** documents useful mob location and level fields. Its documented partial mob record lacks a rotation. **[XIVAPI](https://v2.xivapi.com/docs/guides/sheets/)** supports version and schema pinning and is useful for row lookups. Keep local 3.3 sheets authoritative for this client.
5. **BossMod** is useful for numeric boss and helper IDs. The [Manor Claviger module](https://github.com/awgil/ffxiv_bossmod/blob/f078ceb299fa9513e9fea13dd7e705fbdd81cbe6/BossMod.Modules/RealmReborn/Dungeon/D06Haukke/D061ManorClaviger.cs) has OID 0x110 matching base 272. [Sapphire](../../data/encounterTimelines/dungeons/haukke/Claviger.json) already uses Sweet Steel 489 and Dark Mist 705. Void Fire II 855 exists locally as a ground spell but needs period evidence before adding it. The [Lady Amandine module](https://github.com/awgil/ffxiv_bossmod/blob/f078ceb299fa9513e9fea13dd7e705fbdd81cbe6/BossMod.Modules/RealmReborn/Dungeon/D06Haukke/D063LadyAmandine.cs) uses 0x38A8 versus local base 255. Its 2864x actions are absent locally. Reject that automatic match.

## Pilot and review priorities

Combining the sources produced **24 enemy/skill leads across 20 groups and 258 placements**. These are candidates, including the high-risk cases below. A unique name match still leaves frequency, level requirements, mechanics and patch applicability open.

| Enemy and evidence | Territory, name/base | Placements | What to check in 3.3 |
| --- | --- | ---: | --- |
| [Wild Boar](https://ffxiv.gamerescape.com/wiki/Wild_Boar) and [Collect](https://ffxivcollect.com/spells) | 152, 16/15 | 12 | Reckless Charge 334 is a 2.5 s box in the client despite the wiki cone description. Bristle 335 targets self. Bellowing Grunt 336 is a 3 s point-blank cast. Verify buff, stun and level gates. |
| [Apkallu and Qiqirn Shellsweeper](https://ffxivcollect.com/spells) | 137, 341/314 and 141, 266/771 | 19 + 2 | Flying Sardine 573 is instant with 25y range. Faze 495 is a 3 s cone. Test ranged engagement and facing. |
| [Painted Colibri](https://ffxiv.gamerescape.com/wiki/Painted_Colibri) | 158, 1289/1043 | 9 | Loop 923 is instant melee. Slowcall 924 is a 2.5 s cone. Establish which are used in normal Brayflox and verify Slow. |
| [Manor Maidservant](https://ffxiv.gamerescape.com/wiki/Manor_Maidservant) and [normal duty guide](https://www.thonky.com/final-fantasy-xiv/duties/haukke-manor) | 166, 633/276 | 9 | Dark Mist has five local rows. 705 is a plausible 4 s, 8y circle. Check cast time, Terror, interrupts and first-use timing. |
| [Manor Servitor](https://ffxiv.gamerescape.com/wiki/Manor_Servitor) | 166, 434/1366 | 12 | Hell Slash has four IDs. The captures show 341 on Tam-Tara skeleton soldiers. Confirm its use here independently. |
| [Temple Bee](https://ffxiv.consolegameswiki.com/wiki/The_Sunken_Temple_of_Qarn) | 163, 1575/1763 | 5 | Final Sting has three IDs. [Dung Wespe](../../data/encounterTimelines/dungeons/theSunkenTempleofQarn/Teratotaur.json) uses 919 on name 1568. Verify the bee's trigger, interrupt behavior, damage and suicide separately. |
| [Huge Hornet](https://ffxiv.gamerescape.com/wiki/Huge_Hornet), [Bomb](https://ffxiv.gamerescape.com/wiki/Bomb_%28Enemy%29), [Morbol](https://ffxiv.gamerescape.com/wiki/Morbol) | See CSV | 92 + 7 + 16 | Hold lethal and status-heavy actions for evidence. In particular, a generic listing of Final Sting is insufficient to enable it on level 1-4 hornets. Self-destruct has 34 local name matches. |

## Suggested implementation order

1. **Build an offline evidence table.** Extend the [packet audit](packets.csv) to link server InitZone 0x019A, spawn/despawn, RequestCast 0x0196 and ActionResult1/ActionResult 0x0146/0x0147. Deduplicate overlapping files, repeated targets of one AoE and multi-hit results. Preserve instant results without cast starts, interrupted starts, autos, helper actions and status ticks as separate event types. Attach source, patch, sample time, territory, layout, name, base, level, target, HP, cast and outcome. Treat [timing samples](npc-timing.csv) as observations. Infer first use and repeat delays from several uninterrupted pulls with range and HP context.
2. **Resolve a single owner on spawn.** Existing encounters, FATEs, quest battles, companions, helpers and scripted objects retain control. Otherwise look up an explicit layout override, then territory + name + base + level band, then an explicitly approved shared profile. Default to existing behavior. Never infer from model alone. Haukke's Maidservant, Claviger, Lady Amandine and Handmaiden all use model 18. Even name 430 covers attic bats with bases 268 and 1362.
3. **Share the ordinary rule evaluator.** Reuse the encounter criteria with per-spawn state and reset on disengage, death and respawn. Check skill reach before melee closure. Respect enmity, facing, target validity, control effects, line of sight and movement. Allow one decision per actor per tick, including instant skills. Route ground actions through [placed action handling](../../src/world/Manager/ActionMgr.cpp#L33). Keep damage, knockback, status effects, interrupts, telegraphs and vparty responses independently testable. A matching animation alone does not establish correct combat behavior.
4. **Start small.** Record long pulls on Wild Boar, Apkallu and Qiqirn, then compare normal Haukke and Brayflox packs. Retain the five starter-duty checks. Test two nearby players, pulls behind a door, vparty tanks, interrupted casts, wipes and re-engagement. Track verified assignments, unknown IDs, successful casts and reasons for skipped casts. Promote high-impact actions only after confirming the correct actor, conditions and effects.
