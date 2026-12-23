# Action effects

See the [3.3 class and job audit](action-audit.md) for missing mechanics, the proposed repair order and a [filterable inventory of actions and traits](action-audit.csv).

Players and virtual party members use the same action pipeline. Start with the client Action sheet for targeting, cast time, category, cost and recast. Use [the action table](../data/actions/player.json) for damage, healing, resource recovery and status effects. Keep individual action IDs and job rules out of `Action.cpp`.

## Job and additional actions

The 3.3 x86 client sends command 304 with mode 0 for assignment or clearing and mode 1 for a swap. In IDA, see `0xDF2A30` and `0xDF2910`. Both slots in a swap are zero-based. The ten 32-bit entries share a class work index. Persist all 40 bytes. A job has half the additional slots of its base class, rounded down, from `ParamGrow.ApplyAction` (`0xDF2880`). Keep assignments while synced and limit usable slots to the effective level.

The native client checks the source class, source level and receiving category in `0xB44EA0`. The server validates additional actions on assignment and checks learned actions for player requests. Companion AI and scripted encounters still enter the normal action pipeline without reading a human player's hotbar.

The client checks `Action.Reward` in `0x8FCD30` and reads the unlock bit at `0x83CAE0`. In Sapphire's Quest layout, `Reward.System[0]` is an action ID and `Reward.System[2]` is a direct unlock. For example, 92 in the first field teaches Jump through bit 46, while 92 in the last field unlocks the challenge log. General actions have their own sheet. An action gated directly by a quest event ID uses the completed journal entry. Existing characters recover earned unlock bits on login without repeating item or currency rewards.

## Consumable items

The zone request carries an item key, a request ID and a packed bag and slot. Resolve the matching inventory stack before using the Item and ItemAction rows. An HQ key adds 1,000,000 to the catalog ID. Keep the original key on the action result and use the underlying Action row for the animation. In the 3.3 client, `0x8AA410` resolves the item key, `0xDED120` resolves the action, `0xDEE740` picks the zero-based recast slot and `0xDF1040` computes the delay in milliseconds. HQ items take 90% of the Item sheet recast time.

Potions, ethers and elixirs share recast group 59. Each recovery component uses its own percentage of maximum HP or MP and its own cap. The action result applies through the regular integrity task. Food, drinks and attribute medicines use the ItemFood row referenced by the status parameter. Their bonuses are recalculated with equipment and removed with the status.

## Status effects

The following optional fields work on both caster and target statuses.

| Field | Default | Behavior |
| --- | --- | --- |
| `requiresHit` | `false` | Skip the effect when the action has no affected actors. Useful for caster effects earned by landing an attack. |
| `chance` | `100` | Percent chance per application, from 0 to 100. A caster effect rolls once per action. A target effect rolls for each target. |
| `replaces` | `[]` | Remove the listed status IDs from the recipient when this effect passes the checks. The usual refresh policy still handles repeat applications of the same status. |

For example, the Monk form transitions use `requiresHit` and `replaces`. A missed attack preserves the current form.

## Conditional potency

An attack can spend a status for increased potency. Slug Shot uses the following fields.

```json
{
  "potency": 100,
  "enhancement": { "consumeStatus": 856, "potency": 180 }
}
```

The action chooses its potency once for the whole hit list. An empty hit list leaves the status intact. Each cast has its own copy of the action entry.

## Native scripts

Use an [action script](../src/scripts/action) for mechanics that need additional state. Register each skill with `EXPOSE_SCRIPT`. The loader discovers the registrations at build time.

* Keep `canCast` free of side effects. It can run several times before resource consumption. The world validates target identity and party membership. Use the supplied source and target for extra spell rules, as in [ActionRevival](../src/scripts/action/DoM/ActionRevival.h).
* Use `onExecute` to queue custom results through the action result builder. Call `enableGenericHandler()` to retain table-driven potency and healing.
* Use `onAfterBuildEffect` for effects that depend on the hit list. [JobAction](../src/scripts/action/DoW/JobAction.h) shares this pattern across skills with the same job mechanic.

For server-side actor selection use `Chara::getActionTargets` or `lookupTargetById`. This includes eligible companions. Request dead targets explicitly where appropriate. Delayed results check eligibility again because a party slot may have changed.

Run `test.cmd` from the launcher checkout to exercise [action rules](../tests/xiv_offline/ActionTests.cpp) and [party combat](../tests/xiv_offline/PartyTests.cpp).

## Heavensward combat checks

- The [3.4 patch notes](https://na.finalfantasyxiv.com/lodestone/topics/detail/3e346198c51cd42590ae680297f30908c0bd0c4d)
  date the melee facing change. The 3.3 implementation approximates the permitted
  arc with the forward half-plane.
- The [4.0 patch notes](https://na.finalfantasyxiv.com/lodestone/topics/detail/8937c86379b2124393409732025dac57f23839bc)
  date the Skill Speed change. Auto-attacks use weapon delay independently of
  weaponskill recast and receive no Skill Speed damage multiplier.
- [Dervy's contemporary analysis](https://dervyxiv.wordpress.com/damage-formulae-other-mechanics/)
  gives a level 60 parry divisor of 565. The existing curve remains an estimate
  below 60. Block and critical hits already exclude parry.
- The [Gladiator trait list](https://www.ffxivinfo.com/class/gladiator) places
  Enhanced Convalescence at 32. The recipient's modifier applies to direct
  healing spells. The tests compare Cure with Second Wind across the sync boundary.

- Protect (123) reads the spell radius from the Action sheet. The
  [patch history](https://ffxiv.consolegameswiki.com/wiki/Protect) and
  patch 3.3 status 146 both include physical and magic defence. The
  [reported defence increase](https://forum.square-enix.com/ffxiv/threads/141469)
  informs the estimated 15% bonus. The modifier acts on defence before
  damage mitigation. Equipped item values remain unchanged.
- The 3.3 Status sheet describes Manaward (168) as a magic barrier. The
  [action history](https://ffxiv.consolegameswiki.com/wiki/Manaward) dates
  absorption of physical hits to 4.0. `MagicBarrier` on an action specifies
  a percentage of maximum HP. The active status tracks remaining shield HP.
  Confirmed magical hits deplete it, with overflow reaching the target.

The 3.3 client data cannot establish server-side damage formulas or NPC balance.

## Zoning with active cooldowns

For the 3.3 DX9 build identified in [the quest notes](gridania-quests.md),
`0xDEE740` resolves standard action groups from the sheet to zero-based slots.
Return uses group 57 (slot 56) and True Thrust uses group 58 (slot 57).
The action-start control (0x11) takes an action kind and an ID. The client
uses these to resolve the slot. The group snapshot (0x14A, handler 0xE4BF80)
uses two arrays of 80 floats. The first is elapsed seconds and the second is
duration. The client subtracts elapsed from duration when displaying time left.

In the party regression, a zone change 529 seconds into Return leaves 371
seconds on Return and zero on the global cooldown. Expired slots send two
zeroes so old cooldowns cannot restart on the next zone change.
