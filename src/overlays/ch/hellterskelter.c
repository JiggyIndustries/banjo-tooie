#include "ch/hellterskelter.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} HellterSkelterData;

#define HS_DATA(a) ((HellterSkelterData*)(a)->actorData)

void func_808004D0_chhellterskelter(Actor* arg0);
void func_80800540_chhellterskelter(Actor* arg0);
void func_808005E0_chhellterskelter(Actor* arg0);
void func_80800680_chhellterskelter(Actor* arg0, PropId arg1);

extern ActorAnimation D_8011A270[];

void func_808000A8_chhellterskelter(Actor* arg0);
void func_80800024_chhellterskelter(Actor* arg0);
s32 func_80800158_chhellterskelter(Actor* arg0, s32 msg, s32 arg2);
void func_80800274_chhellterskelter(Actor *arg0);
s32 func_80800294_chhellterskelter(Actor* arg0, s32 arg1, s32 arg2);
void func_808002F0_chhellterskelter(Actor* arg0);
void func_808002E8_chhellterskelter(Actor *arg0);

ActorAnimation D_808007B0_chhellterskelter[3] = {{0.0f, 0, 0}, {10.53f, ASSET_100_ANIM_HOTHEAD_CHASE, 0x400}, {10.53f, ASSET_100_ANIM_HOTHEAD_CHASE, 0}};
ActorData D_808007C8_chhellterskelter = {MARKER_2A0_HELLTER_SKELTER_CONTROLLER, PROP_339_HELLTER_SKELTER_CONTROLLER, 0, 1, NULL, func_808000A8_chhellterskelter, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_80800024_chhellterskelter,
    actor_new, {{-32768, 1538}}, func_80800158_chhellterskelter, NULL};
ActorData D_80800810_chhellterskelter = {MARKER_343_SWITCH, PROP_33B_HELLTER_SKELTER_SHOCK_PAD_SWITCH, ASSET_752_MODEL_SHOCK_PAD_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800274_chhellterskelter,
    actor_new, {{-32768, 11266}}, func_80800294_chhellterskelter, NULL};
ActorData D_80800858_chhellterskelter = {MARKER_2A1_HELLTER_SKELTER_HOTHEAD, PROP_33A_HELLTER_SKELTER_HOTHEAD, ASSET_6B8_MODEL_HOTHEAD, 1, D_808007B0_chhellterskelter, func_80102EC0, func_808002F0_chhellterskelter,
    actor_draw, 0, 0, 0.0f, 0, 0, {{2, 4384}}, NULL, func_80108ED0, 0, 0, func_808002E8_chhellterskelter,
    actor_new, {{-32768, 1024}}, NULL, NULL};
s16 D_808008A0_chhellterskelter[6] = {19, SFX_63C_HOTHEAD_IDLE, 13, 243, 268, 0};
s16 D_808008AC_chhellterskelter[10] = {19, SFX_410_BIGBUTT_SLIDE, 13, 192, 217, 24, 1, 300, 1200, 0};
s16 D_808008C0_chhellterskelter[26] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 27, 150, 250, 32, -16192, -16257, 22, 8, 34, 153, 179, 217, 230, 21, 0, 128, 30, 5,
    10, 43, 192, 307, 0, 0
};
s16 D_808008F4_chhellterskelter[24] = {
    29, ASSET_9D3_SPRITE_PARTICLE_UNKNOWN, 20, 22, 0, 7, 1, 22, 4096, 45, 400, 600, 34, 25, 51, 12, 25, 11, 10, 40, 10, -10, 0, 0
};
s16 D_80800924_chhellterskelter[10] = {19, SFX_60F_BANJO_LANDING_05, 13, 243, 268, 1, 500, 2000, 0, 0};
s16 D_80800938_chhellterskelter[30] = {
    2064, 29, ASSET_9DD_SPRITE_SMOKE_1, 45, 600, 800, 11, 20, 50, 10, 0, 31, -16192, -16384, 34, 153, 256, 512, 640, 21,
    0, 153, 42, 0, 10, 204, 256, 15, 0, 0
};
s16 D_80800974_chhellterskelter[14] = {19, SFX_4DC_SIZZLING_NOISE, 13, 204, 230, 21, 128, 102, 51, 1, 500, 2000, 0, 0};

ActorData* chhellterskelter_entrypoint_0(void)
{
    return &D_808007C8_chhellterskelter;
}
ActorData* chhellterskelter_entrypoint_1(void)
{
    return &D_80800810_chhellterskelter;
}
ActorData* chhellterskelter_entrypoint_2(void)
{
    return &D_80800858_chhellterskelter;
}
void func_80800024_chhellterskelter(Actor* arg0)
{
    Prop* propA;
    Prop* propB;

    propA = _gccubesearch_entrypoint_0(PROP_154_POINT_A_UNKNOWN, arg0);
    propB = _gccubesearch_entrypoint_0(PROP_320_POINT_B_UNKNOWN, arg0);
    ml_vec3s_to_vec3f(HS_DATA(arg0)->unk0, propA->position);
    ml_vec3s_to_vec3f(HS_DATA(arg0)->unk10, propB->position);
    if (flag_getValue(FLAG3_A4B_WW_HELLTER_SKELTER_SHOCK_PAD_SWITCH_PRESSED)) {
        arg0->unk64_20 = FALSE;
        actor_queueSpawnCall(arg0, PROP_210_SHOCK_SPRING_PAD);
    }
}

