#include "ch/worlddoors.h"

typedef struct {
    /* 0x18 */ f32 unk0[3];
    /* 0x24 */ s32 unkC;
    /* 0x28 */ f32 unk10[3];
    /* 0x34 */ u8 unk1C;
} WorldDoorsData;

#define DOOR_DATA(a) ((WorldDoorsData*)((a)->actorData))

s32 func_80800068_chworlddoors(Actor *actor);
void func_80800388_chworlddoors(Actor* arg0);
void func_80800798_chworlddoors(Actor* arg0, GraphicsBuffers* arg1);
void func_80800750_chworlddoors(Actor* arg0);
s32 func_808006A8_chworlddoors(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800990_chworlddoors[36] = {
    29, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE, 27, -800, -600, 45, 800, 1000, 14, 0, 40, 22, 4098, 34, 51, 76, 153, 230, 21, 0, 204,
    43, 192, 384, 4, 76, 7, 2, 0, 0, -15563, 0, -15600, 0, -15605, 0
};
s16 D_808009D8_chworlddoors[8] = {19, SFX_673_UNKNOWN, 32, 2, 10, 217, 0, 0};
s16 D_808009E8_chworlddoors[8] = {19, SFX_4A9_UNKNOWN, 2, 30, 10, 256, 0, 0};
s32 D_808009F8_chworlddoors[3] = {255, 255, 255};
ActorData D_80800A04_chworlddoors = {MARKER_158_GENERIC, PROP_51B_WORLD_DOORS, ASSET_966_MODEL_IOH_WORLD_OPENING_UNKNOWN, 1, NULL, func_80800388_chworlddoors, func_80105834, func_80800798_chworlddoors,
    0, 0, 0.0f, 0, 0, {{2, 4096}}, func_80800750_chworlddoors, func_80108ED0, 0,
    0, NULL, actor_new, {{-32704, 1026}}, func_808006A8_chworlddoors, NULL};

void func_80800000_chworlddoors(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, DOOR_DATA(arg0)->unk10);
    ml_translateAngleDist_3D(pos, arg0->rotation[0], arg0->rotation[1], -50.0f);
    func_800BBCB8(DOOR_DATA(arg0)->unk10, pos, 1.0f, 6, D_80800990_chworlddoors);
}

// Finds the start/end props of the world entrance.
s32 func_80800068_chworlddoors(Actor *actor)
{
    Prop *prop_ids[2];
    f32 rot[2];
    s32 unk_0;
    s32 count;
    s32 i;
    s32 world_prop;
    Prop **prop;

    world_prop = _sujiggy_entrypoint_22(actor->unk79_4);
    count = _gccubesearch_entrypoint_9(PROP_4DC_WORLD_DOORS_START, prop_ids, 2);
    i = 0;
    if (count > 0) {
        prop = prop_ids;
        do {
            if (_gspropctrl_entrypoint_8(*prop) == world_prop + 0x32) {
                _gspropctrl_entrypoint_11(*prop, DOOR_DATA(actor)->unk0);
                unk_0 = _gspropctrl_entrypoint_13(*prop) - 1;
                actor->rotation[2] = _gspropctrl_entrypoint_12(*prop);
            }
            i++;
            prop++;
        } while (i != count);
        i = 0;
    }
    count = _gccubesearch_entrypoint_9(PROP_4DD_WORLD_DOORS_END, prop_ids, 2);
    if (count > 0) {
        prop = prop_ids;
        do {
            if (_gspropctrl_entrypoint_8(*prop) == world_prop + 0x32) {
                _gspropctrl_entrypoint_11(*prop, DOOR_DATA(actor)->unk10);
                actor->unk54 = _gspropctrl_entrypoint_13(*prop) / 10.0f;
                actor->unk50 = _gspropctrl_entrypoint_12(*prop) / 10.0f;
            }
            i++;
            prop++;
        } while (i != count);
    }
    func_800F18FC(DOOR_DATA(actor)->unk10, DOOR_DATA(actor)->unk0, rot);
    actor->rotation[0] = rot[0];
    actor->rotation[1] = rot[1];
    func_800EEBF0(DOOR_DATA(actor)->unk0, rot, 4000.0f);
    ml_vec3f_add(DOOR_DATA(actor)->unk0, DOOR_DATA(actor)->unk10);
    return unk_0;
}

void func_80800214_chworlddoors(Actor* arg0, s32 state)
{
    s32 sp24;

    switch (state) {
        case 1:
            sp24 = func_80800068_chworlddoors(arg0);
            ml_vec3f_copy(arg0->position, DOOR_DATA(arg0)->unk0);
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, sp24, 0x6830);
            arg0->unk58 = 0.0f;
            break;

        case 2:
            DOOR_DATA(arg0)->unk1C = 0;
            arg0->unk58 = 1.0f;
            break;

        case 3:
            arg0->unk58 = 0.8f;
            DOOR_DATA(arg0)->unk1C = 0;
            func_800C3F48(0x7FFFF800 + SFX_490_GRUNTY_SPELL_ATTACK_2);
            break;

        case 4:
            func_800E1720(DOOR_DATA(arg0)->unkC - 1);
            _subaddieaudioloop_entrypoint_2(arg0);
            arg0->unk58 = 2.0f;
            func_8010A800(arg0, 3);
            break;

        case 5:
            event_sendToActorsOfType(_sujiggy_entrypoint_23(arg0->unk79_4), EVENT_07_ACTIVATE, arg0->unk50);
            arg0->unk58 = arg0->unk50;
            break;

        case 6:
            if (arg0->unk79_4 == 0) {
                DOOR_DATA(arg0)->unkC = func_800E15CC(2, 50.0f, 0.5f);
                func_80018820(0, 1.0f, 0.4f);
            }
            arg0->unk58 = arg0->unk54;
            break;
    }
    func_80101FDC(arg0, state);
}

