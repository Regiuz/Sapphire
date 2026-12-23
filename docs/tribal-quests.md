# ARR tribal quests

Complete **In Pursuit of the Past** (66488) to make the introductory offers visible. Look for Peace for Thanalan, Seeking Solace, Highway Robbery and They Came from the Deep. The usual level and class requirements still apply.

Each of the four combat tribes has an introduction, three rank advances and 30 daily quests. The server offers every daily at or below the character's rank. The Ixal crafting and allied quest lines still need separate progression rules.

| Tribe | Unlock rank 1 | Next three story quests |
| --- | --- | --- |
| Amalj'aa | Brotherhood of Ash (66754) | 66755 to 66757 |
| Sylphs | Voyce of Concern (66789) | 66790 to 66792 |
| Kobolds | How Low Can You Go (66857) | 66858 to 66860 |
| Sahagin | Clutch and Kin (66911) | 66912 to 66914 |

Rank comes from the highest completed story for each tribe. At ranks 1, 2 and 3, reach 150, 360 and 510 reputation respectively to unlock the next story. Each advance resets that tribe's reputation. Ten new dailies unlock at each of those three ranks. Their base rewards are 5, 7 and 10 reputation per completion.

Daily reservations belong to the acceptance day, starting at 15:00 UTC. A character can accept 12 distinct dailies across all four tribes. Abandoning a quest releases its reservation. An unfinished quest remains active at reset. Turning in yesterday's quest does not consume today's allowance. The journal stores short quest IDs and reputation in `charatribaljournal`. Apply migration `20261223170000_AddTribalJournal.sql` with the server update.

## FATE deliveries

Accept the daily before earning credit. Deliver one item to the quest giver. [TribalFate.h](../src/world/Quest/TribalFate.h) maps each daily to its proof item.

| Daily | FATE ID | Item ID |
| --- | --- | --- |
| Pulling Fangs | 557 | 7001 |
| The Magitek Menace | 691 | 7002 |
| Boar Wars | 692 | 7003 |
| The Lode Warrior | 586 | 7797 |
| A Coblyn Catastrophe | 597 | 7802 |
| Wrath of the Roundsman | 700 | 7803 |
| A Killer Strategy | 572 | 7798 |
| Clutchfather Knows Best | 574 | 7804 |
| Removing the Stain | 575 | 7805 |

## Client verification

Use an isolated character. Complete an introduction and check that ten daily offers appear. Accept a daily, reconnect and verify the quest remains active. Abandon it and confirm the offer returns. Complete a daily and check the reputation notice, then reconnect and confirm the points persist and the offer stays hidden. At the threshold, complete the rank story and verify the new set of ten offers. Check that the other tribes keep their existing points and that the daily count resets at 15:00 UTC.
