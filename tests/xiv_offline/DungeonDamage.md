# ARR dungeon basic attacks

The two tables in `src/world/Action/DungeonDamageData.h` set potency for an enemy's configured basic attack. `Action::init` resolves the per-cast copy after existing action adjustments. The usual combat pipeline still handles critical hits, variance, buffs, defense, shields, blocks and parries. The lookup never changes a shared action entry.

## Calibration

The calibration sample comprises 34,903 positive basic hits from 131 FF Logs reports recorded in 2017-21 before the 6.0 stat changes. Only the original dungeon layouts are used. The four 2016 reports are reserved for comparison. Missing target stats, mitigation and unsynced runs limit the absolute estimates.

1. Match the original territory, BNpcBase, BNpcName and level. Reject ambiguous identities. Use applied damage, discard duplicate uploads and take a median for each report, monster and basic action. Exclude known maximum HP outside 1,000-5,000 at 38, 1,200-8,000 at 44 and 2,000-12,000 at 50. Most reports omit this field.
2. Within each territory and level, separate rank 3 packs and identified bosses. Take the median across actors within each report, then the median across reports. Require at least three reports per role. Convert to nominal potency using the level curve, rounding `110 * median / (2.25 * THREAT[level])`. This uses landed hits as a conservative starting point. No assumed armor correction is applied. Zero in a duty column leaves the role unchanged.
3. For each monster divide its report-balanced median by the nominal damage of that role. Where available, average this ratio with the median of within-report ratios to the same role's center. For that second estimate require at least three hits per monster/action and three distinct monsters of the same role in the report. Use the smaller of the two report counts when combining.
4. Shrink the ratio toward 1 using `1 + clamp((reports - 2) / 6, 0, 1) * (ratio - 1)`. The weight reaches full strength at eight reports. Store it rounded to thousandths. Resolve final potency once as the duty value times the weight, rounded to the nearest integer.

The table covers 17 territories and 192 actor identities. Stone Vigil (Hard) had only two qualifying boss reports. Wanderer's Palace and Snowcloak have no calibrated rank 3 fallback. No multiplier is inferred for an unknown boss, ordinary overworld monster, trial, quest battle, companion or FATE. The generic attack 7 can use a known actor's weight. Only standard swings 7 and 870-873 get the rank 3 fallback. Diabolos 1882 and demonswake 878 have empty base actions, so their exact matches also supply initial potency. A populated skill definition or a nonstandard potency keeps precedence.

## Checks

Run the Sapphire action suite with `XIV_ACTION_TEST_ONLY=1` in an isolated test session. It initializes both recorded and generic swings for each row, validates identity ordering, checks damage ranges for two enemies with the same action and exercises boundaries. Exercise real party combat with the Castrum, Praetorium, Sastasha Hard and Qarn Hard suites.

- Cutter's Cry, level 38, action 870. The [myrmidon sentry](https://www.fflogs.com/reports/Fbk86CpQJnVf4Tdh#fight=16) has potency 81 and the [quicksand basilisk](https://www.fflogs.com/reports/Fbk86CpQJnVf4Tdh#fight=17) has 235. The modeled ratio is 2.90 against 2.82 in 2016 and 2.88 in twelve later paired reports.
- Lost City of Amdapor, level 50, action 872. [Demonstool](https://www.fflogs.com/reports/dfv4ZKXGqHnBr63Q#fight=12) has potency 284 and [hecteyes](https://www.fflogs.com/reports/dfv4ZKXGqHnBr63Q#fight=14) has 152. The modeled ratio is 1.87 against 1.82 in 2016 and 1.87 in nine later paired reports.

Before changing absolute values, compare normal hits on the same target at the same effective level and defense. Do not infer named skill potencies from these basic swings.
