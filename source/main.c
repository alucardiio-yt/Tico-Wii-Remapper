#include <switch.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <stdlib.h>

#define CFG_PATH "sdmc:/tico/system/gc/User/Config/WiimoteNew.ini"
#define CFG_DIR  "sdmc:/tico/system/gc/User/Config"
#define PRESET_DIR "sdmc:/tico/system/gc/User/Config/Presets"
#define PRESET_NAMES_PATH "sdmc:/tico/system/gc/User/Config/Presets/names.ini"
#define PRESET_COUNT 50

static char w_A[16];
static char w_B[16];
static char w_1[16];
static char w_2[16];
static char w_minus[16];
static char w_plus[16];
static char w_home[16];
static char w_up[16];
static char w_down[16];
static char w_left[16];
static char w_right[16];
static char w_shake_x[16];
static char w_shake_y[16];
static char w_shake_z[16];

static char n_C[16];
static char n_Z[16];
static char n_tilt_forward[16];
static char n_tilt_backward[16];
static char n_tilt_left[16];
static char n_tilt_right[16];
static char n_swing_up[16];
static char n_swing_down[16];
static char n_swing_left[16];
static char n_swing_right[16];
static char n_swing_forward[16];
static char n_swing_backward[16];
static char n_shake_x[16];
static char n_shake_y[16];
static char n_shake_z[16];

static char c_A[16];
static char c_B[16];
static char c_X[16];
static char c_Y[16];
static char c_ZL[16];
static char c_ZR[16];
static char c_minus[16];
static char c_plus[16];
static char c_home[16];
static char c_L[16];
static char c_R[16];

static PadState pad;
static char presetNames[PRESET_COUNT][64];

static void loadDefaults(void)
{
    snprintf(w_A,     16, "A");
    snprintf(w_B,     16, "ZR");
    snprintf(w_1,     16, "X");
    snprintf(w_2,     16, "Y");
    snprintf(w_minus, 16, "Minus");
    snprintf(w_plus,  16, "Plus");
    snprintf(w_home,  16, "L3");
    snprintf(w_up,    16, "Up");
    snprintf(w_down,  16, "Down");
    snprintf(w_left,  16, "Left");
    snprintf(w_right, 16, "Right");
    snprintf(w_shake_x, 16, "R3");
    snprintf(w_shake_y, 16, "R3");
    snprintf(w_shake_z, 16, "R3");

    snprintf(n_C, 16, "L");
    snprintf(n_Z, 16, "ZL");
    snprintf(n_tilt_forward, 16, "");
    snprintf(n_tilt_backward, 16, "");
    snprintf(n_tilt_left, 16, "");
    snprintf(n_tilt_right, 16, "");
    snprintf(n_swing_up, 16, "");
    snprintf(n_swing_down, 16, "");
    snprintf(n_swing_left, 16, "");
    snprintf(n_swing_right, 16, "");
    snprintf(n_swing_forward, 16, "");
    snprintf(n_swing_backward, 16, "");
    snprintf(n_shake_x, 16, "");
    snprintf(n_shake_y, 16, "");
    snprintf(n_shake_z, 16, "");

    snprintf(c_A,     16, "A");
    snprintf(c_B,     16, "B");
    snprintf(c_X,     16, "X");
    snprintf(c_Y,     16, "Y");
    snprintf(c_ZL,    16, "ZL");
    snprintf(c_ZR,    16, "ZR");
    snprintf(c_minus, 16, "Minus");
    snprintf(c_plus,  16, "Plus");
    snprintf(c_home,  16, "L3");
    snprintf(c_L,     16, "L");
    snprintf(c_R,     16, "R");
}

static const char* getButtonName(u64 k)
{
    if (k & HidNpadButton_A)     return "A";
    if (k & HidNpadButton_B)     return "B";
    if (k & HidNpadButton_X)     return "X";
    if (k & HidNpadButton_Y)     return "Y";
    if (k & HidNpadButton_L)     return "L";
    if (k & HidNpadButton_R)     return "R";
    if (k & HidNpadButton_ZL)    return "ZL";
    if (k & HidNpadButton_ZR)    return "ZR";
    if (k & HidNpadButton_StickL) return "L3";
    if (k & HidNpadButton_StickR) return "R3";
    if (k & HidNpadButton_Plus)  return "Plus";
    if (k & HidNpadButton_Minus) return "Minus";
    if (k & HidNpadButton_Up)    return "Up";
    if (k & HidNpadButton_Down)  return "Down";
    if (k & HidNpadButton_Left)  return "Left";
    if (k & HidNpadButton_Right) return "Right";
    return NULL;
}

