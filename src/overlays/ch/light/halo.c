#include "ch/light/halo.h"

typedef struct {
    /* 0x00 */ f32 range[2];
} LightHaloRange;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 light;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ u8 probe;
} LightHaloData;

#define LIGHTHALO_DATA(a) ((LightHaloData*)(a)->actorData)

typedef struct Mass46HaloRange {
    f32 inner;
    f32 outer;
} Mass46HaloRange;

void chlighthalo_update(Actor* arg0);
void func_80800068_chlighthalo(Actor* arg0, GraphicsBuffers* arg1);
void func_80800030_chlighthalo(Actor* arg0);
void func_80800630_chlighthalo(Actor *arg0);
s32 chlighthalo_eventHandler(Actor *actor, s32 msg, s32 unk_2);

LightHaloRange D_808006A0_chlighthalo = {{2.5e+02f, 4e+02f}};
ActorData D_808006A8_chlighthalo = {MARKER_158_GENERIC, PROP_50A_LIGHT_HALO, ASSET_9C7_SPRITE_LIGHT_HALO, 1, NULL, chlighthalo_update, func_80105834, func_80800068_chlighthalo,
    0, 0, 0.0f, 0, 0, {{2, 0}}, func_80800030_chlighthalo, NULL, 0, 0, func_80800630_chlighthalo,
    actor_new, {{-32768, 1026}}, chlighthalo_eventHandler, NULL};

// func_80800000_chlighthalo
void chlighthalo_update(Actor* arg0) {
    if (LIGHTHALO_DATA(arg0)->probe) {
        func_800E8830(LIGHTHALO_DATA(arg0)->probe, arg0->position);
    }
}

void func_80800030_chlighthalo(Actor* arg0) {
    if (LIGHTHALO_DATA(arg0)->probe) {
        func_800E87E0(LIGHTHALO_DATA(arg0)->probe);
        LIGHTHALO_DATA(arg0)->probe = 0;
    }
}

void func_80800068_chlighthalo(Actor* arg0, GraphicsBuffers* arg1) {
    f32 screen[2];
    s32 target = 0;
    s32 visible;
    f32 fadeX;
    f32 fadeY;
    f32 scale[3];

    visible = func_800E8918(LIGHTHALO_DATA(arg0)->probe, func_800A89F8(), NULL, screen);
    switch (visible) {
    case -1:
        if (arg0->unk64_20) {
            fadeX = 1.0f;
            fadeY = 1.0f;
            if (screen[0] < arg0->scale * -30.0f || 304.0f + arg0->scale * 30.0f < screen[0]) {
                fadeX = -1.0f;
            } else if (screen[0] <= 0.0f && arg0->scale * -30.0f <= screen[0]) {
                fadeX = ml_map_f(screen[0], 0.0f, arg0->scale * -30.0f, 1.0f, 0.0f);
            } else if (304.0f <= screen[0] && screen[0] <= 304.0f + arg0->scale * 30.0f) {
                fadeX = ml_map_f(screen[0], 304.0f, 304.0f + arg0->scale * 30.0f, 1.0f, 0.0f);
            }
            if (screen[1] < arg0->scale * -30.0f || 228.0f + arg0->scale * 30.0f < screen[1]) {
                fadeY = -1.0f;
            } else if (screen[1] <= 0.0f && arg0->scale * -30.0f <= screen[1]) {
                fadeY = ml_map_f(screen[1], 0.0f, arg0->scale * -30.0f, 1.0f, 0.0f);
            } else if (228.0f <= screen[1] && screen[1] <= 228.0f + arg0->scale * 30.0f) {
                fadeY = ml_map_f(screen[1], 228.0f, 228.0f + arg0->scale * 30.0f, 1.0f, 0.0f);
            }
            if (fadeY != -1.0f && fadeY != -1.0f) {
                target = (fadeX + fadeY) * 0.5f * 255.0f;
                visible = 1;
                break;
            }
        }
    case 0:
        target = arg0->alpha * 0.3f;
        if (target != 0) {
            visible = 1;
        }
        break;
    case 1:
        target = 0xFF;
        break;
    }
    arg0->alpha = (arg0->alpha + target) >> 1;
    if (visible == 1) {
        _subaddiedraw25d_entrypoint_0(arg0);
        ml_vec3f_assign_value(scale, arg0->scale, arg0->scale, arg0->scale);
        func_800E2588(0);
        func_800E24F8(arg0->unk98, arg0->unk99, arg0->unk9A);
        func_800E257C(arg0->alpha);
        func_800E2AA4(arg1, asset_load(arg0->unk0->unk14), 0, 0, arg0->position, scale);
        arg0->unk64_20 = TRUE;
    } else {
        arg0->unk64_20 = FALSE;
    }
}

// Matching: the line breaks in this function are needed for the match.
// Message 0x95: variant picks the colour; variants below 60 also get a point light.
// func_80800448_chlighthalo
s32 chlighthalo_eventHandler(Actor *actor, s32 msg, s32 unk_2)
{
    s32 color;
    s32 rgb[3];
    Mass46HaloRange radius;

    if (msg == EVENT_95_ACTOR_SPAWNED) {
        switch (actor->unk74_7) {
            case 50:
            case 60:
                color = 0xFFFF2000;
                break;
            case 51:
            case 61:
                color = 0x20FF0000;
                break;
            case 52:
            case 62:
                color = 0xFF202000;
                break;
            case 53:
            case 54:
            case 63:
            case 64:
                color = 0x20FFFF00;
                break;
            case 55:
            case 65:
                color = 0xFF802000;
                break;
            case 56:
            case 66:
                color = 0xFF60FF00;
                break;
            case 57:
            case 67:
                color = 0xFFFFFF00;
                break;
            default:
                color = 0xFFFFFF00;
                break;
        }
        rgb[0] = (color & 0xFF000000) >> 24; rgb[1] = (u32) (color & 0xFF0000) >> 16; rgb[2] = (u32) (color & 0xFF00) >> 8;
        _subaddiefade_entrypoint_11(actor, rgb);
        if ((s32) actor->unk74_7 < 60) {
            if (func_800BF8E4() > 0) {
                radius = (*(Mass46HaloRange *) &D_808006A0_chlighthalo);
                radius.inner *= actor->scale;
                radius.outer *= actor->scale;
                LIGHTHALO_DATA(actor)->light = light_createNew();
                func_800C8FB0(LIGHTHALO_DATA(actor)->light, rgb[0], rgb[1], rgb[2]);
                light_setPosition(LIGHTHALO_DATA(actor)->light, actor->position);
                func_800C8F64(LIGHTHALO_DATA(actor)->light, 5);
                func_800C8D4C(LIGHTHALO_DATA(actor)->light, &radius.inner);
                func_800C8FE0(LIGHTHALO_DATA(actor)->light, 1);
            }
        }
        LIGHTHALO_DATA(actor)->probe = func_800E8714(1);
        func_800E8830(LIGHTHALO_DATA(actor)->probe, actor->position);
        actor->rotation[1] += 50.0f;
        func_800E8870(LIGHTHALO_DATA(actor)->probe, 50.0f);
        actor->unk64_20 = 0;
        actor->alpha = 0;
        return 1;
    }
    return 0;
}

void func_80800630_chlighthalo(Actor *arg0) 
{
}
ActorData* chlighthalo_entrypoint_0(void)
{
    return &D_808006A8_chlighthalo;
}
