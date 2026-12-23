# Verify Free Company creation in the 3.3 client

Run this check on an isolated test server with its own database. Use the native menus for all company operations.

## Setup
- Fresh disposable level 35 character in the Order of the Twin Adder
- Carry 30,000 gil
- Load 4 distinct saved companions
- No existing free company
- Do not use any FC chat commands

## Steps
1. Travel to New Gridania and speak with the OIC Administrator (NPC `1002395`)
2. Start a petition with a unique name and tag
3. Summon companions with `!vparty call` and meet them at the aetheryte plaza
4. Target 3 distinct companions via F2, F3, and F4 then use the context menu item **Invite to New Company** on each
5. Confirm the petition shows 3 of 3 signatures
6. Log out, restart the isolated server and verify the three signatures survived
7. Return to the administrator, submit the petition and pay 15,000 gil
8. Verify the remaining balance is exactly 15,000
9. Confirm the founder plus three members appear and one companion remains a nonmember
10. Reload without companions, check that the header reads **1/4** and verify three offline rows. Call the party again and reopen the company window. Expect **4/4**, a Master and three Members. Check Topics, Members, Rank, Actions, Activity and Info.

## Capture checks

- In `freecompany_menu_open.xml`, the Members tab requests online (`0x0f`) and offline (`0x10`) lists separately. Each starts at index zero. Check the high nibble of the hierarchy type for the rank.
- In `freecompany_topics.xml`, check the board type and activity request key against the corresponding replies.
- In `fc_join.xml`, verify the 88-byte status payload and its authority data at offset 56. The full rank response contains a 32-byte master name and 16 rows of 88 bytes. The compact response in `fc_accept_application.xml` uses 16 rows of 48 bytes.
