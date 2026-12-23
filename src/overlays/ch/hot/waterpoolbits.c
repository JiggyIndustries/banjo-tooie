#include "ch/hot/waterpoolbits.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} HotWaterpoolbitsData;

#define HOTWATERPOOLBITS_DATA(a) ((HotWaterpoolbitsData *) (a)->actorData)

typedef struct {
    /* 0x18 */ f32 alpha;
    /* 0x1C */ f32 offset;
    /* 0x20 */ u8 pad8[8];
    /* 0x28 */ s32 color[3];
} WaterPoolBitsData;

#define POOL_DATA(a) ((WaterPoolBitsData*)((a)->actorData))

void func_80800528_chhotwaterpoolbits(Actor* arg0);

extern ActorAnimation D_8011A270[];

void func_80800030_chhotwaterpoolbits(Actor* arg0);
s32 func_80800078_chhotwaterpoolbits(Actor* arg0, s32 msg, s32 arg2);
void func_80800124_chhotwaterpoolbits(Actor* arg0);
s32 func_808001A8_chhotwaterpoolbits(Actor* arg0, s32 msg, s32 arg2);
void func_8080024C_chhotwaterpoolbits(Actor *actor);
void func_80800204_chhotwaterpoolbits(Actor* arg0);
s32 func_808003E0_chhotwaterpoolbits(Actor* arg0, s32 msg, s32 arg2);
void func_80800718_chhotwaterpoolbits(Actor* arg0);
void func_808006BC_chhotwaterpoolbits(Actor* arg0);

ActorData D_80800930_chhotwaterpoolbits = {MARKER_339_HFP_HOT_POOL_SWITCH, PROP_427_HFP_HOT_POOL_SWITCH, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2060}}, NULL, func_80108ED0, 0, 0, func_80800030_chhotwaterpoolbits,
    actor_new, {{-32760, 11266}}, func_80800078_chhotwaterpoolbits, NULL};
ActorData D_80800978_chhotwaterpoolbits = {MARKER_0AC_DOOR, PROP_428_HFP_HOT_POOL_DOOR, ASSET_947_MODEL_HFP_HOT_POOL_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, FLAG_167_HFP_DRAINED_HOT_POOL, 0, {{0, 2052}}, NULL, NULL, 0, 0, func_80800124_chhotwaterpoolbits,
    actor_new, {{-32768, 11266}}, func_808001A8_chhotwaterpoolbits, NULL};
ActorData D_808009C0_chhotwaterpoolbits = {MARKER_158_GENERIC, PROP_439_HFP_HOT_POOL_MESH_CONTROLLER, 0, 1, NULL, func_8080024C_chhotwaterpoolbits, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800204_chhotwaterpoolbits,
    actor_new, {{-32768, 3586}}, func_808003E0_chhotwaterpoolbits, NULL};
ActorData D_80800A08_chhotwaterpoolbits = {MARKER_158_GENERIC, PROP_43A_HFP_HOT_WATER_CONTROLLER, 0, 1, NULL, func_80800718_chhotwaterpoolbits, func_80102EC0, func_8010A730,
    0xBB8, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_808006BC_chhotwaterpoolbits,
    actor_new, {{-32768, 1538}}, NULL, NULL};
s32 D_80800A50_chhotwaterpoolbits[3] = {255, 120, 120};
s32 D_80800A5C_chhotwaterpoolbits[3] = {255, 255, 255};
s16 D_80800A68_chhotwaterpoolbits[16] = {19, SFX_56A_DRAIN_LOOP, 24, 10, 192, 12, 0, 2304, 192, 268, 21, 51, 2380, 128, 0, 0};
s16 D_80800A88_chhotwaterpoolbits[28] = {
    3088, 29, ASSET_9DD_SPRITE_SMOKE_1, 45, 1000, 1200, 11, 0, 20, 0, 0, 24578, 34, 153, 256, 768, 896, 21, 0, 153, 42,
    0, 10, 140, 166, 15, 0, 0
};
s16 D_80800AC0_chhotwaterpoolbits[12] = {19, SFX_4DC_SIZZLING_NOISE, 13, 256, 332, 21, 0, 128, 102, 2, 0, 0};
f32 D_80800AD8_chhotwaterpoolbits[3] = {0.0f, -1.3e+02f, 0.0f};