static void waitForRelease(void)
{
    while (appletMainLoop())
    {
        padUpdate(&pad);
        if (padGetButtons(&pad) == 0) return;
        consoleUpdate(NULL);
    }
}

static const char* waitForButton(void)
{
    waitForRelease();
    while (appletMainLoop())
    {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);
        const char* n = getButtonName(k);
        if (n) return n;
        consoleUpdate(NULL);
    }
    return "";
}

static void ensureConfigDirs(void);

static void writeMapping(FILE* f, const char* key, const char* value)
{
    if (value[0]) fprintf(f, "%s = `%s`\n", key, value);
    else          fprintf(f, "%s = \n", key);
}

static void writeConfig(void)
{
    ensureConfigDirs();

    FILE* f = fopen(CFG_PATH, "w");
    if (!f) return;

    fprintf(f,
        "[Wiimote1]\n"
        "Device = Switch/0/Joypad\n"
        "Source = 1\n"
        "IMUAccelerometer/Up = `Accel Up`\n"
        "IMUAccelerometer/Down = `Accel Down`\n"
        "IMUAccelerometer/Left = `Accel Left`\n"
        "IMUAccelerometer/Right = `Accel Right`\n"
        "IMUAccelerometer/Forward = `Accel Forward`\n"
        "IMUAccelerometer/Backward = `Accel Backward`\n"
        "IMUGyroscope/Pitch Up = `Gyro Pitch Up`\n"
        "IMUGyroscope/Pitch Down = `Gyro Pitch Down`\n"
        "IMUGyroscope/Roll Left = `Gyro Roll Left`\n"
        "IMUGyroscope/Roll Right = `Gyro Roll Right`\n"
        "IMUGyroscope/Yaw Left = `Gyro Yaw Left`\n"
        "IMUGyroscope/Yaw Right = `Gyro Yaw Right`\n"
        "IMUIR/Enabled = True\n"
        "IMUIR/Total Yaw = 25\n"
        "IMUIR/Total Pitch = 20\n"
        "IR/Recenter = `Plus`&`Minus`\n"
        "Extension/Attach MotionPlus = `Attached MotionPlus`\n"
        "Rumble/Motor = `Motor`\n"
    );

    fprintf(f, "Buttons/A = `%s`\n",    w_A);
    fprintf(f, "Buttons/B = `%s`\n",    w_B);
    fprintf(f, "Buttons/1 = `%s`\n",    w_1);
    fprintf(f, "Buttons/2 = `%s`\n",    w_2);
    fprintf(f, "Buttons/- = `%s`\n",    w_minus);
    fprintf(f, "Buttons/+ = `%s`\n",    w_plus);
    fprintf(f, "Buttons/Home = `%s`\n", w_home);
    fprintf(f, "D-Pad/Up = `%s`\n",    w_up);
    fprintf(f, "D-Pad/Down = `%s`\n",  w_down);
    fprintf(f, "D-Pad/Left = `%s`\n",  w_left);
    fprintf(f, "D-Pad/Right = `%s`\n", w_right);
    fprintf(f, "IR/Relative Input = True\n");
    fprintf(f, "IR/Up = `Right Y+`\n");
    fprintf(f, "IR/Down = `Right Y-`\n");
    fprintf(f, "IR/Left = `Right X-`\n");
    fprintf(f, "IR/Right = `Right X+`\n");
    writeMapping(f, "Shake/X", w_shake_x);
    writeMapping(f, "Shake/Y", w_shake_y);
    writeMapping(f, "Shake/Z", w_shake_z);

    fprintf(f,
        "Extension = `Nunchuk`\n"
        "Nunchuk/Buttons/C = `%s`\n"
        "Nunchuk/Buttons/Z = `%s`\n"
        "Nunchuk/Stick/Up = `Left Y+`\n"
        "Nunchuk/Stick/Down = `Left Y-`\n"
        "Nunchuk/Stick/Left = `Left X-`\n"
        "Nunchuk/Stick/Right = `Left X+`\n"
        "Nunchuk/Stick/Calibration = 100 100 100 100 100 100 100 100\n",
        n_C, n_Z
    );

    fprintf(f, "Classic/Buttons/A = `%s`\n",    c_A);
    fprintf(f, "Classic/Buttons/B = `%s`\n",    c_B);
    fprintf(f, "Classic/Buttons/X = `%s`\n",    c_X);
    fprintf(f, "Classic/Buttons/Y = `%s`\n",    c_Y);
    fprintf(f, "Classic/Buttons/ZL = `%s`\n",   c_ZL);
    fprintf(f, "Classic/Buttons/ZR = `%s`\n",   c_ZR);
    fprintf(f, "Classic/Buttons/- = `%s`\n",    c_minus);
    fprintf(f, "Classic/Buttons/+ = `%s`\n",    c_plus);
    fprintf(f, "Classic/Buttons/Home = `%s`\n", c_home);
    fprintf(f, "Classic/Triggers/L = `%s`\n",   c_L);
    fprintf(f, "Classic/Triggers/R = `%s`\n",   c_R);
    fprintf(f,
        "Classic/D-Pad/Up = `Up`\n"
        "Classic/D-Pad/Down = `Down`\n"
        "Classic/D-Pad/Left = `Left`\n"
        "Classic/D-Pad/Right = `Right`\n"
        "Classic/Left Stick/Up = `Left Y+`\n"
        "Classic/Left Stick/Down = `Left Y-`\n"
        "Classic/Left Stick/Left = `Left X-`\n"
        "Classic/Left Stick/Right = `Left X+`\n"
        "Classic/Left Stick/Calibration = 100 100 100 100 100 100 100 100\n"
        "Classic/Right Stick/Up = `Right Y+`\n"
        "Classic/Right Stick/Down = `Right Y-`\n"
        "Classic/Right Stick/Left = `Right X-`\n"
        "Classic/Right Stick/Right = `Right X+`\n"
        "Classic/Right Stick/Calibration = 100 100 100 100 100 100 100 100\n"
    );
    fprintf(f, "[Nunchuk]\n");
    writeMapping(f, "Buttons/C", n_C);
    writeMapping(f, "Buttons/Z", n_Z);
    fprintf(f, "Stick/Up = `Left Y+`\n");
    fprintf(f, "Stick/Down = `Left Y-`\n");
    fprintf(f, "Stick/Left = `Left X-`\n");
    fprintf(f, "Stick/Right = `Left X+`\n");
    writeMapping(f, "Tilt/Forward", n_tilt_forward);
    writeMapping(f, "Tilt/Backward", n_tilt_backward);
    writeMapping(f, "Tilt/Left", n_tilt_left);
    writeMapping(f, "Tilt/Right", n_tilt_right);
    writeMapping(f, "Swing/Up", n_swing_up);
    writeMapping(f, "Swing/Down", n_swing_down);
    writeMapping(f, "Swing/Left", n_swing_left);
    writeMapping(f, "Swing/Right", n_swing_right);
    writeMapping(f, "Swing/Forward", n_swing_forward);
    writeMapping(f, "Swing/Backward", n_swing_backward);
    writeMapping(f, "Shake/X", n_shake_x);
    writeMapping(f, "Shake/Y", n_shake_y);
    writeMapping(f, "Shake/Z", n_shake_z);


    fclose(f);
}


