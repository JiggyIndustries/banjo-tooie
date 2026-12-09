#include "ch/credits.h"

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ s8 unk5;
    /* 0x06 */ s8 unk6;
} CreditsEntry;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 timer;
} CreditsData;

typedef struct {
    /* 0x000 */ char text[5][0x80];
} CreditsMem;

#define CREDITS_DATA(a) ((CreditsData*)(a)->actorData)

extern Unk80127610 D_80127610;

void func_808003E8_chcredits(Actor* arg0, s32 arg1);
void func_80800464_chcredits(Actor* arg0);
void func_80800710_chcredits(Actor* arg0, s32 arg1);

void func_80800800_chcredits(Actor *actor);
void func_80801108_chcredits(Actor* arg0, GraphicsBuffers* arg1);
void func_80800BCC_chcredits(Actor *arg0);
void func_80800BD4_chcredits(Actor* arg0);

CreditsEntry D_80801200_chcredits = {175, 31, 5, 0, 0};
CreditsEntry D_80801208_chcredits[0x16] = {{322, 85, 0, 0, 0}, {335, 24, 0, 0, 0}, {341, 42, 0, 0, 0}, {346, 18, 0, 0, 0},
    {348, 23, 0, 0, 0}, {184, 41, 1, 0, 0}, {199, 12, 1, 0, 0}, {214, 74, 1, 0, 0},
    {423, 65, 1, 0, 0}, {274, 90, 1, 0, 0}, {256, 26, 2, 0, 0}, {295, 46, 2, 0, 0},
    {310, 99, 2, 0, 0}, {184, 42, 3, 0, 0}, {199, 14, 3, 0, 0}, {230, 16, 3, 0, 0},
    {424, 65, 3, 0, 0}, {274, 91, 4, 0, 0}, {256, 27, 4, 0, 0}, {296, 76, 4, 0, 0},
    {310, 109, 5, 0, 0}, {349, 83, 6, 0, 0}};
CreditsEntry D_808012B8_chcredits = {184, 40, 0, 0, 1};
CreditsEntry D_808012C0_chcredits[0x51] = {{184, 35, -1, 0, 0}, {196, 9, -1, 0, 2}, {184, 48, -1, 0, 3}, {197, 0, -1, 0, 4},
    {378, 40, -1, 0, 5}, {216, 6, -1, 1, 0}, {216, 12, -1, 1, 1}, {199, 26, -1, 1,
    2}, {209, 37, -1, 1, 3}, {249, 55, -1, 2, 1}, {214, 78, -1, 2, 0}, {214, 79,
    -1, 2, 2}, {214, 76, -1, 2, 3}, {249, 54, -1, 2, 4}, {237, 14, -1, 3, 0}, {237,
    15, -1, 3, 1}, {238, 12, -1, 3, 4}, {423, 43, -1, 3, 7}, {423, 67, -1, 3, 2},
    {237, 16, -1, 3, 6}, {423, 68, -1, 3, 3}, {255, 6, -1, 3, 5}, {241, 18, -1, 3,
    8}, {241, 19, -1, 3, 9}, {241, 20, -1, 3, 10}, {250, 10, -1, 3, 11}, {252, 55,
    -1, 3, 12}, {274, 97, -1, 4, 0}, {276, 19, -1, 4, 1}, {274, 98, -1, 4, 2}, {277,
    30, -1, 4, 3}, {280, 32, -1, 4, 7}, {280, 33, -1, 4, 8}, {280, 34, -1, 4, 9},
    {280, 35, -1, 4, 10}, {282, 20, -1, 4, 4}, {278, 60, -1, 4, 5}, {275, 62, -1,
    4, 6}, {259, 9, -1, 5, 0}, {259, 10, -1, 5, 1}, {272, 74, -1, 5, 2}, {305, 4,
    -1, 6, 1}, {305, 8, -1, 6, 2}, {305, 5, -1, 6, 3}, {305, 7, -1, 6, 4}, {305,
    6, -1, 6, 5}, {296, 134, -1, 6, 9}, {296, 124, -1, 6, 6}, {296, 135, -1, 6, 7},
    {296, 136, -1, 6, 8}, {297, 28, -1, 6, 0}, {296, 133, -1, 6, 10}, {296, 132,
    -1, 6, 11}, {299, 49, -1, 6, 12}, {300, 49, -1, 6, 13}, {310, 112, -1, 7, 0},
    {314, 9, -1, 7, 1}, {311, 15, -1, 7, 2}, {310, 114, -1, 7, 3}, {319, 25, -1,
    7, 4}, {337, 22, -1, 8, 5}, {335, 25, -1, 8, 6}, {336, 9, -1, 8, 7}, {339, 5,
    -1, 8, 8}, {173, 8, -1, 8, 9}, {352, 6, -1, 8, 20}, {341, 43, -1, 8, 10}, {323,
    8, -1, 8, 11}, {323, 9, -1, 8, 12}, {323, 10, -1, 8, 13}, {361, 0, -1, 8, 14},
    {350, 28, -1, 8, 4}, {324, 21, -1, 8, 2}, {324, 22, -1, 8, 3}, {182, 16, -1,
    8, 1}, {362, 0, -1, 8, 15}, {362, 1, -1, 8, 16}, {362, 2, -1, 8, 17}, {183, 1,
    -1, 8, 0}, {359, 0, 1, 8, 18}, {360, 0, -1, 8, 19}};