ActorData* chhotwaterpoolbits_entrypoint_0(void)
{
    return &D_80800930_chhotwaterpoolbits;
}
ActorData* chhotwaterpoolbits_entrypoint_1(void)
{
    return &D_80800978_chhotwaterpoolbits;
}
ActorData* chhotwaterpoolbits_entrypoint_2(void)
{
    return &D_808009C0_chhotwaterpoolbits;
}
ActorData* chhotwaterpoolbits_entrypoint_3(void)
{
    return &D_80800A08_chhotwaterpoolbits;
}
void func_80800030_chhotwaterpoolbits(Actor* arg0)
{
    s32 drained;

    drained = _chswitch_entrypoint_7(arg0, FLAG_167_HFP_DRAINED_HOT_POOL);
    _chswitch_entrypoint_8(arg0, 0x200);
    if (drained) {
        _chswitch_entrypoint_9(arg0);
    }
}

s32 func_80800078_chhotwaterpoolbits(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (!flag_getValue(FLAG_31B_HFP_WATER_COOLED)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12B0_DIALOG_HOT_POOL_WATER_TOO_HOT, 0xF, arg0->position, 0);
            } else {
                event_sendToActorsOfType(PROP_428_HFP_HOT_POOL_DOOR, msg, 0);
                event_sendToActorsOfType(PROP_439_HFP_HOT_POOL_MESH_CONTROLLER, EVENT_0A_TRIGGER, 0x427);
                func_80103110(arg0, 0);
                _chswitch_entrypoint_9(arg0);
            }
            break;

        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}

void func_80800124_chhotwaterpoolbits(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 300.0f, 0x60, FLAG_167_HFP_DRAINED_HOT_POOL)) {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_6(arg0, 0.15f);
        _chdoormake_entrypoint_9(arg0, 0, 0xD, 0x10);
        _chdoormake_entrypoint_8(arg0, 0xD);
    }
}

s32 func_808001A8_chhotwaterpoolbits(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_0B_CAMERA_PATH_ENDED && arg2 == 0xD) {
        _capod_entrypoint_14();
        _glcutDll_entrypoint_6(MAP_1A7_JRL_JOLLY_ROGERS_LAGOON, 0x29);
        actor_mark_delete(arg0);
        return 4;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

void func_80800204_chhotwaterpoolbits(Actor* arg0)
{
    ml_vec3i_copy_dupe(POOL_DATA(arg0)->color, D_80800A50_chhotwaterpoolbits);
    POOL_DATA(arg0)->offset = 0.0f;
    POOL_DATA(arg0)->alpha = 127.0f;
}

void func_8080024C_chhotwaterpoolbits(Actor *actor)
{
    switch (actor->unk70_10) {
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 3);
                func_80103110(actor, 0);
            }
            func_800F3214(POOL_DATA(actor)->color, D_80800A50_chhotwaterpoolbits,
                          D_80800A5C_chhotwaterpoolbits,
                          ml_map_f(actor->unk58, 0.0f, 4.0f, 1.0f, 0.0f));
            POOL_DATA(actor)->offset = 0.0;
            break;
        case 3:
            ml_vec3i_copy_dupe(POOL_DATA(actor)->color, D_80800A5C_chhotwaterpoolbits);
            POOL_DATA(actor)->offset = 0.0;
            POOL_DATA(actor)->alpha = 100.0f;
            break;
        case 4:
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 3);
                func_80103110(actor, 0);
            }
            POOL_DATA(actor)->offset =
                func_800F12D4(actor->unk58, 0.0f, 10.0f, -800.0f, 0.0f);
            POOL_DATA(actor)->alpha =
                func_800F12D4(actor->unk58, 0.0f, 10.0f, 100.0f, 127.0f);
            ml_vec3i_copy_dupe(POOL_DATA(actor)->color, D_80800A5C_chhotwaterpoolbits);
            break;
        case 5:
            ml_vec3i_copy_dupe(POOL_DATA(actor)->color, D_80800A5C_chhotwaterpoolbits);
            POOL_DATA(actor)->alpha = 100.0f;
            POOL_DATA(actor)->offset = -800.0f;
            actor_mark_delete(actor);
    }
    func_80800528_chhotwaterpoolbits(actor);
}

