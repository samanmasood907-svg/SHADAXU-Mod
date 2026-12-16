#include <windows.h>
#include <vector>
#include <string>
#include <fstream>
#include <cmath>

typedef unsigned long DWORD;
typedef int Ped;
typedef int Player;
typedef int Blip;
typedef unsigned int Hash;

extern "C" {
    __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
    __declspec(dllimport) void scriptUnregister(HMODULE module);
    __declspec(dllimport) void scriptWait(DWORD time);
    __declspec(dllimport) void nativeInit(unsigned long long hash);
    __declspec(dllimport) void nativePush64(unsigned long long val);
    __declspec(dllimport) unsigned long long* nativeCall();
}

template <typename T>
T invoke(unsigned long long hash) {
    nativeInit(hash);
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1>
T invoke(unsigned long long hash, A1 a1) {
    nativeInit(hash);
    nativePush64(static_cast<unsigned long long>(a1));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2>
T invoke(unsigned long long hash, A1 a1, A2 a2) {
    nativeInit(hash);
    nativePush64(static_cast<unsigned long long>(a1));
    nativePush64(static_cast<unsigned long long>(a2));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2, typename A3>
T invoke(unsigned long long hash, A1 a1, A2 a2, A3 a3) {
    nativeInit(hash);
    nativePush64(static_cast<unsigned long long>(a1));
    nativePush64(static_cast<unsigned long long>(a2));
    nativePush64(static_cast<unsigned long long>(a3));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2, typename A3, typename A4>
T invoke(unsigned long long hash, A1 a1, A2 a2, A3 a3, A4 a4) {
    nativeInit(hash);
    nativePush64(static_cast<unsigned long long>(a1));
    nativePush64(static_cast<unsigned long long>(a2));
    nativePush64(static_cast<unsigned long long>(a3));
    nativePush64(static_cast<unsigned long long>(a4));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2, typename A3, typename A4, typename A5>
T invoke(unsigned long long hash, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5) {
    nativeInit(hash);
    nativePush64(static_cast<unsigned long long>(a1));
    nativePush64(static_cast<unsigned long long>(a2));
    nativePush64(static_cast<unsigned long long>(a3));
    nativePush64(static_cast<unsigned long long>(a4));
    nativePush64(static_cast<unsigned long long>(a5));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2, typename A3, typename A4, typename A5, typename A6, typename A7, typename A8>
T invoke(unsigned long long hash, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8) {
    nativeInit(hash);
    nativePush64(static_cast<unsigned long long>(a1));
    nativePush64(static_cast<unsigned long long>(a2));
    nativePush64(static_cast<unsigned long long>(a3));
    nativePush64(static_cast<unsigned long long>(a4));
    nativePush64(static_cast<unsigned long long>(a5));
    nativePush64(static_cast<unsigned long long>(a6));
    nativePush64(static_cast<unsigned long long>(a7));
    nativePush64(static_cast<unsigned long long>(a8));
    return *reinterpret_cast<T*>(nativeCall());
}

struct Vector3 {
    float x;
    DWORD _padX;
    float y;
    DWORD _padY;
    float z;
    DWORD _padZ;
};

const unsigned long long PLAYER_PED_ID = 0xD80958FC74E988A6;
const unsigned long long PLAYER_ID = 0x4F8644AF03D0E0D6;
const unsigned long long SET_PED_COMPONENT_VARIATION = 0x262B14F48D29DE80;
const unsigned long long REMOVE_ALL_PED_WEAPONS = 0xF25DF915FA38C5F3;
const unsigned long long GIVE_WEAPON_TO_PED = 0xBF0FD6E56C964FCB;
const unsigned long long SET_PED_ARMOUR = 0xCEA04D83135264CC;
const unsigned long long SET_ENTITY_HEALTH = 0x6B76DC1F3AE6E6A3;
const unsigned long long GET_ENTITY_HEALTH = 0xEEF059FAD016D209;
const unsigned long long SET_ENTITY_COORDS = 0x06843DA7060A026B;
const unsigned long long SET_ENTITY_HEADING = 0x8E2530AA8ADA980E;
const unsigned long long GET_ENTITY_COORDS = 0x3FEF770D40960D5A;
const unsigned long long IS_ENTITY_DEAD = 0x5F9532F3B5CC2551;
const unsigned long long DRAW_RECT = 0x3A618A217E5154F0;
const unsigned long long DRAW_MARKER = 0x28477EC23D892089;
const unsigned long long SET_TEXT_FONT = 0x66E0276CC5F6B9DA;
const unsigned long long SET_TEXT_SCALE = 0x07C837F9A01C34C9;
const unsigned long long SET_TEXT_COLOUR = 0xBE6B23FFA53FB442;
const unsigned long long SET_TEXT_CENTRE = 0xC02F4DBFB51D988B;
const unsigned long long BEGIN_TEXT_COMMAND_DISPLAY_TEXT = 0x25FBB336DF1804CB;
const unsigned long long ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME = 0x6C188BE134E074AA;
const unsigned long long END_TEXT_COMMAND_DISPLAY_TEXT = 0xCD015E5BB0D96A57;
const unsigned long long IS_CONTROL_JUST_PRESSED = 0x580417101DDB492F;
const unsigned long long SET_PLAYER_HEALTH_RECHARGE_MULTIPLIER = 0x5DB660B38DD98A31;
const unsigned long long NETWORK_SPENT_CASH_DROP = 0x289016EC778D60E0;
const unsigned long long REQUEST_IPL = 0x41B4893843BBDB74;
const unsigned long long REMOVE_IPL = 0xEE6C5AD3ECE0A82D;
const unsigned long long ADD_BLIP_FOR_COORD = 0x5A039BB0BCA604B6;
const unsigned long long SET_BLIP_SPRITE = 0xDF735600A4696DAF;
const unsigned long long SET_BLIP_COLOUR = 0x03D7FB09E75D6B7E;
const unsigned long long SET_BLIP_SCALE = 0xD38744167B2FA257;
const unsigned long long SET_BLIP_AS_SHORT_RANGE = 0xBE8BE4FE60E27B72;
const unsigned long long BEGIN_TEXT_COMMAND_SET_BLIP_NAME = 0xF9113A30DE5C6670;
const unsigned long long END_TEXT_COMMAND_SET_BLIP_NAME = 0xBC38B49BCB83BC9B;

// Inside Pillbox Hill Hospital (Main Lobby)
const float HOSP_SPAWN_X = 319.8f;
const float HOSP_SPAWN_Y = -580.8f;
const float HOSP_SPAWN_Z = 43.3f;
const float HOSP_SPAWN_HEADING = 70.0f;

// Red Circle Healing Zone (Inside Hospital Lobby)
const float HEAL_ZONE_X = 313.5f;
const float HEAL_ZONE_Y = -578.5f;
const float HEAL_ZONE_Z = 42.3f;

int savedRole = -1;
bool menuOpen = false;
bool wasDead = false;
bool injuredAfterDeath = false;
int selectedIndex = 0;
Blip hospitalBlip = 0;
const std::vector<std::string> roles = { "POLICE", "GANG", "ARMY", "CIVILIAN" };
const char* SAVE_FILE = "shadaxu_role.txt";

unsigned long long FloatToU64(float f) {
    unsigned int u = *reinterpret_cast<unsigned int*>(&f);
    return static_cast<unsigned long long>(u);
}

void DrawRect2D(float x, float y, float width, float height, int r, int g, int b, int a) {
    nativeInit(DRAW_RECT);
    nativePush64(FloatToU64(x));
    nativePush64(FloatToU64(y));
    nativePush64(FloatToU64(width));
    nativePush64(FloatToU64(height));
    nativePush64(r);
    nativePush64(g);
    nativePush64(b);
    nativePush64(a);
    nativeCall();
}

void LoadHospitalInterior() {
    invoke<int>(REMOVE_IPL, "rc12b_fixed");
    invoke<int>(REMOVE_IPL, "rc12b_destroyed");
    invoke<int>(REMOVE_IPL, "rc12b_hospitalinterior_lod");
    invoke<int>(REQUEST_IPL, "rc12b_default");
    invoke<int>(REQUEST_IPL, "rc12b_hospitalinterior");
}

void CreateMedicBlip() {
    nativeInit(ADD_BLIP_FOR_COORD);
    nativePush64(FloatToU64(HEAL_ZONE_X));
    nativePush64(FloatToU64(HEAL_ZONE_Y));
    nativePush64(FloatToU64(HEAL_ZONE_Z));
    hospitalBlip = *reinterpret_cast<Blip*>(nativeCall());

    invoke<int>(SET_BLIP_SPRITE, hospitalBlip, 61);
    invoke<int>(SET_BLIP_COLOUR, hospitalBlip, 1);
    nativeInit(SET_BLIP_SCALE);
    nativePush64(hospitalBlip);
    nativePush64(FloatToU64(0.9f));
    nativeCall();
    invoke<int>(SET_BLIP_AS_SHORT_RANGE, hospitalBlip, 0);

    invoke<int>(BEGIN_TEXT_COMMAND_SET_BLIP_NAME, "STRING");
    invoke<int>(ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME, "Hospital / Medic");
    invoke<int>(END_TEXT_COMMAND_SET_BLIP_NAME, hospitalBlip);
}

void DrawMarker3D(int type, float x, float y, float z, float scaleX, float scaleY, float scaleZ, int r, int g, int b, int a) {
    nativeInit(DRAW_MARKER);
    nativePush64(type);
    nativePush64(FloatToU64(x));
    nativePush64(FloatToU64(y));
    nativePush64(FloatToU64(z));
    nativePush64(FloatToU64(0.0f));
    nativePush64(FloatToU64(0.0f));
    nativePush64(FloatToU64(0.0f));
    nativePush64(FloatToU64(0.0f));
    nativePush64(FloatToU64(0.0f));
    nativePush64(FloatToU64(0.0f));
    nativePush64(FloatToU64(scaleX));
    nativePush64(FloatToU64(scaleY));
    nativePush64(FloatToU64(scaleZ));
    nativePush64(r);
    nativePush64(g);
    nativePush64(b);
    nativePush64(a);
    nativePush64(0);
    nativePush64(0);
    nativePush64(2);
    nativePush64(0);
    nativePush64(0);
    nativePush64(0);
    nativePush64(0);
    nativeCall();
}

void TeleportEntity(Ped ped, float x, float y, float z, float heading) {
    nativeInit(SET_ENTITY_COORDS);
    nativePush64(ped);
    nativePush64(FloatToU64(x));
    nativePush64(FloatToU64(y));
    nativePush64(FloatToU64(z));
    nativePush64(1);
    nativePush64(0);
    nativePush64(0);
    nativePush64(1);
    nativeCall();

    nativeInit(SET_ENTITY_HEADING);
    nativePush64(ped);
    nativePush64(FloatToU64(heading));
    nativeCall();
}

void SaveRoleToFile(int role) {
    std::ofstream out(SAVE_FILE, std::ios::trunc);
    if (out.is_open()) {
        out << role;
        out.close();
    }
}

int LoadRoleFromFile() {
    std::ifstream in(SAVE_FILE);
    int role = -1;
    if (in.is_open()) {
        in >> role;
        in.close();
    }
    if (role >= 0 && role < (int)roles.size()) {
        return role;
    }
    return -1;
}

void DrawTextLabel(const char* text, float x, float y, float scale, int r, int g, int b, bool center) {
    invoke<int>(SET_TEXT_FONT, 4);
    nativeInit(SET_TEXT_SCALE);
    nativePush64(FloatToU64(scale));
    nativePush64(FloatToU64(scale));
    nativeCall();
    invoke<int>(SET_TEXT_COLOUR, r, g, b, 255);
    invoke<int>(SET_TEXT_CENTRE, center ? 1 : 0);
    invoke<int>(BEGIN_TEXT_COMMAND_DISPLAY_TEXT, "STRING");
    invoke<int>(ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME, text);
    nativeInit(END_TEXT_COMMAND_DISPLAY_TEXT);
    nativePush64(FloatToU64(x));
    nativePush64(FloatToU64(y));
    nativeCall();
}

void ApplyRole(int index) {
    if (index < 0 || index >= (int)roles.size()) return;
    Ped ped = invoke<Ped>(PLAYER_PED_ID);
    invoke<int>(REMOVE_ALL_PED_WEAPONS, ped, 1);

    if (index == 0) { // POLICE
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 55, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 35, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 25, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 8, 58, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x1B06D571, 250, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x678B81B1, 1, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 10, 0, 0);
    }
    else if (index == 1) { // GANG
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 14, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 5, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 7, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 50);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x22D8FE39, 250, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x99B507EA, 1, 0, 0);
    }
    else if (index == 2) { // ARMY
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 220, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 87, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 24, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x83BF0278, 500, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x1B06D571, 250, 0, 0);
    }
    else if (index == 3) { // CIVILIAN
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 0, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 0, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 1, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 0);
    }
}

void DrawShadaxuMenu() {
    float x = 0.16f;
    float y = 0.25f;
    float width = 0.22f;

    DrawRect2D(x, y, width, 0.065f, 15, 15, 20, 240);
    DrawRect2D(x, y + 0.032f, width, 0.004f, 0, 180, 255, 255);
    DrawTextLabel("SHADAXU", x, y - 0.018f, 0.65f, 255, 255, 255, true);

    float subY = y + 0.048f;
    DrawRect2D(x, subY, width, 0.030f, 25, 25, 35, 230);
    DrawTextLabel("SELECT YOUR ROLE (ONCE)", x, subY - 0.011f, 0.35f, 0, 180, 255, true);

    for (int i = 0; i < (int)roles.size(); i++) {
        float itemY = subY + 0.034f + (i * 0.038f);
        if (i == selectedIndex) {
            DrawRect2D(x, itemY, width, 0.036f, 0, 150, 255, 220);
            DrawTextLabel(roles[i].c_str(), x, itemY - 0.013f, 0.45f, 255, 255, 255, true);
        } else {
            DrawRect2D(x, itemY, width, 0.036f, 10, 10, 15, 200);
            DrawTextLabel(roles[i].c_str(), x, itemY - 0.013f, 0.42f, 200, 200, 200, true);
        }
    }
}

void ScriptMain() {
    scriptWait(2000);

    LoadHospitalInterior();
    CreateMedicBlip();

    savedRole = LoadRoleFromFile();
    if (savedRole == -1) {
        menuOpen = true;
    } else {
        menuOpen = false;
        ApplyRole(savedRole);
    }

    while (true) {
        Ped ped = invoke<Ped>(PLAYER_PED_ID);
        Player player = invoke<Player>(PLAYER_ID);
        bool isDead = (invoke<int>(IS_ENTITY_DEAD, ped, 0) != 0);

        nativeInit(SET_PLAYER_HEALTH_RECHARGE_MULTIPLIER);
        nativePush64(player);
        nativePush64(FloatToU64(0.0f));
        nativeCall();

        if (isDead) {
            wasDead = true;
        } else if (wasDead && !isDead) {
            wasDead = false;
            scriptWait(1500);
            ped = invoke<Ped>(PLAYER_PED_ID);

            LoadHospitalInterior();
            TeleportEntity(ped, HOSP_SPAWN_X, HOSP_SPAWN_Y, HOSP_SPAWN_Z, HOSP_SPAWN_HEADING);

            if (savedRole != -1) {
                ApplyRole(savedRole);
            }

            invoke<int>(SET_ENTITY_HEALTH, ped, 115, 0);
            invoke<int>(SET_PED_ARMOUR, ped, 0);
            injuredAfterDeath = true;
        }

        if (injuredAfterDeath && !isDead) {
            int curHealth = invoke<int>(GET_ENTITY_HEALTH, ped);
            if (curHealth > 115) {
                invoke<int>(SET_ENTITY_HEALTH, ped, 115, 0);
            }
        }

        DrawMarker3D(1, HEAL_ZONE_X, HEAL_ZONE_Y, HEAL_ZONE_Z, 2.0f, 2.0f, 1.0f, 255, 0, 0, 200);

        Vector3 pos = invoke<Vector3>(GET_ENTITY_COORDS, ped, 1);
        float dx = pos.x - HEAL_ZONE_X;
        float dy = pos.y - HEAL_ZONE_Y;
        float dz = pos.z - HEAL_ZONE_Z;
        float dist = std::sqrt(dx * dx + dy * dy + dz * dz);

        if (dist < 2.0f && !isDead) {
            DrawRect2D(0.5f, 0.85f, 0.36f, 0.045f, 15, 15, 20, 220);
            DrawTextLabel("PRESS [E / SPRINT] TO BUY HEALTH ($500)", 0.5f, 0.838f, 0.42f, 255, 60, 60, true);

            if (invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 51) || invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 21)) {
                injuredAfterDeath = false;
                invoke<int>(SET_ENTITY_HEALTH, ped, 200, 0);
                invoke<int>(NETWORK_SPENT_CASH_DROP, 500, 0, 0);
            }
        }

        if (menuOpen && savedRole == -1) {
            DrawShadaxuMenu();

            if (invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 172)) {
                selectedIndex--;
                if (selectedIndex < 0) selectedIndex = (int)roles.size() - 1;
            }
            if (invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 173)) {
                selectedIndex++;
                if (selectedIndex >= (int)roles.size()) selectedIndex = 0;
            }
            if (invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 176)) {
                savedRole = selectedIndex;
                SaveRoleToFile(savedRole);
                ApplyRole(savedRole);
                menuOpen = false;
            }
        }

        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        scriptRegister(hModule, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(hModule);
    }
    return TRUE;
}
