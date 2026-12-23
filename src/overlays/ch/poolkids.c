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

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
} PoolKidsData;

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

subaddiedialog_UnkStruct1 D_808012B0_chpoolkids[5] = {
    {1, ASSET_1014_DIALOG_PIGGLES_MEET, 1, 0},
    {0x601, ASSET_1016_DIALOG_PIGGLES_REPEAT, 2, 0},
    {512, ASSET_1061_DIALOG_PIGGLES_MEET_AS_BANJO, 1, 0},
    {0x400, ASSET_1062_DIALOG_PIGGLES_MEET_AS_KAZOOIE, 1, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_808012D8_chpoolkids[4] = {{0x201, ASSET_1018_DIALOG_PIGGLES_POOL_CLEAN, 1, 0}, {0x601, ASSET_101A_DIALOG_PIGGLES_POOL_CLEAN_REPEAT, 2, 0}, {0x400, ASSET_1065_DIALOG_PIGGLES_POOL_CLEAN_AS_KAZOOIE, 1, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
subaddiedialog_UnkStruct1 D_808012F8_chpoolkids[4] = {{0x201, ASSET_101C_DIALOG_PIGGLES_POOL_WARM, 1, 0}, {0x601, ASSET_101E_DIALOG_PIGGLES_POOL_WARM_REPEAT, 2, 0}, {0x400, ASSET_1067_DIALOG_PIGGLES_POOL_WARM_AS_KAZOOIE, 1, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
subaddiedialog_UnkStruct1 D_80801318_chpoolkids[5] = {
    {1, ASSET_1015_DIALOG_TROTTY_MEET, 1, 0},
    {0x601, ASSET_1017_DIALOG_TROTTY_REPEAT, 2, 0},
    {512, ASSET_1063_DIALOG_TROTTY_MEET_AS_BANJO, 1, 0},
    {0x400, ASSET_1064_DIALOG_TROTTY_MEET_AS_KAZOOIE, 1, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80801340_chpoolkids[4] = {{0x401, ASSET_1019_DIALOG_TROTTY_POOL_CLEAN, 1, 0}, {0x601, ASSET_101B_DIALOG_TROTTY_POOL_CLEAN_REPEAT, 2, 0}, {512, ASSET_1066_DIALOG_TROTTY_POOL_CLEAN_AS_BANJO, 1, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
subaddiedialog_UnkStruct1 D_80801360_chpoolkids[4] = {{0x401, ASSET_101D_DIALOG_TROTTY_POOL_WARM, 1, 0}, {0x601, ASSET_101F_DIALOG_TROTTY_POOL_WARM_REPEAT, 2, 0}, {512, ASSET_1068_DIALOG_TROTTY_POOL_WARM_AS_BANJO, 1, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
ActorAnimation D_80801380_chpoolkids[7] = {
    {0.0f, 0, 0},
    {11.33f, ASSET_2B9_ANIM_PIGGLES_IDLE, 0},
    {11.33f, ASSET_2B9_ANIM_PIGGLES_IDLE, 0},
    {11.33f, ASSET_2B9_ANIM_PIGGLES_IDLE, 0},
    {11.33f, ASSET_2B9_ANIM_PIGGLES_IDLE, 0},
    {11.33f, ASSET_2B9_ANIM_PIGGLES_IDLE, 0},
    {10.9f, ASSET_2C0_ANIM_PIGGLES_SWIM, 0},
};
ActorAnimation D_808013B8_chpoolkids[7] = {
    {0.0f, 0, 0},
    {6.03f, ASSET_2BA_ANIM_TROTTY_IDLE, 0},
    {6.03f, ASSET_2BA_ANIM_TROTTY_IDLE, 0},
    {6.03f, ASSET_2BA_ANIM_TROTTY_IDLE, 0},
    {6.03f, ASSET_2BA_ANIM_TROTTY_IDLE, 0},
    {6.03f, ASSET_2BA_ANIM_TROTTY_IDLE, 0},
    {5.0f, ASSET_2B4_ANIM_TROTTY_SWIM, 0},
};
ActorData D_808013F0_chpoolkids = {MARKER_30C_PIGGLES, PROP_3A3_PIGGLES, ASSET_7D4_MODEL_PIGGLES, 1, D_80801380_chpoolkids, func_80800058_chpoolkids, func_80105834,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 1.0f, 0, 0, {{128, 256}}, NULL, NULL, 0, 0, func_80800024_chpoolkids,
    actor_new, {{-31728, 25746}}, func_808003DC_chpoolkids, NULL};
ActorData D_80801438_chpoolkids = {MARKER_30D_TROTTY, PROP_3A4_TROTTY, ASSET_7D5_MODEL_TROTTY, 1, D_808013B8_chpoolkids, func_80800290_chpoolkids, func_80105834,
    actor_draw, 0x7D0, 0, 1.0f, 0, 0, {{0, 256}}, NULL, NULL, 0, 0, func_80800024_chpoolkids,
    actor_new, {{-31728, 25746}}, func_808003DC_chpoolkids, NULL};
ActorData D_80801480_chpoolkids = {MARKER_32D_JRL_POOL_WATER_CONTROLLER, PROP_3CD_JRL_POOL_WATER_CONTROLLER, 0, 1, NULL, func_80800B68_chpoolkids, func_80102EC0, func_8010A730, 0xBB8,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x34, 0, NULL, actor_new, {{-32768,
    9730}}, func_80800D3C_chpoolkids, NULL};
subaddiedialog_UnkStruct2 D_808014C8_chpoolkids = {FLAG_168_DIALOG_JRL_PIGGLES, 0, 250, ZOOMBOX_SPRITE_A0_PIGGLES, 0, 12, 6, 50, 2};
subaddiedialog_UnkStruct2 D_808014D8_chpoolkids = {FLAG_1CE_DIALOG_JRL_TROTTY, 0, 250, ZOOMBOX_SPRITE_A1_TROTTY, 0, 12, 6, 50, 2};
f32 D_808014E8_chpoolkids[4] = {1.4e+02f, 1e+02f, 1e+02f, 4e+01f};
f32 D_808014F8_chpoolkids[4] = {1.4e+02f, 1.5e+02f, 1.5e+02f, 4e+01f};
f32 D_80801508_chpoolkids[3] = {-15700.0f, 8189.0f, -7000.0f};
f32 D_80801514_chpoolkids[3] = {-14800.0f, 8189.0f, -8000.0f};
s16 D_80801520_chpoolkids[6] = {19, SFX_409_SMALL_WATER_SPLASH, 13, 243, 268, 0};
s16 D_8080152C_chpoolkids[8] = {19, SFX_524_BOGGY_KID_CRYING, 13, 243, 268, 22, 18000, 0};
s16 D_8080153C_chpoolkids[8] = {19, SFX_41D_PULLING_NOISE, 13, 179, 204, 22, 18000, 0};
s16 D_8080154C_chpoolkids[8] = {19, SFX_55E_UNKNOWN, 13, 243, 268, 22, 18000, 0};
s16 D_8080155C_chpoolkids[8] = {19, SFX_3FF_CLAW_SWIPE, 13, 243, 268, 22, 18000, 0};
s16 D_8080156C_chpoolkids[8] = {19, SFX_402_BANJO_LANDING_02, 13, 243, 268, 22, 24000, 0};
f32 D_8080157C_chpoolkids[6] = {0.2f, 0.35f, 0.54f, 0.78f, 0.99f, -1.0f};
s16 D_80801594_chpoolkids[6] = {19, SFX_62C_UNKNOWN, 22, 18000, 0, 0};
s16 D_808015A0_chpoolkids[38] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 27, 450, 550, 45, 200, 250, 11, 40, 80, 10, -10, 22, 1536, 50, 0, 51, 2, 39, -100,
    -100, 100, 100, 34, 145, 171, 248, 271, 21, 12, 166, 43, 153, 179, -32766, 282, 0
};
f32 D_808015EC_chpoolkids[3] = {-1.53e+04f, 8.2e+03f, -8.2e+03f};

ActorData* chpoolkids_entrypoint_0(void)
{
    return &D_808013F0_chpoolkids;
}
ActorData* chpoolkids_entrypoint_1(void)
{
    return &D_80801438_chpoolkids;
}
ActorData* chpoolkids_entrypoint_2(void)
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
            ((PoolKidsData*)arg0->actorData)->unk14 = ml_sin_deg(ml_map_f(temp_f0, 0.75f, 0.99f, 0.0f, 180.0f));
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
            ((PoolKidsData*)arg0->actorData)->unk14 = 0;
        }
    }
    func_8008FB58(arg0->position, 60.0f, 60.0f);
    switch (arg0->unk70_10)
    {
    case 1:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014C8_chpoolkids, D_808012B0_chpoolkids, 5);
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
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014C8_chpoolkids, D_808012D8_chpoolkids, 4);
        func_80800AA0_chpoolkids(arg0);
        return;
    case 5:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014C8_chpoolkids, D_808012F8_chpoolkids, 4);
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
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, D_80801318_chpoolkids, 5);
        func_80800B38_chpoolkids(arg0);
        return;
    case 2:
        func_80800B38_chpoolkids(arg0);
        return;
    case 4:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, D_80801340_chpoolkids, 4);
        func_80800B38_chpoolkids(arg0);
        return;
    case 5:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, D_80801360_chpoolkids, 4);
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
    case EVENT_0C_CAMERA_AT_KEY_NODE:
        flag1 = flag_getValue(FLAG_166_GI_WASTE_DISPOSAL_TOXIC_WASTE_LOWERED);
        flag2 = flag_getValue(FLAG_167_HFP_DRAINED_HOT_POOL);
        if (flag1 && flag2)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1022_DIALOG_POOL_KIDS_COMPLETE, 6, arg0->position, ZOOMBOX_SPRITE_A0_PIGGLES);
            return 3;
        }
        if (flag1)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1021_DIALOG_POOL_KIDS_WATER_CLEANED, 6, arg0->position, ZOOMBOX_SPRITE_A0_PIGGLES);
            return 3;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1020_DIALOG_POOL_KIDS_WATER_WARMED, 6, arg0->position, ZOOMBOX_SPRITE_A0_PIGGLES);
        return 3;
    case EVENT_1F_ACTOR_PRE_DRAW:
        model = *(ModelBin**)&arg2;
        weights[0] = weights[1] = ((PoolKidsData*)arg0->actorData)->unk14;
        _dbmorph_entrypoint_3(modelbin_getMorph(model), func_80103CB8(arg0, model), modelbin_getVtxList(model), 1, weights);
        actor_predrawMethod(arg0);
        break;
    case EVENT_49_MAP_LOADED:
        if (arg0->unk6C_9 != PROP_3A3_PIGGLES)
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
    case EVENT_52_DIALOG_CAMERA_FRAMING:
        _gcdialogcamera_entrypoint_3((arg0->unk6C_9 == PROP_3A3_PIGGLES) ? D_808014E8_chpoolkids : D_808014F8_chpoolkids, arg0->scale);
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
    case PROP_3A3_PIGGLES:
        ml_vec3f_copy(arg0->position, D_80801508_chpoolkids);
        break;
    case PROP_3A4_TROTTY:
        ml_vec3f_copy(arg0->position, D_80801514_chpoolkids);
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
    sp24 = flag_getValue(FLAG_166_GI_WASTE_DISPOSAL_TOXIC_WASTE_LOWERED);
    sp20 = flag_getValue(FLAG_167_HFP_DRAINED_HOT_POOL);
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
        flag_setValueFalse(FLAG_168_DIALOG_JRL_PIGGLES);
        flag_setValueFalse(FLAG_1CE_DIALOG_JRL_TROTTY);
    }
}

