#include "ch/bosskogsdoor.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} BossKogsDoorData;

#define DOOR_DATA(a) ((BossKogsDoorData*)((a)->actorData))

void func_80800090_chbosskogsdoor(Actor* arg0);
void func_80800000_chbosskogsdoor(Actor* arg0);
s32 func_80800458_chbosskogsdoor(Actor* arg0, s32 arg1, s32 arg2);
void func_80800544_chbosskogsdoor(Actor* arg0);
void func_808004F4_chbosskogsdoor(Actor* arg0);
s32 func_80800714_chbosskogsdoor(Actor* arg0, s32 arg1, s32 arg2);

s16 D_808008B0_chbosskogsdoor[28] = {
    29, ASSET_9CD_SPRITE_ELECTRICITY, 27, -1000, -800, 45, 300, 400, 22, 4352, 24, 0, 4, 7680, 8960, 34, 64, 89, 25, 51, 21,
    0, 204, 43, 128, 128, 0, 0
};
s16 D_808008E8_chbosskogsdoor[8] = {19, SFX_528_UNKNOWN, 10, 192, 1, 200, 6000, 0};
s16 D_808008F8_chbosskogsdoor[6] = {19, SFX_4A0_METAL_BREAK, 10, 153, 0, 0};
s16 D_80800904_chbosskogsdoor[4] = {19, SFX_4CE_SLAM, 0, 0};
s16 D_8080090C_chbosskogsdoor[6] = {19, SFX_4E2_UNKNOWN, 10, 102, 0, 0};
ActorData D_80800918_chbosskogsdoor = {MARKER_118_BOSS_KOGS_DOOR, PROP_3FD_BOSS_KOGS_DOOR, ASSET_880_MODEL_GI_BASEMENT_DOOR, 1, NULL, func_80800090_chbosskogsdoor, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chbosskogsdoor,
    actor_new, {{-32760, 1026}}, func_80800458_chbosskogsdoor, NULL};
ActorAnimation D_80800960_chbosskogsdoor[5] = {{0.0f, 0, 0}, {0.5f, ASSET_D4_ANIM_SWITCH_DOWN, 68}, {1.0f, ASSET_D4_ANIM_SWITCH_DOWN, 66}, {0.5f, ASSET_D4_ANIM_SWITCH_DOWN, 132}, {0.5f, ASSET_D4_ANIM_SWITCH_DOWN, 132}};
s16 D_80800988_chbosskogsdoor[6] = {19, SFX_456_SWITCH_PRESS, 10, 204, 0, 0};
s16 D_80800994_chbosskogsdoor[6] = {19, SFX_51B_WHIPCRACK_CREAKING, 10, 128, 0, 0};
s16 D_808009A0_chbosskogsdoor[8] = {19, SFX_51C_UNKNOWN, 10, 307, 1, 200, 6000, 0};
s16 D_808009B0_chbosskogsdoor[30] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 43, 512, 768, 34, 256, 384, 768, 1024, 21, 0, 51, 13, 100, 25, 0, 7, 44, -20, 20, 20,
    20, 40, 20, 32, -32146, 24704, 0, 0
};
ActorData D_808009EC_chbosskogsdoor = {MARKER_119_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH, PROP_3FC_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH, ASSET_87E_MODEL_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH, 1, D_80800960_chbosskogsdoor, func_80800544_chbosskogsdoor, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 3080}}, NULL, func_80108ED0, 0, 0, func_808004F4_chbosskogsdoor,
    actor_new, {{-32760, 9216}}, func_80800714_chbosskogsdoor, NULL};

void func_80800000_chbosskogsdoor(Actor* arg0)
{
    if (flag_getValue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED) != 0)
    {
        arg0->unk58 = arg0->unk74_7 / 10.0f;
        func_80101FDC(arg0, 9);
    }
    else
    {
        arg0->unk58 = 0.0f;
    }
    DOOR_DATA(arg0)->unk1C = arg0->position[1];
}

