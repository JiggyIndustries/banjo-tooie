#include "ch/poolkids.h"

typedef struct {
    /* 0x00 */ s16 sect;
    /* 0x02 */ s16 state;
    /* 0x04 */ f32 timer;
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 pad12;
    /* 0x14 */ s16 unk14[3];
    /* 0x1A */ s16 unk1A[3];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 pad26;
    /* 0x28 */ s16 unk28[3];
    /* 0x2E */ s16 unk2E[3];
} PoolKidsMem;

void func_808006F8_chpoolkids(Actor*);
void func_808007F0_chpoolkids(Actor*, s32, s32);
void func_80800884_chpoolkids(Actor*);
void func_808008DC_chpoolkids(Actor*);
void func_80800944_chpoolkids(Actor*, f32);
void func_80800AA0_chpoolkids(Actor*);
void func_80800B38_chpoolkids(Actor*);
void func_80800D74_chpoolkids(Actor*);
void func_808011A8_chpoolkids(Actor*);

void func_80800058_chpoolkids(Actor* arg0);
void func_80800024_chpoolkids(Actor* arg0);
s32 func_808003DC_chpoolkids(Actor* arg0, s32 arg1, s32 arg2);
void func_80800290_chpoolkids(Actor* arg0);
void func_80800B68_chpoolkids(Actor* arg0);
s32 func_80800D3C_chpoolkids(Actor* arg0, s32 arg1, s32 arg2);

s32 D_808012B0_chpoolkids = 1;
s32 D_808012B4_chpoolkids[9] = {0x10140100, 0x601, 0x10160200, 0x200, 0x10610100,
    0x400, 0x10620100, 0xFFFEDFFF, 0x120B0300};
s32 D_808012D8_chpoolkids = 513;
s32 D_808012DC_chpoolkids[7] = {0x10180100, 0x601, 0x101A0200, 0x400, 0x10650100,
    0xFFFEDFFF, 0x120B0300};
s32 D_808012F8_chpoolkids = 513;
s32 D_808012FC_chpoolkids[7] = {0x101C0100, 0x601, 0x101E0200, 0x400, 0x10670100,
    0xFFFEDFFF, 0x120B0300};
s32 D_80801318_chpoolkids = 1;
s32 D_8080131C_chpoolkids[9] = {0x10150100, 0x601, 0x10170200, 0x200, 0x10630100,
    0x400, 0x10640100, 0xFFFEDFFF, 0x120B0300};
s32 D_80801340_chpoolkids = 1025;
s32 D_80801344_chpoolkids[7] = {0x10190100, 0x601, 0x101B0200, 0x200, 0x10660100,
    0xFFFEDFFF, 0x120B0300};
s32 D_80801360_chpoolkids = 1025;
s32 D_80801364_chpoolkids[7] = {0x101D0100, 0x601, 0x101F0200, 0x200, 0x10680100,
    0xFFFEDFFF, 0x120B0300};
u32 D_80801380_chpoolkids[14] = {0x0,        0x0,        0x413547AE, 0x2B90000,  0x413547AE,
                                 0x2B90000,  0x413547AE, 0x2B90000,  0x413547AE, 0x2B90000,
                                 0x413547AE, 0x2B90000,  0x412E6666, 0x2C00000};
u32 D_808013B8_chpoolkids[14] = {0x0,        0x0,        0x40C0F5C3, 0x2BA0000,  0x40C0F5C3,
                                 0x2BA0000,  0x40C0F5C3, 0x2BA0000,  0x40C0F5C3, 0x2BA0000,
                                 0x40C0F5C3, 0x2BA0000,  0x40A00000, 0x2B40000};
ActorData D_808013F0_chpoolkids = {780, 931, 0x7D4, 1, D_80801380_chpoolkids, func_80800058_chpoolkids, func_80105834,
    func_801018A4, 0x7D0, 0, 1.0f, 0, 0, {{128, 256}}, NULL, NULL, 0, 0, func_80800024_chpoolkids,
    func_80107C2C, {{-31728, 25746}}, func_808003DC_chpoolkids, 0, 0};
ActorData D_80801438_chpoolkids = {781, 932, 0x7D5, 1, D_808013B8_chpoolkids, func_80800290_chpoolkids, func_80105834,
    func_80101870, 0x7D0, 0, 1.0f, 0, 0, {{0, 256}}, NULL, NULL, 0, 0, func_80800024_chpoolkids,
    func_80107C2C, {{-31728, 25746}}, func_808003DC_chpoolkids, 0, 0};