static void ensureConfigDirs(void)
{
    mkdir("sdmc:/tico", 0777);
    mkdir("sdmc:/tico/system", 0777);
    mkdir("sdmc:/tico/system/gc", 0777);
    mkdir("sdmc:/tico/system/gc/User", 0777);
    mkdir(CFG_DIR, 0777);
    mkdir(PRESET_DIR, 0777);
}


static void initPresetNames(void)
{
    for (int i = 0; i < PRESET_COUNT; i++)
    {
        snprintf(presetNames[i], sizeof(presetNames[i]), "Preset %02d", i + 1);
    }
}

static void trimLine(char* s)
{
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
    {
        s[len - 1] = '\0';
        len--;
    }
}

static void loadPresetNames(void)
{
    initPresetNames();
    ensureConfigDirs();

    FILE* f = fopen(PRESET_NAMES_PATH, "r");
    if (!f) return;

    char line[160];
    while (fgets(line, sizeof(line), f))
    {
        trimLine(line);

        char* eq = strchr(line, '=');
        if (!eq) continue;

        *eq = '\0';
        int slot = atoi(line);
        if (slot < 1 || slot > PRESET_COUNT) continue;

        const char* name = eq + 1;
        if (name[0] == '\0') continue;

        snprintf(presetNames[slot - 1], sizeof(presetNames[slot - 1]), "%s", name);
    }

    fclose(f);
}

static void savePresetNames(void)
{
    ensureConfigDirs();

    FILE* f = fopen(PRESET_NAMES_PATH, "w");
    if (!f) return;

    for (int i = 0; i < PRESET_COUNT; i++)
    {
        fprintf(f, "%02d=%s\n", i + 1, presetNames[i]);
    }

    fclose(f);
}

static bool renamePresetSlot(int slot)
{
    if (slot < 1 || slot > PRESET_COUNT) return false;

    SwkbdConfig kbd;
    char out[64] = {0};

    swkbdCreate(&kbd, 0);
    swkbdConfigMakePresetDefault(&kbd);
    swkbdConfigSetGuideText(&kbd, "Nombre del preset");
    swkbdConfigSetInitialText(&kbd, presetNames[slot - 1]);

    Result rc = swkbdShow(&kbd, out, sizeof(out));
    swkbdClose(&kbd);

    if (R_FAILED(rc) || out[0] == '\0') return false;

    snprintf(presetNames[slot - 1], sizeof(presetNames[slot - 1]), "%s", out);
    savePresetNames();
    return true;
}