s32 func_808003E0_chhotwaterpoolbits(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_0A_TRIGGER:
            if (arg2 == 0x3E7) {
                func_80101FDC(arg0, 2);
                func_80103110(arg0, 1);
                arg0->unk58 = 4.0f;
            } else {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800A68_chhotwaterpoolbits);
                func_80101FDC(arg0, 4);
                func_80103110(arg0, 1);
                arg0->unk58 = 10.0f;
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(FLAG_167_HFP_DRAINED_HOT_POOL)) {
                ml_vec3i_copy_dupe(POOL_DATA(arg0)->color, D_80800A5C_chhotwaterpoolbits);
                POOL_DATA(arg0)->alpha = 100.0f;
                POOL_DATA(arg0)->offset = -800.0f;
                actor_mark_delete(arg0);
            } else if (flag_getValue(FLAG_31B_HFP_WATER_COOLED)) {
                ml_vec3i_copy_dupe(POOL_DATA(arg0)->color, D_80800A5C_chhotwaterpoolbits);
                POOL_DATA(arg0)->offset = 0.0f;
                POOL_DATA(arg0)->alpha = 100.0f;
                func_80101FDC(arg0, 3);
            }
            func_80800528_chhotwaterpoolbits(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800528_chhotwaterpoolbits(Actor* arg0)
{
    GlIdMake *id;

    id = func_800BEA88(1);
    if (id) {
        _glid_entrypoint_0(id, 0xA, (GlIdRunFunc) _chhotwaterpoolbits_entrypoint_4, arg0->unk0);
    }
}

void chhotwaterpoolbits_entrypoint_4(s32 arg0, Vtx* src, Vtx* dst, s32 count, ActorMarker* arg4)
{
    Actor* actor;
    Vtx* end;
    u8 alpha;
    s16 offset;
    s32 i;

    actor = actorList_getFromMarker(arg4);
    alpha = (u32)POOL_DATA(actor)->alpha;
    offset = POOL_DATA(actor)->offset;
    for (end = dst + count; dst < end; dst++, src++) {
        for (i = 0; i < 3; i++) {
            dst->v.cn[i] = (src->v.cn[i] * POOL_DATA(actor)->color[i]) >> 8;
        }
        dst->v.cn[3] = alpha;
        dst->v.ob[1] = src->v.ob[1] + offset;
    }
}

void func_808006BC_chhotwaterpoolbits(Actor* arg0)
{
    if (arg0->unk74_7 == 0x33 && flag_getValue(FLAG_31B_HFP_WATER_COOLED)) {
        actor_mark_delete(arg0);
        return;
    }
    ml_vec3f_copy(HOTWATERPOOLBITS_DATA(arg0)->unk0, arg0->position);
}

void func_80800718_chhotwaterpoolbits(Actor* arg0)
{
    s32 character;
    s32 state;
    s32 result;
    s32 inMask;
    f32 pos[3];

    switch (arg0->unk70_10) {
        case 1:
            character = character_getActiveIndex();
            if (func_800F6A38(character)) {
                state = func_800F5C94(character);
                result = func_800F5D18(character);
                inMask = character_includedInTransformMask(character, 2);
                if (state != 0xC && state != 0xE && (result || inMask) && timer_reachedZero(&arg0->unk58)) {
                    func_800F7D90(character, 0x52, HOTWATERPOOLBITS_DATA(arg0)->unk0, 1);
                    func_80101FDC(arg0, 2);
                    chhotwaterpoolbits_entrypoint_5(arg0, 1.0f);
                    arg0->unk58 = 1.0f;
                }
            } else {
                character_getCoords(character, pos);
                pos[1] = character_getGroundHeight(character);
                if (character_getFloorProperties(character) & 0x08000000) {
                    ml_vec3f_copy(HOTWATERPOOLBITS_DATA(arg0)->unk0, pos);
                }
                arg0->unk58 = 0.04f;
            }
            break;

        case 2:
            if (timer_reachedZero(&arg0->unk58) && character_getCurrentHealth(character_getActiveIndex()) > 0) {
                func_80101FDC(arg0, 1);
                arg0->unk58 = 0.04f;
            }
            break;
    }
}

void chhotwaterpoolbits_entrypoint_5(Actor* arg0, f32 arg1)
{
    f32 dst[3];
    f32 pos[3];
    s32 character;

    character = character_getActiveIndex();
    func_800F7620(character, 1.0f, 0.5f, 0.4f);
    character_getCoords(character, pos);
    ml_vec3f_sum(dst, pos, D_80800AD8_chhotwaterpoolbits);
    func_800BABB8(0, pos, dst, arg1, D_80800A88_chhotwaterpoolbits);
    _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800AC0_chhotwaterpoolbits);
}
