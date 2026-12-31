# ARR hard trial basic attacks

These trials use the existing scripted fights. Each active enemy receives its swing from its encounter's `combatProfiles` entry. Some layouts share BNpcBase, name and rank across difficulties, and the same Mogglesguard members change rank between phases. Keeping potency with the encounter avoids changing their counterparts elsewhere.

| Trial | Territory | Minimum item level | Boss action | Potency | Nominal damage before defense |
|---|---:|---:|---:|---:|---:|
| The Bowl of Embers | 292 | 49 | 870 | 244 | 349 |
| The Howling Eye | 294 | 52 | 870 | 260 | 372 |
| The Navel | 293 | 57 | 872 | 288 | 412 |
| Thornmarch | 207 | 54 | 872 | 272 | 389 |
| The Whorleater | 281 | 60 | 1853 | 305 | 437 |
| The Striking Tree | 374 | 65 | 2446 | 333 | 477 |
| Akh Afah Amphitheatre | 377 | 80 | 2458 | 417 | 597 |

## Evidence and limits

The archive has report-level ability lists for these trials. It has no trial hit amounts in the event extracts used for the dungeon calibration. The numbers above are **estimates**. The principal evidence for specific magic swings is the corresponding 3.3 Action row and consistent appearance in reports containing that territory. This includes 1853 in 12 of 12 reports containing Leviathan, 2446 in 11 of 11 containing Ramuh, and 2458 in 15 of 15 containing Shiva. Report-level lists mix fights. They cannot establish exact timing or attribute every common attack to a particular actor. Shiva starts with 2458 and uses 2459 and 2463 during weapon changes. The [mechanics implementation](HardTrialMechanics.md) estimates stance timings and keeps a single swing clock. The other physical attack choices are estimates based on weapon or attack type. The three-second interval follows existing dungeon profiles.

- Example reports for [Leviathan](https://www.fflogs.com/reports/wQR8y24DmhndbGxZ#fight=38), [Ramuh](https://www.fflogs.com/reports/z1yWcbdr4Bnp3VtP#fight=50) and [Shiva](https://www.fflogs.com/reports/2B68tXT1zY3VnF7Q#fight=116).
- Minimum item levels from the [ARR trial list](https://ffxiv.consolegameswiki.com/wiki/Trials) and [level 50 dungeon list](https://ffxiv.consolegameswiki.com/wiki/Dungeons).
- The starting values use [the existing dungeon calibration](DungeonDamage.md). For optional level 50 dungeons at minimum item levels 45, 48, 55, 70 and 80, take the median pairwise slope across different item levels, then the median intercept. Exclude missing roles and the old eight-player MSQ duties. For minimum item level L, boss potency is round(5.6 L - 30.8), and ordinary add potency is 3 L + 44. This fit gives an initial estimate of progression.
- Use ordinary add strength for Garuda's sisters, Leviathan's tail and the Sahagin. Use 75% for the two melee guards, Grey Arbiters and ice soldiers, and 50% for plumes and the rest of the guard. These are tuning choices for concurrent attackers. Keep existing phase mechanics, HP, attack-disabled flags and named skill potencies.

## Validation

Run the Release runner in the isolated lab with `XIV_ARR_HARD_TRIAL_TEST_ONLY=1` for full party combat, `XIV_SERVER_PATH_TEST_ONLY=1` for encounter routes, waves, resets, rewards and exits, and `XIV_ACTION_TEST_ONLY=1` for action precedence and ordinary dungeon regressions. Use one selector per run.

The party check runs three seeds per duty with a level 50 full party. It covers both Thornmarch encounters and counts a tank holding a live guard during the linked fight. On The Whorleater the player fights near Leviathan's head. A damage dealer must cross the deck to the elemental converter, even when the owner is more than 30 yalms away. The runner must still get within three yalms and have line of sight to interact.
