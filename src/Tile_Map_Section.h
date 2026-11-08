#pragma once
#include "Entity_Registry.h"
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <vector>

namespace Appeal_World
{
    inline std::string File_Name(const std::string &Name)
    {
        if(Name.empty()) throw std::runtime_error("Section/type name cannot be empty");
        const char *Hex = "0123456789ABCDEF";
        std::string Result;
        // Prefix avoids Windows reserved device names; encoding prevents paths.
        Result = "Name_";
        for(unsigned char C : Name)
        {
            // Encode uppercase too: names differing only by case must remain
            // distinct on Windows filesystems.
            if((C >= 'a' && C <= 'z') ||
               (C >= '0' && C <= '9') || C == '_' || C == '-') Result += C;
            else { Result += '%'; Result += Hex[C >> 4]; Result += Hex[C & 15]; }
        }
        return Result;
    }

    class Tile_Map_Section
    {
        std::size_t Columns_, Rows_;
        std::vector<Entity*> Cells;
    public:
        std::string Name;
        Tile_Map_Section *Left = nullptr, *Right = nullptr, *Above = nullptr,
                         *Below = nullptr, *Front = nullptr, *Back = nullptr;
        // Only unresolved names live here; resolved links use the pointers.
        std::array<std::string, 6> Neighbor_Names;
        std::string Orientation = "Side_Scrolling";
        Vec3 Origin, Tile_Size = {1, 1, 1};