ActorData D_80801480_chpoolkids = {813, 973, 0, 1, NULL, func_80800B68_chpoolkids, func_80102EC0, func_8010A730, 0xBB8,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x34, 0, NULL, func_80107C2C, {{-32768,
    9730}}, func_80800D3C_chpoolkids, 0, 0};
s32 D_808014C8_chpoolkids = 0x1680000;
s32 D_808014CC_chpoolkids[3] = {0xFA00A0, 0xC, 0x6320200};
s32 D_808014D8_chpoolkids = 0x1CE0000;
s32 D_808014DC_chpoolkids[3] = {0xFA00A1, 0xC, 0x6320200};
f32 D_808014E8_chpoolkids[4] = {1.4e+02f, 1e+02f, 1e+02f, 4e+01f};
f32 D_808014F8_chpoolkids[4] = {1.4e+02f, 1.5e+02f, 1.5e+02f, 4e+01f};
f32 D_80801508_chpoolkids = -1.57e+04f;
s32 D_8080150C_chpoolkids[2] = {0x45FFE800, 0xC5DAC000};
f32 D_80801514_chpoolkids = -1.48e+04f;
s32 D_80801518_chpoolkids[2] = {0x45FFE800, 0xC5FA0000};
s32 D_80801520_chpoolkids = 0x130409;
s32 D_80801524_chpoolkids[2] = {0xD00F3, 0x10C0000};
u32 D_8080152C_chpoolkids = 0x130524;
s32 D_80801530_chpoolkids[3] = {0xD00F3, 0x10C0016, 0x46500000};
u32 D_8080153C_chpoolkids = 0x13041D;
s32 D_80801540_chpoolkids[3] = {0xD00B3, 0xCC0016, 0x46500000};
u32 D_8080154C_chpoolkids = 0x13055E;
s32 D_80801550_chpoolkids[3] = {0xD00F3, 0x10C0016, 0x46500000};
u32 D_8080155C_chpoolkids = 0x1303FF;
s32 D_80801560_chpoolkids[3] = {0xD00F3, 0x10C0016, 0x46500000};
u32 D_8080156C_chpoolkids = 0x130402;
s32 D_80801570_chpoolkids[3] = {0xD00F3, 0x10C0016, 0x5DC00000};
u32 D_8080157C_chpoolkids = 0x3E4CCCCD;
s32 D_80801580_chpoolkids[5] = {0x3EB33333, 0x3F0A3D71, 0x3F47AE14, 0x3F7D70A4, 0xBF800000};
s32 D_80801594_chpoolkids[3] = {0x13062C, 0x164650, 0};
s32 D_808015A0_chpoolkids[3] = {0x1D09DD, 0x1B01C2, 0x226002D};
s32 D_808015AC_chpoolkids[16] = {0xC800FA, 0xB0028, 0x50000A, 0xFFF60016, 0x6000032,
    0x33, 0x20027, 0xFF9CFF9C, 0x640064, 0x220091, 0xAB00F8, 0x10F0015, 0xC00A6,
    0x2B0099, 0xB38002, 0x11A0000};
f32 D_808015EC_chpoolkids[3] = {-1.53e+04f, 8.2e+03f, -8.2e+03f};

ActorData* chpoolkids_entrypoint_0()
{
    return &D_808013F0_chpoolkids;
}
ActorData* chpoolkids_entrypoint_1()
{
    return &D_80801438_chpoolkids;
}
ActorData* chpoolkids_entrypoint_2()
{
    return &D_80801480_chpoolkids;
}

void func_80800024_chpoolkids(Actor* arg0)
{
    u32 temp_v0;

    temp_v0 = _subaddiesect_entrypoint_1(arg0);
    arg0->actorData[6] = temp_v0;
    _subaddiesect_entrypoint_2(arg0, temp_v0, 1);
}

