#include <windows.h>
#include <vector>
#include <string>
#include <fstream>
#include <cstring>
#include <cstdio>

#pragma comment(lib, "user32.lib")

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

const unsigned long long PLAYER_PED_ID = 0xD80958FC74E988A6;
const unsigned long long PLAYER_ID = 0x4F8644AF03D0E0D6;
const unsigned long long GET_HASH_KEY = 0xD24D37CC275948CC;
const unsigned long long REQUEST_MODEL = 0x963D27A58DF860AC;
const unsigned long long HAS_MODEL_LOADED = 0x98A4EB5D89A0C952;
const unsigned long long SET_PLAYER_MODEL = 0x00A1CADD00108836;
const unsigned long long SET_MODEL_AS_NO_LONGER_NEEDED = 0xE532F5D78798DAAB;
const unsigned long long SET_PED_DEFAULT_COMPONENT_VARIATION = 0x45EEE61580806D63;
const unsigned long long SET_PED_COMPONENT_VARIATION = 0x262B14F48D29DE80;
const unsigned long long SET_PED_PROP_INDEX = 0x93376B65A266EB5F;
const unsigned long long REMOVE_ALL_PED_WEAPONS = 0xF25DF915FA38C5F3;
const unsigned long long GIVE_WEAPON_TO_PED = 0xBF0FD6E56C964FCB;
const unsigned long long SET_CURRENT_PED_WEAPON = 0xADF692B254977C0C;
const unsigned long long SET_PED_ARMOUR = 0xCEA04D83135264CC;
const unsigned long long SET_ENTITY_HEALTH = 0x6B76DC1F3AE6E6A3;
const unsigned long long SET_ENTITY_COORDS = 0x06843DA7060A026B;
const unsigned long long SET_ENTITY_HEADING = 0x8E2530AA8ADA980E;
const unsigned long long GET_ENTITY_MODEL = 0x9F47B058362C84B5;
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
const unsigned long long IS_DISABLED_CONTROL_PRESSED = 0xE2587F8CBBD87B1D;
const unsigned long long DISABLE_CONTROL_ACTION = 0xFE99B66D079CF6BC;

const float OUT_HOSP_X = 298.6f;
const float OUT_HOSP_Y = -584.5f;
const float OUT_HOSP_Z = 43.3f;
const float OUT_HOSP_HEADING = 75.0f;

int savedRole = -1;
bool menuOpen = false;
int menuPage = 0;
int selectedIndex = 0;
bool wasDead = false;
int bgTextureId = -1;
ULONGLONG weaponBanEndTime = 0;
ULONGLONG lastNavTime = 0;
ULONGLONG lastModelCheckTime = 0;
bool wasAPressed = false;
bool wasXPressed = false;