f32 D_80801548_chcredits[3] = {0.0f, 562.5f, -1125.0f};
// BUG: the sign's rotation is read as three angles, the third being D_8080155C_chcredits after it.
#ifdef AVOID_UB
f32 D_80801554_chcredits[3] = {0.0f, 0.0f, 0.0f};
#define D_8080155C_chcredits D_80801554_chcredits[2]
#else
f32 D_80801554_chcredits[2] = {0.0f, 0.0f};
f32 D_8080155C_chcredits = 0.0f;
#endif
f32 D_80801560_chcredits[2][3] = {{357.9f, 0.16f, 0.0f}, {0.15f, 0.16f, 0.0f}};
f32 D_80801578_chcredits[2][3] = {{-9.29f, 635.68f, 224.39f}, {-3.29f, 568.34f, -99.52f}};
s32 D_80801590_chcredits[3] = {0, 0, 0};
ActorData D_8080159C_chcredits = {MARKER_158_GENERIC, PROP_174_CREDITS, ASSET_9A0_MODEL_TOWER_OF_TRAGEDY_UNKNOWN, 1, NULL, func_80800800_chcredits, func_80105834, func_80801108_chcredits,
    0, 0, 0.0f, 0, 0, {{64, 1028}}, func_80800BCC_chcredits, NULL, 0x280, 0, func_80800BD4_chcredits,
    actor_new, {{-32768, 2}}, NULL, NULL};

s32 func_80800000_chcredits(s32 arg0)
{
    // BUG: index -1 reads the entry declared before each table.
#ifdef AVOID_UB
    if (arg0 < 0) {
        return D_80127610.unk1 == 2 ? D_808012B8_chcredits.map : D_80801200_chcredits.map;
    }
#endif
    if (D_80127610.unk1 == 2) {
        return D_808012C0_chcredits[arg0].map;
    }
    return D_80801208_chcredits[arg0].map;
}

s32 func_8080003C_chcredits(s32 arg0)
{
    // BUG: index 0 reads the entry declared before each table.
#ifdef AVOID_UB
    if (arg0 == 0) {
        return D_80127610.unk1 == 2 ? D_808012B8_chcredits.unk2 : D_80801200_chcredits.unk2;
    }
#endif
    if (D_80127610.unk1 == 2) {
        return D_808012C0_chcredits[arg0 - 1].unk2;
    }
    return D_80801208_chcredits[arg0 - 1].unk2;
}

s32 func_80800078_chcredits(void)
{
    if (D_80127610.unk1 == 2) {
        return D_80127610.index >= sizeof(D_808012C0_chcredits) / sizeof(CreditsEntry);
    }
    return D_80127610.index >= sizeof(D_80801208_chcredits) / sizeof(CreditsEntry);
}

void func_808000B4_chcredits(s32 arg0)
{
    D_80127610.unk1 = arg0;
    D_80127610.index = 0;
}

void func_808000C8_chcredits(void)
{
    _glcutDll_entrypoint_17();
}