void func_80800058_chpoolkids(Actor* arg0)
{
    s32 pad;
    f32 temp_f0;

    if (func_80104248(arg0) != NULL)
    {
        if (func_801022E4(arg0) == 0x2B9)
        {
            temp_f0 = func_80101F24(arg0);
            (f32)arg0->actorData[5] = func_80013970(ml_map_f(temp_f0, 0.75f, 0.99f, 0.0f, 180.0f));
            if ((temp_f0 > 0.33f) && (temp_f0 < 0.52f))
            {
                arg0->unk74_0 = 2;
            }
            else
            {
                arg0->unk74_0 = 1;
            }
        }
        else
        {
            arg0->unk74_0 = 1;
            (f32)arg0->actorData[5] = 0;
        }
    }
    func_8008FB58(arg0->position, 60.0f, 60.0f);
    switch (arg0->unk70_10)
    {
    case 1:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808014C8_chpoolkids, (s32)&D_808012B0_chpoolkids, 5);
        func_80800AA0_chpoolkids(arg0);
        return;
    case 2:
        func_80800AA0_chpoolkids(arg0);
        return;
    case 3:
        func_80800AA0_chpoolkids(arg0);
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            _glcutDll_entrypoint_17();
            return;
        }
    default:
        return;
    case 4:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808014C8_chpoolkids, (s32)&D_808012D8_chpoolkids, 4);
        func_80800AA0_chpoolkids(arg0);
        return;
    case 5:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808014C8_chpoolkids, (s32)&D_808012F8_chpoolkids, 4);
        func_80800AA0_chpoolkids(arg0);
        return;
    case 6:
        func_808008DC_chpoolkids(arg0);
        func_80800944_chpoolkids(arg0, 0.55f);
        break;
    }
}

void func_80800290_chpoolkids(Actor* arg0)
{
    func_8008FB58(arg0->position, 60.0f, 60.0f);
    switch (arg0->unk70_10)
    {
    case 1:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, &D_80801318_chpoolkids, 5);
        func_80800B38_chpoolkids(arg0);
        return;
    case 2:
        func_80800B38_chpoolkids(arg0);
        return;
    case 4:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, &D_80801340_chpoolkids, 4);
        func_80800B38_chpoolkids(arg0);
        return;
    case 5:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, &D_80801360_chpoolkids, 4);
        func_80800B38_chpoolkids(arg0);
        return;
    case 6:
        func_80800884_chpoolkids(arg0);
        func_808008DC_chpoolkids(arg0);
        func_80800944_chpoolkids(arg0, 0.9f);
    default:
        return;
    }
}

s32 func_808003DC_chpoolkids(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 flag1;
    s32 flag2;
    f32 weights[2];
    ModelBin* model;

    switch (arg1)
    {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_808007F0_chpoolkids(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case 0xC:
        flag1 = flag_getValue(FLAG_166_UNK);
        flag2 = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
        if (flag1 && flag2)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1022, 6, arg0->position, 0xA0);
            return 3;
        }
        if (flag1)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1021, 6, arg0->position, 0xA0);
            return 3;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1020, 6, arg0->position, 0xA0);
        return 3;
    case EVENT_1F_ACTOR_ONSCREEN:
        model = *(ModelBin**)&arg2;
        weights[0] = weights[1] = ((f32*)arg0->actorData)[5];
        _dbmorph_entrypoint_3(func_800B2768(model), func_80103CB8(arg0, (s32)model), (void*)func_800B2840(model), 1, weights);
        func_801015D0(arg0);
        break;
    case 0x49:
        if (arg0->unk6C_9 != 0x3A3)
        {
            return 0;
        }
        if (_glcutDll_entrypoint_19(0x2A))
        {
            _capod_entrypoint_13(arg0->unk0, NULL, 0x1F, 0x2830);
            return 1;
        }
        if (_glcutDll_entrypoint_19(0x29))
        {
            _capod_entrypoint_13(arg0->unk0, NULL, 0x2A, 0x2830);
            return 1;
        }
        return 0;
    case EVENT_95_ACTOR_SPAWNED:
        func_808006F8_chpoolkids(arg0);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3((arg0->unk6C_9 == 0x3A3) ? D_808014E8_chpoolkids : D_808014F8_chpoolkids, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800618_chpoolkids(Actor* arg0)
{
    func_80102424(arg0, 6);
    switch (arg0->unk6C_9)
    {
    case 0x3A3:
        ml_vec3f_copy(arg0->position, &D_80801508_chpoolkids);
        break;
    case 0x3A4:
        ml_vec3f_copy(arg0->position, &D_80801514_chpoolkids);
        func_801020DC(arg0, 0);
        func_80101DAC(arg0, 0);
        break;
    }
    if (_glcutDll_entrypoint_20() == 0)
    {
        ml_translateAngleDist(arg0->position, rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, 200.0f));
    }
    func_80103014(arg0);
}

