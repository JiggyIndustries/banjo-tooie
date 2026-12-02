#include "ch/anglerboss/flare.h"

typedef struct {
    /* 0x18 */ f32 yaw;
    /* 0x1C */ f32 pad4[3];
    /* 0x28 */ f32 velocity[3];
} AnglerBossFlareData;

#define FLARE_DATA(a) ((AnglerBossFlareData*)((a)->actorData))

void func_80800190_changlerbossflare(Actor* arg0);
void func_8080021C_changlerbossflare(Actor* arg0);
void func_808003A4_changlerbossflare(Actor* arg0);

void changlerbossflare_update(Actor* arg0);
void func_8080000C_changlerbossflare(Actor* arg0);
s32 changlerbossflare_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800480_changlerbossflare = {MARKER_2A8_LORD_WOO_FAK_FAK_FLARE, PROP_45F_LORD_WOO_FAK_FAK_FLARE, ASSET_7FB_MODEL_FLARE, 1, NULL, changlerbossflare_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{2, 4100}}, NULL, func_80108ED0, 0, 0, func_8080000C_changlerbossflare,
    actor_new, {{0, 0}}, changlerbossflare_eventHandler, NULL};
s16 D_808004C8_changlerbossflare[10] = {19, SFX_5E0_FLARE_APPEAR, 27, 24, 2, 13, 320, 345, 0, 0};
s16 D_808004DC_changlerbossflare[12] = {19, SFX_52E_SPARK_LOOP, 27, 24, 1, 1000, 8000, 14, 192, 217, 384, 0};
s32 D_808004F4_changlerbossflare[3] = {0xFF, 0xFF, 0x60};
s16 D_80800500_changlerbossflare[30] = {
    29, ASSET_9EA_SPRITE_DARK_ORANGE_SPARKLE, 22, 512, 21, 0, 153, 43, 192, 256, 34, 204, 256, 64, 89, 45, 100, 200, 14, 40, 60, 27,
    -150, -100, 39, -200, -200, 200, 200, 0
};
s16 D_8080053C_changlerbossflare[10] = {19, SFX_413_EXPLOSION_1, 27, 24, 2, 13, 294, 320, 0, 0};
s16 D_80800550_changlerbossflare[24] = {22, 4, 34, 153, 204, 38, 51, 21, 25, 153, 43, 153, 204, 39, 20, 20, 60, 60, 282, 0, 0, 0, 0, 0};

ActorData* changlerbossflare_entrypoint_0(void)
{
    return &D_80800480_changlerbossflare;
}
void func_8080000C_changlerbossflare(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004C8_changlerbossflare);
    func_8010A3E8(arg0, 0.3f);
    arg0->unk54s = light_createNew();
    arg0->unk70_0 = TRUE;
}

// func_80800068_changlerbossflare
void changlerbossflare_update(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808004DC_changlerbossflare);
    FLARE_DATA(arg0)->yaw += time_getDelta() * 300.0f;
    if (arg0->unk70_10 == 1) {
        func_800C8E54(arg0->unk54s, arg0->scale * 400.0f, arg0->scale * 1000.0f);
        light_setColors(arg0->unk54s, D_808004F4_changlerbossflare);
        light_setPosition(arg0->unk54s, arg0->position);
        func_8080021C_changlerbossflare(arg0);
        func_808003A4_changlerbossflare(arg0);
        if (func_8010B990(arg0, 0x400007) & 0x20) {
            func_80800190_changlerbossflare(arg0);
        }
    }
}

// func_80800154_changlerbossflare
s32 changlerbossflare_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            func_80800190_changlerbossflare(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800190_changlerbossflare(Actor* arg0)
{
    if (arg0->unk54s != 0) {
        arg0->unk54s = _chlightfader_entrypoint_1(arg0->unk54s, 1.4f, 2);
    }
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 0xC, D_80800500_changlerbossflare);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080053C_changlerbossflare);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void func_8080021C_changlerbossflare(Actor* arg0)
{
    f32 angles[3];
    f32 pos[3];
    f32 offset[3];
    s32 i;
    f32 yaw;
    f32 dist;
    Emitter *sp6C;

    func_800F1A88(FLARE_DATA(arg0)->velocity, angles);
    angles[0] += 90;
    angles[2] = 0.0f;
    if (globalTimer_getTimeMasked(1) == 0) {
        dist = func_80103EAC(arg0) * 0.35f;
        sp6C = func_800B53A4(4);
        func_800BA3FC(sp6C, ASSET_9E2_SPRITE_GOLD_SPARKLE);
        for (i = 0, yaw = 0.0f; i < 4; i++, yaw += 90.0f) {
            ml_vec3f_getVecFromYaw(offset, FLARE_DATA(arg0)->yaw + yaw, dist);
            func_800EF5A0(offset, angles, offset[0], offset[1], offset[2]);
            ml_vec3f_sum(pos, arg0->position, offset);
            func_800BABB8(sp6C, pos, NULL, 1.0f, D_80800550_changlerbossflare);
        }
    }
}

void func_808003A4_changlerbossflare(Actor* arg0)
{
    f32 playerPos[3];
    f32 angles[2];

    if (arg0->unk64_20) {
        if (func_800F6438(arg0->unk6C_0)) {
            character_getCoords(arg0->unk6C_0, playerPos);
            if (ml_vec3f_distance_sq(arg0->position, playerPos) < 1440000.0f) {
                arg0->unk64_20 = FALSE;
            } else {
                func_800F18FC(arg0->position, playerPos, angles);
                func_800EEBF0(FLARE_DATA(arg0)->velocity, angles, ml_vec3f_magnitude(FLARE_DATA(arg0)->velocity));
            }
        }
    }
}