const std::vector<std::string> mainMenuItems = { "POLICE", "GANG", "ARMY", "CIVIL" };
const std::vector<std::string> policeRankItems = { "BAREWBAR", "JEGRE BAREWBAR", "AFSAR" };
const std::vector<std::string> gangRankItems = { "SAROK GANG", "JEGRE GANG", "GANG MEMBER" };
const std::vector<std::string> armyRankItems = { "GENERAL", "COMMANDER", "ARMY" };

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
    if (role >= 0 && role <= 9) {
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

const char* GetModelNameForRole(int index) {
    if (index == 0) return "s_m_m_ciasec_01";   // 0: POLICE - BAREWBAR (Formal Black Suit & Jacket)
    if (index == 1) return "u_m_m_jewelsec_01"; // 1: POLICE - JEGRE BAREWBAR (Very Stylish Suit & Tie)
    if (index == 2) return "s_m_y_cop_01";      // 2: POLICE - AFSAR (Official Officer Uniform)
    if (index == 3) return "s_m_m_movprem_01";  // 3: GANG - SAROK GANG (Luxury Royal Mafia Suit)
    if (index == 4) return "g_m_m_armboss_01";  // 4: GANG - JEGRE GANG (Stylish Leather Mafia Jacket)
    if (index == 5) return "s_m_m_highsec_01";  // 5: GANG - GANG MEMBER (Bodyguard Suit, Tie & Earpiece)
    if (index == 6) return "s_m_m_marine_01";   // 6: ARMY - GENERAL (Army General)
    if (index == 7) return "s_m_y_blackops_01"; // 7: ARMY - COMMANDER (Special Forces Commando)
    if (index == 8) return "s_m_y_marine_01";   // 8: ARMY - ARMY (Soldier)
    return "a_m_y_hipster_01";                  // 9: CIVIL
}

void ForcePlayerRoleModel(int index) {
    if (index < 0 || index > 9) return;
    const char* modelName = GetModelNameForRole(index);
    Hash modelHash = invoke<Hash>(GET_HASH_KEY, modelName);
    Ped currentPed = invoke<Ped>(PLAYER_PED_ID);
    Hash currentModel = invoke<Hash>(GET_ENTITY_MODEL, currentPed);

    if (currentModel == modelHash) return;

    invoke<int>(REQUEST_MODEL, modelHash);
    int tries = 0;
    while (invoke<int>(HAS_MODEL_LOADED, modelHash) == 0 && tries < 150) {
        scriptWait(10);
        tries++;
    }

    if (invoke<int>(HAS_MODEL_LOADED, modelHash) != 0) {
        Player player = invoke<Player>(PLAYER_ID);
        invoke<int>(SET_PLAYER_MODEL, player, modelHash);
        scriptWait(100);
        Ped newPed = invoke<Ped>(PLAYER_PED_ID);
        invoke<int>(SET_PED_DEFAULT_COMPONENT_VARIATION, newPed);
        invoke<int>(SET_MODEL_AS_NO_LONGER_NEEDED, modelHash);
    }
}

int GetCooldownSecondsForRole(int index) {
    if (index >= 0 && index <= 2) return 5 * 60;
    if (index >= 3 && index <= 5) return 7 * 60;
    if (index >= 6 && index <= 8) return 4 * 60;
    return 10 * 60;
}

void GiveRoleWeapons(int index) {
    if (index < 0 || index > 9) return;
    Ped ped = invoke<Ped>(PLAYER_PED_ID);
    invoke<int>(REMOVE_ALL_PED_WEAPONS, ped, 1);

    if (index == 0 || index == 1) {
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x83BF0278, 500, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x1B06D571, 250, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 20, 0, 0);
    }
    else if (index == 2) {
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x2BE6766B, 400, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x1B06D571, 250, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 20, 0, 0);
    }
    else if (index == 3) {
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x83BF0278, 600, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0xC0A3098D, 600, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x1B06D571, 250, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 20, 0, 0);
    }
    else if (index == 4) {
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x2BE6766B, 400, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0xCD274149, 1, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 20, 0, 0);
    }
    else if (index == 5) {
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0xBFEFFF6D, 500, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x13532244, 400, 0, 0);
    }
    else if (index >= 6 && index <= 8) {
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x7FD62962, 999, 0, 1);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x83BF0278, 800, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x2C3731D9, 15, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0xB1CA77B1, 10, 0, 0);
        invoke<int>(GIVE_WEAPON_TO_PED, ped, 0x3656C8C1, 20, 0, 0);
    }
}
void ApplyRole(int index, bool withWeapons) {
    if (index < 0 || index > 9) return;

    ForcePlayerRoleModel(index);

    Ped ped = invoke<Ped>(PLAYER_PED_ID);
    invoke<int>(REMOVE_ALL_PED_WEAPONS, ped, 1);

    if (index == 0) { // POLICE - BAREWBAR
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 0, 0, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 3, 0, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 4, 0, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 1) { // POLICE - JEGRE BAREWBAR (Stylish Suit)
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 0, 0, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 3, 0, 0, 2);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 2) { // POLICE - AFSAR
        invoke<int>(SET_PED_ARMOUR, ped, 75);
    }
    else if (index == 3) { // GANG - SAROK GANG (Royal Mafia Boss)
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 0, 0, 0, 2);
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 3, 0, 0, 2);
        invoke<int>(SET_PED_PROP_INDEX, ped, 1, 0, 0, 1); // Luxury Mafia Shades
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 4) { // GANG - JEGRE GANG
        invoke<int>(SET_PED_ARMOUR, ped, 75);
    }
    else if (index == 5) { // GANG - GANG MEMBER (Bodyguard Suit & Tie)
        invoke<int>(SET_PED_COMPONENT_VARIATION, ped, 3, 0, 0, 2);
        invoke<int>(SET_PED_PROP_INDEX, ped, 1, 0, 0, 1);
        invoke<int>(SET_PED_ARMOUR, ped, 50);
    }
    else if (index == 6) { // ARMY - GENERAL
        invoke<int>(SET_PED_PROP_INDEX, ped, 0, 1, 0, 1);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 7) { // ARMY - COMMANDER
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 8) { // ARMY - ARMY
        invoke<int>(SET_PED_PROP_INDEX, ped, 0, 0, 0, 1);
        invoke<int>(SET_PED_ARMOUR, ped, 100);
    }
    else if (index == 9) { // CIVIL
        invoke<int>(SET_PED_ARMOUR, ped, 0);
    }

    if (withWeapons) {
        GiveRoleWeapons(index);
    }
}

