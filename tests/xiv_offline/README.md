# XIV Offline integration tests

Run `test.cmd` in the XIV Offline checkout with the game and launcher closed. The script builds the optional `xiv_offline_tests` target, prepares the local database and supplies the same client data and scripts used by the world server. Navigation checks require the New Gridania and Central Shroud meshes (`f1t1` and `f1f1`). The runner writes its output to `local/xiv_offline_tests.out` in the launcher checkout.

The executable links the production `world` library. Its [main function](main.cpp) starts the world, calls the suites and shuts it down. It exits with 0 for success, 1 for startup failure or 2 for a failed check.

| File | Coverage |
| --- | --- |
| [ActionTests.cpp](ActionTests.cpp) | Hit requirements, exclusive forms, status consumption and revival targets |
| [ConditionTests.cpp](ConditionTests.cpp) | Player conditions and packets |
| [EncounterTests.cpp](EncounterTests.cpp) | Timeline definitions, the first three dungeons, Basic Training, Ifrit and subactors |
| [FateSmokeTest.cpp](FateSmokeTest.cpp) | Central Shroud timelines, participation and rewards, plus boss activation, range, defeat and cleanup in the other three Shroud areas |
| [QuestTests.cpp](QuestTests.cpp) | Gridania quests, Bentbranch trial, repeatable leve cancellation and solo duties including 15 class and job battles |
| [InventoryTests.cpp](InventoryTests.cpp) | Crystal stacks, Armoury Chest placement, reward capacity, gathering, synthesis, gear repairs and materia persistence |
| [NavigationTests.cpp](NavigationTests.cpp) | Terrain, crowd movement and avoidance |
| [PartyTests.cpp](PartyTests.cpp) | Party lifecycle, gear, combat, movement packets and progression |
| [DutyFinderTests.cpp](DutyFinderTests.cpp) | Quest flags, registration, companion selection, instance start, level sync, wipes, disconnects and cleanup |

Add scenarios to the relevant suite. For a new suite, list its source in [CMakeLists.txt](CMakeLists.txt), declare its entry point in [TestSuites.h](TestSuites.h) and call it from `runTests()`. Return `false` on failure and log enough context to identify the failed scenario. Checks that need the synthetic party's actors can run from `PartyTests.cpp`, as the condition and subactor checks do.