static void getPresetPath(int slot, char* out, size_t outSize)
{
    snprintf(out, outSize, "%s/Preset%d.ini", PRESET_DIR, slot);
}

static bool copyFile(const char* src, const char* dst)
{
    FILE* in = fopen(src, "rb");
    if (!in) return false;

    FILE* out = fopen(dst, "wb");
    if (!out)
    {
        fclose(in);
        return false;
    }

    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), in)) > 0)
    {
        if (fwrite(buf, 1, n, out) != n)
        {
            fclose(in);
            fclose(out);
            return false;
        }
    }

    fclose(in);
    fclose(out);
    return true;
}

static bool presetExists(int slot)
{
    char path[128];
    getPresetPath(slot, path, sizeof(path));

    FILE* f = fopen(path, "rb");
    if (!f) return false;
    fclose(f);
    return true;
}

static void copyValueFromLine(const char* line, const char* key, char* target)
{
    size_t keyLen = strlen(key);
    if (strncmp(line, key, keyLen) != 0) return;

    const char* start = strchr(line, '`');
    if (!start) return;
    start++;

    const char* end = strchr(start, '`');
    if (!end) return;

    size_t len = end - start;
    if (len > 15) len = 15;

    memcpy(target, start, len);
    target[len] = '\0';
}

static bool loadMappingsFromFile(const char* path)
{
    FILE* f = fopen(path, "r");
    if (!f) return false;

    enum { SEC_NONE, SEC_WIIMOTE1, SEC_NUNCHUK, SEC_CLASSIC } section = SEC_NONE;
    char line[256];

    while (fgets(line, sizeof(line), f))
    {
        if (strncmp(line, "[Wiimote1]", 10) == 0) { section = SEC_WIIMOTE1; continue; }
        if (strncmp(line, "[Nunchuk]", 9) == 0)  { section = SEC_NUNCHUK;  continue; }
        if (strncmp(line, "[Wiimote2]", 10) == 0 ||
            strncmp(line, "[Wiimote3]", 10) == 0 ||
            strncmp(line, "[Wiimote4]", 10) == 0)
        {
            section = SEC_NONE;
            continue;
        }

        if (section == SEC_WIIMOTE1)
        {
            copyValueFromLine(line, "Buttons/A = ", w_A);
            copyValueFromLine(line, "Buttons/B = ", w_B);
            copyValueFromLine(line, "Buttons/1 = ", w_1);
            copyValueFromLine(line, "Buttons/2 = ", w_2);
            copyValueFromLine(line, "Buttons/- = ", w_minus);
            copyValueFromLine(line, "Buttons/+ = ", w_plus);
            copyValueFromLine(line, "Buttons/Home = ", w_home);
            copyValueFromLine(line, "D-Pad/Up = ", w_up);
            copyValueFromLine(line, "D-Pad/Down = ", w_down);
            copyValueFromLine(line, "D-Pad/Left = ", w_left);
            copyValueFromLine(line, "D-Pad/Right = ", w_right);
            copyValueFromLine(line, "Shake/X = ", w_shake_x);
            copyValueFromLine(line, "Shake/Y = ", w_shake_y);
            copyValueFromLine(line, "Shake/Z = ", w_shake_z);

            copyValueFromLine(line, "Nunchuk/Buttons/C = ", n_C);
            copyValueFromLine(line, "Nunchuk/Buttons/Z = ", n_Z);
        }
        else if (section == SEC_NUNCHUK)
        {
            copyValueFromLine(line, "Buttons/C = ", n_C);
            copyValueFromLine(line, "Buttons/Z = ", n_Z);
            copyValueFromLine(line, "Tilt/Forward = ", n_tilt_forward);
            copyValueFromLine(line, "Tilt/Backward = ", n_tilt_backward);
            copyValueFromLine(line, "Tilt/Left = ", n_tilt_left);
            copyValueFromLine(line, "Tilt/Right = ", n_tilt_right);
            copyValueFromLine(line, "Swing/Up = ", n_swing_up);
            copyValueFromLine(line, "Swing/Down = ", n_swing_down);
            copyValueFromLine(line, "Swing/Left = ", n_swing_left);
            copyValueFromLine(line, "Swing/Right = ", n_swing_right);
            copyValueFromLine(line, "Swing/Forward = ", n_swing_forward);
            copyValueFromLine(line, "Swing/Backward = ", n_swing_backward);
            copyValueFromLine(line, "Shake/X = ", n_shake_x);
            copyValueFromLine(line, "Shake/Y = ", n_shake_y);
            copyValueFromLine(line, "Shake/Z = ", n_shake_z);
        }
        else if (section == SEC_CLASSIC || section == SEC_WIIMOTE1)
        {
            copyValueFromLine(line, "Classic/Buttons/A = ", c_A);
            copyValueFromLine(line, "Classic/Buttons/B = ", c_B);
            copyValueFromLine(line, "Classic/Buttons/X = ", c_X);
            copyValueFromLine(line, "Classic/Buttons/Y = ", c_Y);
            copyValueFromLine(line, "Classic/Buttons/ZL = ", c_ZL);
            copyValueFromLine(line, "Classic/Buttons/ZR = ", c_ZR);
            copyValueFromLine(line, "Classic/Buttons/- = ", c_minus);
            copyValueFromLine(line, "Classic/Buttons/+ = ", c_plus);
            copyValueFromLine(line, "Classic/Buttons/Home = ", c_home);
            copyValueFromLine(line, "Classic/Triggers/L = ", c_L);
            copyValueFromLine(line, "Classic/Triggers/R = ", c_R);
        }

        if (section == SEC_WIIMOTE1)
        {
            copyValueFromLine(line, "Classic/Buttons/A = ", c_A);
            copyValueFromLine(line, "Classic/Buttons/B = ", c_B);
            copyValueFromLine(line, "Classic/Buttons/X = ", c_X);
            copyValueFromLine(line, "Classic/Buttons/Y = ", c_Y);
            copyValueFromLine(line, "Classic/Buttons/ZL = ", c_ZL);
            copyValueFromLine(line, "Classic/Buttons/ZR = ", c_ZR);
            copyValueFromLine(line, "Classic/Buttons/- = ", c_minus);
            copyValueFromLine(line, "Classic/Buttons/+ = ", c_plus);
            copyValueFromLine(line, "Classic/Buttons/Home = ", c_home);
            copyValueFromLine(line, "Classic/Triggers/L = ", c_L);
            copyValueFromLine(line, "Classic/Triggers/R = ", c_R);
        }
    }

    fclose(f);
    return true;
}