void func_808000A8_chhellterskelter(Actor* arg0)
{
    if (arg0->unk64_19 && !flag_getValue(FLAG3_A4B_WW_HELLTER_SKELTER_SHOCK_PAD_SWITCH_PRESSED)) {
        if (!flag_getAndSetValue(FLAG2_6A2_WW_HELLTER_SKELTER_SHOCK_PAD_DISAPPEARS_CUTSCENE, 1)) {
            _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x10);
        }
        _chshockjump_entrypoint_2(arg0->unk3C);
        arg0->unk3C = NULL;
        arg0->unk64_19 = FALSE;
    }
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        actor_queueSpawnCall(arg0, PROP_33A_HELLTER_SKELTER_HOTHEAD);
        arg0->unk58 = rand_fBounded(6.0f, 8.0f);
    }
}

s32 func_80800158_chhellterskelter(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800680_chhellterskelter(arg0, arg2);
            break;

        case EVENT_0E_CAMERA_UPDATE:
            if (arg2 == 1 && _capod_entrypoint_17(0.9f)) {
                arg0->unk64_20 = TRUE;
                actor_queueSpawnCall(arg0, 0x210);
            }
            return 3;

        case EVENT_0A_TRIGGER:
            if (!flag_getAndSetValue(FLAG2_6A1_WW_HELLTER_SKELTER_SHOCK_PAD_APPEARS_CUTSCENE, 1)) {
                _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x10);
            } else {
                arg0->unk64_20 = FALSE;
                actor_queueSpawnCall(arg0, 0x210);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (arg0->unk3C == NULL) {
                _subaddiefind_entrypoint_10(arg0, PROP_210_SHOCK_SPRING_PAD, 0);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800274_chhellterskelter(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG3_A4B_WW_HELLTER_SKELTER_SHOCK_PAD_SWITCH_PRESSED);
}

s32 func_80800294_chhellterskelter(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_339_HELLTER_SKELTER_CONTROLLER, EVENT_0A_TRIGGER, 0);
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_808002E8_chhellterskelter(Actor *arg0)
{
}
void func_808002F0_chhellterskelter(Actor* arg0)
{
    f32 prevY;
    s32 player;
    s32 inRange;
    Unk80105494* path;

    prevY = arg0->position[1];
    player = character_getActiveIndex();
    if (character_includedInTransformMask(player, 0x8000) || !func_800F6478(player)) {
        func_800F4F34(player, arg0->position, 50.0f, 80.0f);
    }
    func_80105834(arg0);
    func_808004D0_chhellterskelter(arg0);
    if (!arg0->unk64_20 && func_8010CAC0(arg0->position, 400)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008A0_chhellterskelter);
        arg0->unk64_20 = TRUE;
    }
    switch (arg0->unk70_10) {
        case 1:
            inRange = func_8010CAC0(arg0->position, 0x5DC);
            path = func_80105494(arg0);
            if (inRange || (!inRange && arg0->unk5F)) {
                _subaddieaudioloop_entrypoint_5(arg0, arg0->position, inRange, 0x4B0, D_808008AC_chhellterskelter);
            }
            if (path->path_t > 0.94f) {
                func_80101FDC(arg0, 2);
            }
            break;

        case 2:
            if (-110.0f < prevY && arg0->position[1] <= -110.0f) {
                func_80800540_chhellterskelter(arg0);
            }
            if (func_80105998(arg0, 0.985f)) {
                func_808005E0_chhellterskelter(arg0);
            }
            if (func_80105A5C(arg0)) {
                actor_mark_delete(arg0);
            }
            break;
    }
}

void func_808004D0_chhellterskelter(Actor* arg0)
{
    if (func_80105494(arg0)->path_t > 0.9f) {
        return;
    }
    if (rand_percentChance(0.1f)) {
        func_800BBCB8(arg0->position, NULL, 1.0f, 1, D_808008C0_chhellterskelter);
    }
}

void func_80800540_chhellterskelter(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] -= 100.0f;
    ml_translateAngleDist(pos, arg0->rotation[1] + 180.0f, 50.0f);
    func_800BBCB8(arg0->position, pos, 1.0f, 10, D_808008F4_chhellterskelter);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800924_chhellterskelter);
}

void func_808005E0_chhellterskelter(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] -= 100.0f;
    ml_translateAngleDist(pos, arg0->rotation[1] + 180.0f, 50.0f);
    func_800BABB8(0, arg0->position, pos, 1.0f, D_80800938_chhellterskelter);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800974_chhellterskelter);
}

void func_80800680_chhellterskelter(Actor* arg0, PropId arg1)
{
    f32 rotation[2];
    Actor* child;
    Unk80132ED0* marker;
    Actor* spawned;

    switch (arg1) {
        case PROP_33A_HELLTER_SKELTER_HOTHEAD:
            marker = arg0->unk0;
            rotation[0] = 0.0f;
            rotation[1] = arg0->rotation[1];
            child = func_8010856C(arg1, HS_DATA(arg0)->unk0, rotation);
            arg0 = actorList_getFromMarker(marker);
            func_80102FDC(child, arg0->scale);
            func_80105A9C(child, 700.0f);
            break;

        case PROP_210_SHOCK_SPRING_PAD:
            spawned = func_80108528(arg1, HS_DATA(arg0)->unk10, 0, &arg0);
            func_80102FDC(spawned, 0.7f);
            if (arg0->unk64_20) {
                _subaddiefade_entrypoint_2(spawned);
                _chappearfx_entrypoint_1(spawned, 0x22, 1, 1.0f);
            }
            arg0->unk64_20 = FALSE;
            arg0->unk64_19 = TRUE;
            arg0->unk3C = spawned->unk0;
            break;
    }
}