void func_808006F8_chpoolkids(Actor* arg0)
{
    s32 sp24;
    s32 sp20;
    s32 sp1C;

    sp1C = 0;
    sp24 = flag_getValue(FLAG_166_UNK);
    sp20 = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
    if (_glcutDll_entrypoint_20() != 0) {
        func_80800618_chpoolkids(arg0);
    }
    else if ((_glcutDll_entrypoint_19(0x2AU) != 0) || (_glcutDll_entrypoint_19(0x29U) != 0))
    {
        sp1C = 1;
    }
    else if ((sp24 != 0) && (sp20 == 0))
    {
        func_80102424(arg0, 4);
    }
    else if ((sp24 == 0) && (sp20 != 0))
    {
        func_80102424(arg0, 5);
    }
    else if ((sp24 != 0) && (sp20 != 0))
    {
        func_80800618_chpoolkids(arg0);
    }
    if (sp1C != 0)
    {
        flag_setValueFalse(FLAG_168_UNK);
        flag_setValueFalse(FLAG_1CE_UNK);
    }
}

void func_808007F0_chpoolkids(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x1020:
    case 0x1021:
        _capod_entrypoint_14();
        _glcutDll_entrypoint_17();
        return;
    case 0x1022:
        func_800D0C78(0x22U, 1U, 0U);
        arg0->unk58 = 4.5f;
        func_80102424(arg0, 3);
        return;
    default:
        func_80102424(arg0, arg0->actorData[4]);
        return;
    }
}

void func_80800884_chpoolkids(Actor* arg0)
{
    f32 sp1C[3];

    if (_glcutDll_entrypoint_20() == 0)
    {
        func_8010D600(sp1C);
        arg0->unk54 = func_80102D78(arg0, sp1C);
        func_80102BF8(arg0, 0.15f, 4.0f, 120.0f);
    }
}

void func_808008DC_chpoolkids(Actor* arg0)
{
    timer_reachedZero(&arg0->unk58);
    if (arg0->unk58 <= 0.0f)
    {
        _fxripple_entrypoint_0(3, arg0->position);
        arg0->unk58 = rand_fBounded(0.6f, 1.2f);
    }
}

void func_80800944_chpoolkids(Actor* arg0, f32 arg1)
{
    f32 sp34[3];
    s32 temp_v0;

    if (func_80101E14(arg0, arg1) != 0)
    {
        ml_vec3f_copy(sp34, arg0->position);
        _subaddieaudioquick_entrypoint_2(arg0, sp34, &D_80801520_chpoolkids);
        _fxripple_entrypoint_0(3, sp34);
        _fxsplash25d_entrypoint_0(sp34);
        temp_v0 = _fxsplash_entrypoint_2(sp34, 35.0f);
        func_800BA930(temp_v0, -0x15E, 0x12C, -0x15E, 0x15E, 0x1F4, 0x15E);
        func_800BA22C(temp_v0, 6);
        func_800BA930(temp_v0, -0x96, 0x1F4, -0x96, 0x96, 0x320, 0x96);
        func_800BA22C(temp_v0, 6);
        sp34[1] -= 30.0f;
        temp_v0 = _fxairbub_entrypoint_1(sp34, 20.0f, arg0->position[1], 1.0f);
        func_800BA930(temp_v0, -0x3C, -0xFA, -0x3C, 0x3C, -0x96, 0x3C);
        func_800BA22C(temp_v0, 4);
    }
}

void func_80800AA0_chpoolkids(Actor* arg0)
{
    f32* temp_s1;

    temp_s1 = arg0->position;
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, &D_8080152C_chpoolkids, 0.4f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, &D_8080153C_chpoolkids, 0.18f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, &D_8080154C_chpoolkids, 0.73f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, &D_8080155C_chpoolkids, 0.77f);
}

void func_80800B38_chpoolkids(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_8080156C_chpoolkids, &D_8080157C_chpoolkids);
}