void func_808007F0_chpoolkids(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case ASSET_1020_DIALOG_POOL_KIDS_WATER_WARMED:
    case ASSET_1021_DIALOG_POOL_KIDS_WATER_CLEANED:
        _capod_entrypoint_14();
        _glcutDll_entrypoint_17();
        return;
    case ASSET_1022_DIALOG_POOL_KIDS_COMPLETE:
        collectable_setJiggySpawnedAndCollected(0x22U, TYPE_1_JIGGY, 0U);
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
    Emitter *temp_v0;

    if (func_80101E14(arg0, arg1) != 0)
    {
        ml_vec3f_copy(sp34, arg0->position);
        _subaddieaudioquick_entrypoint_2(arg0, sp34, D_80801520_chpoolkids);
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
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, D_8080152C_chpoolkids, 0.4f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, D_8080153C_chpoolkids, 0.18f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, D_8080154C_chpoolkids, 0.73f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, D_8080155C_chpoolkids, 0.77f);
}

void func_80800B38_chpoolkids(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080156C_chpoolkids, D_8080157C_chpoolkids);
}

void func_80800B68_chpoolkids(Actor* arg0)
{
    PoolKidsMem* mem;
    s32 on;
    s32 done1;
    s32 done2;
    GlIdMake *id;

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
        if (id != NULL)
        {
            if (mem->unk24 == 0 && viewport_isBoundingBoxInFrustum_vec3s(mem->unk28, mem->unk2E))
            {
                _glid_entrypoint_0(id, 1, (GlIdRunFunc) _chpoolkids_entrypoint_3, arg0->unk0);
            }
            if (mem->unk10 == 0 && viewport_isBoundingBoxInFrustum_vec3s(mem->unk14, mem->unk1A))
            {
                _glid_entrypoint_0(id, 2, (GlIdRunFunc) _chpoolkids_entrypoint_3, arg0->unk0);
            }
        }
    }
}

s32 func_80800D3C_chpoolkids(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_95_ACTOR_SPAWNED)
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
    GlIdMake *id;

    mem = actor_getAdditionalMem(arg0, 0);
    drained1 = flag_getValue(FLAG_166_GI_WASTE_DISPOSAL_TOXIC_WASTE_LOWERED);
    drained2 = flag_getValue(FLAG_167_HFP_DRAINED_HOT_POOL);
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

void chpoolkids_entrypoint_3(s32 arg0, Vtx* src, Vtx* dst, s32 count, ActorMarker* arg4)
{
    PoolKidsMem* mem;
    Vtx* end;
    f32 alpha;

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg4), 0);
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
    Emitter *particle;
    s32 count;
    s32 i;

    particle = func_800B5BE4(0x23);
    count = 1;
    for (i = 0; i < count; i++)
    {
        func_800BABB8(particle, D_808015EC_chpoolkids, D_808015EC_chpoolkids, arg0->scale * 1.15f, D_808015A0_chpoolkids);
    }
}