static void showMessage(const char* title, const char* message)
{
    consoleClear();
    printf("%s\n", title);
    printf("----------------\n\n");
    printf("%s\n\n", message);
    printf("Press B to return\n");

    waitForRelease();
    while (appletMainLoop())
    {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_B) break;
        consoleUpdate(NULL);
    }
}

static bool confirmAction(const char* title, const char* message)
{
    consoleClear();
    printf("%s\n", title);
    printf("----------------\n\n");
    printf("%s\n\n", message);
    printf("Press A to confirm, B to cancel\n");

    waitForRelease();
    while (appletMainLoop())
    {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);
        if (k & HidNpadButton_A) return true;
        if (k & HidNpadButton_B) return false;
        consoleUpdate(NULL);
    }

    return false;
}

static void savePresetSlot(int slot)
{
    char path[128];
    getPresetPath(slot, path, sizeof(path));

    bool firstSave = !presetExists(slot);

    char msg[128];
    snprintf(msg, sizeof(msg), "Save current mappings to %02d - %s?", slot, presetNames[slot - 1]);
    if (!confirmAction("Save Preset", msg)) return;

    if (firstSave)
    {
        if (!renamePresetSlot(slot))
        {
            showMessage("Save Preset", "Preset name was not changed. Saving with default name.");
        }
    }

    writeConfig();

    if (copyFile(CFG_PATH, path))
    {
        snprintf(msg, sizeof(msg), "%02d - %s saved correctly.", slot, presetNames[slot - 1]);
        showMessage("Save Preset", msg);
    }
    else
    {
        snprintf(msg, sizeof(msg), "Could not save %02d - %s.", slot, presetNames[slot - 1]);
        showMessage("Save Preset", msg);
    }
}

static void loadPresetSlot(int slot)
{
    char path[128];
    getPresetPath(slot, path, sizeof(path));

    char msg[128];
    if (!presetExists(slot))
    {
        snprintf(msg, sizeof(msg), "%02d - %s does not exist yet.", slot, presetNames[slot - 1]);
        showMessage("Load Preset", msg);
        return;
    }

    snprintf(msg, sizeof(msg), "Load %02d - %s and replace current mappings?", slot, presetNames[slot - 1]);
    if (!confirmAction("Load Preset", msg)) return;

    if (loadMappingsFromFile(path))
    {
        writeConfig();
        snprintf(msg, sizeof(msg), "%02d - %s loaded correctly.", slot, presetNames[slot - 1]);
        showMessage("Load Preset", msg);
    }
    else
    {
        snprintf(msg, sizeof(msg), "Could not load %02d - %s.", slot, presetNames[slot - 1]);
        showMessage("Load Preset", msg);
    }
}

