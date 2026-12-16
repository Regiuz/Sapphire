# Action effects

Players and virtual party members use the same action pipeline. Start with the client Action sheet for targeting, cast time, category, cost and recast. Use [the action table](../data/actions/player.json) for damage, healing, resource recovery and status effects. Keep individual action IDs and job rules out of `Action.cpp`.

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
