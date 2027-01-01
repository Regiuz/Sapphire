# Trial and raid damage through patch 3.3

Run `python -B tests/xiv_offline/auditTrialRaidDamage.py` from Sapphire. For route progression use `XIV_RAID_ROUTE_TEST_ONLY=1` in the isolated server tests. Add `XIV_RAID_PROFILED_ONLY=1` to select the first 19. Other selectors are `XIV_ACTION_TEST_ONLY`, `XIV_ARR_HARD_TRIAL_TEST_ONLY`, `XIV_ARR_LATE_TEST_ONLY` and `XIV_HW_MSQ_TEST_ONLY`. Run each separately.

## Scope

The 75 battle territories have 23 existing timelines and 52 Dungeon routes. For the latter, read the instance script, then `data/encounterTimelines/dungeons/raid<content ID>/route.json` and the encounter files it names. The audit maps content IDs to territories and layout folders. The first 19 routes reuse named layouts. The remaining 33 use 345 authored layout IDs in the RaidCombat groups, including five territories where the original unnamed entries remain intact. Those IDs identify server spawns. They are not client placement IDs.

The 52 routes have 135 encounters, 501 actors, 145 reinforcement waves and 582 action rules. Thirty-three phases require the party to resolve adds or devices before continuing. Checkpoints refer to the arrival position for the following encounter. Earlier floor transitions remain usable through the named passage objects. Large gaps between arenas use party transfers. Some maps contain several start circles, so the script selects the entrance in the duty area.

## Evidence and limits

The reference CSV preserves the pre-binding audit. Its `unbound` column records the original state. Only 32 of those 33 territories have reliable damage samples. Reports labelled Blaster in the normal Cuff sample included Onslaughter or Brute Justice. Normal Cuff uses 3.3 actions with estimated damage. Second Coil Savage turns 1, 3 and 4 also lack reliable damage series. Their swings use estimates from the corresponding normal turns.