static void drawPresetList(int sel)
{
    const int visible = 14;
    int start = sel - (visible / 2);

    if (start < 0) start = 0;
    if (start > PRESET_COUNT - visible) start = PRESET_COUNT - visible;
    if (start < 0) start = 0;

    int end = start + visible;
    if (end > PRESET_COUNT) end = PRESET_COUNT;

    consoleClear();
    printf("Presets\n");
    printf("-------\n\n");
    printf("Select preset slot\n\n");

    if (start > 0) printf("  ...\n");

    for (int i = start; i < end; i++)
    {
        int slot = i + 1;
        if (sel == i)
            printf("\x1b[7m> %02d - %.32s %s\x1b[0m\n", slot, presetNames[i], presetExists(slot) ? "[saved]" : "[empty]");
        else
            printf("  %02d - %.32s %s\n", slot, presetNames[i], presetExists(slot) ? "[saved]" : "[empty]");
    }

    if (end < PRESET_COUNT) printf("  ...\n");

    printf("\nUp/Down to move, A to open, B to return\n");
}

static void drawPresetActionMenu(int slot, int sel)
{
    consoleClear();
    printf("%02d - %s\n", slot, presetNames[slot - 1]);
    printf("------------------------------\n\n");
    printf("Status: %s\n\n", presetExists(slot) ? "saved" : "empty");

    if (sel == 0) printf("\x1b[7m> Save current mapping here\x1b[0m\n");
    else          printf("  Save current mapping here\n");

    if (sel == 1) printf("\x1b[7m> Load this preset\x1b[0m\n");
    else          printf("  Load this preset\n");

    if (sel == 2) printf("\x1b[7m> Rename preset\x1b[0m\n");
    else          printf("  Rename preset\n");

    if (sel == 3) printf("\x1b[7m> Back\x1b[0m\n");
    else          printf("  Back\n");

    printf("\nUp/Down to move, A to select, B to return\n");
}

static void presetActionMenu(int slot)
{
    int sel = 0;
    const int count = 4;

    waitForRelease();
    while (appletMainLoop())
    {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);

        if (k & HidNpadButton_Up)
        {
            sel--;
            if (sel < 0) sel = count - 1;
        }
        if (k & HidNpadButton_Down)
        {
            sel++;
            if (sel >= count) sel = 0;
        }
        if (k & HidNpadButton_B) break;

        if (k & HidNpadButton_A)
        {
            if (sel == 0) savePresetSlot(slot);
            else if (sel == 1) loadPresetSlot(slot);
            else if (sel == 2)
            {
                if (renamePresetSlot(slot)) showMessage("Rename Preset", "Preset renamed correctly.");
                else showMessage("Rename Preset", "Preset name was not changed.");
            }
            else break;
        }

        drawPresetActionMenu(slot, sel);
        consoleUpdate(NULL);
    }
}

static void presetsMenu(void)
{
    int sel = 0;

    waitForRelease();
    while (appletMainLoop())
    {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);

        if (k & HidNpadButton_Up)
        {
            sel--;
            if (sel < 0) sel = PRESET_COUNT - 1;
        }
        if (k & HidNpadButton_Down)
        {
            sel++;
            if (sel >= PRESET_COUNT) sel = 0;
        }
        if (k & HidNpadButton_B) break;

        if (k & HidNpadButton_A)
        {
            presetActionMenu(sel + 1);
        }

        drawPresetList(sel);
        consoleUpdate(NULL);
    }
}

typedef struct {
    const char* label;
    char*       target;
} Field;

static void runRemap(const char* title, Field* fields, int n)
{
    for (int i = 0; i < n; i++)
    {
        consoleClear();
        printf("%s\n\n", title);
        printf("Press button to map: %s\n", fields[i].label);

        const char* in = waitForButton();
        snprintf(fields[i].target, 16, "%s", in);
    }

    writeConfig();

    consoleClear();
    printf("Saved!\n\nPress B to return to menu\n");
    while (appletMainLoop())
    {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_B) break;
        consoleUpdate(NULL);
    }
}

static void remapWiimote(void)
{
    Field f[] = {
        {"A",     w_A},
        {"B",     w_B},
        {"1",     w_1},
        {"2",     w_2},
        {"-",     w_minus},
        {"+",     w_plus},
        {"Home",  w_home},
        {"D-Pad Up",    w_up},
        {"D-Pad Down",  w_down},
        {"D-Pad Left",  w_left},
        {"D-Pad Right", w_right}
    };
    runRemap("Remap Wiimote Buttons", f, sizeof(f)/sizeof(f[0]));
}

