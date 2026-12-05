#pragma once
#include "Tile_Map_Section.h"
#include "World_Cast_API.h"

// Native integration hooks supplied by Appeal_Standard_World. Resolve these
// exports from the plugin DLL, or link to a compatible World implementation.
extern "C"
{
    void Register_Entity_Type(std::string Type, Appeal_World::Entity*(*Factory)());
    void Set_Entity_Renderer(void (*Renderer)(const Appeal_World::Entity*, Appeal_World::Vec3));
    Appeal_World::Entity *Get_Entity_Pointer(std::string Type, std::string ID);
    Appeal_World::Tile_Map_Section *Get_Section_Pointer(std::string Name);
    std::string Export_Level();
    void Import_Level(std::string Data);
}
