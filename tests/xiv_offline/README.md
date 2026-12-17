# XIV Offline integration tests

Run `test.cmd` in the XIV Offline checkout with the game and launcher closed. The script builds the optional `xiv_offline_tests` target, prepares the local database and supplies the same client data and scripts used by the world server. Navigation checks require the New Gridania and Central Shroud meshes (`f1t1` and `f1f1`). The runner writes its output to `local/xiv_offline_tests.out` in the launcher checkout.

The executable links the production `world` library. Its [main function](main.cpp) starts the world, calls the suites and shuts it down. It exits with 0 for success, 1 for startup failure or 2 for a failed check.

| File | Coverage |
| --- | --- |
| [ActionTests.cpp](ActionTests.cpp) | Hit requirements, exclusive forms, status consumption and revival targets |
| [ConditionTests.cpp](ConditionTests.cpp) | Player conditions and packets |
| [EncounterTests.cpp](EncounterTests.cpp) | Version 31 definitions, six dungeon routes, Basic Training, Ifrit, Titan, target priorities and subactors |
| [FateSmokeTest.cpp](FateSmokeTest.cpp) | Central Shroud timelines, participation and rewards, plus boss activation, range, defeat and cleanup in the other three Shroud areas |
| [QuestTests.cpp](QuestTests.cpp) | Gridania to Titan script dependencies via each Grand Company, gate retries, field quests, leves and solo duties |
| [InventoryTests.cpp](InventoryTests.cpp) | Crystal stacks, Armoury Chest placement, reward capacity, gathering, synthesis, gear repairs and materia persistence |
| [NavigationTests.cpp](NavigationTests.cpp) | Terrain, crowd movement and avoidance |
| [PartyTests.cpp](PartyTests.cpp) | Party lifecycle, gear, combat, speed tiers, recasts, periodic damage and healing, movement and progression |
| [DutyFinderTests.cpp](DutyFinderTests.cpp) | Eight duty unlocks and clears, return locations, registration, companion selection, level sync, wipes and cleanup |

Add scenarios to the relevant suite. For a new suite, list its source in [CMakeLists.txt](CMakeLists.txt), declare its entry point in [TestSuites.h](TestSuites.h) and call it from `runTests()`. Return `false` on failure and log enough context to identify the failed scenario. Checks that need the synthetic party's actors can run from `PartyTests.cpp`, as the condition and subactor checks do.

### Scope of the progression checks

The route check resolves quest dependencies from the installed client and looks up
native script handlers. A passing result establishes that the scripts are loaded
and their prerequisites are reachable. Only the interactions exercised by the
individual tests have been simulated.

Encounter tests advance scripted waves and defeat individual actors directly.
They check encounter state and objective selection. Timing, positioning and
damage still require comparison with a period recording.

### Treasure review

Run `python tests/xiv_offline/auditTreasure.py` from the Sapphire root. The read-only
report compares the configured encounter rewards with named chest listings from
FFXIV Info, intersected with equipment names present in the 3.3 client. Each
dungeon's source URL is in [chestReferences.json](chestReferences.json).

An unconfirmed ID needs investigation. An absent ID is a candidate for research.
The listings mix versions, omit some obsolete items and group repeated encounters.
They cannot establish chest counts, guaranteed rewards, probabilities, HQ rates or
the exact 3.3 contents. The world never reads this fixture.