Of 449 action rules in the second group, 410 match a patch 3.3 reference by territory, NPC name ID and action ID. Twenty match later evidence and 19 use estimates. Multiple phases can use the same reference. The audit does not treat every recorded hit as an independent cast. Model and action IDs were checked against the local 3.3 sheets. Historical reports supplied some base IDs. Other assignments use local model families and encounter order, with [BossMod](https://github.com/awgil/ffxiv_bossmod) as a secondary check for selected actor IDs and arena centers. Some assignments, especially Alexander variants, remain inferred.

Enemy HP, cast cadence, target choices and several phase thresholds are estimates. The server route test drives objectives, damage thresholds and deaths directly. It does not certify full alliance combat, pathfinding or visual fidelity. Duty loot is outside its scope.

## Multi-stage encounters

The following mechanics use the 3.3 client sheets and floor data. The linked guides describe the sequence. Positions, timeouts, HP thresholds and server transfers are approximations. The guides do not establish exact 2016 timings.

- [Bismarck Extreme](https://ffxiv.consolegameswiki.com/wiki/The_Limitless_Blue_%28Extreme%29) uses the Dragonkiller pair before boarding for the carapace and corona. A lone shot expires after 15 seconds at these route gates. Two further timed waves require clearing the boarders and firing both weapons again. Transfers represent boarding and returning to the island.
- [World of Darkness](https://ffxiv.consolegameswiki.com/wiki/The_World_of_Darkness) assigns the Atomos platforms by party and synchronizes the three health pools. At Cerberus the middle group goes inside after the gastric juice phase. Smaller groups send a subset and keep the tank outside when possible. Destroying four stomach walls returns the group for two pairs of fetters. Entry is automatic. Manual shrinking and swallowing, and Atomos knockbacks and recovery pads, remain incomplete.
- [Ozma](https://ffxiv.consolegameswiki.com/wiki/The_Weeping_City_of_Mhach) separates the alliance onto three lower platforms. Each occupied pad enables damage to the neighboring Echo. A short party can visit all three without simultaneous pad occupancy. The Echo and Ozmashade checks share a 90-second deadline. Returning to the upper platforms is automatic. The Echo models, add composition and positions are provisional. The full shape rotation, Trace and Ripple waves and manual portal remain open.
- [Quickthinx](https://ffxiv.consolegameswiki.com/wiki/Alexander_-_The_Arm_of_the_Son_%28Savage%29) uses corner cells, breakable locks and moving True Hearts. A surviving heart heals 1.5% and grants High Wire for 30 seconds with four stacks on Savage. The normal stack count, damage multiplier and travel time are estimates. The [3.4 patch notes](https://fr.finalfantasyxiv.com/lodestone/topics/detail/159309cb1ef0706cf37a9a91e3e18865b70097a6) document the removal of the earlier Savage jail silence. The 3.3 route retains it. Role-specific jail puzzles, Prey transfers, bomb patterns and other Savage failure conditions remain incomplete.

For the party tests, a pull can show four defeated Ifrit nails and two surviving helpers. The two untargetable Cyclone doubles are movement checks. The third pull requires both doubles to cross and retire. Compare all 21 seed results and the movement assertions across multiple processes. Exact HP and durations can still vary.

## How to read the data

The lookup requires the exact territory, base, name, level, rank, action and original potency. Authored attacks with a different value retain that value. A zero input only supplies a named missing direct hit in action initialization when the action has no usable definition, explicit skill or fallback. Repeated keys for Shiva represent different Dreams of Ice stacks. They do not represent independent observations.

FF Logs supplied positive enemy damage events from 92 distinct reports after duplicate removal. Of these, 69 have dates within [patch 3.3](https://na.finalfantasyxiv.com/lodestone/topics/detail/197e9c8b2f04efdecffe26bebe43b40551d1e3e8). Exclude ticks and critical hits. Older logs use report-local actor IDs. Match those by territory and enemy name, with specific redirects for field emitters and alternate hit IDs. Prefer June 7 through September 26, 2016 UTC, then other Heavensward reports, then available pre-Endwalker reports. Require at least two hits for a measured skill. In the reference CSV, the median combines fight medians and the link identifies an example fight. Reference hits may include failure mechanics, shared hits or scripted damage. Do not copy them directly into potency.

For the runtime table, take the median of report medians and estimate potency from the level threat table with a nominal 15% reduction. Actual damage varies with target stats, mitigation, distance, statuses and random rolls. The build uses 388 entries from patch 3.3, 25 with other Heavensward evidence, 89 using later data and 81 estimates. The latter use existing combat profiles or comparable swings and the original relative skill strength. Mapped entries use a separate damage ID or emitter. Falloff entries compensate for distance scaling. Stance entries scale with the scripted buff. FF Logs records damage taken. The original server formulas remain unknown.

| Example | Historical damage | Before | Calibrated |
| --- | ---: | ---: | ---: |
| [Ifrit Hard, Hellfire](https://www.fflogs.com/reports/8wGFx7nbvLkzyB9f#fight=11) | 3895 | 316 | 3893 |
| [Titan Hard, Tumult per hit](https://www.fflogs.com/reports/fhxY6G2nzMwLRCcg#fight=22) | 577 | 145 | 576 |
| [Shiva Hard, Icebrand](https://www.fflogs.com/reports/MmWhLwDNtv9aZr3K#fight=2) | 1810.5 | 237 | 1810 |
| [Ramuh Hard, Shock Strike](https://www.fflogs.com/reports/4gtKXJZTcNhwa7yF#fight=14) | 2421.5 | 212 | 2421 |
| [Twintania, Plummet](https://www.fflogs.com/reports/37dMZBy1GPWcX84t#fight=127) | 2370 | 0 | 2368 |
| [Melusine Savage, Tail Slap](https://www.fflogs.com/reports/GfzXH7YMhbBvJqrx#fight=44) | 2108.5 | 0 | 2107 |

These are model comparisons at fixed defense. The links illustrate individual pulls from the sample. In [Leviathan Hard](https://www.fflogs.com/reports/4gtKXJZTcNhwa7yF#fight=206) the last Tidal Wave in each sampled 2016 pull has the lower damage associated with activating the converter. That group calibrates the protected cast. Instant kills, explicitly scripted overrides and failed mechanics need separate validation.
