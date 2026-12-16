# Early Gridania quests on client 3.3

## Scope

Starting at The Gridanian Envoy (66043), following the three prerequisite
columns of the client Quest sheet reaches 31 records including the envoy
and all three Close to Home variants. Each has a native quest script.
The count includes alternate paths. A single character does not play all 31.

The side quest review covers early Gridania, Central Shroud and North Shroud
scripts. The checks use the client Quest listeners, quest journal text,
scene and event item definitions, zone layouts and Sapphire's BNpc data.
A matching script file alone does not establish that the quest works in game.

## Regression checks

The offline smoke test runs the quest callbacks on an in-memory player.
It declines the final rewards to keep the test independent of character saves.

| Quest | What to check in the client |
| --- | --- |
| Eggs over Queasy (65664) | Gather eight chigoe egg sacs. Monranguin should ask for the items before showing the reward. A save already at delivery should recover the missing stack. |
| A Soldier's Breakfast (65661) | Gather four eggs from different nests and kill six anoles in either order. Report to Pauline, then deliver the eggs to Tsubh Khamazom at the Bannock. |
| You Shall Not Trespass (65912) | Only kills after the briefing count toward the four Qiqirn scramblers. |
| Ruffled Feathers (65692) | Deliver six roselet seeds to Keitha. Extra kills should leave the delivery unchanged. |
| Extending Fences (65693) | After Not a Material Girl, gather six strands of web and return to Luquelot. |
| Drink Your Beans, Dear (65634) | After Death to the Bean Thieves, gather four microchu leaflets and return to Dametta. |
| A Glim Harvest (65731) | Search the glimshroom in Peacegarden and deliver it to Linyeve at Hyrstmill. |

For a live check, cancel a hand-in, change zones, relog and retry. Confirm
that accepting the final reward completes the quest once and unlocks the
next eligible quest. The smoke test does not run the client UI or persist a reward.

## Remaining gaps

1. **Leia's Legacy (65697)** and **To Guard a Guardian (65983)** explicitly
   advance past quest battles 14 and 12. Their instance scripts register
   objects but lack the fight logic. Keep the existing bypasses until the
   encounters have objectives, victory, defeat, retry and quest return handling.
2. **The Valued Vilekin (65707)** has no quest script and gates the existing
   No Quarter Given. Its listeners include a specific spawn (2653890) and
   a second interaction after the kill.
3. **Harriers of the Hedgetree (65633)** and **The Kindness of Strangers
   (65635)** still need quest scripts. The latter lists both Harriers and
   Drink Your Beans, Dear as prerequisites. Bind kills to the correct
   player's triggered enemy and test retries after disengaging.
4. **Slimy Hollows (65696)** and **Look, but Won't Touch (65914)** need
   separate interaction and spawn tracking at multiple sites. Ordinary
   roaming enemies of the same type should not grant credit.
5. **Leves of Bentbranch (65756)** and **Simply the Hest (65596)** need
   their respective content unlocks checked alongside their missing scripts.
   **He's Got a Ticket to Ride (66964)** also has a spoken objective.
