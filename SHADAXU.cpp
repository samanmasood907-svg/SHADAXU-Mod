#include <windows.h>
#include <vector>
#include <string>
#include <fstream>
#include <cstring>
#include <cstdio>

typedef unsigned long DWORD;
typedef int Ped;
typedef int Player;
typedef unsigned int Hash;

extern "C" {
    __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
    __declspec(dllimport) void scriptUnregister(HMODULE module);
    __declspec(dllimport) void scriptWait(DWORD time);
    __declspec(dllimport) void nativeInit(unsigned long long hash);
    __declspec(dllimport) void nativePush64(unsigned long long val);
    __declspec(dllimport) unsigned long long* nativeCall();
}

typedef int (*CreateTextureFn)(const char* texFileName);
typedef void (*DrawTextureFn)(int id, int index, int level, int time, float sizeX, float sizeY, float centerX, float centerY, float posX, float posY, float rotation, float screenHeightScaleFactor, float r, float g, float b, float a);

CreateTextureFn pCreateTexture = nullptr;
DrawTextureFn pDrawTexture = nullptr;

template <typename T>
unsigned long long toU64(T val) {
    unsigned long long res = 0;
    std::memcpy(&res, &val, sizeof(T) < sizeof(unsigned long long) ? sizeof(T) : sizeof(unsigned long long));
    return res;
}

