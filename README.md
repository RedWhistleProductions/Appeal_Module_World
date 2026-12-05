# World

An Appeal module project.

## Development status

This repository was separated from the Appeal beta development tree. Its build and installer configuration will be modernized before the first standalone release.

Generated binaries and intermediate objects are intentionally excluded from version control.

## Actors, characters, players and users

Include `src/Actor.h` or `src/Character.h`. `Actor` derives from
`Mutable_Entity` and inherits its name, placement and entity properties. It adds
named mechanics sets with enable flags, sprite-sheet references by role, and an
optional 3D model reference. These are presets; the host loads assets and applies
mechanics. Clone preserves the Actor type and copies its presets.

`Character` holds a name, game-defined numeric `Stats`, an `Actor* Actor` and a
`Character_Control* Control`. Assign either pointer to change the casting or
controller while retaining character stats. Multiple characters may reference
one actor preset; use separate actor instances for independent world placements.
Both pointers are borrowed and nullable: their targets must outlive their use.
Character and Player cannot be copied; their addresses stay stable for borrowers.

Control kinds are Player, AI and Scripted. `Player` is a controller with a
`User* User` and a `Character* Character`. Use `Player::Possess()` to transfer
control and return the previous role to its FSM. `User` holds a stable identity,
display name and settings independently of scene or player slot.

Implement the input/state/sequence behavior using the controllers' `On_Update`
callbacks, then call `Character::Update()` or `World Update_Characters Delta`.
A null Control does nothing; a controller assigned during Update runs on the
next update. Actor selection does not reset stats or controller selection.

The Standard plugin and module bridge expose 38 cast/profile commands; the Test
plugin supplies matching diagnostic exports. Actor is a built-in entity type.
Scene saves and Storage snapshots preserve presets, stats, FSM transitions and
control relationships; saved user settings are kept in separate shared profiles.
Asset loading, animation/input binding and the play-style Level Script parser
remain host integration work.

See [the cast and profile API](Docs/World_Cast.md). The Appeal example is
`Resources/Examples/World_Examples/Appeal/Examples/World/Character_Control.Appeal`. Run
`make -C Appeal_Standard_World test` and `python Tests/World_Cast_Tests.py`
(the latter from the Appeal workspace) for native and interpreter checks.

## Optional tile maps

The World bridge, Standard plugin, and diagnostic Test plugin support named
tile-map sections alongside free entity placement. Sections contain a 2D array
of Entity pointers and six neighbor pointers. Type-grouped Named_List registries
resolve stable numeric IDs; immutable objects may be reused across cells.
Entity is abstract; all game entities derive from Mutable_Entity or
Immutable_Entity. The branch fixes sharing eligibility and is restored on load.
Sections save by name; full scene saves restore entity lists before pointers.

See [the tile-map design and API](Appeal_Standard_World/TILE_MAPS.md),
[the HTML command reference](Docs/World.html), and the native SDK headers in src.
The script example is Resources/Examples/World_Examples/Appeal/Examples/World/Tile_Map_Sections.Appeal.
World Draw emits placement callbacks without moving shared prototypes; Graphics
binding is explicit. Legacy free-entity scenes remain readable.

