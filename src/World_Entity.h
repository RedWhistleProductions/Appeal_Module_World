#pragma once
#include <cstdint>
#include <map>
#include <memory>
#include <set>
#include <string>

namespace Appeal_World
{
    class Tile_Map_Section;
    struct Vec3 { float X = 0, Y = 0, Z = 0; };

    struct Entity
    {
        virtual ~Entity() = default;
        virtual bool Is_Immutable() const = 0;
        virtual std::unique_ptr<Entity> Clone() const = 0;
        std::string Name;
        std::string Type = "Entity";
        std::uint64_t ID = 0;
        bool Active = true;
        std::string Tag;
        Vec3 Position, Rotation, Scale = {1, 1, 1};
        std::set<std::string> Components;
        std::map<std::string, std::string> Properties;
        Tile_Map_Section *Destination = nullptr;
        std::string Destination_Name; // Pending name until the destination loads.
        Vec3 Entry_Position;
        // Maintained by section cell operations, not by gameplay code.
        std::size_t Tile_References = 0;
    };

    struct Mutable_Entity : Entity
    {
        bool Is_Immutable() const final { return false; }
        std::unique_ptr<Entity> Clone() const override
        {
            auto Copy = std::make_unique<Mutable_Entity>(*this);
            Copy->Tile_References = 0;
            return Copy;
        }
    };

    struct Immutable_Entity : Entity
    {
        bool Is_Immutable() const final { return true; }
        std::unique_ptr<Entity> Clone() const override
        {
            auto Copy = std::make_unique<Immutable_Entity>(*this);
            Copy->Tile_References = 0;
            return Copy;
        }
    };
}