void func_80800B68_chpoolkids(Actor* arg0)
{
    PoolKidsMem* mem;
    s32 on;
    s32 done1;
    s32 done2;
    s32 id;

    mem = actor_getAdditionalMem(arg0, 0);
    if (_gcmapsects_entrypoint_5(mem->sect) == 0)
    {
        return;
    }
    on = mem->unk10 == FALSE;
    if (on || (!on && arg0->unk5F))
    {
        _subaddieaudioloop_entrypoint_5(arg0, arg0->position, on, -1, D_80801594_chpoolkids);
    }
    switch (mem->state)
    {
    case 1:
        done1 = timer_reachedZero(&mem->timer);
        mem->unkC = func_800F12D4(mem->timer, 0.0f, 4.0f, 1.0f, 0.0f);
        if (done1)
        {
            mem->unk10 = 1;
            mem->state = 0;
        }
        break;
    case 2:
        done2 = timer_reachedZero(&mem->timer);
        func_808011A8_chpoolkids(arg0);
        func_800BF744(3, 1);
        mem->unk20 = func_800F12D4(mem->timer, 0.0f, 2.1f, 1.0f, 0.0f);
        if (done2)
        {
            mem->unk24 = 1;
            mem->state = 0;
        }
        break;
    }
    if (!mem->unk10 || !mem->unk24)
    {
        id = func_800BEA88(1);
        if (id != 0)
        {
            if (mem->unk24 == 0 && func_800E3DC0(mem->unk28, mem->unk2E))
            {
                _glid_entrypoint_0(id, 1, _chpoolkids_entrypoint_3, arg0->unk0);
            }
            if (mem->unk10 == 0 && func_800E3DC0(mem->unk14, mem->unk1A))
            {
                _glid_entrypoint_0(id, 2, _chpoolkids_entrypoint_3, arg0->unk0);
            }
        }
    }
}

s32 func_80800D3C_chpoolkids(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95)
    {
        func_80800D74_chpoolkids(arg0);
        return 1;
    }
    return 0;
}

void func_80800D74_chpoolkids(Actor* arg0)
{
    PoolKidsMem* mem;
    s32 drained1;
    s32 drained2;
    s32 id;

    mem = actor_getAdditionalMem(arg0, 0);
    drained1 = flag_getValue(FLAG_166_UNK);
    drained2 = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
    mem->sect = _gcmapsects_entrypoint_4(arg0->position);
    mem->state = 0;
    mem->timer = 0.0f;
    mem->duration = 0.0f;
    mem->unk20 = 0.0f;
    mem->unkC = 0.0f;
    if (_glcutDll_entrypoint_20())
    {
        drained1 = TRUE;
        drained2 = TRUE;
    }
    if (drained1)
    {
        mem->unkC = 1.0f;
    }
    if (drained2)
    {
        mem->unk20 = 1.0f;
    }
    if (_glcutDll_entrypoint_19(0x2A))
    {
        mem->state = 1;
        mem->unkC = 0.0f;
        mem->timer = 4.0f;
        mem->duration = 4.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    else if (_glcutDll_entrypoint_19(0x29))
    {
        mem->state = 2;
        mem->unk20 = 0.0f;
        mem->timer = 6.0f;
        mem->duration = 6.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    mem->unk10 = (mem->unkC == 1.0f) ? TRUE : FALSE;
    mem->unk24 = (mem->unk20 == 1.0f) ? TRUE : FALSE;
    func_800BF744(3, 0);
    func_800BF744(2, mem->unk10 ? 0 : 1);
    id = func_800BEA88(1);
    _glidmake_entrypoint_2(id, 1, mem->unk28, mem->unk2E);
    _glidmake_entrypoint_2(id, 2, mem->unk14, mem->unk1A);
    _idworldmake_entrypoint_1(id, 0x8D, 1, 1);
    _idworldmake_entrypoint_1(id, 0x8D, 2, 1);
}

void chpoolkids_entrypoint_3(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    PoolKidsMem* mem;
    Vtx* end;
    f32 alpha;

    mem = actor_getAdditionalMem(func_80106790(arg4), 0);
    switch (arg0)
    {
    case 1:
        alpha = 1.0f - mem->unk20;
        for (end = src + count; src < end; src++, dst++)
        {
            dst->v.cn[3] = src->v.cn[3] * alpha;
        }
        break;
    case 2:
        alpha = 1.0f - mem->unkC;
        for (end = src + count; src < end; src++, dst++)
        {
            dst->v.cn[3] = src->v.cn[3] * alpha;
        }
        break;
    }
}

void func_808011A8_chpoolkids(Actor* arg0)
{
    s32 particle;
    s32 count;
    s32 i;

    particle = func_800B5BE4(0x23);
    count = 1;
    for (i = 0; i < count; i++)
    {
        func_800BABB8(particle, D_808015EC_chpoolkids, D_808015EC_chpoolkids, arg0->scale * 1.15f, D_808015A0_chpoolkids);
    }
}
