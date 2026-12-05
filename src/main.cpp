#include "Plugin.h"
#include "Data_Source.h"

void (*Create_Typed_Entity)(std::string Name, std::string Type, std::string ID, bool Immutable);
std::string (*Entity_Type)(std::string Name);
std::string (*Entity_ID)(std::string Name);
void (*Create_Section)(std::string Name, int Columns, int Rows);
void (*Delete_Section)(std::string Name);
void (*Set_Tile)(std::string Section, int X, int Y, std::string Entity_Name);
void (*Clear_Tile)(std::string Section, int X, int Y);
std::string (*Get_Tile)(std::string Section, int X, int Y, std::string Field);
void (*Connect_Sections)(std::string Name, std::string Direction, std::string Neighbor);
void (*Disconnect_Section)(std::string Name, std::string Direction);
std::string (*Get_Neighbor)(std::string Name, std::string Direction);
void (*Use_Section)(std::string Name);
void (*Set_Section_Position)(std::string Name, float X, float Y, float Z);
void (*Set_Tile_Size)(std::string Name, float X, float Y, float Z);
void (*Set_Section_Orientation)(std::string Name, std::string Orientation);
std::string (*Get_Section)(std::string Name, std::string Field);
void (*Save_Section)(std::string Name);
void (*Load_Section)(std::string Name);
void (*Set_Door_Destination)(std::string Name, std::string Section, float X, float Y, float Z);
std::string (*Get_Door_Destination)(std::string Name);

std::string (*Export_Level)();
void (*Import_Level)(std::string Data);

void (*Create_Actor)(std::string Name) = nullptr;
void (*Set_Actor_Mechanics)(std::string Name, std::string Set, bool Enabled) = nullptr;
std::string (*Get_Actor_Mechanics)(std::string Name, std::string Set) = nullptr;
void (*Set_Actor_Sprite)(std::string Name, std::string Role, std::string Asset) = nullptr;
std::string (*Get_Actor_Sprite)(std::string Name, std::string Role) = nullptr;
void (*Set_Actor_Model)(std::string Name, std::string Asset) = nullptr;
std::string (*Get_Actor_Model)(std::string Name) = nullptr;
void (*Create_Character)(std::string Name, std::string Actor_Name) = nullptr;
void (*Delete_Character)(std::string Name) = nullptr;
void (*Set_Character_Actor)(std::string Name, std::string Actor_Name) = nullptr;
std::string (*Get_Character_Actor)(std::string Name) = nullptr;
void (*Set_Character_Stat)(std::string Name, std::string Stat, double Value) = nullptr;
std::string (*Get_Character_Stat)(std::string Name, std::string Stat) = nullptr;
std::string (*Get_Character_Control)(std::string Name) = nullptr;
void (*Set_Character_Control)(std::string Name, std::string Mode) = nullptr;
void (*Set_AI_State)(std::string Name, std::string State) = nullptr;
std::string (*Get_AI_State)(std::string Name) = nullptr;
void (*Add_AI_Transition)(std::string Name, std::string From, std::string Event, std::string To) = nullptr;
std::string (*Send_AI_Event)(std::string Name, std::string Event) = nullptr;
void (*Begin_Cutscene)(std::string Name, std::string Sequence) = nullptr;
void (*End_Cutscene)(std::string Name) = nullptr;
std::string (*Get_Character_Sequence)(std::string Name) = nullptr;
void (*Update_Characters)(double Delta) = nullptr;
void (*Set_User_Path)(std::string Path) = nullptr;
void (*Create_User)(std::string ID, std::string Name) = nullptr;
void (*Load_User)(std::string ID) = nullptr;
void (*Save_User)(std::string ID) = nullptr;
void (*Set_User_Setting)(std::string ID, std::string Key, std::string Value) = nullptr;
std::string (*Get_User_Setting)(std::string ID, std::string Key) = nullptr;
void (*Set_User_Name)(std::string ID, std::string Name) = nullptr;
std::string (*Get_User_Name)(std::string ID) = nullptr;
void (*Create_Player)(std::string Name, std::string User_ID) = nullptr;
void (*Delete_Player)(std::string Name) = nullptr;
void (*Set_Player_User)(std::string Name, std::string User_ID) = nullptr;
std::string (*Get_Player_User)(std::string Name) = nullptr;
void (*Possess_Character)(std::string Name, std::string Character_Name) = nullptr;
std::string (*Get_Player_Character)(std::string Name) = nullptr;
std::string (*Get_Character_Player)(std::string Name) = nullptr;