void func_808000E8_chcredits(void)
{
    switch (D_80127610.unk2) {
        case 0:
            switch (D_80127610.unk1) {
                case 0:
                    func_808000B4_chcredits(1);
                    break;
                case 1:
                    func_808000C8_chcredits();
                    break;
            }
            break;
        case 1:
            _gcfrontend_entrypoint_9(0x85);
            switch (D_80127610.unk1) {
                case 0:
                    func_808000B4_chcredits(2);
                    break;
                case 2:
                    func_808000C8_chcredits();
                    break;
            }
            break;
        case 2:
            switch (D_80127610.unk1) {
                case 0:
                    func_808000B4_chcredits(1);
                    break;
                case 1:
                    func_808000B4_chcredits(2);
                    break;
                case 2:
                    func_808000C8_chcredits();
                    break;
            }
            break;
    }
}

void chcredits_entrypoint_0(s32 arg0)
{
    D_80127610.unk1 = 0;
    D_80127610.unk2 = arg0;
    func_808000E8_chcredits();
    flag_setValueTrue(FLAG2_650_CREDITS_STARTING);
    _glcutDll_entrypoint_0();
    _glcutDll_entrypoint_7(func_80800000_chcredits(-1));
    _glcutDll_entrypoint_22(0x8C);
    _glcutDll_entrypoint_16();
}

s32 chcredits_entrypoint_1(void)
{
    if (D_80127610.unk1 == 2) {
        return func_8080003C_chcredits(D_80127610.index);
    }
    return -1;
}

void func_808002A4_chcredits(Actor* arg0)
{
    if (D_80127610.index == 0) {
        func_80800710_chcredits(arg0, 2);
    } else {
        func_80800710_chcredits(arg0, 3);
    }
    func_808003E8_chcredits(arg0, func_8080003C_chcredits(D_80127610.index));
}

void func_80800300_chcredits(Actor* arg0)
{
    s32 map;

    if (func_80800078_chcredits()) {
        func_808000E8_chcredits();
        return;
    }
    map = func_80800000_chcredits(D_80127610.index);
    D_80127610.index++;
    if (map_getCurrent() != map) {
        _glcutDll_entrypoint_24(map, -1, -1);
        return;
    }
    _capod_entrypoint_14();
    func_808002A4_chcredits(arg0);
}

void func_8080038C_chcredits(void)
{
    s32 map;

    map = map_getCurrent();
    if (map == MAP_19C_CS_CREDITS || map == MAP_19D_CS_CHARACTER_PARADE) {
        if (game_isReplayMinigame()) {
            _gcfrontend_entrypoint_10();
        } else {
            _gcgoto_entrypoint_1(MAP_194_CS_ABOUT_TO_BOB, 0);
        }
    }
}

void func_808003E8_chcredits(Actor* arg0, s32 arg1)
{
    switch (func_800A5854(arg1)) {
        case 5:
        case 6:
        case 8:
            _capod_entrypoint_13(arg0->unk0, NULL, arg1, 0x834);
            break;
        case 2:
            _capod_entrypoint_21(arg0->unk0, NULL, arg1, 0x814);
            break;
    }
}

void func_80800464_chcredits(Actor* arg0)
{
    CreditsMem* mem;
    s32 i;
    s32 textId;
    u8* strings;
    char* str;

    mem = actor_getAdditionalMem(arg0, 0);
    if (D_80127610.unk1 == 2) {
        if (D_808012C0_chcredits[D_80127610.index - 1].unk4 >= 0) {
            textId = D_808012C0_chcredits[D_80127610.index - 1].unk4 + 0x1B86;
            strings = _gldbstring_entrypoint_0(NULL, textId);
            for (i = 0; i < 2; i++) {
                str = _gldbstring_entrypoint_1(strings, i);
                if (str != NULL) {
                    string_copy(mem->text[i], str);
                } else {
                    string_copy(mem->text[i], "");
                }
            }
            _gldbstring_free(textId);
        } else {
            for (i = 0; i < 2; i++) {
                string_copy(mem->text[i], "");
            }
        }
        textId = D_808012C0_chcredits[D_80127610.index - 1].unk5 + 0x1B88;
        string_copy(mem->text[2], _gldbstring_entrypoint_1(_gldbstring_entrypoint_0(NULL, textId), D_808012C0_chcredits[D_80127610.index - 1].unk6));
        _gldbstring_free(textId);
        return;
    }
    if (D_80801208_chcredits[D_80127610.index - 1].unk4 >= 0) {
        textId = D_80801208_chcredits[D_80127610.index - 1].unk4 + 0x1B68;
        strings = _gldbstring_entrypoint_0(NULL, textId);
        for (i = 0; i < 2; i++) {
            str = _gldbstring_entrypoint_1(strings, i);
            if (str != NULL) {
                string_copy(mem->text[i], str);
            } else {
                string_copy(mem->text[i], "");
            }
        }
        _gldbstring_free(textId);
    } else {
        for (i = 0; i < 2; i++) {
            string_copy(mem->text[i], "");
        }
    }
    textId = D_80127610.index + 0x1B6F;
    strings = _gldbstring_entrypoint_0(NULL, textId);
    for (i = 0; i < 3; i++) {
        str = _gldbstring_entrypoint_1(strings, i);
        if (str != NULL) {
            string_copy(mem->text[i + 2], str);
        } else {
            string_copy(mem->text[i + 2], "");
        }
    }
    _gldbstring_free(textId);
}