void func_80800388_chworlddoors(Actor* arg0)
{
    f32 t;

    switch (arg0->unk70_10) {
        case 1:
            t = _capod_entrypoint_18();
            if (t < 0.1f) {
                t = 0.1f;
            }
            if (DOOR_DATA(arg0)->unkC == 0) {
                DOOR_DATA(arg0)->unkC = func_800E15CC(0, 0.0f, 1.0f) + 1;
            }
            func_800E13F0(DOOR_DATA(arg0)->unkC - 1, t * 10.0f);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009E8_chworlddoors);
            func_800C4B70(24000.0f * t);
            func_80018820(0, t, 0.1f);
            break;

        case 2:
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009E8_chworlddoors);
            func_800C4B70(24000);
            func_80018820(0, 1.0f, 0.1f);
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80800214_chworlddoors(arg0, 3);
                ml_vec3f_copy(arg0->position, DOOR_DATA(arg0)->unk10);
            } else {
                ml_vec3f_interpolate(arg0->position, DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk10, ml_map_f(arg0->unk58, 1.0f, 0.0f, 0.0f, 1.0f));
            }
            DOOR_DATA(arg0)->unk1C = _subaddieaudioloop_entrypoint_7(DOOR_DATA(arg0)->unk1C, arg0->position, 1, D_808009D8_chworlddoors, 0);
            break;

        case 3:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80800214_chworlddoors(arg0, 4);
                DOOR_DATA(arg0)->unk1C = _subaddieaudioloop_entrypoint_3(DOOR_DATA(arg0)->unk1C);
                _subaddieaudioloop_entrypoint_2(arg0);
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009E8_chworlddoors);
                func_800C4B70(24000);
                func_80018820(0, 1.0f, 0.1f);
                func_80800000_chworlddoors(arg0);
                arg0->scale = ml_map_f(arg0->unk58, 0.8f, 0.0f, 1.0f, 0.001f);
                DOOR_DATA(arg0)->unk1C = _subaddieaudioloop_entrypoint_7(DOOR_DATA(arg0)->unk1C, arg0->position, 1, D_808009D8_chworlddoors, 0);
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009E8_chworlddoors);
                func_800C4B70(24000);
            }
            break;

        case 4:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80800214_chworlddoors(arg0, 5);
            }
            break;

        case 5:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80800214_chworlddoors(arg0, 6);
            }
            break;

        case 6:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                _glcutDll_entrypoint_17();
            }
            break;
    }
}

s32 func_808006A8_chworlddoors(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            if (arg2 >= 0x7A && arg2 < 0x84) {
                arg0->unk79_4 = arg2 - 0x7A;
                func_8010A800(arg0, 0);
                func_80800214_chworlddoors(arg0, 1);
                return TRUE;
            }
            actor_mark_delete(arg0);
            return FALSE;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg0->unk70_10 == 1) {
                func_80800214_chworlddoors(arg0, 2);
            }
            return 3;
    }
    return FALSE;
}

void func_80800750_chworlddoors(Actor* arg0)
{
    if (DOOR_DATA(arg0)->unkC != 0) {
        func_800E1720(DOOR_DATA(arg0)->unkC - 1);
    }
    if (arg0->unk5F) {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
}

void func_80800798_chworlddoors(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 pos[3];
    f32 scale;
    s32 alpha;
    s32 pad;

    ml_vec3f_copy(pos, arg0->position);
    ml_translateAngleDist_3D(arg0->position, arg0->rotation[0], arg0->rotation[1], func_80103EAC(arg0));
    switch (arg0->unk70_10) {
        case 3:
            scale = ml_map_f(arg0->unk58, 0.8f, 0.0f, 0.0001f, 20.0f);
            alpha = ml_map_f(arg0->unk58, 0.8f, 0.0f, 0.0f, 255.0f);
            modelRender_setDepthMode(0);
            modelRender_draw(arg1, DOOR_DATA(arg0)->unk10, arg0->rotation, scale, NULL, asset_load(ASSET_8CB_MODEL_WORLD_DOOR_UNKNOWN));
            actor_draw(arg0, arg1);
            func_800B99CC(arg1, alpha, D_808009F8_chworlddoors);
            break;

        case 2:
            actor_draw(arg0, arg1);
            break;

        case 4:
            func_800B99CC(arg1, ml_map_f(arg0->unk58, 2.0f, 0.0f, 255.0f, 0.0f), D_808009F8_chworlddoors);
            break;
    }
    ml_vec3f_copy(arg0->position, pos);
}

ActorData* chworlddoors_entrypoint_0(void)
{
    return &D_80800A04_chworlddoors;
}
