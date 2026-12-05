#pragma once
#include "Character.h"
#include "User.h"

namespace Appeal_World
{
    struct Player : Character_Control
    {
        std::string Name; // Session slot, e.g. Player_1.
        Appeal_World::User *User = nullptr; // Borrowed persistent profile.
        Appeal_World::Character *Character = nullptr; // Borrowed current role.
        std::function<void(Appeal_World::Character&, float)> On_Update;

        Player() = default;
        Player(const Player&) = delete;
        Player &operator=(const Player&) = delete;
        Kind Get_Kind() const override { return Kind::Player; }
        void Update(Appeal_World::Character &Target, float Delta) override
        {
            if(On_Update) On_Update(Target, Delta);
        }
        void Possess(Appeal_World::Character *Target)
        {
            if((Character && Character->In_Cutscene) || (Target && Target->In_Cutscene))
                throw std::runtime_error("End the cutscene before changing possession");
            auto *Other = Target ? dynamic_cast<Player*>(Target->Control) : nullptr;
            if(Target == Character) return;
            if(Character) Character->Control = &Character->AI;
            if(Other && Other != this) Other->Character = nullptr;
            Character = Target;
            if(Target) Target->Control = this;
        }
    };
}