void func_80800710_chcredits(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 2:
            arg0->unk64_19 = TRUE;
            CREDITS_DATA(arg0)->timer = 1.0f;
            break;
        case 3:
            func_80800464_chcredits(arg0);
            arg0->unk58 = 0.75f;
            break;
        case 4:
            arg0->unk64_19 = FALSE;
            if (map_getCurrent() == MAP_116_TDL_INSIDE_MOUNTAIN) {
                arg0->unk58 = 10.0f;
            } else {
                arg0->unk58 = 7.0f;
            }
            break;
        case 5:
            arg0->unk58 = 0.75f;
            break;
        case 8:
            func_8080038C_chcredits();
            break;
        case 6:
            CREDITS_DATA(arg0)->timer = 1.0f;
            break;
    }
}

void func_80800800_chcredits(Actor *actor)
{
    f32 dt;
    s32 input[6];

    dt = time_getDelta();
    if ((s32) actor->unk70_10 >= 3 &&
        (s32) actor->unk70_10 < 6) {
        controller_copyFaceButtonsPrimary(0, input);
        if (input[1] == 1) {
            func_808000C8_chcredits();
        }
    }
    switch (actor->unk70_10) {
        case 2:
            if (CREDITS_DATA(actor)->timer <= 0) {
                func_80800710_chcredits(actor, 3);
                return;
            }
            CREDITS_DATA(actor)->timer = CREDITS_DATA(actor)->timer - dt;
            break;
        case 3:
            if (actor->unk58 <= 0) {
                func_80800710_chcredits(actor, 4);
                actor->unk6C_0 = 0xFF;
                break;
            }
            actor->unk58 = actor->unk58 - dt;
            actor->unk6C_0 = (u32) ml_map_f(actor->unk58, 0.75f, 0.0f, 0.0f, 255.0f);
            break;
        case 4:
            if (actor->unk58 <= 0) {
                func_80800710_chcredits(actor, 5);
                return;
            }
            actor->unk58 = actor->unk58 - dt;
            break;
        case 5:
            if (actor->unk58 <= 0) {
                func_80800300_chcredits(actor);
                actor->unk6C_0 = 0;
                break;
            }
            actor->unk58 = actor->unk58 - dt;
            actor->unk6C_0 = (u32) ml_map_f(actor->unk58, 0.75f, 0.0f, 255.0f, 0.0f);
            break;
        case 7:
            if (func_800C954C()) {
                return;
            }
            switch (map_getCurrent()) {
                case 0x19C:
                    if (flag_getAndSetValue(FLAG2_650_CREDITS_STARTING, 0)) {
                        func_8080038C_chcredits();
                    } else {
                        chcredits_entrypoint_0(0);
                    }
                    return;
                case 0x19D:
                    if (flag_getAndSetValue(FLAG2_650_CREDITS_STARTING, 0)) {
                        func_8080038C_chcredits();
                    } else {
                        chcredits_entrypoint_0(1);
                    }
            }
            return;
        case 6:
            if (CREDITS_DATA(actor)->timer <= 0) {
                func_80800710_chcredits(actor, 8);
                return;
            }
            CREDITS_DATA(actor)->timer = CREDITS_DATA(actor)->timer - dt;
        case 8:
            break;
    }
}

void func_80800BCC_chcredits(Actor *arg0)
{
}
void func_80800BD4_chcredits(Actor* arg0)
{
    s32 map;

    arg0->unk7A_14 = 0;
    ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
    map = map_getCurrent();
    if (map == MAP_19C_CS_CREDITS || map == MAP_19D_CS_CHARACTER_PARADE) {
        if (flag_getAndSetValue(FLAG2_650_CREDITS_STARTING, 0)) {
            func_80800710_chcredits(arg0, 6);
        } else {
            func_80800710_chcredits(arg0, 7);
        }
        func_808003E8_chcredits(arg0, 0);
    } else {
        func_808002A4_chcredits(arg0);
    }
}