Plugin Module;
bool Module_Debug = false;

void (*Debug)(bool Enable);
void (*Set_Paths)(std::string Resources);
void (*Create)(std::string Name);
void (*Open_Scene)(std::string Name);
void (*Load)(std::string Name);
void (*Load_Scene)(std::string Name);
void (*Save)(std::string Name);
void (*Save_Scene)(std::string Name);
void (*Switch)(std::string Name);
void (*Use_Scene)(std::string Name);
void (*Close_Scene)(std::string Name);
void (*Clear_Scene)(std::string Name);
void (*Update)(std::string Name);
void (*Draw)(std::string Name);
void (*Entity_Create)(std::string Name);
void (*Create_Entity)(std::string Name);
void (*Entity_Destroy)(std::string Name);
void (*Delete_Entity)(std::string Name);
void (*Clone_Entity)(std::string Source, std::string Target);
void (*Entity_Set_Active)(std::string Name, bool Active);
void (*Set_Active_Entity)(std::string Name);
void (*Entity_Set_Tag)(std::string Name, std::string Tag);
void (*Set_Position)(std::string Name, float X, float Y, float Z);
void (*Set_Location)(std::string Name, float X, float Y, float Z);
void (*Set_Rotation)(std::string Name, float X, float Y, float Z);
void (*Set_Orientation)(std::string Name, float X, float Y, float Z);
void (*Set_Scale)(std::string Name, float X, float Y, float Z);
void (*Move)(std::string Name, float X, float Y, float Z);
void (*Rotate)(std::string Name, float X, float Y, float Z);
void (*Add_Component)(std::string Entity, std::string Component);
void (*Remove_Component)(std::string Entity, std::string Component);
void (*Has_Component)(std::string Entity, std::string Component);
void (*List_Components)(std::string Entity);
void (*Set)(std::string Entity, std::string Key, std::string Value);
void (*Get)(std::string Entity, std::string Key);
void (*List_Entities)();
void (*Query)(std::string Tag);
void (*Pause)();
void (*Resume)();
void (*Set_Time_Scale)(float Scale);
void (*Emit_Event)(std::string Event);
void (*Clear_Events)();

template<typename T>
void Assign(std::string Name, T &Function)
{
    Module.Assign(Name, Function);
}

