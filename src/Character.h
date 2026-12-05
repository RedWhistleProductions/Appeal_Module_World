#pragma once
#include "Actor.h"
#include <functional>
#include <stdexcept>

namespace Appeal_World
{
    struct Character;

    // Implemented by the game's player-input or AI adapter.
    struct Character_Control
    {
        enum class Kind { Player, AI, Scripted };
        virtual ~Character_Control() = default;
        virtual Kind Get_Kind() const = 0;
        virtual void Update(Character &Target, float Delta_Seconds) = 0;
    };

    struct FSM_Control : Character_Control
    {
        std::string State = "Idle";
        std::map<std::pair<std::string, std::string>, std::string> Transitions;
        std::function<void(Character&, float)> On_Update;
        Kind Get_Kind() const override { return Kind::AI; }
        void Update(Character &Target, float Delta) override
        {
            if(On_Update) On_Update(Target, Delta);
        }
        bool Send(const std::string &Event)
        {
            auto Found = Transitions.find({State, Event});
            if(Found == Transitions.end()) return false;
            State = Found->second;
            return true;
        }
    };

    struct Scripted_Control : Character_Control
    {
        std::string Sequence;
        std::function<void(Character&, float)> On_Update;
        Kind Get_Kind() const override { return Kind::Scripted; }
        void Update(Character &Target, float Delta) override
        {
            if(On_Update) On_Update(Target, Delta);
        }
    };

    // Game-specific role, separate from its reusable actor presets.
    struct Character
    {
        std::string Name;
        std::map<std::string, double> Stats;
        // Borrowed, nullable pointers. The host must keep targets alive and
        // detach/rebind these pointers before destroying their targets.
        Appeal_World::Actor *Actor = nullptr;
        Character_Control *Control = nullptr;
        FSM_Control AI;
        Scripted_Control Scripted;
        Character_Control *Previous_Control = nullptr;
        bool In_Cutscene = false;

        // Controllers and players borrow this address; keep it stable.
        Character() = default;
        Character(const Character&) = delete;
        Character &operator=(const Character&) = delete;

        void Begin_Cutscene(const std::string &Sequence)
        {
            if(In_Cutscene) throw std::runtime_error("Character is already in a cutscene");
            Previous_Control = Control;
            Scripted.Sequence = Sequence;
            In_Cutscene = true;
            Control = &Scripted;
        }
        void End_Cutscene()
        {
            if(!In_Cutscene) throw std::runtime_error("Character is not in a cutscene");
            Control = Previous_Control;
            Previous_Control = nullptr;
            In_Cutscene = false;
            Scripted.Sequence.clear();
        }

        void Update(float Delta_Seconds)
        {
            // Snapshot the current controller so it may reassign Control
            // during the callback. The new controller runs on the next update.
            auto *Current = Control;
            if(Current) Current->Update(*this, Delta_Seconds);
        }
    };
}
