#pragma once
#include <map>
#include <string>

namespace Appeal_World
{
    struct User
    {
        // Stable profile identity, independent of game, slot or character.
        std::string ID;
        std::string Name;
        std::map<std::string, std::string> Settings;
    };
}
