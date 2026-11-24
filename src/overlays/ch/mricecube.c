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
void func_80800734_chmricecube(Actor* arg0, void* arg1);
void func_8080000C_chmricecube(Actor* arg0);
s32 func_8080050C_chmricecube(Actor* arg0, s32 arg1, s32 arg2);

s32 D_808008B0_chmricecube = 1;
s32 D_808008B4_chmricecube[9] = {0x13CA0100, 0x601, 0x13CB0200, 0x200, 0x14520100,
    0x400, 0x14530100, 0xFFFEDFFF, 0x120B0300};
u32 D_808008D8_chmricecube[20] = {0x0,        0x0,        0x3FA66666, 0x4A80044,  0x3FA66666,
                                  0x4A80002,  0x3FA66666, 0x4A90001,  0x3FA66666, 0x4A80092,
                                  0x3FA66666, 0x4A80002,  0x3FA66666, 0x4A80002,  0x3FA66666,
                                  0x4A90001,  0x3FA66666, 0x4A90001,  0x3FA66666, 0x4A90001};
ActorData D_80800928_chmricecube = {174, 999, 0x915, 1, D_808008D8_chmricecube, func_808000AC_chmricecube, func_80105834,
    func_80800734_chmricecube, 0x7D0, 0, 0.0f, 0, 0, {{2, 2308}}, NULL, func_80108ED0,
    0, 0, func_8080000C_chmricecube, func_80107C2C, {{-32768, 1026}}, func_8080050C_chmricecube,
    0, 0};
s32 D_80800970_chmricecube[4] = {0x130446, 0xA0199, 0x20018, 0};
u32 D_80800980_chmricecube[4] = {0x130410, 0xA0133, 0x20018, 0};
s32 D_80800990_chmricecube[6] = {0x1304DC, 0xA014C, 0x180015, 1024, 0x660002, 0};
f32 D_808009A8_chmricecube[4] = {4.8e+02f, 3e+02f, 284.0f, 1.2e+02f};
s32 D_808009B8_chmricecube = 0x1C90000;
s32 D_808009BC_chmricecube[3] = {0x19000A9, 0xC, 0x200};
s32 D_808009C8_chmricecube[14] = {0x1D09DD, 0x160200, 0x2D0190, 0x258000B, 0xF000FA, 0, 0x220099, 0x1000300, 0x3800015,
    179, 0x2B0080, 0x99001E, 0x640064, 0};
u32 D_80800A00_chmricecube[4] = {0x13047F, 0xD00F3, 0x10C0000, 0};

ActorData* chmricecube_entrypoint_0()
{
    return &D_80800928_chmricecube;
}

void func_8080000C_chmricecube(Actor* arg0)
{
    ml_vec3f_copy(MRICECUBE_DATA(arg0)->unk0, arg0->position);
    MRICECUBE_DATA(arg0)->unk14 = 0.0f;
    arg0->unk54 = arg0->rotation[1];
    actor_setCollision(arg0, flag_getValue(FLAG_1C9_FTT_CCL_GEORGE_ICE_CUBE));
    if (_glcutDll_entrypoint_20() != 0)
    {
        arg0->rotation[1] -= 180.0f;
        func_80102424(arg0, 6);
        return;
    }
    if (flag_getValue(FLAG_31B_PROGRESS_HFP_WATER_COOLED) != 0)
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
        if (func_800EFC7C(arg0->position, MRICECUBE_DATA(arg0)->unk0) > 160000.0f)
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
                _glcutDll_entrypoint_6(MAP_127_HP_LAVA_SIDE, 0x49);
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
            func_800C4AF0(arg0->position, D_80800990_chmricecube);
            func_80102424(arg0, 9);
            arg0->unk58 = 4.0f;
            event_sendToActorsOfType(0x439, 0xA, 0x3E7);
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
            flag_setValueTrue(FLAG_31B_PROGRESS_HFP_WATER_COOLED);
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
        if (_subaddiedialog_entrypoint_9(arg0, id, &D_808008B0_chmricecube, 5) == 1)
        {
            actor_enableCollision(arg0);
        }
        if ((arg0->unk70_10 == 3) || (arg0->unk70_10 == 2))
        {
            func_80102424(arg0, 4);
        }
        break;
    case 0x40:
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
    case 0x49:
        if ((map_getCurrent() == MAP_127_HP_LAVA_SIDE) && (_glcutDll_entrypoint_19(0x49) != 0))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x13CC, 4, NULL, 0xA9);
            func_80102424(arg0, 8);
            _subaddieDll_entrypoint_4(arg0, 1);
            MRICECUBE_DATA(arg0)->unk18 = 100.0f;
            MRICECUBE_DATA(arg0)->unk14 = 1200.0f;
            _capod_entrypoint_13(arg0->unk0, NULL, 0x13, 0x2831);
            break;
        }
        return 0;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_808009A8_chmricecube, arg0->scale);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        if ((map_getCurrent() == MAP_127_HP_LAVA_SIDE) && (_glcutDll_entrypoint_19(0x49) == 0))
        {
            actor_mark_delete(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800734_chmricecube(Actor* arg0, void* arg1)
{
    func_800DF744(3, arg0->unk64_19);
    func_80101870(arg0, arg1);
}

void func_80800778_chmricecube(Actor* arg0)
{
    _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808009B8_chmricecube, &D_808008B0_chmricecube, 5);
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
