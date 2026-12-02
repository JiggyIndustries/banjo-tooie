#include "ch/mine/light.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ u8 padC[0xC];
    /* 0x18 */ f32 brightness;
} MineLightData;

typedef struct {
    u8 r : 8;
    u8 g : 8;
    u8 b : 8;
} MineLightColor;

#define MINELIGHT_DATA(a) ((MineLightData*)(a)->actorData)

void func_8080011C_chminelight(Actor* this);

void func_808004CC_chminelight(Actor *arg0);
void func_808004D4_chminelight(Actor* this);
s32 func_80800000_chminelight(Actor* this, s32 msg, s32 arg2);

s16 D_80800660_chminelight[10] = {19, SFX_4FC_UNKNOWN, 13, 243, 268, 22, 12000, 2, 0, 0};
s16 D_80800674_chminelight[10] = {19, SFX_4FC_UNKNOWN, 13, 243, 268, 22, 6000, 2, 0, 0};
s32 D_80800688_chminelight[9] = {3, 4, 5, 6, 7, 8, 9, 10, 11};
ActorData D_808006AC_chminelight = {MARKER_2C8_GGM_MINE_LIGHT, PROP_303_GGM_MINE_LIGHT, 0, 4, NULL, func_8080011C_chminelight, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_808004CC_chminelight, NULL, 0x1B, 0, func_808004D4_chminelight,
    actor_new, {{-32768, 2}}, func_80800000_chminelight, NULL};

s32 func_80800000_chminelight(Actor* this, s32 msg, s32 arg2)
{
    unkStruct800ECD60 *world;
    f32 color[4];
    GlIdMake *model;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            world = _idworld_entrypoint_3(0x1AA);
            if (world != NULL) {
                color[0] = MINELIGHT_DATA(this)->brightness;
                color[1] = MINELIGHT_DATA(this)->brightness;
                color[2] = MINELIGHT_DATA(this)->brightness;
                color[3] = MINELIGHT_DATA(this)->brightness;
                if (model = func_800BEA88(0)) {
                    _idworldmake_entrypoint_1(model, 0x69, 0x1AA, 1);
                }
                if (model = func_800BEA88(1)) {
                    _idworldmake_entrypoint_1(model, 0x69, 0x1AA, 1);
                }
                func_800EDDDC(world, color, color, 0.0f);
            }
            if (_glcutDll_entrypoint_19(0x15)) {
                if (flag_getValue(FLAG3_9E0_GGM_POWER_HUT_BASEMENT_LIGHT_SWITCH_PRESSED)) {
                    _capod_entrypoint_13(this->unk0, NULL, 0, 0x6910);
                } else {
                    _capod_entrypoint_13(this->unk0, NULL, 2, 0x6910);
                }
                this->unk64_20 = TRUE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080011C_chminelight(Actor* this)
{
    MineLightColor* colors;
    f32 brightness;
    s32 color[3];
    s32 i;
    unkStruct800ECD60 *world;
    f32 sp3C[4];

    colors = actor_getAdditionalMem(this, 0);
    switch ((s32)this->unk70_10) {
        case 2:
            if (MINELIGHT_DATA(this)->brightness <= 0.975f) {
                if (globalTimer_getTimeMasked(3)) {
                    MINELIGHT_DATA(this)->brightness += 0.025f;
                }
            } else {
                this->unk70_10 = 3;
            }
            break;

        case 4:
            if (0.02f <= MINELIGHT_DATA(this)->brightness) {
                if (globalTimer_getTimeMasked(3)) {
                    MINELIGHT_DATA(this)->brightness -= 0.02f;
                }
            } else {
                this->unk70_10 = 1;
            }
            break;
    }
    if (MINELIGHT_DATA(this)->brightness != this->unk54) {
        brightness = MINELIGHT_DATA(this)->brightness;
        if (brightness < 0.9f && rand_f() < 0.8f) {
            brightness *= rand_fBounded(0.25f, 0.5f);
            func_800C8800(D_80800688_chminelight[this->unk6C_0], MINELIGHT_DATA(this)->position);
            if (this->unk70_10 == 2) {
                if (rand_f() < 0.3f) {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_80800660_chminelight);
                }
            } else if (rand_f() < 0.15f) {
                _subaddieaudioquick_entrypoint_2(this, this->position, D_80800674_chminelight);
            }
        }
        for (i = 0; i < 2; i++) {
            color[0] = colors[this->unk6C_0].r * brightness;
            color[1] = colors[this->unk6C_0].g * brightness;
            color[2] = colors[this->unk6C_0].b * brightness;
            light_setColors(D_80800688_chminelight[this->unk6C_0], color);
            if (this->unk6C_0 >= 8) {
                this->unk6C_0 = 0;
                this->unk54 = MINELIGHT_DATA(this)->brightness;
            } else {
                this->unk6C_0++;
            }
        }
    }
    world = _idworld_entrypoint_3(0x1AA);
    if (world != NULL) {
        sp3C[0] = MINELIGHT_DATA(this)->brightness;
        sp3C[1] = MINELIGHT_DATA(this)->brightness;
        sp3C[2] = MINELIGHT_DATA(this)->brightness;
        sp3C[3] = MINELIGHT_DATA(this)->brightness;
        func_800EDDDC(world, sp3C, sp3C, 0.0f);
    }
}

void func_808004CC_chminelight(Actor *arg0)
{
}

void func_808004D4_chminelight(Actor* this)
{
    MineLightColor* colors;
    s32 i;
    s32 color[3];

    colors = actor_getAdditionalMem(this, 0);
    for (i = 0; i < 9; i++) {
        func_800C8900(D_80800688_chminelight[i], color);
        colors[i].r = color[0];
        colors[i].g = color[1];
        colors[i].b = color[2];
    }
    if (flag_getValue(FLAG3_9E0_GGM_POWER_HUT_BASEMENT_LIGHT_SWITCH_PRESSED)) {
        if (this->unk70_10 != 3) {
            this->unk70_10 = 2;
            this->unk54 = -1.0f;
            if (!_glcutDll_entrypoint_19(0x15)) {
                MINELIGHT_DATA(this)->brightness = 1.0f;
            } else {
                MINELIGHT_DATA(this)->brightness = 0.0f;
            }
        }
    } else if (this->unk70_10 != 1) {
        this->unk70_10 = 4;
        this->unk54 = -1.0f;
        if (!_glcutDll_entrypoint_19(0x15)) {
            MINELIGHT_DATA(this)->brightness = 0.0f;
        } else {
            MINELIGHT_DATA(this)->brightness = 1.0f;
        }
    }
    func_8080011C_chminelight(this);
}

ActorData* chminelight_entrypoint_0(void)
{
    return &D_808006AC_chminelight;
}