extern "C" void Init(std::string Name)
{
    Module.Load(Name);
    Assign("Create_Actor", Create_Actor);
    Assign("Set_Actor_Mechanics", Set_Actor_Mechanics);
    Assign("Get_Actor_Mechanics", Get_Actor_Mechanics);
    Assign("Set_Actor_Sprite", Set_Actor_Sprite);
    Assign("Get_Actor_Sprite", Get_Actor_Sprite);
    Assign("Set_Actor_Model", Set_Actor_Model);
    Assign("Get_Actor_Model", Get_Actor_Model);
    Assign("Create_Character", Create_Character);
    Assign("Delete_Character", Delete_Character);
    Assign("Set_Character_Actor", Set_Character_Actor);
    Assign("Get_Character_Actor", Get_Character_Actor);
    Assign("Set_Character_Stat", Set_Character_Stat);
    Assign("Get_Character_Stat", Get_Character_Stat);
    Assign("Get_Character_Control", Get_Character_Control);
    Assign("Set_Character_Control", Set_Character_Control);
    Assign("Set_AI_State", Set_AI_State);
    Assign("Get_AI_State", Get_AI_State);
    Assign("Add_AI_Transition", Add_AI_Transition);
    Assign("Send_AI_Event", Send_AI_Event);
    Assign("Begin_Cutscene", Begin_Cutscene);
    Assign("End_Cutscene", End_Cutscene);
    Assign("Get_Character_Sequence", Get_Character_Sequence);
    Assign("Update_Characters", Update_Characters);
    Assign("Set_User_Path", Set_User_Path);
    Assign("Create_User", Create_User);
    Assign("Load_User", Load_User);
    Assign("Save_User", Save_User);
    Assign("Set_User_Setting", Set_User_Setting);
    Assign("Get_User_Setting", Get_User_Setting);
    Assign("Set_User_Name", Set_User_Name);
    Assign("Get_User_Name", Get_User_Name);
    Assign("Create_Player", Create_Player);
    Assign("Delete_Player", Delete_Player);
    Assign("Set_Player_User", Set_Player_User);
    Assign("Get_Player_User", Get_Player_User);
    Assign("Possess_Character", Possess_Character);
    Assign("Get_Player_Character", Get_Player_Character);
    Assign("Get_Character_Player", Get_Character_Player);
    Assign("Export_Level", Export_Level);
    Assign("Import_Level", Import_Level);
    Assign("Debug", Debug);
    Assign("Set_Paths", Set_Paths);
    Assign("Create", Create);
    Assign("Open_Scene", Open_Scene);
    Assign("Load", Load);
    Assign("Load_Scene", Load_Scene);
    Assign("Save", Save);
    Assign("Save_Scene", Save_Scene);
    Assign("Switch", Switch);
    Assign("Use_Scene", Use_Scene);
    Assign("Close_Scene", Close_Scene);
    Assign("Clear_Scene", Clear_Scene);
    Assign("Update", Update);
    Assign("Draw", Draw);
    Assign("Entity_Create", Entity_Create);
    Assign("Create_Entity", Create_Entity);
    Assign("Entity_Destroy", Entity_Destroy);
    Assign("Delete_Entity", Delete_Entity);
    Assign("Clone_Entity", Clone_Entity);
    Assign("Entity_Set_Active", Entity_Set_Active);
    Assign("Set_Active_Entity", Set_Active_Entity);
    Assign("Entity_Set_Tag", Entity_Set_Tag);
    Assign("Set_Position", Set_Position);
    Assign("Set_Location", Set_Location);
    Assign("Set_Rotation", Set_Rotation);
    Assign("Set_Orientation", Set_Orientation);
    Assign("Set_Scale", Set_Scale);
    Assign("Move", Move);
    Assign("Rotate", Rotate);
    Assign("Add_Component", Add_Component);
    Assign("Remove_Component", Remove_Component);
    Assign("Has_Component", Has_Component);
    Assign("List_Components", List_Components);
    Assign("Set", Set);
    Assign("Get", Get);
    Assign("List_Entities", List_Entities);
    Assign("Query", Query);
    Assign("Pause", Pause);
    Assign("Resume", Resume);
    Assign("Set_Time_Scale", Set_Time_Scale);
    Assign("Emit_Event", Emit_Event);
    Assign("Clear_Events", Clear_Events);
    Assign("Create_Typed_Entity", Create_Typed_Entity);
    Assign("Entity_Type", Entity_Type);
    Assign("Entity_ID", Entity_ID);
    Assign("Create_Section", Create_Section);
    Assign("Delete_Section", Delete_Section);
    Assign("Set_Tile", Set_Tile);
    Assign("Clear_Tile", Clear_Tile);
    Assign("Get_Tile", Get_Tile);
    Assign("Connect_Sections", Connect_Sections);
    Assign("Disconnect_Section", Disconnect_Section);
    Assign("Get_Neighbor", Get_Neighbor);
    Assign("Use_Section", Use_Section);
    Assign("Set_Section_Position", Set_Section_Position);
    Assign("Set_Tile_Size", Set_Tile_Size);
    Assign("Set_Section_Orientation", Set_Section_Orientation);
    Assign("Get_Section", Get_Section);
    Assign("Save_Section", Save_Section);
    Assign("Load_Section", Load_Section);
    Assign("Set_Door_Destination", Set_Door_Destination);
    Assign("Get_Door_Destination", Get_Door_Destination);
}