const std::vector<std::string>& GetCurrentMenuList() {
    if (menuPage == 1) return policeRankItems;
    if (menuPage == 2) return gangRankItems;
    if (menuPage == 3) return armyRankItems;
    return mainMenuItems;
}

const char* GetCurrentMenuTitle() {
    if (menuPage == 1) return "POLICE - PLAKAN";
    if (menuPage == 2) return "GANG - PLAKAN";
    if (menuPage == 3) return "ARMY - PLAKAN";
    return "HALBZHARDNI ROLE";
}

void DrawShadaxuCenterMenu() {
    const std::vector<std::string>& items = GetCurrentMenuList();
    float cx = 0.50f;
    float cy = 0.50f;
    float cardW = 0.34f;
    float cardH = 0.44f;

    DrawRect2D(cx, cy, cardW + 0.008f, cardH + 0.012f, 210, 15, 25, 240);
    DrawRect2D(cx, cy, cardW, cardH, 8, 8, 10, 245);

    if (bgTextureId != -1 && pDrawTexture != nullptr) {
        pDrawTexture(bgTextureId, 0, 0, 100, cardW, cardH, 0.5f, 0.5f, cx, cy, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.88f);
        DrawRect2D(cx, cy, cardW, cardH, 0, 0, 0, 115);
    } else {
        DrawRect2D(cx, cy - 0.145f, cardW, 0.13f, 35, 5, 10, 220);
        DrawRect2D(cx, cy - 0.190f, 0.055f, 0.011f, 220, 15, 25, 255);
        DrawRect2D(cx - 0.020f, cy - 0.199f, 0.010f, 0.014f, 220, 15, 25, 255);
        DrawRect2D(cx, cy - 0.202f, 0.010f, 0.018f, 240, 25, 35, 255);
        DrawRect2D(cx + 0.020f, cy - 0.199f, 0.010f, 0.014f, 220, 15, 25, 255);
        DrawTextLabel("SHADAXU", cx, cy - 0.178f, 0.82f, 235, 25, 35, true);
        DrawRect2D(cx, cy - 0.118f, cardW - 0.03f, 0.003f, 220, 20, 30, 255);
    }

    float listStartY = cy - 0.045f;
    DrawRect2D(cx, listStartY - 0.036f, cardW - 0.03f, 0.030f, 175, 12, 20, 230);
    DrawTextLabel(GetCurrentMenuTitle(), cx, listStartY - 0.048f, 0.36f, 255, 255, 255, true);

    for (int i = 0; i < (int)items.size(); i++) {
        float itemY = listStartY + (i * 0.048f);
        if (i == selectedIndex) {
            DrawRect2D(cx, itemY, cardW - 0.03f, 0.042f, 215, 18, 28, 240);
            DrawTextLabel(items[i].c_str(), cx, itemY - 0.015f, 0.46f, 255, 255, 255, true);
        } else {
            DrawRect2D(cx, itemY, cardW - 0.03f, 0.042f, 14, 14, 18, 200);
            DrawTextLabel(items[i].c_str(), cx, itemY - 0.015f, 0.42f, 215, 215, 215, true);
        }
    }

    float footY = cy + 0.175f;
    if (menuPage == 0) {
        DrawTextLabel("[DOWN] XWARAWA  |  [A] KRDNAWA  |  [P] DAXSTN", cx, footY, 0.29f, 255, 90, 90, true);
    } else {
        DrawTextLabel("[DOWN] XWARAWA | [A] HALBZHARDN | [X] GARANAWA", cx, footY, 0.29f, 255, 90, 90, true);
    }
}
bool IsUpPressed() {
    return (invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 172) ||
            invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 172) ||
            invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 188) ||
            invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 188) ||
            invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 27) ||
            invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 27) ||
            invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 300) ||
            invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 300) ||
            (GetAsyncKeyState(VK_UP) & 1));
}

bool IsDownPressed() {
    return (invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 173) ||
            invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 173) ||
            invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 187) ||
            invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 187) ||
            invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 301) ||
            invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 301) ||
            (GetAsyncKeyState(VK_DOWN) & 1));
}