static void remapNunchuk(void)
{
    Field f[] = {
        {"C", n_C},
        {"Z", n_Z}
    };
    runRemap("Remap Nunchuk Buttons", f, sizeof(f)/sizeof(f[0]));
}

static void remapWiimoteMotion(void)
{
    Field f[] = {
        {"Sacudida Wiimote X (Shake X)", w_shake_x},
        {"Sacudida Wiimote Y (Shake Y)", w_shake_y},
        {"Sacudida Wiimote Z (Shake Z)", w_shake_z}
    };
    runRemap("Remap Wiimote Motion", f, sizeof(f)/sizeof(f[0]));
}

static void remapNunchukMotion(void)
{
    Field f[] = {
        {"Inclinar Adelante (Tilt Forward)", n_tilt_forward},
        {"Inclinar Atras (Tilt Backward)", n_tilt_backward},
        {"Inclinar Izquierda (Tilt Left)", n_tilt_left},
        {"Inclinar Derecha (Tilt Right)", n_tilt_right},
        {"Golpe Arriba (Swing Up)", n_swing_up},
        {"Golpe Abajo (Swing Down)", n_swing_down},
        {"Golpe Izquierda (Swing Left)", n_swing_left},
        {"Golpe Derecha (Swing Right)", n_swing_right},
        {"Golpe Adelante (Swing Forward)", n_swing_forward},
        {"Golpe Atras (Swing Backward)", n_swing_backward},
        {"Sacudida Nunchuk X (Shake X)", n_shake_x},
        {"Sacudida Nunchuk Y (Shake Y)", n_shake_y},
        {"Sacudida Nunchuk Z (Shake Z)", n_shake_z}
    };
    runRemap("Remap Nunchuk Motion", f, sizeof(f)/sizeof(f[0]));
}


static void drawMotionControlsMenu(int sel)
{
    const char* items[] = {
        "Remap Wiimote Motion",
        "Remap Nunchuk Motion",
        "Back"
    };
    const int count = sizeof(items) / sizeof(items[0]);

    consoleClear();
    printf("Motion Controls\n");
    printf("---------------\n\n");
    printf("Map shake, tilt and swing here.\n\n");

    for (int i = 0; i < count; i++)
    {
        if (i == sel) printf("\x1b[7m> %s\x1b[0m\n", items[i]);
        else          printf("  %s\n", items[i]);
    }

    printf("\nUp/Down to move, A to select, B to return\n");
}

static void motionControlsMenu(void)
{
    int sel = 0;
    const int count = 3;

    waitForRelease();
    while (appletMainLoop())
    {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);

        if (k & HidNpadButton_Up)
        {
            sel--;
            if (sel < 0) sel = count - 1;
        }
        if (k & HidNpadButton_Down)
        {
            sel++;
            if (sel >= count) sel = 0;
        }
        if (k & HidNpadButton_B) break;

        if (k & HidNpadButton_A)
        {
            if (sel == 0) remapWiimoteMotion();
            else if (sel == 1) remapNunchukMotion();
            else break;
        }

        drawMotionControlsMenu(sel);
        consoleUpdate(NULL);
    }
}

static void remapClassic(void)
{
    Field f[] = {
        {"A",     c_A},
        {"B",     c_B},
        {"X",     c_X},
        {"Y",     c_Y},
        {"ZL",    c_ZL},
        {"ZR",    c_ZR},
        {"L",     c_L},
        {"R",     c_R},
        {"-",     c_minus},
        {"+",     c_plus},
        {"Home",  c_home}
    };
    runRemap("Remap Classic Controller Buttons", f, sizeof(f)/sizeof(f[0]));
}