template <typename T>
T invoke(unsigned long long hash) {
    nativeInit(hash);
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1>
T invoke(unsigned long long hash, A1 a1) {
    nativeInit(hash);
    nativePush64(toU64(a1));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2>
T invoke(unsigned long long hash, A1 a1, A2 a2) {
    nativeInit(hash);
    nativePush64(toU64(a1));
    nativePush64(toU64(a2));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2, typename A3>
T invoke(unsigned long long hash, A1 a1, A2 a2, A3 a3) {
    nativeInit(hash);
    nativePush64(toU64(a1));
    nativePush64(toU64(a2));
    nativePush64(toU64(a3));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2, typename A3, typename A4>
T invoke(unsigned long long hash, A1 a1, A2 a2, A3 a3, A4 a4) {
    nativeInit(hash);
    nativePush64(toU64(a1));
    nativePush64(toU64(a2));
    nativePush64(toU64(a3));
    nativePush64(toU64(a4));
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename A1, typename A2, typename A3, typename A4, typename A5>
T invoke(unsigned long long hash, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5) {
    nativeInit(hash);
    nativePush64(toU64(a1));
    nativePush64(toU64(a2));
    nativePush64(toU64(a3));
    nativePush64(toU64(a4));
    nativePush64(toU64(a5));
    return *reinterpret_cast<T*>(nativeCall());
}

// Native Hashes
const unsigned long long PLAYER_PED_ID = 0xD80958FC74E988A6;
const unsigned long long SET_PED_COMPONENT_VARIATION = 0x262B14F48D29DE80;
const unsigned long long SET_PED_PROP_INDEX = 0x93376B65A266EB5F;
const unsigned long long CLEAR_ALL_PED_PROPS = 0xCD8A7537A9B52F06;
const unsigned long long REMOVE_ALL_PED_WEAPONS = 0xF25DF915FA38C5F3;
const unsigned long long GIVE_WEAPON_TO_PED = 0xBF0FD6E56C964FCB;
const unsigned long long SET_CURRENT_PED_WEAPON = 0xADF692B254977C0C;
const unsigned long long SET_PED_ARMOUR = 0xCEA04D83135264CC;
const unsigned long long SET_ENTITY_HEALTH = 0x6B76DC1F3AE6E6A3;
const unsigned long long SET_ENTITY_COORDS = 0x06843DA7060A026B;
const unsigned long long SET_ENTITY_HEADING = 0x8E2530AA8ADA980E;
const unsigned long long IS_ENTITY_DEAD = 0x5F9532F3B5CC2551;
const unsigned long long DRAW_RECT = 0x3A618A217E5154F0;
const unsigned long long SET_TEXT_FONT = 0x66E0276CC5F6B9DA;
const unsigned long long SET_TEXT_SCALE = 0x07C837F9A01C34C9;
const unsigned long long SET_TEXT_COLOUR = 0xBE6B23FFA53FB442;
const unsigned long long SET_TEXT_CENTRE = 0xC02F4DBFB51D988B;
const unsigned long long BEGIN_TEXT_COMMAND_DISPLAY_TEXT = 0x25FBB336DF1804CB;
const unsigned long long ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME = 0x6C188BE134E074AA;
const unsigned long long END_TEXT_COMMAND_DISPLAY_TEXT = 0xCD015E5BB0D96A57;
const unsigned long long IS_CONTROL_JUST_PRESSED = 0x580417101DDB492F;
const unsigned long long IS_DISABLED_CONTROL_JUST_PRESSED = 0x91AEF906BCA88877;
const unsigned long long DISABLE_CONTROL_ACTION = 0xFE99B66D079CF6BC;

// Outside Pillbox Hill Hospital Entrance
const float OUT_HOSP_X = 298.6f;
const float OUT_HOSP_Y = -584.5f;
const float OUT_HOSP_Z = 43.3f;
const float OUT_HOSP_HEADING = 75.0f;

// State
int savedRole = -1;
bool menuOpen = false;
bool wasDead = false;
int selectedIndex = 0;
int bgTextureId = -1;
ULONGLONG weaponBanEndTime = 0;

const std::vector<std::string> roles = {
    "POLICE - BAREWBAR",
    "POLICE - JEGR",
    "POLICE - AFSAR",
    "GANG - BAREWBAR",
    "GANG - JEGR",
    "GANG - AFSAR",
    "ARMY",
    "CIVILIAN"
};

const char* SAVE_FILE = "shadaxu_role.txt";
const char* BG_IMAGE_FILE = "shadaxu_bg.png";

void InitTextureFuncs() {
    HMODULE hSHV = GetModuleHandleA("ScriptHookV.dll");
    if (hSHV) {
        pCreateTexture = reinterpret_cast<CreateTextureFn>(GetProcAddress(hSHV, "createTexture"));
        pDrawTexture = reinterpret_cast<DrawTextureFn>(GetProcAddress(hSHV, "drawTexture"));
    }
}

void DrawRect2D(float x, float y, float width, float height, int r, int g, int b, int a) {
    nativeInit(DRAW_RECT);
    nativePush64(toU64(x));
    nativePush64(toU64(y));
    nativePush64(toU64(width));
    nativePush64(toU64(height));
    nativePush64(toU64(r));
    nativePush64(toU64(g));
    nativePush64(toU64(b));
    nativePush64(toU64(a));
    nativeCall();
}

void TeleportEntity(Ped ped, float x, float y, float z, float heading) {
    nativeInit(SET_ENTITY_COORDS);
    nativePush64(toU64(ped));
    nativePush64(toU64(x));
    nativePush64(toU64(y));
    nativePush64(toU64(z));
    nativePush64(toU64(1));
    nativePush64(toU64(0));
    nativePush64(toU64(0));
    nativePush64(toU64(1));
    nativeCall();

    nativeInit(SET_ENTITY_HEADING);
    nativePush64(toU64(ped));
    nativePush64(toU64(heading));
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

bool FileExists(const char* name) {
    std::ifstream f(name);
    return f.good();
}

void DrawTextLabel(const char* text, float x, float y, float scale, int r, int g, int b, bool center) {
    invoke<int>(SET_TEXT_FONT, 4);
    nativeInit(SET_TEXT_SCALE);
    nativePush64(toU64(scale));
    nativePush64(toU64(scale));
    nativeCall();
    invoke<int>(SET_TEXT_COLOUR, r, g, b, 255);
    invoke<int>(SET_TEXT_CENTRE, center ? 1 : 0);
    invoke<int>(BEGIN_TEXT_COMMAND_DISPLAY_TEXT, "STRING");
    invoke<int>(ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME, text);
    nativeInit(END_TEXT_COMMAND_DISPLAY_TEXT);
    nativePush64(toU64(x));
    nativePush64(toU64(y));
    nativeCall();
}

int GetCooldownSecondsForRole(int index) {
    if (index >= 0 && index <= 2) return 5 * 60; // Police: 5 minutes
    if (index >= 3 && index <= 5) return 7 * 60; // Gang: 7 minutes
    if (index == 6) return 4 * 60;               // Army: 4 minutes
    return 10 * 60;                              // Civilian: 10 minutes
}

void GiveRoleWeapons(int index) {
    if (index < 0 || index >= (int)roles.size()) return;
    Ped ped = invoke<Ped>(PLAYER_PED_ID);
    invoke<int>(REMOVE_ALL_PED_WEAPONS, ped, 1);

    if (index == 0) { // POLICE - BAREWBAR
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x83BF0278, 500, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x5EF9FEC4, 250, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 10, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x678B81B1, 1, 0, 0);
    }
    else if (index == 1) { // POLICE - JEGR
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x2BE6766B, 400, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x5EF9FEC4, 250, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 10, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x678B81B1, 1, 0, 0);
    }
    else if (index == 2) { // POLICE - AFSAR
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x1B06D571, 250, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 10, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x678B81B1, 1, 0, 0);
    }
    else if (index == 3) { // GANG - BAREWBAR
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0xBFEFFF6D, 500, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x22D8FE39, 250, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x99B507EA, 1, 0, 0);
    }
    else if (index == 4) { // GANG - JEGR
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x13532244, 400, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x22D8FE39, 250, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x99B507EA, 1, 0, 0);
    }
    else if (index == 5) { // GANG - AFSAR
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x1B06D571, 250, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x958A4A8F, 1, 0, 0);
    }
    else if (index == 6) { // ARMY
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x83BF0278, 800, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x7FD62962, 600, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x5EF9FEC4, 250, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x93E220BD, 10, 0, 0);
    }
}

