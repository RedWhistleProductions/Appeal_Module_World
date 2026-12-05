#pragma once
#include "Player.h"

namespace Appeal_World
{
    // Scene-owned, stable allocations. Entities/Actors are owned by the scene;
    // Users are owned by the host profile registry outside all scenes.
    struct World_Cast
    {
        std::map<std::string, std::unique_ptr<Character>> Characters;
        std::map<std::string, std::unique_ptr<Player>> Players;

        Character &Get_Character(const std::string &Name) const
        {
            auto Found = Characters.find(Name);
            if(Found == Characters.end()) throw std::runtime_error("Unknown character: " + Name);
            return *Found->second;
        }
        Player &Get_Player(const std::string &Name) const
        {
            auto Found = Players.find(Name);
            if(Found == Players.end()) throw std::runtime_error("Unknown player: " + Name);
            return *Found->second;
        }
        Character &Create_Character(const std::string &Name, Actor *Preset)
        {
            if(Name.empty() || Characters.count(Name)) throw std::runtime_error("Character name empty or already in use");
            auto Value = std::make_unique<Character>();
            Value->Name = Name;
            Value->Actor = Preset;
            Value->Control = &Value->AI;
            auto *Result = Value.get();
            Characters.emplace(Name, std::move(Value));
            return *Result;
        }
        Player &Create_Player(const std::string &Name, User *Profile)
        {
            if(Name.empty() || Players.count(Name)) throw std::runtime_error("Player name empty or already in use");
            auto Value = std::make_unique<Player>();
            Value->Name = Name;
            Value->User = Profile;
            auto *Result = Value.get();
            Players.emplace(Name, std::move(Value));
            return *Result;
        }
        void Delete_Character(const std::string &Name)
        {
            auto &Value = Get_Character(Name);
            for(auto &Pair : Players)
                if(Pair.second->Character == &Value) Pair.second->Character = nullptr;
            Characters.erase(Name);
        }
        void Delete_Player(const std::string &Name)
        {
            auto &Value = Get_Player(Name);
            // Includes a temporarily suspended player controller.
            for(auto &Pair : Characters)
            {
                auto &Role = *Pair.second;
                if(Role.Control == &Value) Role.Control = &Role.AI;
                if(Role.Previous_Control == &Value) Role.Previous_Control = &Role.AI;
            }
            Players.erase(Name);
        }
        void Detach_Actor(const Actor *Value)
        {
            for(auto &Pair : Characters)
                if(Pair.second->Actor == Value) Pair.second->Actor = nullptr;
        }
    };
}