void func_80800C84_chcredits(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 scale;
    s32 setting;

    scale = 0.0f;
    setting = _settings_isWideScreenEnabled();
    viewport_backupState();
    viewport_setNearAndFar(50.0f, 2000.0f);
    viewport_setPositionAndRotation(D_80801578_chcredits[setting], D_80801560_chcredits[setting]);
    viewport_update();
    viewport_setRenderPerspectiveMatrix(arg1);
    depthbuffer_clear(&arg1->gfx);
    gfx_setColorImageToTarget(&arg1->gfx);
    switch (arg0->unk70_10) {
        case 2:
            scale = ml_map_f(CREDITS_DATA(arg0)->timer, 1.0f, 0.0f, 1.0f, 0.0f);
            D_8080155C_chcredits = scale * 360.0f;
            break;
        case 6:
            scale = ml_map_f(CREDITS_DATA(arg0)->timer, 1.0f, 0.0f, 0.0f, 1.0f);
            D_8080155C_chcredits = scale * 360.0f;
            break;
        case 7:
        case 8:
            scale = 1.0f;
            break;
    }
    if (scale > 0.0f) {
        modelRender_setDepthMode(1);
        modelRender_draw(arg1, D_80801548_chcredits, D_80801554_chcredits, scale, NULL, asset_load(ASSET_9A1_MODEL_TOWER_OF_TRAGEDY_SIGN));
    }
    actor_draw(arg0, arg1);
    viewport_restoreState();
    viewport_setRenderPerspectiveMatrix(arg1);
}

void func_80800E4C_chcredits(char* str, s32 y, GraphicsBuffers* arg2, s32 alpha)
{
    f32 scale;
    s32 x;

    scale = _settings_isWideScreenEnabled() ? 0.95f : 1.0f;
    x = (304.0f - func_800B8CFC(str) * scale) / 2;
    graphics_setTextAlpha(alpha);
    graphics_setTextColors(0, 0, 0);
    graphics_setTextScale(scale);
    func_800B80D0(arg2);
    graphics_drawString(arg2, x + 1, y + 1, str);
    graphics_setTextColors(0xFF, 0xFF, 0xFF);
    graphics_setTextScale(scale);
    func_800B80D0(arg2);
    graphics_drawString(arg2, x, y + 1, str);
}

void func_80800F50_chcredits(Actor* arg0, GraphicsBuffers* arg1)
{
    CreditsMem* mem;
    s32 y;
    s32 y2;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    graphics_resetTextParams();
    func_800B7F14(arg1);
    func_800B8CB0(1);
    if (D_80127610.unk1 == 2) {
        y = 0xA0;
        y2 = 0xAF;
        if (string_length(mem->text[1])) {
            y = 0x91;
        }
    } else {
        y = 0x55;
        y2 = 0x78;
    }
    if (string_length(mem->text[0])) {
        if (string_length(mem->text[1])) {
            func_80800E4C_chcredits(mem->text[0], y - 7.5f, arg1, arg0->unk6C_0);
            func_80800E4C_chcredits(mem->text[1], y + 7.5f, arg1, arg0->unk6C_0);
        } else {
            func_80800E4C_chcredits(mem->text[0], y, arg1, arg0->unk6C_0);
        }
    }
    for (i = 0; i < 3; i++) {
        if (string_length(mem->text[i + 2])) {
            func_80800E4C_chcredits(mem->text[i + 2], i * 15 + y2, arg1, arg0->unk6C_0);
        }
    }
    func_800B811C(arg1);
}

void func_80801108_chcredits(Actor* arg0, GraphicsBuffers* arg1)
{
    s32 alpha;

    if (!arg0->unk64_19) {
        alpha = 0xFF - arg0->unk6C_0;
        if (alpha > 0xF5) {
            alpha = 0xFF;
        } else if (alpha < 0xA) {
            alpha = 0;
        }
        func_800B99CC(arg1, alpha, D_80801590_chcredits);
    }
    func_80800F50_chcredits(arg0, arg1);
    func_80800C84_chcredits(arg0, arg1);
}

ActorData* chcredits_entrypoint_2(void)
{
    return &D_8080159C_chcredits;
}