static void viewMappings(void)
{
    consoleClear();
    printf("Current Mappings\n");
    printf("----------------\n\n");

    printf("\x1b[33m[Wiimote Buttons]\x1b[0m\n");
    printf("  A     = %-8s  B     = %s\n", w_A, w_B);
    printf("  1     = %-8s  2     = %s\n", w_1, w_2);
    printf("  -     = %-8s  +     = %s\n", w_minus, w_plus);
    printf("  Home  = %s\n", w_home);
    printf("  Up    = %-8s  Down  = %s\n", w_up, w_down);
    printf("  Left  = %-8s  Right = %s\n", w_left, w_right);

    printf("\n\x1b[33m[Nunchuk Buttons]\x1b[0m\n");
    printf("  C = %-8s  Z = %s\n", n_C, n_Z);

    printf("\n\x1b[33m[Motion Controls]\x1b[0m\n");
    printf("  Wiimote Shake X = %-8s\n", w_shake_x);
    printf("  Wiimote Shake Y = %-8s\n", w_shake_y);
    printf("  Wiimote Shake Z = %-8s\n", w_shake_z);
    printf("\n");
    printf("  Nunchuk Tilt Forward  = %-8s\n", n_tilt_forward);
    printf("  Nunchuk Tilt Backward = %-8s\n", n_tilt_backward);
    printf("  Nunchuk Tilt Left     = %-8s\n", n_tilt_left);
    printf("  Nunchuk Tilt Right    = %-8s\n", n_tilt_right);
    printf("\n");
    printf("  Nunchuk Swing Up       = %-8s\n", n_swing_up);
    printf("  Nunchuk Swing Down     = %-8s\n", n_swing_down);
    printf("  Nunchuk Swing Left     = %-8s\n", n_swing_left);
    printf("  Nunchuk Swing Right    = %-8s\n", n_swing_right);
    printf("  Nunchuk Swing Forward  = %-8s\n", n_swing_forward);
    printf("  Nunchuk Swing Backward = %-8s\n", n_swing_backward);
    printf("\n");
    printf("  Nunchuk Shake X = %-8s\n", n_shake_x);
    printf("  Nunchuk Shake Y = %-8s\n", n_shake_y);
    printf("  Nunchuk Shake Z = %-8s\n", n_shake_z);

    printf("\n\x1b[33m[Classic Controller]\x1b[0m\n");
    printf("  A  = %-8s  B  = %s\n", c_A, c_B);
    printf("  X  = %-8s  Y  = %s\n", c_X, c_Y);
    printf("  ZL = %-8s  ZR = %s\n", c_ZL, c_ZR);
    printf("  L  = %-8s  R  = %s\n", c_L, c_R);
    printf("  -  = %-8s  +  = %s\n", c_minus, c_plus);
    printf("  Home = %s\n", c_home);

    printf("\nPress B to return to menu\n");
    while (appletMainLoop())
    {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_B) break;
        consoleUpdate(NULL);
    }
}

static void restoreDefaults(void)
{
    consoleClear();
    printf("Restore Defaults\n");
    printf("----------------\n\n");
    printf("This will reset ALL mappings\n");
    printf("(Wiimote, Nunchuk, Classic) to\n");
    printf("their default values.\n\n");
    printf("Press A to confirm, B to cancel\n");

    waitForRelease();
    while (appletMainLoop())
    {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);
        if (k & HidNpadButton_A)
        {
            loadDefaults();
            writeConfig();
            consoleClear();
            printf("Defaults restored!\n\nPress B to return to menu\n");
            while (appletMainLoop())
            {
                padUpdate(&pad);
                if (padGetButtonsDown(&pad) & HidNpadButton_B) break;
                consoleUpdate(NULL);
            }
            return;
        }
        if (k & HidNpadButton_B) return;
        consoleUpdate(NULL);
    }
}

#define MENU_COUNT 8

static const char* menuItems[MENU_COUNT] = {
    "Remap Wiimote Buttons",
    "Remap Nunchuk Buttons",
    "Remap Classic Controller Buttons",
    "Motion Controls",
    "View Current Mappings",
    "Presets",
    "Restore Defaults",
    "Exit"
};

static void drawMenu(int sel)
{
    consoleClear();
    printf("Tico Wii Remapper\n");
    printf("------------------\n\n");
    for (int i = 0; i < MENU_COUNT; i++)
    {
        if (i == sel) printf("\x1b[7m> %s\x1b[0m\n", menuItems[i]);
        else          printf("  %s\n", menuItems[i]);
    }
    printf("\nUp/Down to move, A to select\n");
}

int main(int argc, char* argv[])
{
    consoleInit(NULL);

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);

    loadDefaults();
    loadPresetNames();
    writeConfig();

    int sel = 0;
    bool exitFlag = false;

    while (appletMainLoop() && !exitFlag)
    {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);

        if (k & HidNpadButton_Up)
        {
            sel--;
            if (sel < 0) sel = MENU_COUNT - 1;
        }
        if (k & HidNpadButton_Down)
        {
            sel++;
            if (sel >= MENU_COUNT) sel = 0;
        }
        if (k & HidNpadButton_A)
        {
            waitForRelease();
            switch (sel)
            {
                case 0: remapWiimote();       break;
                case 1: remapNunchuk();       break;
                case 2: remapClassic();       break;
                case 3: motionControlsMenu(); break;
                case 4: viewMappings();       break;
                case 5: presetsMenu();        break;
                case 6: restoreDefaults();    break;
                case 7: exitFlag = true;      break;
            }
        }

        drawMenu(sel);
        consoleUpdate(NULL);
    }

    consoleExit(NULL);
    return 0;
}
