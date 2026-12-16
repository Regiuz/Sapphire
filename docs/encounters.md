# Encounter definitions for the 3.3 server

The instance creates its event objects, then registers an `EncounterDefinition::load` path relative to `data/encounterTimelines`, without the JSON extension. The instance decides when to initialize each encounter and ticks it through `Encounter::update`. The Bowl of Embers uses a single controller encounter. Sastasha registers four fights and advances through them using its director. Reconfigure CMake after changing data to refresh the runtime copy.

## Version 31

The examples in [Sastasha](../data/encounterTimelines/dungeons/sastasha) and [Ifrit Normal](../data/encounterTimelines/trials/IfritNormal.json) are the reference files for this fork's interpretation of the supplied version 31 example. The version 30 timeline reader remains available for scripts with C++ definitions.

| Field | Contract |
| --- | --- |
| `key`, `name` | Stable instance lookup key and display name |
| `arena` | `polygon` with a file under `data/encounterShapes`, `cylinder` with center, radius and height, or `box` with min and max. Points are XYZ triples. |
| `actors` | BNpcs have a unique name, layout ID, positive HP, flags and a definition binding. Initial actors spawn at encounter initialization. Timeline actors spawn through a timepoint or a mechanic calling `spawnParticipant`. |
| `completion` | `allRequiredDefeated` waits for every required initial actor. `retreatBelowPercent` also accepts a living required actor below the specified percent. Supporting actors never block completion. |
| `eobjs` | Each alias binds to an existing instance object by name. Lockout entrance and exit lists use those aliases. A reset preserves object identity. |
| `lockout`, `placeName`, `bgm` | Sealing uses `enabled` and `delayMs`. The place name drives announcements. Music uses `combat` and `restore`. |
| `lifecycle` | `onReset` establishes the initial state and runs again on reset. `onActivate` runs on combat activation. `onSuccess` runs after unlocking. Steps execute in declaration order. Supported immediate steps are `setEObjTimeline` with a target and mask, and `setEObjState` with a target and state. Use phase schedules for delayed steps. |
| `phases`, `triggers`, `selectors`, `mechanics` | Existing controller timeline syntax. Actor-level triggers are included in every phase. Trigger IDs must be unique within the resulting phase. Empty phase lists are valid for passive participants. |

## Subactors

Declare children in order, for example `"subactors": [{"name": "North"}, {"name": "South"}]`. Use the child's name in a cast's `sourceActor`, a position step's `actorName` or an interrupt. A subactor belongs to its BNpc and shares the parent's layout. It has a transform and one independent cast. It has no entity ID, territory entry, AI controller, navigation agent, hate list or independent HP. A targetable add such as the Infernal Nail needs a BNpc definition.

Each viewer receives the parent spawn followed immediately by the declared children. The viewer allocator uses the parent ID and a one-based ordinal internally. The packets carry individual display slots, the invalid entity sentinel for each child and a parent reference. If the viewer has insufficient free slots, the group is skipped as a unit. Removal frees the children before the parent. Reset, death and zone removal interrupt pending casts.

Subactor casts use the normal action pipeline with the parent as the combat and packet source. Position steps update the child transform. Ground positions and cast rotations are captured per action, so parallel casts leave the parent's transform, current cast and navigation agent intact.

## Client evidence and limitations

Both IDA input hashes were checked against the local 3.3 executables. Addresses are virtual addresses in those databases.

| Client | Creation and pending queue | Deletion | Character lookup |
| --- | --- | --- | --- |
| DX9, MD5 `d1250f062d15c36a1449d46b9bacf63b` | `0xE53970`, `0xE53590` | `0xE52F90` | `0xE4A220` |
| DX11, MD5 `719d9a64ab7f9630ad6d4e631383dbd5` | `0x140CC8F00`, `0x140CC8990` | `0x140CC8250` | `0x140CBDA20` |

Both clients take the display slot from byte 45 of the create payload, deduplicate pending creates by slot, and use byte zero of the delete payload to clear the queued and displayed slot. Both character lookup routines scan up to 100 slots and return the first match on the entity field at offset 0x74. The DX9 cast handler at `0xE50BB0` and result handlers at `0xE4B170` and `0xE4B1A0` resolve by entity ID. A shared invalid ID cannot distinguish simultaneous casts in that lookup. Parent attribution is a compatibility choice. Static inspection does not establish retail's exact wire representation, object subtype or simultaneous visual effects.

## Verification

Run the offline launcher's `session.ps1 -Smoke` after building. The server loads all five definitions, rejects a duplicate child name, starts real Sastasha and Ifrit instances, invokes the ripple mechanic and checks deferred spawns, reset, parent identity, concurrent outer plumes and cleanup. For a live client check, observe the outer plumes from two entry times, then wipe during a cast and re-enter. Check each ground effect against its hit area, look for duplicate models or stale effects, and confirm the Nail remains independently targetable.