extern "C" void Interpreter(Data_Source *Data)
{
    std::string Command;
    *Data >> Command;

    if(Command == "Export_Level")
    {
        if(!Export_Level) throw std::runtime_error("World plugin does not support Export_Level");
        Data->Return_Value(Export_Level());
    }
    else if(Command == "Import_Level")
    {
        std::string Snapshot;
        *Data >> Snapshot;
        if(!Import_Level) throw std::runtime_error("World plugin does not support Import_Level");
        Import_Level(Snapshot);
    }
    else if(Command == "Create_Actor")
    {
        std::string Name;
        *Data >> Name;
        if(!Create_Actor) throw std::runtime_error("World plugin does not support Create_Actor");
        Create_Actor(Name);
    }
    else if(Command == "Set_Actor_Mechanics")
    {
        std::string Name;
        *Data >> Name;
        std::string Set;
        *Data >> Set;
        bool Enabled;
        *Data >> Enabled;
        if(!Set_Actor_Mechanics) throw std::runtime_error("World plugin does not support Set_Actor_Mechanics");
        Set_Actor_Mechanics(Name, Set, Enabled);
    }
    else if(Command == "Get_Actor_Mechanics")
    {
        std::string Name;
        *Data >> Name;
        std::string Set;
        *Data >> Set;
        if(!Get_Actor_Mechanics) throw std::runtime_error("World plugin does not support Get_Actor_Mechanics");
        Data->Return_Value(Get_Actor_Mechanics(Name, Set));
    }
    else if(Command == "Set_Actor_Sprite")
    {
        std::string Name;
        *Data >> Name;
        std::string Role;
        *Data >> Role;
        std::string Asset;
        *Data >> Asset;
        if(!Set_Actor_Sprite) throw std::runtime_error("World plugin does not support Set_Actor_Sprite");
        Set_Actor_Sprite(Name, Role, Asset);
    }
    else if(Command == "Get_Actor_Sprite")
    {
        std::string Name;
        *Data >> Name;
        std::string Role;
        *Data >> Role;
        if(!Get_Actor_Sprite) throw std::runtime_error("World plugin does not support Get_Actor_Sprite");
        Data->Return_Value(Get_Actor_Sprite(Name, Role));
    }
    else if(Command == "Set_Actor_Model")
    {
        std::string Name;
        *Data >> Name;
        std::string Asset;
        *Data >> Asset;
        if(!Set_Actor_Model) throw std::runtime_error("World plugin does not support Set_Actor_Model");
        Set_Actor_Model(Name, Asset);
    }
    else if(Command == "Get_Actor_Model")
    {
        std::string Name;
        *Data >> Name;
        if(!Get_Actor_Model) throw std::runtime_error("World plugin does not support Get_Actor_Model");
        Data->Return_Value(Get_Actor_Model(Name));
    }
    else if(Command == "Create_Character")
    {
        std::string Name;
        *Data >> Name;
        std::string Actor_Name;
        *Data >> Actor_Name;
        if(!Create_Character) throw std::runtime_error("World plugin does not support Create_Character");
        Create_Character(Name, Actor_Name);
    }
    else if(Command == "Delete_Character")
    {
        std::string Name;
        *Data >> Name;
        if(!Delete_Character) throw std::runtime_error("World plugin does not support Delete_Character");
        Delete_Character(Name);
    }
    else if(Command == "Set_Character_Actor")
    {
        std::string Name;
        *Data >> Name;
        std::string Actor_Name;
        *Data >> Actor_Name;
        if(!Set_Character_Actor) throw std::runtime_error("World plugin does not support Set_Character_Actor");
        Set_Character_Actor(Name, Actor_Name);
    }
    else if(Command == "Get_Character_Actor")
    {
        std::string Name;
        *Data >> Name;
        if(!Get_Character_Actor) throw std::runtime_error("World plugin does not support Get_Character_Actor");
        Data->Return_Value(Get_Character_Actor(Name));
    }
    else if(Command == "Set_Character_Stat")
    {
        std::string Name;
        *Data >> Name;
        std::string Stat;
        *Data >> Stat;
        double Value;
        *Data >> Value;
        if(!Set_Character_Stat) throw std::runtime_error("World plugin does not support Set_Character_Stat");
        Set_Character_Stat(Name, Stat, Value);
    }
    else if(Command == "Get_Character_Stat")
    {
        std::string Name;
        *Data >> Name;
        std::string Stat;
        *Data >> Stat;
        if(!Get_Character_Stat) throw std::runtime_error("World plugin does not support Get_Character_Stat");
        Data->Return_Value(Get_Character_Stat(Name, Stat));
    }
    else if(Command == "Get_Character_Control")
    {
        std::string Name;
        *Data >> Name;
        if(!Get_Character_Control) throw std::runtime_error("World plugin does not support Get_Character_Control");
        Data->Return_Value(Get_Character_Control(Name));
    }
    else if(Command == "Set_Character_Control")
    {
        std::string Name;
        *Data >> Name;
        std::string Mode;
        *Data >> Mode;
        if(!Set_Character_Control) throw std::runtime_error("World plugin does not support Set_Character_Control");
        Set_Character_Control(Name, Mode);
    }
    else if(Command == "Set_AI_State")
    {
        std::string Name;
        *Data >> Name;
        std::string State;
        *Data >> State;
        if(!Set_AI_State) throw std::runtime_error("World plugin does not support Set_AI_State");
        Set_AI_State(Name, State);
    }
    else if(Command == "Get_AI_State")
    {
        std::string Name;
        *Data >> Name;
        if(!Get_AI_State) throw std::runtime_error("World plugin does not support Get_AI_State");
        Data->Return_Value(Get_AI_State(Name));
    }
    else if(Command == "Add_AI_Transition")
    {
        std::string Name;
        *Data >> Name;
        std::string From;
        *Data >> From;
        std::string Event;
        *Data >> Event;
        std::string To;
        *Data >> To;
        if(!Add_AI_Transition) throw std::runtime_error("World plugin does not support Add_AI_Transition");
        Add_AI_Transition(Name, From, Event, To);
    }
    else if(Command == "Send_AI_Event")
    {
        std::string Name;
        *Data >> Name;
        std::string Event;
        *Data >> Event;
        if(!Send_AI_Event) throw std::runtime_error("World plugin does not support Send_AI_Event");
        Data->Return_Value(Send_AI_Event(Name, Event));
    }
    else if(Command == "Begin_Cutscene")
    {
        std::string Name;
        *Data >> Name;
        std::string Sequence;
        *Data >> Sequence;
        if(!Begin_Cutscene) throw std::runtime_error("World plugin does not support Begin_Cutscene");
        Begin_Cutscene(Name, Sequence);
    }
    else if(Command == "End_Cutscene")
    {
        std::string Name;
        *Data >> Name;
        if(!End_Cutscene) throw std::runtime_error("World plugin does not support End_Cutscene");
        End_Cutscene(Name);
    }
    else if(Command == "Get_Character_Sequence")
    {
        std::string Name;
        *Data >> Name;
        if(!Get_Character_Sequence) throw std::runtime_error("World plugin does not support Get_Character_Sequence");
        Data->Return_Value(Get_Character_Sequence(Name));
    }
    else if(Command == "Update_Characters")
    {
        double Delta;
        *Data >> Delta;
        if(!Update_Characters) throw std::runtime_error("World plugin does not support Update_Characters");
        Update_Characters(Delta);
    }
    else if(Command == "Set_User_Path")
    {
        std::string Path;
        *Data >> Path;
        if(!Set_User_Path) throw std::runtime_error("World plugin does not support Set_User_Path");
        Set_User_Path(Path);
    }
    else if(Command == "Create_User")
    {
        std::string ID;
        *Data >> ID;
        std::string Name;
        *Data >> Name;
        if(!Create_User) throw std::runtime_error("World plugin does not support Create_User");
        Create_User(ID, Name);
    }
    else if(Command == "Load_User")
    {
        std::string ID;
        *Data >> ID;
        if(!Load_User) throw std::runtime_error("World plugin does not support Load_User");
        Load_User(ID);
    }
    else if(Command == "Save_User")
    {
        std::string ID;
        *Data >> ID;
        if(!Save_User) throw std::runtime_error("World plugin does not support Save_User");
        Save_User(ID);
    }
    else if(Command == "Set_User_Setting")
    {
        std::string ID;
        *Data >> ID;
        std::string Key;
        *Data >> Key;
        std::string Value;
        *Data >> Value;
        if(!Set_User_Setting) throw std::runtime_error("World plugin does not support Set_User_Setting");
        Set_User_Setting(ID, Key, Value);
    }
    else if(Command == "Get_User_Setting")
    {
        std::string ID;
        *Data >> ID;
        std::string Key;
        *Data >> Key;
        if(!Get_User_Setting) throw std::runtime_error("World plugin does not support Get_User_Setting");
        Data->Return_Value(Get_User_Setting(ID, Key));
    }
    else if(Command == "Set_User_Name")
    {
        std::string ID;
        *Data >> ID;
        std::string Name;
        *Data >> Name;
        if(!Set_User_Name) throw std::runtime_error("World plugin does not support Set_User_Name");
        Set_User_Name(ID, Name);
    }
    else if(Command == "Get_User_Name")
    {
        std::string ID;
        *Data >> ID;
        if(!Get_User_Name) throw std::runtime_error("World plugin does not support Get_User_Name");
        Data->Return_Value(Get_User_Name(ID));
    }
    else if(Command == "Create_Player")
    {
        std::string Name;
        *Data >> Name;
        std::string User_ID;
        *Data >> User_ID;
        if(!Create_Player) throw std::runtime_error("World plugin does not support Create_Player");
        Create_Player(Name, User_ID);
    }
    else if(Command == "Delete_Player")
    {
        std::string Name;
        *Data >> Name;
        if(!Delete_Player) throw std::runtime_error("World plugin does not support Delete_Player");
        Delete_Player(Name);
    }
    else if(Command == "Set_Player_User")
    {
        std::string Name;
        *Data >> Name;
        std::string User_ID;
        *Data >> User_ID;
        if(!Set_Player_User) throw std::runtime_error("World plugin does not support Set_Player_User");
        Set_Player_User(Name, User_ID);
    }
    else if(Command == "Get_Player_User")
    {
        std::string Name;
        *Data >> Name;
        if(!Get_Player_User) throw std::runtime_error("World plugin does not support Get_Player_User");
        Data->Return_Value(Get_Player_User(Name));
    }
    else if(Command == "Possess_Character")
    {
        std::string Name;
        *Data >> Name;
        std::string Character_Name;
        *Data >> Character_Name;
        if(!Possess_Character) throw std::runtime_error("World plugin does not support Possess_Character");
        Possess_Character(Name, Character_Name);
    }
    else if(Command == "Get_Player_Character")
    {
        std::string Name;
        *Data >> Name;
        if(!Get_Player_Character) throw std::runtime_error("World plugin does not support Get_Player_Character");
        Data->Return_Value(Get_Player_Character(Name));
    }
    else if(Command == "Get_Character_Player")
    {
        std::string Name;
        *Data >> Name;
        if(!Get_Character_Player) throw std::runtime_error("World plugin does not support Get_Character_Player");
        Data->Return_Value(Get_Character_Player(Name));
    }
    else if(Command == "Init")
    {
        std::string Name;
        *Data >> Name;
        Init(Name);
    }
    else if(Command == "Create_Typed_Entity")
    {
        std::string Name;
        std::string Type;
        std::string ID;
        bool Immutable;
        *Data >> Name;
        *Data >> Type;
        *Data >> ID;
        *Data >> Immutable;
        Create_Typed_Entity(Name, Type, ID, Immutable);
    }
    else if(Command == "Entity_Type")
    {
        std::string Name;
        *Data >> Name;
        Data->Return_Value(Entity_Type(Name));
    }
    else if(Command == "Entity_ID")
    {
        std::string Name;
        *Data >> Name;
        Data->Return_Value(Entity_ID(Name));
    }
    else if(Command == "Create_Section")
    {
        std::string Name;
        int Columns;
        int Rows;
        *Data >> Name;
        *Data >> Columns;
        *Data >> Rows;
        Create_Section(Name, Columns, Rows);
    }
    else if(Command == "Delete_Section")
    {
        std::string Name;
        *Data >> Name;
        Delete_Section(Name);
    }
    else if(Command == "Set_Tile")
    {
        std::string Section;
        int X;
        int Y;
        std::string Entity_Name;
        *Data >> Section;
        *Data >> X;
        *Data >> Y;
        *Data >> Entity_Name;
        Set_Tile(Section, X, Y, Entity_Name);
    }
    else if(Command == "Clear_Tile")
    {
        std::string Section;
        int X;
        int Y;
        *Data >> Section;
        *Data >> X;
        *Data >> Y;
        Clear_Tile(Section, X, Y);
    }
    else if(Command == "Get_Tile")
    {
        std::string Section;
        int X;
        int Y;
        std::string Field;
        *Data >> Section;
        *Data >> X;
        *Data >> Y;
        *Data >> Field;
        Data->Return_Value(Get_Tile(Section, X, Y, Field));
    }
    else if(Command == "Connect_Sections")
    {
        std::string Name;
        std::string Direction;
        std::string Neighbor;
        *Data >> Name;
        *Data >> Direction;
        *Data >> Neighbor;
        Connect_Sections(Name, Direction, Neighbor);
    }
    else if(Command == "Disconnect_Section")
    {
        std::string Name;
        std::string Direction;
        *Data >> Name;
        *Data >> Direction;
        Disconnect_Section(Name, Direction);
    }
    else if(Command == "Get_Neighbor")
    {
        std::string Name;
        std::string Direction;
        *Data >> Name;
        *Data >> Direction;
        Data->Return_Value(Get_Neighbor(Name, Direction));
    }
    else if(Command == "Use_Section")
    {
        std::string Name;
        *Data >> Name;
        Use_Section(Name);
    }
    else if(Command == "Set_Section_Position")
    {
        std::string Name;
        float X;
        float Y;
        float Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Set_Section_Position(Name, X, Y, Z);
    }
    else if(Command == "Set_Tile_Size")
    {
        std::string Name;
        float X;
        float Y;
        float Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Set_Tile_Size(Name, X, Y, Z);
    }
    else if(Command == "Set_Section_Orientation")
    {
        std::string Name;
        std::string Orientation;
        *Data >> Name;
        *Data >> Orientation;
        Set_Section_Orientation(Name, Orientation);
    }
    else if(Command == "Get_Section")
    {
        std::string Name;
        std::string Field;
        *Data >> Name;
        *Data >> Field;
        Data->Return_Value(Get_Section(Name, Field));
    }
    else if(Command == "Save_Section")
    {
        std::string Name;
        *Data >> Name;
        Save_Section(Name);
    }
    else if(Command == "Load_Section")
    {
        std::string Name;
        *Data >> Name;
        Load_Section(Name);
    }
    else if(Command == "Set_Door_Destination")
    {
        std::string Name;
        std::string Section;
        float X;
        float Y;
        float Z;
        *Data >> Name;
        *Data >> Section;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Set_Door_Destination(Name, Section, X, Y, Z);
    }
    else if(Command == "Get_Door_Destination")
    {
        std::string Name;
        *Data >> Name;
        Data->Return_Value(Get_Door_Destination(Name));
    }
    else if(Command == "Debug")
    {
        std::string Value;
        *Data >> Value;
        if(Value == "1" || Value == "On" || Value == "on" || Value == "True" || Value == "true")
        {
            Module_Debug = true;
        }
        else if(Value == "0" || Value == "Off" || Value == "off" || Value == "False" || Value == "false")
        {
            Module_Debug = false;
        }
        if(Debug != nullptr) Debug(Module_Debug);
    }
    else if(Command == "Set_Paths")
    {
        std::string Resources;
        *Data >> Resources;
        Set_Paths(Resources);
    }
    else if(Command == "Create")
    {
        std::string Name;
        *Data >> Name;
        Create(Name);
    }
    else if(Command == "Open_Scene")
    {
        std::string Name;
        *Data >> Name;
        Open_Scene(Name);
    }
    else if(Command == "Load")
    {
        std::string Name;
        *Data >> Name;
        Load(Name);
    }
    else if(Command == "Load_Scene")
    {
        std::string Name;
        *Data >> Name;
        Load_Scene(Name);
    }
    else if(Command == "Save")
    {
        std::string Name;
        *Data >> Name;
        Save(Name);
    }
    else if(Command == "Save_Scene")
    {
        std::string Name;
        *Data >> Name;
        Save_Scene(Name);
    }
    else if(Command == "Switch")
    {
        std::string Name;
        *Data >> Name;
        Switch(Name);
    }
    else if(Command == "Use_Scene")
    {
        std::string Name;
        *Data >> Name;
        Use_Scene(Name);
    }
    else if(Command == "Close_Scene")
    {
        std::string Name;
        *Data >> Name;
        Close_Scene(Name);
    }
    else if(Command == "Clear_Scene")
    {
        std::string Name;
        *Data >> Name;
        Clear_Scene(Name);
    }
    else if(Command == "Update")
    {
        std::string Name;
        *Data >> Name;
        Update(Name);
    }
    else if(Command == "Draw")
    {
        std::string Name;
        *Data >> Name;
        Draw(Name);
    }
    else if(Command == "Entity_Create")
    {
        std::string Name;
        *Data >> Name;
        Entity_Create(Name);
    }
    else if(Command == "Create_Entity")
    {
        std::string Name;
        *Data >> Name;
        Create_Entity(Name);
    }
    else if(Command == "Entity_Destroy")
    {
        std::string Name;
        *Data >> Name;
        Entity_Destroy(Name);
    }
    else if(Command == "Delete_Entity")
    {
        std::string Name;
        *Data >> Name;
        Delete_Entity(Name);
    }
    else if(Command == "Clone_Entity")
    {
        std::string Source, Target;
        *Data >> Source;
        *Data >> Target;
        Clone_Entity(Source, Target);
    }
    else if(Command == "Entity_Set_Active")
    {
        std::string Name;
        bool Active;
        *Data >> Name;
        *Data >> Active;
        Entity_Set_Active(Name, Active);
    }
    else if(Command == "Set_Active_Entity")
    {
        std::string Name;
        *Data >> Name;
        Set_Active_Entity(Name);
    }
    else if(Command == "Entity_Set_Tag")
    {
        std::string Name, Tag;
        *Data >> Name;
        *Data >> Tag;
        Entity_Set_Tag(Name, Tag);
    }
    else if(Command == "Set_Position")
    {
        std::string Name;
        float X, Y, Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Set_Position(Name, X, Y, Z);
    }
    else if(Command == "Set_Location")
    {
        std::string Name;
        float X, Y, Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Set_Location(Name, X, Y, Z);
    }
    else if(Command == "Set_Rotation")
    {
        std::string Name;
        float X, Y, Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Set_Rotation(Name, X, Y, Z);
    }
    else if(Command == "Set_Orientation")
    {
        std::string Name;
        float X, Y, Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Set_Orientation(Name, X, Y, Z);
    }
    else if(Command == "Set_Scale")
    {
        std::string Name;
        float X, Y, Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Set_Scale(Name, X, Y, Z);
    }
    else if(Command == "Move")
    {
        std::string Name;
        float X, Y, Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Move(Name, X, Y, Z);
    }
    else if(Command == "Rotate")
    {
        std::string Name;
        float X, Y, Z;
        *Data >> Name;
        *Data >> X;
        *Data >> Y;
        *Data >> Z;
        Rotate(Name, X, Y, Z);
    }
    else if(Command == "Add_Component")
    {
        std::string Entity, Component;
        *Data >> Entity;
        *Data >> Component;
        Add_Component(Entity, Component);
    }
    else if(Command == "Remove_Component")
    {
        std::string Entity, Component;
        *Data >> Entity;
        *Data >> Component;
        Remove_Component(Entity, Component);
    }
    else if(Command == "Has_Component")
    {
        std::string Entity, Component;
        *Data >> Entity;
        *Data >> Component;
        Has_Component(Entity, Component);
    }
    else if(Command == "List_Components")
    {
        std::string Entity;
        *Data >> Entity;
        List_Components(Entity);
    }
    else if(Command == "Set")
    {
        std::string Entity, Key, Value;
        *Data >> Entity;
        *Data >> Key;
        *Data >> Value;
        Set(Entity, Key, Value);
    }
    else if(Command == "Get")
    {
        std::string Entity, Key;
        *Data >> Entity;
        *Data >> Key;
        Get(Entity, Key);
    }
    else if(Command == "List_Entities")
    {
        List_Entities();
    }
    else if(Command == "Query")
    {
        std::string Tag;
        *Data >> Tag;
        Query(Tag);
    }
    else if(Command == "Pause")
    {
        Pause();
    }
    else if(Command == "Resume")
    {
        Resume();
    }
    else if(Command == "Set_Time_Scale")
    {
        float Scale;
        *Data >> Scale;
        Set_Time_Scale(Scale);
    }
    else if(Command == "Emit_Event")
    {
        std::string Event;
        *Data >> Event;
        Emit_Event(Event);
    }
    else if(Command == "Clear_Events")
    {
        Clear_Events();
    }
    else
    {
        if(Module_Debug) std::cout << "\tError: " << Command << " not found in World Dictionary" << std::endl;
    }
}

extern "C" void Shutdown()
{
    Module.Unload();
}
