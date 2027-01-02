# Heavensward 3.3 level and equipment sync

## Rules and examples

The 3.3 client supplies separate character and gear maxima in `InstanceContent.LevelMax` and `InstanceContent.ItemLevelMax`. The latter can matter even for a player who stays level 60. `ContentFinderCondition.ItemLevel` is the minimum for admission. It sets an equipment ceiling only when the party selects Minimum IL.

| Duty | Character maximum | Usual explicit item cap | Minimum IL setting |
|---|---:|---:|---:|
| Sastasha | 18 | None | Character sync only |
| The Wanderer's Palace | 50 | 110 | 45 |
| Thornmarch (Hard) | 50 | None | 54 |
| Binding Coil, Turn 1 | 50 | None | 70 |
| The Great Gubal Library | 60 | 150 | No additional reduction |
| The Aetherochemical Research Facility | 60 | 180 | 142 |
| Neverreap and The Fractal Continuum | 60 | 210 | 145 |

- The [patch 3.0 notes](https://na.finalfantasyxiv.com/lodestone/topics/detail/8fe819184fa9f441fe018c134584e3bd75a7a4d1) specify HQ-equivalent ceilings for character sync. They exempt undersized ARR dungeons, trials and Coil from sync. Minimum IL takes precedence over that exemption.
- The [patch 2.5 notes](https://na.finalfantasyxiv.com/lodestone/topics/detail/82d5a12408d9be6e97336eccb8d0d8aba91d373e) restored materia on lower-level pieces in PvE. A piece at the cap retains melds here because its item level is unchanged. Synced PvP suppresses all melds.
- The [patch 3.2 notes](https://na.finalfantasyxiv.com/lodestone/topics/detail/2a6c761ba95ff9d2f7566366aa3faf64b145ed4b) confirm the i180 and i210 restrictions. The local sheets supply all explicit limits.

## Equipment calculation

`Inventory/GearSync.h` reads the equipped item's actual values and applies its HQ bonus fields before limiting each stat separately. The base budget is `ItemLevel.BaseParam[param - 1]`. Multiply by the slot percentage at `BaseParam.ItemParamRate[slot - 1]` and role percentage at `BaseParam.RoleRate[role]`, then round to the nearest integer. The slot is the item's slot category, including two-handed and multi-slot equipment. Low secondary stats stay low. A reduced piece cannot contribute melds. Gear identity, item level, delay, quality and sockets stay unchanged.

For example, the i150 HQ sword 10591 contributes 60 physical damage normally, 51 at i110 and 13 at i18. On i240 body 14409 at i210, Determination falls from 107 to 90 and Skill Speed stays 78. Older armor uses separate defense curves. The tier values in the helper come from the physical and magic defenses of HQ and dungeon or raid pieces in the 3.3 Item sheet, grouped by slot and role. At i110 a caster body has 67 physical defense and 115 magic defense, while a tank body has 162 of each. The 16 sampled tiers from i50 to i142 reproduce all 2,756 observed non-tank defense values with 70%, 55% or 40% weights on standard armor slots at those tiers. Intermediate Minimum IL values use interpolation.

## Evidence limits

The client defines item budgets but does not publish the server's full character-level conversion in ParamGrow. For actual downsyncs below 50 the implementation assumes the character level as the item ceiling. At 50 the highest native tiers are i130 for armor and accessories and i135 for weapons and shields. Keep these until the leveling curve overtakes them, with i133 at 54, i136 at 55, then three item levels per level through 59. An explicit lower cap wins. FATE and quest-battle sync use the same path. These implicit ceilings, rounding, unusual shield distributions and defense for unobserved gear combinations are estimates. The item view uses available stored bonuses. It does not generate missing random rolls or implement a new materia melding system.

## Isolated checks

Run the Release runner with one environment selector per fresh process and an isolated test database.

- `XIV_INVENTORY_TEST_ONLY=1` checks six duty definitions and the four combinations of undersized and Minimum IL. Real items exercise HQ, weapon damage, defense, shields, secondary stats, melds across two equal-cap territories, broken gear and restoration.
- `XIV_LEVEL_SYNC_TEST_ONLY=1` runs party, action and Duty Finder transfer tests. Companion checks use the same actor and weapon across an equipment-only change, character sync and restoration.
- `XIV_FATE_TEST_ONLY=1` checks open-world participation and cleanup. `XIV_ACTION_TEST_ONLY=1` runs the focused combat suite.
