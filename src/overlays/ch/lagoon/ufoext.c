#include "ch/lagoon/ufoext.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u32 unkC;
    /* 0x10 */ f32 unk10[3];
} LagoonUfoextData;

#define LAGOONUFOEXT_DATA(a) ((LagoonUfoextData *) (a)->actorData)

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
}UFOActorData;
#define UFO_DATA(arg0) ((UFOActorData*)(arg0->actorData))
void func_808002A4_chlagoonufoext(Actor*);

void func_8080032C_chlagoonufoext(Actor* arg0);
void func_8080047C_chlagoonufoext(Actor* arg0, GraphicsBuffers *arg1);
void func_80800168_chlagoonufoext(Actor* arg0);
void func_808001D8_chlagoonufoext(Actor* arg0);
s32 func_80800000_chlagoonufoext(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800500_chlagoonufoext[8] = {19, SFX_5F0_UNKNOWN, 22, 18000, 1, 10000, 15000, 0};
s16 D_80800510_chlagoonufoext[10] = {19, SFX_4DF_UNKNOWN, 22, 12000, 27, 258, 1, 10000, 15000, 0};
s16 D_80800524_chlagoonufoext[10] = {19, SFX_4B5_MOTOR_RUCKUS, 10, 217, 22, 25000, 1, 10000, 15000, 0};
ActorAnimation D_80800538_chlagoonufoext[4] = {{0.0f, 0, 0}, {0.0f, 0, 0}, {0.0f, 0, 0}, {30.0f, ASSET_1CD_ANIM_UFO_TAKEOFF, 0}};
ActorData D_80800558_chlagoonufoext = {MARKER_158_GENERIC, PROP_1C2_JRL_UFO_EXT, ASSET_6FC_MODEL_UFO, 1, D_80800538_chlagoonufoext, func_8080032C_chlagoonufoext, func_80102EC0,
    func_8080047C_chlagoonufoext, 0, 0, 0.0f, 0, 0, {{0, 5126}}, func_80800168_chlagoonufoext,
    NULL, 0x18, 0, func_808001D8_chlagoonufoext, actor_new, {{-32768, 1026}},
    func_80800000_chlagoonufoext, NULL};
f32 D_808005A0_chlagoonufoext[5] = {0.53f, 0.7f, 0.78f, 0.87f, -1.0f};

s32 func_80800000_chlagoonufoext(Actor* arg0, s32 arg1, s32 arg2)
{
    u32 temp_v0;

    switch (arg1)
    {
    case EVENT_0B_CAMERA_PATH_ENDED:
        if (arg2 == 0x32)
        {
            flag_setValueTrue(FLAG_0B6_JRL_UFO_LEFT_JRL);
            _susubgame_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 0U));
            if (_gclevel_entrypoint_3(0x17) != 0)
            {
                _glcutDll_entrypoint_6(0x128, 0x4A);
            }
            return 4;
        }
        return 3;
    case EVENT_32_PLAYER_GOTO_DONE:
        func_808002A4_chlagoonufoext(arg0);
        return 1;
    case EVENT_95_ACTOR_SPAWNED:
        if ((flag_getValue(FLAG3_9F0_JRL_UFO_COMPLETE) != 0) && (activePlayer_includedInTransformMask(ALLOW_BK) != 0) && (map_getCurrentExit() == 9))
        {
            temp_v0 = character_getActiveIndex();
            func_800F608C(temp_v0, 1);
            func_800F497C(temp_v0);
            func_800F49D4(temp_v0, actor_sendGotoDone, arg0->unk0);
            func_800F4AC0(temp_v0, LAGOONUFOEXT_DATA(arg0)->unk10, 300.0f);
            _susubgame_entrypoint_6(arg0, actor_getAdditionalMem(arg0, 0U), 0x42, 0x60, 0);
            func_80102424(arg0, 2);
            return 1;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800168_chlagoonufoext(Actor* arg0) {
    UFO_DATA(arg0)->unk1C = _subaddieaudioloop_entrypoint_3(UFO_DATA(arg0)->unk1C);
    if (_susubgame_entrypoint_2(arg0, actor_getAdditionalMem(arg0, 0U)) != 0)
    {
        _susubgame_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 0U));
    }
}