        Tile_Map_Section(std::string Name_, std::size_t Columns, std::size_t Rows)
            : Columns_(Columns), Rows_(Rows), Name(std::move(Name_))
        {
            if(Name.empty() || !Columns || !Rows || Columns > 1000000 / Rows)
                throw std::runtime_error("Section needs a name and 1..1000000 cells");
            Cells.resize(Columns * Rows, nullptr);
        }
        Tile_Map_Section(const Tile_Map_Section&) = delete;
        Tile_Map_Section &operator=(const Tile_Map_Section&) = delete;
        ~Tile_Map_Section() { for(auto *Value : Cells) if(Value) --Value->Tile_References; }
        std::size_t Columns() const { return Columns_; }
        std::size_t Rows() const { return Rows_; }
        Entity *At(std::size_t X, std::size_t Y) const
        {
            if(X >= Columns_ || Y >= Rows_) throw std::out_of_range("Tile coordinates outside section");
            return Cells[Y * Columns_ + X];
        }
        void Set(std::size_t X, std::size_t Y, Entity *Value)
        {
            Entity *Old = At(X, Y);
            if(Old == Value) return;
            if(Value && !Value->Is_Immutable() && Value->Tile_References)
                throw std::runtime_error("Only immutable entities may occupy multiple cells");
            if(Old) --Old->Tile_References;
            Cells[Y * Columns_ + X] = Value;
            if(Value) ++Value->Tile_References;
        }
        void Remove(Entity *Value)
        {
            for(auto &Cell : Cells) if(Cell && Cell == Value) { --Cell->Tile_References; Cell = nullptr; }
        }
        std::size_t References(Entity *Value) const
        {
            std::size_t Count = 0;
            for(auto *Cell : Cells) if(Cell == Value) ++Count;
            return Count;
        }
        void Replace(Tile_Map_Section &Other)
        {
            if(Name != Other.Name) throw std::runtime_error("Cannot replace a section with a different name");
            std::swap(Columns_, Other.Columns_); std::swap(Rows_, Other.Rows_); Cells.swap(Other.Cells);
            Orientation.swap(Other.Orientation); Neighbor_Names.swap(Other.Neighbor_Names);
            std::swap(Origin, Other.Origin); std::swap(Tile_Size, Other.Tile_Size);
            for(std::size_t I = 0; I < 6; ++I) std::swap(Neighbor(I), Other.Neighbor(I));
        }
        Tile_Map_Section *&Neighbor(std::size_t Direction)
        {
            switch(Direction)
            {
                case 0: return Left; case 1: return Right; case 2: return Above;
                case 3: return Below; case 4: return Front; case 5: return Back;
                default: throw std::out_of_range("Invalid neighbor direction");
            }
        }
        static std::size_t Direction(const std::string &Name)
        {
            const std::array<std::string, 6> Names = {"Left", "Right", "Above", "Below", "Front", "Back"};
            for(std::size_t I = 0; I < Names.size(); ++I) if(Names[I] == Name) return I;
            throw std::runtime_error("Direction must be Left, Right, Above, Below, Front, or Back");
        }
        Vec3 Cell_Position(std::size_t X, std::size_t Y) const
        {
            At(X, Y);
            if(Orientation == "3D") return {Origin.X + X * Tile_Size.X, Origin.Y, Origin.Z + Y * Tile_Size.Z};
            return {Origin.X + X * Tile_Size.X, Origin.Y + Y * Tile_Size.Y, Origin.Z};
        }
        void Save(const std::filesystem::path &Directory) const
        {
            std::filesystem::create_directories(Directory);
            std::ofstream Output(Directory / (File_Name(Name) + ".section"));
            if(!Output) throw std::runtime_error("Cannot save section " + Name);
            Write(Output);
        }
        void Write(std::ostream &Output) const
        {
            Output << std::setprecision(9) << "APPEAL_SECTION 1\n" << std::quoted(Name) << ' ' << Columns_ << ' ' << Rows_ << '\n'
                << std::quoted(Orientation) << '\n' << Origin.X << ' ' << Origin.Y << ' ' << Origin.Z << '\n'
                << Tile_Size.X << ' ' << Tile_Size.Y << ' ' << Tile_Size.Z << '\n';
            const std::array<Tile_Map_Section*, 6> Neighbors = {Left, Right, Above, Below, Front, Back};
            for(std::size_t I = 0; I < 6; ++I)
                Output << std::quoted(Neighbors[I] ? Neighbors[I]->Name : Neighbor_Names[I]) << '\n';
            for(auto *Value : Cells)
            {
                if(Value) Output << "1 " << std::quoted(Value->Type) << ' ' << Value->ID << '\n';
                else Output << "0\n";
            }
            if(!Output) throw std::runtime_error("Section write failed");
        }
        static std::unique_ptr<Tile_Map_Section> Load(const std::filesystem::path &Directory,
            const std::string &Name, const Entity_Registry &Entities, const Tile_Map_Section *Replacing = nullptr)
        {
            std::ifstream Input(Directory / (File_Name(Name) + ".section"));
            return Read(Input, Name, Entities, Replacing);
        }
        static std::unique_ptr<Tile_Map_Section> Read(std::istream &Input,
            const std::string &Name, const Entity_Registry &Entities, const Tile_Map_Section *Replacing = nullptr)
        {
            std::string Magic, Saved_Name;
            int Version = 0;
            std::size_t Columns = 0, Rows = 0;
            if(!(Input >> Magic >> Version >> std::quoted(Saved_Name) >> Columns >> Rows) ||
                Magic != "APPEAL_SECTION" || Version != 1 || Saved_Name != Name)
                throw std::runtime_error("Invalid/missing section " + Name);
            auto Result = std::make_unique<Tile_Map_Section>(Name, Columns, Rows);
            Input >> std::quoted(Result->Orientation) >> Result->Origin.X >> Result->Origin.Y >> Result->Origin.Z
                >> Result->Tile_Size.X >> Result->Tile_Size.Y >> Result->Tile_Size.Z;
            if((Result->Orientation != "Side_Scrolling" && Result->Orientation != "Top_Down" && Result->Orientation != "3D") ||
                !std::isfinite(Result->Origin.X) || !std::isfinite(Result->Origin.Y) || !std::isfinite(Result->Origin.Z) ||
                !std::isfinite(Result->Tile_Size.X) || !std::isfinite(Result->Tile_Size.Y) || !std::isfinite(Result->Tile_Size.Z) ||
                Result->Tile_Size.X <= 0 || Result->Tile_Size.Y <= 0 || Result->Tile_Size.Z <= 0)
                throw std::runtime_error("Invalid section geometry");
            for(auto &Neighbor : Result->Neighbor_Names) Input >> std::quoted(Neighbor);
            for(std::size_t Y = 0; Y < Rows; ++Y) for(std::size_t X = 0; X < Columns; ++X)
            {
                int Present = -1;
                Input >> Present;
                if(Present == 1)
                {
                    std::string Type; std::uint64_t ID = 0;
                    Input >> std::quoted(Type) >> ID;
                    Entity *Value = Entities.Resolve(Type, ID);
                    if(!Value) throw std::runtime_error("Unresolved entity " + Type + ":" + std::to_string(ID));
                    const std::size_t Replaced_References = Replacing ? Replacing->References(Value) : 0;
                    if(!Value->Is_Immutable() && Value->Tile_References > Replaced_References)
                        throw std::runtime_error("Interactive entity referenced more than once");
                    Result->Cells[Y * Columns + X] = Value;
                    ++Value->Tile_References;
                }
                else if(Present != 0) throw std::runtime_error("Invalid tile record");
                if(!Input) throw std::runtime_error("Incomplete section " + Name);
            }
            return Result;
        }
    };
}
