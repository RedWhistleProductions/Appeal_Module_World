#pragma once
#include "World_Entity.h"
#include "Named_List.h"
#include <limits>
#include <stdexcept>

namespace Appeal_World
{
    // Scene owns entities. Each type's named list holds borrowed base pointers,
    // including pointers to derived entities. Node names are decimal stable IDs.
    class Entity_Registry
    {
        std::map<std::string, std::uint64_t> Next_ID;
    public:
        std::uint64_t Next(const std::string &Type) const
        {
            auto Found = Next_ID.find(Type);
            return Found == Next_ID.end() ? 1 : Found->second;
        }
        void Restore_Next(const std::string &Type, std::uint64_t Value)
        {
            if(Value < Next(Type) || Value == 0) throw std::runtime_error("Invalid next entity ID");
            Next_ID[Type] = Value;
        }
        std::map<std::string, std::unique_ptr<Named_List<Entity*>>> Lists;
        Entity *Resolve(const std::string &Type, std::uint64_t ID) const
        {
            auto Found = Lists.find(Type);
            if(Found == Lists.end() || !Found->second->Find(std::to_string(ID))) return nullptr;
            return Found->second->Current->Value;
        }
        void Add(Entity &Value)
        {
            const bool Mutable = dynamic_cast<Mutable_Entity*>(&Value) != nullptr;
            const bool Immutable = dynamic_cast<Immutable_Entity*>(&Value) != nullptr;
            if(Mutable == Immutable) throw std::runtime_error("Entity must derive from exactly one of Mutable_Entity or Immutable_Entity");
            if(Value.Type.empty()) throw std::runtime_error("Entity type cannot be empty");
            auto &Next = Next_ID[Value.Type];
            if(Next == 0) Next = 1;
            if(Value.ID == 0)
            {
                if(Next == std::numeric_limits<std::uint64_t>::max()) throw std::runtime_error("Entity IDs exhausted");
                while(Resolve(Value.Type, Next))
                {
                    if(Next == std::numeric_limits<std::uint64_t>::max()) throw std::runtime_error("Entity IDs exhausted");
                    ++Next;
                }
                Value.ID = Next;
            }
            if(Value.ID == std::numeric_limits<std::uint64_t>::max()) throw std::runtime_error("Entity ID outside supported range");
            if(Resolve(Value.Type, Value.ID)) throw std::runtime_error("Duplicate entity type/ID");
            if(Value.ID >= Next && Value.ID != std::numeric_limits<std::uint64_t>::max()) Next = Value.ID + 1;
            auto &List = Lists[Value.Type];
            if(!List) List = std::make_unique<Named_List<Entity*>>();
            List->Add_Node(std::to_string(Value.ID), &Value);
        }
        void Remove(Entity &Value)
        {
            auto Found = Lists.find(Value.Type);
            if(Found != Lists.end()) Found->second->Remove(std::to_string(Value.ID));
        }
    };
}
