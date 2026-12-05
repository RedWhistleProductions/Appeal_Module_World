#pragma once
#include "World_Entity.h"

namespace Appeal_World
{
    // Reusable actor presets. Asset names/paths are resolved by the host;
    // World does not own Graphics or Mechanics resources.
    struct Actor : Mutable_Entity
    {
        Actor() { Type = "Actor"; }

        std::map<std::string, bool> Mechanics_Sets; // Name -> enabled/unlocked.
        std::map<std::string, std::string> Sprite_Sheets; // Role -> asset reference.
        std::string Model; // Optional 3D model asset reference.

        std::unique_ptr<Entity> Clone() const override
        {
            auto Copy = std::make_unique<Actor>(*this);
            Copy->Tile_References = 0;
            return Copy;
        }
    };
}