void ApplyRole(int index, bool withWeapons) {
    if (index < 0 || index >= (int)roles.size()) return;
    Ped ped = invoke<Ped>(PLAYER_PED_ID);
    invoke<int>(REMOVE_ALL_PED_WEAPONS, ped, 1);
    invoke<int>(CLEAR_ALL_PED_PROPS, ped);

    if (index == 0) { // POLICE - BAREWBAR
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 55, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 35, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 25, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 8, 58, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 9, 12, 1, 2);
        invoke<int>(SET_PED_PROP_INDEX, ped, 0, 46, 0, 1);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 1) { // POLICE - JEGR
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 55, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 35, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 25, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 8, 58, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 9, 10, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 2) { // POLICE - AFSAR
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 55, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 35, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 25, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 8, 58, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 75);
    }
    else if (index == 3) { // GANG - BAREWBAR
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 70, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 24, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 10, 0, 2);
        invoke<int>(SET_PED_PROP_INDEX, ped, 1, 5, 0, 1);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 4) { // GANG - JEGR
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 14, 1, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 5, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 7, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 75);
    }
    else if (index == 5) { // GANG - AFSAR
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 14, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 5, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 7, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 50);
    }
    else if (index == 6) { // ARMY
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 220, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 87, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 24, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 9, 16, 2, 2);
        invoke<int>(SET_PED_PROP_INDEX, ped, 0, 106, 0, 1);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 7) { // CIVILIAN
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 11, 0, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 0, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 6, 1, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 0);
    }

    if (withWeapons) {
        GiveRoleWeapons(index);
    }
}

void DrawShadaxuCenterMenu() {
    float cx = 0.50f;
    float cy = 0.50f;
    float cardW = 0.34f;
    float cardH = 0.60f;

    // Crimson Outer Glow & Pitch Black Card
    DrawRect2D(cx, cy, cardW + 0.008f, cardH + 0.012f, 210, 15, 25, 240);
    DrawRect2D(cx, cy, cardW, cardH, 8, 8, 10, 245);

    if (bgTextureId != -1 && pDrawTexture != nullptr) {
        pDrawTexture(bgTextureId, 0, 0, 100, cardW, cardH, 0.5f, 0.5f, cx, cy, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.88f);
        DrawRect2D(cx, cy, cardW, cardH, 0, 0, 0, 115);
    } else {
        // Built-in Royal Crown + Crimson Moon SHADAXU Header
        DrawRect2D(cx, cy - 0.21f, cardW, 0.16f, 35, 5, 10, 220);
        // Red Crown Spikes
        DrawRect2D(cx, cy - 0.265f, 0.055f, 0.012f, 220, 15, 25, 255);
        DrawRect2D(cx - 0.020f, cy - 0.275f, 0.010f, 0.015f, 220, 15, 25, 255);
        DrawRect2D(cx, cy - 0.278f, 0.010f, 0.020f, 240, 25, 35, 255);
        DrawRect2D(cx + 0.020f, cy - 0.275f, 0.010f, 0.015f, 220, 15, 25, 255);
        // SHADAXU Title
        DrawTextLabel("SHADAXU", cx, cy - 0.252f, 0.88f, 235, 25, 35, true);
        DrawRect2D(cx, cy - 0.185f, cardW - 0.03f, 0.003f, 220, 20, 30, 255);
    }

    // Header Bar
    float listStartY = cy - 0.115f;
    DrawRect2D(cx, listStartY - 0.032f, cardW - 0.03f, 0.028f, 175, 12, 20, 230);
    DrawTextLabel("HALBZHARDNI ROLE (YAK JAR)", cx, listStartY - 0.043f, 0.34f, 255, 255, 255, true);

    // 8 Role Items
    for (int i = 0; i < (int)roles.size(); i++) {
        float itemY = listStartY + (i * 0.043f);
        if (i == selectedIndex) {
            DrawRect2D(cx, itemY, cardW - 0.03f, 0.038f, 215, 18, 28, 240);
            DrawTextLabel(roles[i].c_str(), cx, itemY - 0.014f, 0.44f, 255, 255, 255, true);
        } else {
            DrawRect2D(cx, itemY, cardW - 0.03f, 0.038f, 14, 14, 18, 200);
            DrawTextLabel(roles[i].c_str(), cx, itemY - 0.014f, 0.40f, 215, 215, 215, true);
        }
    }

    // Bottom Controls Guide
    float footY = listStartY + ((int)roles.size() * 0.043f) + 0.008f;
    DrawTextLabel("[DOWN] XWARAWA  |  [A] HALBZHARDN  |  [X] GARANAWA", cx, footY, 0.30f, 255, 90, 90, true);
}

