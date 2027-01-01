# ARR and Heavensward dungeon damage

## Effective damage profiles

The original basic swing calibration below remains the fallback. For exact matches in `src/world/Action/DungeonBossDamageData.h`, the newer profile replaces that estimate. Player defense, statuses, critical hits, blocks and shields still apply once. No global NPC multiplier is applied.

The roster covers 35 implemented dungeon routes and 115 lockouts. It includes multiple actors in group fights, both Ultima Weapon phases, and rank-zero bosses such as Yeti. Some bosses already use special handling. Tam-Tara's original overrides, Dzemael's Crystal Veil check, fixed and split damage, zero-potency announcements and disabled swings are preserved. Trials, guildhests, FATEs, player abilities and pets do not use these dungeon profiles.

* The 170 swing rows include 105 boss or phase actors and 65 ordinary enemies. An actor must match territory, base, name, actual level, rank and configured swing (or generic 7). Explicit combat profile potency and nonstandard swings take precedence. Ash's otherwise empty 1700 uses its explicit Haukke Hard profile.
* Each of the 361 named attack rows matches the same territory, base, name and level plus the exact action and incoming direct potency. The expected value protects stronger or weaker versions such as Cuca Fera's enrage. Resolution is local to the hit, before falloff and status modifiers. It cannot grant damage to a non-damaging action or modify a periodic effect. The three grades of Blood Rain retain separate keys. The three Goblin Rush strikes roll and mitigate independently.
* Nightmare gets a direct 660-potency effect from its timeline and retains sleep and interruption behavior. The Gourmand's Spit hits a surviving prisoner on destruction of the maw. Sastasha Hard's explicit effects, Madison's rising shot sequence and Fenrir's conditional bite are handled at their scripted sources.

## Evidence and uncertainty

The profile comments identify the source of each estimate. The four 2016 FF Logs reports cover seven ARR dungeons and bracket patch 3.3. None comes from 3.3 itself. We also used original-layout reports from 2017 through 2021, before the 6.0 stat change. The 2016 observations enter this fit, so comparisons against them are calibration checks. The archived reports are incomplete and do not establish original internal potencies.

