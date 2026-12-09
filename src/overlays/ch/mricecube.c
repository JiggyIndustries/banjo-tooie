#include "ch/mricecube.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} MrIceCubeData;

#define MRICECUBE_DATA(a) ((MrIceCubeData*)(a)->actorData)

void func_80800778_chmricecube(Actor* arg0);
void func_808007B0_chmricecube(Actor* arg0);
void func_80800850_chmricecube(Actor* arg0);

void func_808000AC_chmricecube(Actor* arg0);
void func_80800734_chmricecube(Actor* arg0, GraphicsBuffers *arg1);
void func_8080000C_chmricecube(Actor* arg0);
s32 func_8080050C_chmricecube(Actor* arg0, s32 arg1, s32 arg2);

subaddiedialog_UnkStruct1 D_808008B0_chmricecube[5] = {
    {1, ASSET_13CA_DIALOG_GEORGE_ICE_CUBE_FIRST_MEET, 1, 0},
    {0x601, ASSET_13CB_DIALOG_GEORGE_ICE_CUBE_REPEAT, 2, 0},
    {512, ASSET_1452_DIALOG_GEORGE_ICE_CUBE_MEET_AS_BANJO, 1, 0},
    {0x400, ASSET_1453_DIALOG_GEORGE_ICE_CUBE_MEET_AS_KAZOOIE, 1, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
ActorAnimation D_808008D8_chmricecube[10] = {
    {0.0f, 0, 0},
    {1.3f, ASSET_4A8_ANIM_GEORGE_ICE_CUBE_IDLE, 68},
    {1.3f, ASSET_4A8_ANIM_GEORGE_ICE_CUBE_IDLE, 2},
    {1.3f, ASSET_4A9_ANIM_ICE_CUBE_UNKNOWN, 1},
    {1.3f, ASSET_4A8_ANIM_GEORGE_ICE_CUBE_IDLE, 146},
    {1.3f, ASSET_4A8_ANIM_GEORGE_ICE_CUBE_IDLE, 2},
    {1.3f, ASSET_4A8_ANIM_GEORGE_ICE_CUBE_IDLE, 2},
    {1.3f, ASSET_4A9_ANIM_ICE_CUBE_UNKNOWN, 1},
    {1.3f, ASSET_4A9_ANIM_ICE_CUBE_UNKNOWN, 1},
    {1.3f, ASSET_4A9_ANIM_ICE_CUBE_UNKNOWN, 1},
};
ActorData D_80800928_chmricecube = {MARKER_0AE_GEORGE_ICE_CUBE, PROP_3E7_GEORGE_ICE_CUBE, ASSET_915_MODEL_GEORGE_ICE_CUBE, 1, D_808008D8_chmricecube, func_808000AC_chmricecube, func_80105834,
    func_80800734_chmricecube, 0x7D0, 0, 0.0f, 0, 0, {{2, 2308}}, NULL, func_80108ED0,
    0, 0, func_8080000C_chmricecube, actor_new, {{-32768, 1026}}, func_8080050C_chmricecube,
    NULL};
s16 D_80800970_chmricecube[8] = {19, SFX_446_BANJO_UWAAAAOOH, 10, 409, 2, 24, 0, 0};
s16 D_80800980_chmricecube[8] = {19, SFX_410_BIGBUTT_SLIDE, 10, 307, 2, 24, 0, 0};
s16 D_80800990_chmricecube[12] = {19, SFX_4DC_SIZZLING_NOISE, 10, 332, 24, 21, 0, 1024, 102, 2, 0, 0};
f32 D_808009A8_chmricecube[4] = {4.8e+02f, 3e+02f, 284.0f, 1.2e+02f};
subaddiedialog_UnkStruct2 D_808009B8_chmricecube = {FLAG_1C9_DIALOG_CCL_GEORGE_ICE_CUBE, 0, 400, ZOOMBOX_SPRITE_A9_GEORGE, 0, 12, 0, 0, 2};
s16 D_808009C8_chmricecube[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 45, 400, 600, 11, 240, 250, 0, 0, 34, 153, 256, 768, 896, 21, 0, 179, 43,
    128, 153, 30, 100, 100, 0, 0
};
s16 D_80800A00_chmricecube[8] = {19, SFX_47F_TINKER_ATTENTION, 13, 243, 268, 0, 0, 0};

ActorData* chmricecube_entrypoint_0(void)
{
    return &D_80800928_chmricecube;
}

void func_8080000C_chmricecube(Actor* arg0)
{
    ml_vec3f_copy(MRICECUBE_DATA(arg0)->unk0, arg0->position);
    MRICECUBE_DATA(arg0)->unk14 = 0.0f;
    arg0->unk54 = arg0->rotation[1];
    actor_setCollision(arg0, flag_getValue(FLAG_1C9_DIALOG_CCL_GEORGE_ICE_CUBE));
    if (_glcutDll_entrypoint_20() != 0)
    {
        arg0->rotation[1] -= 180.0f;
        func_80102424(arg0, 6);
        return;
    }
    if (flag_getValue(FLAG_31B_HFP_WATER_COOLED) != 0)
    {
        actor_mark_delete(arg0);
    }
}

void func_808000AC_chmricecube(Actor* arg0)
{
    f32 sp3C;
    f32 sp38;
    s32 sp34;
    f32 sp30;

    switch (arg0->unk70_10)
    {
    case 1:
        func_80800778_chmricecube(arg0);
        break;
    case 2:
        arg0->unk64_19 = 1;
        func_80800850_chmricecube(arg0);
        if (func_80101DDC(arg0) != 0)
        {
            func_80102424(arg0, 3);
        }
        break;
    case 4:
        if (func_80101DDC(arg0) != 0)
        {
            arg0->unk64_19 = 0;
            func_80102424(arg0, 1);
        }
        break;
    case 5:
        sp3C = time_getDelta();
        MRICECUBE_DATA(arg0)->unkC = func_800F15F8(MRICECUBE_DATA(arg0)->unkC, 200.0f, sp3C * 150.0f);
        ml_translateAngleDist(arg0->position, arg0->unk54, -(MRICECUBE_DATA(arg0)->unkC * sp3C));
        arg0->unk64_19 = 1;
        MRICECUBE_DATA(arg0)->unk18 = func_800F15F8(MRICECUBE_DATA(arg0)->unk18, 100.0f, sp3C * 120.0f);
        arg0->rotation[1] += MRICECUBE_DATA(arg0)->unk18 * sp3C;
        if (ml_vec3f_horizontal_distance_squared_zero_likely(arg0->position, MRICECUBE_DATA(arg0)->unk0) > 160000.0f)
        {
            if (!arg0->unk64_20)
            {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800970_chmricecube);
                arg0->unk64_20 = 1;
            }
            MRICECUBE_DATA(arg0)->unk14 += sp3C * 800.0f;
            arg0->position[1] -= sp3C * MRICECUBE_DATA(arg0)->unk14;
            if (arg0->position[1] < MRICECUBE_DATA(arg0)->unk0[1] - 8000.0f)
            {
                _capod_entrypoint_14();
                _glcutDll_entrypoint_6(MAP_127_HFP_LAVA_SIDE, 0x49);
            }
        }
        else
        {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800980_chmricecube);
        }
        break;
    case 8:
        sp38 = time_getDelta();
        MRICECUBE_DATA(arg0)->unk18 = func_800F15F8(MRICECUBE_DATA(arg0)->unk18, 100.0f, sp38 * 120.0f);
        MRICECUBE_DATA(arg0)->unk14 += sp38 * 800.0f;
        arg0->position[1] -= sp38 * MRICECUBE_DATA(arg0)->unk14;
        arg0->rotation[1] += MRICECUBE_DATA(arg0)->unk18 * sp38;
        if (arg0->position[1] < 600.0f)
        {
            arg0->position[1] = 600.0f;
            sfx_playCommandList(arg0->position, D_80800990_chmricecube);
            func_80102424(arg0, 9);
            arg0->unk58 = 4.0f;
            event_sendToActorsOfType(PROP_439_HFP_HOT_POOL_MESH_CONTROLLER, EVENT_0A_TRIGGER, 0x3E7);
        }
        break;
    case 9:
        sp34 = timer_reachedZero(&arg0->unk58);
        sp30 = time_getDelta();
        arg0->position[1] = func_800F12D4(arg0->unk58, 0.0f, 4.0f, 400.0f, 600.0f);
        func_80102FDC(arg0, func_800F12D4(arg0->unk58, 0.0f, 4.0f, 0.5f, 1.0f));
        _subaddiefade_entrypoint_1(arg0, func_800F12D4(arg0->unk58, 0.0f, 4.0f, 0, 255.0f));
        if (arg0->unk58 > 1.0f)
        {
            MRICECUBE_DATA(arg0)->unk18 = func_800F15F8(MRICECUBE_DATA(arg0)->unk18, 0.0f, sp30 * 40.0f);
            func_808007B0_chmricecube(arg0);
        }
        arg0->rotation[1] += MRICECUBE_DATA(arg0)->unk18 * sp30;
        if (sp34 != 0)
        {
            flag_setValueTrue(FLAG_31B_HFP_WATER_COOLED);
            _glcutDll_entrypoint_17();
        }
        break;
    case 6:
        func_80800850_chmricecube(arg0);
        arg0->unk64_19 = 1;
        if (func_80101DDC(arg0) != 0)
        {
            func_80102424(arg0, 7);
        }
        break;
    }
}