bool IsPKeyPressed() {
    return ((GetAsyncKeyState(0x50) & 1) ||
            invoke<int>(IS_CONTROL_JUST_PRESSED, 0, 199) ||
            invoke<int>(IS_DISABLED_CONTROL_JUST_PRESSED, 0, 199));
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
        menuPage = 0;
        selectedIndex = 0;
    } else {
        menuOpen = false;
        ApplyRole(savedRole, true);
    }

    while (true) {
        Ped ped = invoke<Ped>(PLAYER_PED_ID);
        bool isDead = (invoke<int>(IS_ENTITY_DEAD, ped, 0) != 0);
        ULONGLONG now = GetTickCount64();

        if (IsPKeyPressed()) {
            menuOpen = !menuOpen;
            if (menuOpen) {
                menuPage = 0;
                selectedIndex = 0;
                wasAPressed = false;
                wasXPressed = false;
            }
        }

        if (isDead) {
            wasDead = true;
        } else if (wasDead && !isDead) {
            wasDead = false;
            scriptWait(2000);
            ped = invoke<Ped>(PLAYER_PED_ID);

            TeleportEntity(ped, OUT_HOSP_X, OUT_HOSP_Y, OUT_HOSP_Z, OUT_HOSP_HEADING);

            if (savedRole != -1) {
                int waitSec = GetCooldownSecondsForRole(savedRole);
                weaponBanEndTime = GetTickCount64() + (static_cast<ULONGLONG>(waitSec) * 1000ULL);
                ApplyRole(savedRole, false);
                ped = invoke<Ped>(PLAYER_PED_ID);
            }
            invoke<int>(SET_ENTITY_HEALTH, ped, 200, 0);
        }

        if (!isDead && !wasDead && savedRole != -1 && !menuOpen && (now - lastModelCheckTime > 500)) {
            lastModelCheckTime = now;
            Hash expectedModel = invoke<Hash>(GET_HASH_KEY, GetModelNameForRole(savedRole));
            Hash curModel = invoke<Hash>(GET_ENTITY_MODEL, ped);
            if (curModel != expectedModel) {
                bool canHaveWeapons = (weaponBanEndTime == 0 || now >= weaponBanEndTime);
                ApplyRole(savedRole, canHaveWeapons);
            }
        }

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

        if (menuOpen) {
            invoke<int>(DISABLE_CONTROL_ACTION, 0, 21, 1);
            invoke<int>(DISABLE_CONTROL_ACTION, 0, 22, 1);
            invoke<int>(DISABLE_CONTROL_ACTION, 0, 172, 1);
            invoke<int>(DISABLE_CONTROL_ACTION, 0, 173, 1);

            const std::vector<std::string>& items = GetCurrentMenuList();
            DrawShadaxuCenterMenu();

            bool isADown = (invoke<int>(IS_DISABLED_CONTROL_PRESSED, 0, 21) != 0);
            bool isXDown = (invoke<int>(IS_DISABLED_CONTROL_PRESSED, 0, 22) != 0);

            // Only allow Down/Up navigation when A is NOT held down
            if (!isADown && !wasAPressed && (now - lastNavTime > 160)) {
                if (IsUpPressed()) {
                    selectedIndex--;
                    if (selectedIndex < 0) selectedIndex = (int)items.size() - 1;
                    lastNavTime = now;
                }
                else if (IsDownPressed()) {
                    selectedIndex++;
                    if (selectedIndex >= (int)items.size()) selectedIndex = 0;
                    lastNavTime = now;
                }
            }

            // Back with X (Jump = 22)
            if (wasXPressed && !isXDown) {
                if (menuPage > 0) {
                    menuPage = 0;
                    selectedIndex = 0;
                } else {
                    menuOpen = false;
                }
            }

            // Select ONLY with A (Sprint = 21) without moving down
            if (wasAPressed && !isADown) {
                if (menuPage == 0) {
                    if (selectedIndex == 0) {
                        menuPage = 1;
                        selectedIndex = 0;
                    } else if (selectedIndex == 1) {
                        menuPage = 2;
                        selectedIndex = 0;
                    } else if (selectedIndex == 2) {
                        menuPage = 3;
                        selectedIndex = 0;
                    } else if (selectedIndex == 3) {
                        savedRole = 9;
                        SaveRoleToFile(savedRole);
                        ApplyRole(savedRole, true);
                        menuOpen = false;
                    }
                } else {
                    if (menuPage == 1) savedRole = selectedIndex;
                    else if (menuPage == 2) savedRole = 3 + selectedIndex;
                    else if (menuPage == 3) savedRole = 6 + selectedIndex;

                    SaveRoleToFile(savedRole);
                    ApplyRole(savedRole, true);
                    menuOpen = false;
                }
                lastNavTime = now + 200; // Block any ghost Down input right after pressing A
            }

            wasAPressed = isADown;
            wasXPressed = isXDown;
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