* `3.x` marks historical 2016 observations. For instance, [Stormwind](https://www.fflogs.com/reports/dfv4ZKXGqHnBr63Q#fight=21) hit for a median 1,237 against a median swing of 313.5. [Diabolos](https://www.fflogs.com/reports/dfv4ZKXGqHnBr63Q#fight=24) dealt damage with Nightmare. [Goblin Rush](https://www.fflogs.com/reports/CAXaD7wkWfjbM2JB#fight=36) occurred as three hits per cast, corroborated by [another group](https://www.fflogs.com/reports/wQR8y24DmhndbGxZ#fight=52).
* `4-5` marks later evidence. `3.x+4-5` blends the two. For swings, the 2016 weight is the smaller of 75% and 2016 hits divided by 20. For named actions the blend uses hits divided by 6 with the same cap. Each era uses medians of report medians. Skill-to-swing ratios are paired by source and fight, also by recipient when available. Very sparse later-only skills with at most two hits are averaged with their authored ratio. One cast can produce several hits. Gear, crits, mitigation and individual target HP often cannot be reconstructed.
* For measured baseline swings, use a reference DEF or MDEF equal to the level divisor (15% mitigation). Divide the landed median by 0.85 and convert to potency with 110 / (2.25 * THREAT). This is an explicit modeling assumption. It never changes actual defense. Multiply the rounded nominal swing potency by the estimated skill-to-swing ratio for each measured ability. Special scripted effects and exceptional actions are handled separately.
* `estimate` marks extrapolation. This includes the five active HW expansion routes, for which the archive had no usable 2016 damage series. Use nearby duties as a starting point for the swing and preserve the original ability to 110-potency swing relationship, limiting the reference swing to 330 for unmeasured skills. Replace estimates with measurements when available. An individual action can still have multiple impacts, cast windows and avoidable mechanics.

## Player side

The 3.3 ParamGrow field labeled `RepairExp` by the legacy reader contains the HP coefficient in hundredths. The [historical sheet](https://github.com/xivapi/ffxiv-datamining/blob/ec986d2640c929a0253ef8d1b57036faf9b45e70/csv/ParamGrow.csv) labels this column HpModifier. Local rows give 1,052 at 38, 1,429 at 49, 1,525 at 50, 1,945 at 58 and 2,050 at 60. The [level 60 measurement](https://forum.square-enix.com/ffxiv/threads/274131-Strength-Tanks?mode=threaded&p=3526782) also gives 20.5 HP per VIT. Use the player's effective level, floor the job and bonus Vitality terms separately, then apply HP modifiers. This corrects player HP across the game, including synced companions. Enemy HP and MP formulas are unchanged. Automatic companion gear selection uses the combat role and job to choose the relevant attribute. In particular healers benefit from Mind and tanks from Vitality.

## Calibration results

Of 361 named attack profiles, 31 use 2016 observations, 121 rely exclusively on later pre-6.0 observations and 209 are extrapolated. At a fixed 500 relevant defense, the median ratio of modeled to observed landed damage rose from 0.200 to 0.935 across 32 report, boss and ability combinations, and from 0.701 to 0.908 across 13 basic swing combinations. Each combination counts once. These numbers measure the fit to the calibration sample. They do not measure party damage per second or establish the original targets' defense.

31 of 32 named comparisons and 12 of 13 swing comparisons moved closer. Pyracmon's 100-tonze Swing overshoots its lone 2016 hit (2,096 modeled vs 1,141 recorded). The commander's basic attack moved closer to the group with 605.5 median damage and farther from the group with 428. Additional reports with target gear and mitigation would help resolve these differences.

## Checks

From the Sapphire root run `python -B tests/xiv_offline/auditDungeonDamage.py`. It validates roster coverage, layouts, profile ordering and action inputs. The isolated `XIV_ACTION_TEST_ONLY` suite checks real initialization, override isolation, all table entries, conditional variants, profile precedence and synced Vitality samples.

## Original basic attack calibration

The two tables in `src/world/Action/DungeonDamageData.h` set potency for an enemy's configured basic attack. `Action::init` resolves the per-cast copy after existing action adjustments. The usual combat pipeline still handles critical hits, variance, buffs, defense, shields, blocks and parries. The lookup never changes a shared action entry.

### Baseline calculation

The calibration sample comprises 34,903 positive basic hits from 131 FF Logs reports recorded in 2017-21 before the 6.0 stat changes. Only the original dungeon layouts are used. The original baseline held out the four 2016 reports. Missing target stats, mitigation and unsynced runs limit the absolute estimates.

1. Match the original territory, BNpcBase, BNpcName and level. Reject ambiguous identities. Use applied damage, discard duplicate uploads and take a median for each report, monster and basic action. Exclude known maximum HP outside 1,000-5,000 at 38, 1,200-8,000 at 44 and 2,000-12,000 at 50. Most reports omit this field.
2. Within each territory and level, separate rank 3 packs and identified bosses. Take the median across actors within each report, then the median across reports. Require at least three reports per role. Convert to nominal potency using the level curve, rounding `110 * median / (2.25 * THREAT[level])`. This uses landed hits as a conservative starting point. No assumed armor correction is applied. Zero in a duty column leaves the role unchanged.
3. For each monster divide its report-balanced median by the nominal damage of that role. Where available, average this ratio with the median of within-report ratios to the same role's center. For that second estimate require at least three hits per monster/action and three distinct monsters of the same role in the report. Use the smaller of the two report counts when combining.
4. Shrink the ratio toward 1 using `1 + clamp((reports - 2) / 6, 0, 1) * (ratio - 1)`. The weight reaches full strength at eight reports. Store it rounded to thousandths. Resolve final potency once as the duty value times the weight, rounded to the nearest integer.

This original table covers 17 territories and 192 actor identities. Stone Vigil (Hard) had only two qualifying boss reports. Wanderer's Palace and Snowcloak have no calibrated rank 3 fallback. No multiplier is inferred for an unknown boss, ordinary overworld monster, trial, quest battle, companion or FATE. The generic attack 7 can use a known actor's weight. Only standard swings 7 and 870-873 get the rank 3 fallback. Diabolos 1882 and demonswake 878 have empty base actions, so their exact matches also supply initial potency. A populated skill definition or a nonstandard potency keeps precedence.

## Checks

Run the Sapphire action suite with `XIV_ACTION_TEST_ONLY=1` in an isolated test session. It initializes both recorded and generic swings for each row, validates identity ordering, checks damage ranges for two enemies with the same action and exercises boundaries. Exercise real party combat with the Castrum, Praetorium, Sastasha Hard and Qarn Hard suites.

- Cutter's Cry, level 38, action 870. The [myrmidon sentry](https://www.fflogs.com/reports/Fbk86CpQJnVf4Tdh#fight=16) has original baseline potency 81 and the [quicksand basilisk](https://www.fflogs.com/reports/Fbk86CpQJnVf4Tdh#fight=17) has 235. The modeled ratio is 2.90 against 2.82 in 2016 and 2.88 in twelve later paired reports.
- Lost City of Amdapor, level 50, action 872. [Demonstool](https://www.fflogs.com/reports/dfv4ZKXGqHnBr63Q#fight=12) has original baseline potency 284 and [hecteyes](https://www.fflogs.com/reports/dfv4ZKXGqHnBr63Q#fight=14) has 152. The modeled ratio is 1.87 against 1.82 in 2016 and 1.87 in nine later paired reports.

Before changing absolute values, compare normal hits on the same target at the same effective level and defense. Do not infer named skill potencies from these basic swings.
