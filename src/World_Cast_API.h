#pragma once
#include "World_Cast.h"

// Native cast/profile exports supplied by a compatible World plugin.
extern "C"
{
    void Create_Actor(std::string Name);
    void Set_Actor_Mechanics(std::string Name, std::string Set, bool Enabled);
    std::string Get_Actor_Mechanics(std::string Name, std::string Set);
    void Set_Actor_Sprite(std::string Name, std::string Role, std::string Asset);
    std::string Get_Actor_Sprite(std::string Name, std::string Role);
    void Set_Actor_Model(std::string Name, std::string Asset);
    std::string Get_Actor_Model(std::string Name);
    void Create_Character(std::string Name, std::string Actor_Name);
    void Delete_Character(std::string Name);
    void Set_Character_Actor(std::string Name, std::string Actor_Name);
    std::string Get_Character_Actor(std::string Name);
    void Set_Character_Stat(std::string Name, std::string Stat, double Value);
    std::string Get_Character_Stat(std::string Name, std::string Stat);
    std::string Get_Character_Control(std::string Name);
    void Set_Character_Control(std::string Name, std::string Mode);
    void Set_AI_State(std::string Name, std::string State);
    std::string Get_AI_State(std::string Name);
    void Add_AI_Transition(std::string Name, std::string From, std::string Event, std::string To);
    std::string Send_AI_Event(std::string Name, std::string Event);
    void Begin_Cutscene(std::string Name, std::string Sequence);
    void End_Cutscene(std::string Name);
    std::string Get_Character_Sequence(std::string Name);
    void Update_Characters(double Delta);
    void Set_User_Path(std::string Path);
    void Create_User(std::string ID, std::string Name);
    void Load_User(std::string ID);
    void Save_User(std::string ID);
    void Set_User_Setting(std::string ID, std::string Key, std::string Value);
    std::string Get_User_Setting(std::string ID, std::string Key);
    void Set_User_Name(std::string ID, std::string Name);
    std::string Get_User_Name(std::string ID);
    void Create_Player(std::string Name, std::string User_ID);
    void Delete_Player(std::string Name);
    void Set_Player_User(std::string Name, std::string User_ID);
    std::string Get_Player_User(std::string Name);
    void Possess_Character(std::string Name, std::string Character_Name);
    std::string Get_Player_Character(std::string Name);
    std::string Get_Character_Player(std::string Name);
    Appeal_World::User *Get_User_Pointer(std::string Name);
    Appeal_World::Player *Get_Player_Pointer(std::string Name);
    Appeal_World::Character *Get_Character_Pointer(std::string Name);
    Appeal_World::Actor *Get_Actor_Pointer(std::string Name);
}