ActorData* chlagoonufoext_entrypoint_0(void)
{
    return &D_80800558_chlagoonufoext;
}

void func_808001D8_chlagoonufoext(Actor* arg0)
{
    MarkerRecord sp28;
    s32 temp_a0;

    LAGOONUFOEXT_DATA(arg0)->unkC = func_800CBDD4(arg0->position, 0x64, 6);
    if (flag_getValue(FLAG_0B6_JRL_UFO_LEFT_JRL) != 0)
    {
        temp_a0 = LAGOONUFOEXT_DATA(arg0)->unkC;
        if (temp_a0 != -1)
        {
            func_800CBB80(temp_a0, 0);
        }
        actor_mark_delete(arg0);
    }
    else
    {
        arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
    }
    if (_subaddiemarker_entrypoint_0(arg0, PROP_1C0_SPAWN_POINT, &sp28, 1) != 0)
    {
        ml_vec3f_copy(LAGOONUFOEXT_DATA(arg0)->unk10, sp28.position);
    }
    _susubgame_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 0), 0);
}

void func_808002A4_chlagoonufoext(Actor* arg0)
{
    func_80101FDC(arg0, 3U);
    func_80101D4C(arg0);
    collectable_spawnItem(JIGGY_28_JRL_UFO, TYPE_1_JIGGY, NULL, 3U, NULL);
    _susubgame_entrypoint_6(arg0, actor_getAdditionalMem(arg0, 0U), 0x32, 0x30, 0);
    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1047_DIALOG_ALIEN_DAD_JRL_UFO_TAKEOFF, 0x40U, arg0->position, 0U);
}

void func_8080032C_chlagoonufoext(Actor* arg0)
{
    s32 sp34;

    switch (arg0->unk70_10)
    {
    case 1:
        if (_subaddiesect_entrypoint_0(arg0, arg0->unk6C_0, 4) == 0)
        {
        }
        return;
    case 3:
        sp34 = 0;
        if (func_80101E14(arg0, 0.49f) != 0)
        {
            arg0->unk70_0 = 0;
        }
        if (func_80102320(arg0, 0.53f, 0.7f) != 0)
        {
            sp34 = 1;
        }
        else
        {
            _subaddieaudioloop_entrypoint_4(arg0, &UFO_DATA(arg0)->unk0, 1, D_80800510_chlagoonufoext);
        }
        UFO_DATA(arg0)->unk1C = _subaddieaudioloop_entrypoint_7(UFO_DATA(arg0)->unk1C, &UFO_DATA(arg0)->unk0, sp34, D_80800500_chlagoonufoext, arg0->unk70_0);
        _subaddieaudioquick_entrypoint_4(arg0, &UFO_DATA(arg0)->unk0, D_80800524_chlagoonufoext, D_808005A0_chlagoonufoext);
        if (flag_getValue(FLAG_0B6_JRL_UFO_LEFT_JRL) != 0)
        {
            if (UFO_DATA(arg0)->unkC != -1U)
            {
                func_800CBB80(UFO_DATA(arg0)->unkC, 0);
            }
            actor_mark_delete(arg0);
        }
        break;
    }
}

void func_8080047C_chlagoonufoext(Actor* arg0, GraphicsBuffers *arg1) {
    if ((arg0->unk70_10) != 3)
    {
        func_800DF428(9000.0f);
    }
    else
    {
        func_800DF440(0);
    }
    actor_drawWithPreDraw(arg0, actor_predrawMethod);
    _subaddieskeleton_entrypoint_3(arg0->unk0, 4, &UFO_DATA(arg0)->unk0);
}