s32 func_8080050C_chmricecube(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 id;
    f32 sp38[3];
    Unk80132ED0* sp34;

    switch (arg1)
    {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        id = *(s16*)&arg2;
        if (_subaddiedialog_entrypoint_9(arg0, id, D_808008B0_chmricecube, 5) == 1)
        {
            actor_enableCollision(arg0);
        }
        if ((arg0->unk70_10 == 3) || (arg0->unk70_10 == 2))
        {
            func_80102424(arg0, 4);
        }
        break;
    case EVENT_40_ACTOR_KILLED:
        sp34 = *(Unk80132ED0**)&arg2;
        func_8010A624(arg0);
        ml_vec3f_copy(sp38, arg0->position);
        ml_translateAngleDist(sp38, arg0->rotation[1], 300.0f);
        func_800F77E8(sp34->unk18_5, sp38);
        _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x831);
        func_80102424(arg0, 5);
        _subaddieDll_entrypoint_4(arg0, 1);
        actor_disableCollision(arg0);
        func_800FC660(0xE);
        break;
    case EVENT_49_MAP_LOADED:
        if ((map_getCurrent() == MAP_127_HFP_LAVA_SIDE) && (_glcutDll_entrypoint_19(0x49) != 0))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_13CC_DIALOG_GEORGE_ICE_CUBE_WRONG_SIDE, 4, NULL, ZOOMBOX_SPRITE_A9_GEORGE);
            func_80102424(arg0, 8);
            _subaddieDll_entrypoint_4(arg0, 1);
            MRICECUBE_DATA(arg0)->unk18 = 100.0f;
            MRICECUBE_DATA(arg0)->unk14 = 1200.0f;
            _capod_entrypoint_13(arg0->unk0, NULL, 0x13, 0x2831);
            break;
        }
        return 0;
    case EVENT_52_DIALOG_CAMERA_FRAMING:
        _gcdialogcamera_entrypoint_3(D_808009A8_chmricecube, arg0->scale);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        if ((map_getCurrent() == MAP_127_HFP_LAVA_SIDE) && (_glcutDll_entrypoint_19(0x49) == 0))
        {
            actor_mark_delete(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800734_chmricecube(Actor* arg0, GraphicsBuffers *arg1)
{
    modelRender_setAppendageVisibility(3, arg0->unk64_19);
    actor_draw(arg0, arg1);
}

void func_80800778_chmricecube(Actor* arg0)
{
    _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808009B8_chmricecube, D_808008B0_chmricecube, 5);
}

void func_808007B0_chmricecube(Actor* arg0)
{
    f32 sp34[3];
    f32 sp28[3];

    if (timer_reachedZero_dupe(&MRICECUBE_DATA(arg0)->unk10) != 0)
    {
        ml_vec3f_copy(sp34, arg0->position);
        sp34[1] = 200.0f;
        ml_vec3f_copy(sp28, arg0->position);
        sp28[1] = 600.0f;
        func_800BBCB8(sp28, sp34, arg0->scale, 5, D_808009C8_chmricecube);
        MRICECUBE_DATA(arg0)->unk10 = rand_fBounded(0.1f, 0.15f);
    }
}

void func_80800850_chmricecube(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800A00_chmricecube, 0.1f);
}