void ScriptMain() {
    scriptWait(2000);

    InitTextureFuncs();
    if (pCreateTexture != nullptr && FileExists(BG_IMAGE_FILE)) {
        bgTextureId = pCreateTexture(BG_IMAGE_FILE);
    }

    savedRole = LoadRoleFromFile();
    if (savedRole == -1) {
        menuOpen = true;
    } else {
        menuOpen = false;
        ApplyRole(savedRole, true);
    }

    while (true) {
        Ped ped = invoke<Ped>(PLAYER_PED_ID);
        bool isDead = (invoke<int>(IS_ENTITY_DEAD, ped, 0) != 0);
        ULONGLONG now = GetTickCount64();

        // Respawn OUTSIDE Hospital with FULL HEALTH & Start Weapon Ban Timer
        if (isDead) {
            wasDead = true;
        } else if (wasDead && !isDead) {
            wasDead = false;
            scriptWait(1500);
            ped = invoke<Ped>(PLAYER_PED_ID);

            TeleportEntity(ped, OUT_HOSP_X, OUT_HOSP_Y, OUT_HOSP_Z, OUT_HOSP_HEADING);
            invoke<int>(SET_ENTITY_HEALTH, ped, 200, 0);

            if (savedRole != -1) {
                int waitSec = GetCooldownSecondsForRole(savedRole);
                weaponBanEndTime = GetTickCount64() + (static_cast<ULONGLONG>(waitSec) * 1000ULL);
                ApplyRole(savedRole, false);
            }
        }

        // Enforce Weapon Ban & Draw Red Timer on Right Side of Screen
        if (weaponBanEndTime > 0 && !isDead) {
            if (now < weaponBanEndTime) {
                int remainingSec = static_cast<int>((weaponBanEndTime - now) / 1000ULL) + 1;
                int mins = remainingSec / 60;
                int secs = remainingSec % 60;

                invoke<int>(SET_CURRENT_PED_WEAPON, ped, 0xA2719263, 1);
                invoke<int>(DISABLE_CONTROL_ACTION, 0, 24, 1);
                invoke<int>(DISABLE_CONTROL_ACTION, 0, 25, 1);
                invoke<int>(DISABLE_CONTROL_ACTION, 0, 37, 1);
                invoke<int>(DISABLE_CONTROL_ACTION, 0, 140, 1);
                invoke<int>(DISABLE_CONTROL_ACTION, 0, 141, 1);
                invoke<int>(DISABLE_CONTROL_ACTION, 0, 142, 1);

                char timerBuf[64];
                std::snprintf(timerBuf, sizeof(timerBuf), "CHAK QADAGHAYA: %02d:%02d", mins, secs);

                float rx = 0.85f;
                float ry = 0.22f;
                DrawRect2D(rx, ry, 0.25f, 0.048f, 15, 10, 10, 225);
                DrawRect2D(rx, ry + 0.023f, 0.25f, 0.003f, 230, 20, 20, 255);
                DrawTextLabel(timerBuf, rx, ry - 0.014f, 0.42f, 255, 35, 35, true);
            } else {
                weaponBanEndTime = 0;
                if (savedRole != -1) {
                    GiveRoleWeapons(savedRole);
                }
            }
        }

        // Centered SHADAXU Role Menu (Opens ONCE)
        if (menuOpen && savedRole == -1) {
            invoke<int>(DISABLE_CONTROL_ACTION, 0, 21, 1); // Sprint (A)
            invoke<int>(DISABLE_CONTROL_ACTION, 0, 22, 1); // Jump (X)

            DrawShadaxuCenterMenu();

            if (invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 172)) {
                selectedIndex--;
                if (selectedIndex < 0) selectedIndex = (int)roles.size() - 1;
            }
            if (invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 173)) {
                selectedIndex++;
                if (selectedIndex >= (int)roles.size()) selectedIndex = 0;
            }
            if (invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 22)) {
                selectedIndex = 0;
            }
            if (invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 21)) {
                savedRole = selectedIndex;
                SaveRoleToFile(savedRole);
                ApplyRole(savedRole, true);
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
