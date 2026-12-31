# Dungeon aggro in the 3.3 captures

Use a single local XML export per run. From the Sapphire repository, with the
working path to the censored 3.3_3.35 directory in `$caps`, run

```powershell
python -B tests/xiv_offline/auditDungeonAggro.py "$caps/df_sastasha_ttd_register_ttd_full_cap.xml"
python -B tests/xiv_offline/auditDungeonAggro.py "$caps/df_sastasha_final_fight_exit.xml" --zone s1d1
```

The audit emits NPC layout IDs, movement counts and distances only. It pairs
each NPC's first SetBattle with its next SetTarget within 27 packets. It
measures 3D center distances from the most recent spawn, ActorMove or local
instance position, ignoring prediction. The prior distance uses the preceding
NPC position with the same target sample. Target ages use whole packet seconds.
The action column flags earlier player casts or action results targeting that
NPC. It cannot rule out every other way of starting combat.

## Tam-Tara Deepcroft

Of 54 contacts, seven were ungrouped sight enemies with no observed prior
player action against them. The estimates below are in yalms.

| Layout | Last position | Previous position | Target age (s) |
| --- | ---: | ---: | ---: |
| 4174609 | 14.4 | 15.1 | 3 |
| 2372233 | 13.8 | 14.5 | 3 |
| 4217128 | 14.0 | 14.8 | 1 |
| 2373649 | 13.1 | 13.8 | 0 |
| 4174678 | 5.3 | 5.9 | 0 |
| 4217144 | 10.6 | 11.2 | 0 |
| 2373664 | 12.6 | 13.2 | 0 |

The median was 13.1. Four hearing enemies identified by CallForHelp without
a prior player action against the caller entered battle at 5.5, 7.4, 8.4 and
8.6. A party member could have attacked a linked enemy. Group 22 illustrates
why the longest distances are misleading. The caller was at 10.2 while two
other members joined at 17.7 and 17.9.

Packet timing, facing, terrain, linked enemies and stale positions all affect
these measurements. They support retaining the existing 14-yalm sight and
10-yalm hearing settings for these templates. They do not measure an exact
cutoff or establish the correct settings for every dungeon.

## Shared behavior

All 1,821 instance updates in Tam-Tara and all 315 in the Sastasha exit clip
had bit 0x40 in the first movement byte. Testing the combined bytes for zero
made all of them silent. In Tam-Tara, player ActorMove packets with state 0x40
included 402 regular and 139 strafing samples at speed 60. The 108 samples
with animation 0x02 or 0x06 used speed 24. Decode walking from the first
byte's 0x02 bit and clear running on stationary and stop updates.

Layouts 4174609, 2372233 and 4174678 have zero random wandering radius and
assigned patrol routes. The old immobility flag blocked both following the
route and checking reachability beyond attack range. For a zero radius, the
exception requires an unbound patrol (MoveAI 2) with at least two route points.
Bound actors and explicit immobility flags retain their restrictions.

The Sapphire tests exercise hearing at nine and ten yalms through the real
movement handler, walk and stop updates, both packet formats, actual patrol
movement, and a sight check on either side of 14 yalms in Tam-Tara.