void func_80800090_chbosskogsdoor(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
        break;
    case 2:
        if (timer_reachedZero_dupe(&DOOR_DATA(arg0)->unk14) != 0)
        {
            func_80101FDC(arg0, 3);
            flag_setValueTrue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED);
        }
        break;
    case 3:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080090C_chbosskogsdoor);
        DOOR_DATA(arg0)->unk0[2] += 1200.0f * time_getDelta();
        if (DOOR_DATA(arg0)->unk0[2] > -220.0f)
        {
            DOOR_DATA(arg0)->unk0[2] = -220.0f;
            func_80101FDC(arg0, 4);
        }
        func_800BBCB8(DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk0, 1.0f, 1, D_808008B0_chbosskogsdoor);
        break;
    case 4:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080090C_chbosskogsdoor);
        DOOR_DATA(arg0)->unk0[1] += 1200.0f * time_getDelta();
        if (DOOR_DATA(arg0)->unk0[1] > 2480.0f)
        {
            DOOR_DATA(arg0)->unk0[1] = 2480.0f;
            func_80101FDC(arg0, 5);
        }
        func_800BBCB8(DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk0, 1.0f, 1, D_808008B0_chbosskogsdoor);
        break;
    case 5:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080090C_chbosskogsdoor);
        DOOR_DATA(arg0)->unk0[2] += 1200.0f * time_getDelta();
        if (DOOR_DATA(arg0)->unk0[2] > 0.0f)
        {
            DOOR_DATA(arg0)->unk0[2] = 0.0f;
            func_80101FDC(arg0, 6);
        }
        func_800BBCB8(DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk0, 1.0f, 1, D_808008B0_chbosskogsdoor);
        break;
    case 6:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080090C_chbosskogsdoor);
        DOOR_DATA(arg0)->unk0[1] -= 1200.0f * time_getDelta();
        if (DOOR_DATA(arg0)->unk0[1] < 2204.0f)
        {
            func_80101FDC(arg0, 7);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800904_chbosskogsdoor);
            _subaddieaudioloop_entrypoint_2(arg0);
        }
        func_800BBCB8(DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk0, 1.0f, 4, D_808008B0_chbosskogsdoor);
        break;
    case 7:
        if (timer_reachedValueInc(&arg0->unk58, arg0->unk74_7 / 10.0f) != 0)
        {
            func_80101FDC(arg0, 8);
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008F8_chbosskogsdoor);
        }
        else
        {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808008E8_chbosskogsdoor);
        }
        break;
    case 9:
        func_80103110(arg0, 0);
        break;
    }
    arg0->position[1] = ml_map_f(arg0->unk58, 0.0f, arg0->unk74_7 / 10.0f, 0.0f, func_80103EF4(arg0)) + DOOR_DATA(arg0)->unk1C;
}

s32 func_80800458_chbosskogsdoor(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_49_MAP_LOADED)
    {
        if (arg2 == 0x40)
        {
            _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x930);
            func_80101FDC(arg0, 2);
            ml_vec3f_assign_value(DOOR_DATA(arg0)->unk0, -7472.0f, 2405.0f, -1240.0f);
            DOOR_DATA(arg0)->unk14 = 5.0f;
            return 1;
        }
        return 0;
    }
    return 0;
}

ActorData* chbosskogsdoor_entrypoint_0(void)
{
    return &D_80800918_chbosskogsdoor;
}
void func_808004F4_chbosskogsdoor(Actor* arg0)
{
    if (flag_getValue(FLAG_1B8_GI_ELECTROMAGNET_CHAMBER_BIG_SWITCH_PRESSED) != 0)
    {
        func_80102424(arg0, 4);
        arg0->unk74_30 = 1;
    }
    else
    {
        func_80102424(arg0, 1);
    }
}

void func_80800544_chbosskogsdoor(Actor* arg0)
{
    f32 sp34[3];

    switch (arg0->unk70_10)
    {
    case 1:
        if (arg0->unk64_20)
        {
            func_80102424(arg0, 2);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800994_chbosskogsdoor);
            DOOR_DATA(arg0)->unk10 = 0.0f;
        }
        else
        {
            func_80103110(arg0, 0);
        }
        break;
    case 2:
        if (func_80101E14(arg0, 0.35f) != 0)
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800988_chbosskogsdoor);
        }
        else if (func_80101E14(arg0, 0.4f) != 0)
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009A0_chbosskogsdoor);
            func_800BBCB8(arg0->position, NULL, arg0->scale, 4, D_808009B0_chbosskogsdoor);
        }
        if (func_80101F24(arg0) > 0.4f)
        {
            ml_vec3f_assign_value(sp34, -247.0f, DOOR_DATA(arg0)->unk10 + 150.0f, 1720.0f);
            DOOR_DATA(arg0)->unk10 += 1200.0f * time_getDelta();
            func_800BBCB8(sp34, sp34, 1.0f, 2, D_808008B0_chbosskogsdoor);
        }
        if (func_80101DDC(arg0) != 0)
        {
            arg0->unk58 = 2.0f;
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        break;
    case 4:
        break;
    }
}

s32 func_80800714_chbosskogsdoor(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_91_ACTOR_STOOD_ON:
        if (character_includedInTransformMask(character_getActiveIndex(), 0x40) != 0)
        {
            if ((flag_getValue(FLAG3_A06_MUMBO_MAGIC_EMP_ELECTROMAGNET_ACTIVE) != 0) && (arg0->unk70_10 == 1))
            {
                arg0->unk64_20 = 1;
                func_80103110(arg0, 1);
                _capod_entrypoint_13(arg0->unk0, NULL, 0x18, 0x810);
                return 1;
            }
        }
        else if (!arg0->unk74_30)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1354_DIALOG_MR_TANNOY_BIG_SWITCH_INSUFFICIENT_WEIGHT, 6, arg0->position, 0);
            arg0->unk74_30 = 1;
        }
        return 1;
    case EVENT_95_ACTOR_SPAWNED:
        func_80102424(arg0, arg0->unk70_10);
        func_80102204(arg0);
        return 1;
    case EVENT_0B_CAMERA_PATH_ENDED:
        if (arg2 == 0x18)
        {
            _capod_entrypoint_14();
            func_80102424(arg0, 4);
            _glcutDll_entrypoint_6(0x10F, 0x40);
            return 4;
        }
        return 3;
    }
    return 0;
}

ActorData* chbosskogsdoor_entrypoint_1(void)
{
    return &D_808009EC_chbosskogsdoor;
}
