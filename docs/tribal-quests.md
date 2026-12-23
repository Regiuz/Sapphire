# ARR tribal quests

Complete **In Pursuit of the Past** (66488) to make the introductory offers visible. Look for Peace for Thanalan, Seeking Solace, Highway Robbery, They Came from the Deep and A Bad Bladder. The usual level and class requirements still apply.

Each of the four combat tribes has an introduction, three rank advances and 30 daily quests. The server offers every daily at or below the character's rank.

| Tribe | Unlock rank 1 | Next three story quests |
| --- | --- | --- |
| Amalj'aa | Brotherhood of Ash (66754) | 66755 to 66757 |
| Sylphs | Voyce of Concern (66789) | 66790 to 66792 |
| Kobolds | How Low Can You Go (66857) | 66858 to 66860 |
| Sahagin | Clutch and Kin (66911) | 66912 to 66914 |

Rank comes from the highest completed story for each tribe. At ranks 1, 2 and 3, reach 150, 360 and 510 reputation respectively to unlock the next story. Each advance resets that tribe's reputation. Ten new dailies unlock at each of those three ranks. Their base rewards are 5, 7 and 10 reputation per completion.

Daily reservations belong to the acceptance day, starting at 15:00 UTC. A character can accept 12 distinct dailies across all five tribes. Abandoning a quest releases its reservation. An unfinished quest remains active at reset. Turning in yesterday's quest does not consume today's allowance. The journal stores short quest IDs and reputation in `charatribaljournal`. Apply migration `20261223170000_AddTribalJournal.sql` with the server update.

## Ixal crafting

Apply `20261223190000_AddIxalReputation.sql` after the journal migration. **A Bad Bladder** (67022) leads to **Reaching for Cloud Nine** (67023) on a crafting class. The seven stories through **Spread Your Wings and Soar** (67029) unlock ranks 1 to 7. To advance, earn 150, 360, 510, 720, 990 and 1,320 points in order. The client lists zero reputation for the 34 Ixal dailies. Offline awards are 20, 24, 29, 35, 42 and 50 points by unlock rank, with 50 for Deliverance.

1. Complete the material objectives. For the nine gathering quests, equip the indicated gathering tool and visit the marked area. Use `!gather` there to see the item IDs, then `!gather <item ID>` for each unit. These actions update the quest counters directly.
2. Exchange the materials with the indicated attendant for 15 minutes of facility access. Return there if the effect expires, inventory space runs out or you lose the materials. The attendant replaces missing wristgloves and supplies only the outstanding components' materials.
3. Equip **Ehcatl wristgloves** on a crafting class. Use the command from the attendant, such as `!ixal 8129` for the first sample. Each use makes one component. The server selects the class-specific recipe from 312 recipes across 39 components. It checks the recipe level, equipped tool, quest stage, facility effect and ingredients, including crystals. The offline workshop produces HQ when required. Quick synthesis is disabled for these recipes.
4. Trade the exact amount and quality requested. In Reaching for Cloud Nine, show the sample to Tataramu before handing it to Sezul.

For **Deliverance** (67105), stand near the foreman and use `!supply <item ID>` to donate one normal-quality item from a regular recipe you have previously crafted. This offline quota awards the recipe level or 10 points, whichever is higher. Reach 100 and return to the quest giver.

## Allied quests

Finish the four combat tribes at Trusted (rank 4) and the Ixal at Sworn (rank 7). At level 50, take **Call of the Wild** from your Grand Company. Only one of the three versions can be accepted. All lead to **Little Sylphs Lost** and the shared story through **Friends Forever**. Completion sets all five ranks to Allied (8). Existing dailies stay available.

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
