# World

An Appeal module project.

## Development status

This repository was separated from the Appeal beta development tree. Its build and installer configuration will be modernized before the first standalone release.

Generated binaries and intermediate objects are intentionally excluded from version control.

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
The script example is Resources/Appeal/Examples/World/Tile_Map_Sections.Appeal.
World Draw emits placement callbacks without moving shared prototypes; Graphics
binding is explicit. Legacy free-entity scenes remain readable.

