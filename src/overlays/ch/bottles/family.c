#include "ch/bottles/family.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BottlesFamilyData;

typedef struct {
    /* 0x00 */ RouteResult unk0;
    /* 0x0C */ f32 unkC;
} BottlesFamilyMem;

s32 func_808004B4_chbottlesfamily(Actor*);
void func_80800520_chbottlesfamily(Actor*);
void func_808005D0_chbottlesfamily(Actor*);
s32 func_80800720_chbottlesfamily(Actor*, s32, s32);
void func_8080088C_chbottlesfamily(Actor*, s32, s32);
void func_8080099C_chbottlesfamily(Actor*, s32, s32);
s32 func_808009F0_chbottlesfamily(Actor*, subaddiedialog_UnkStruct0 *);
s32 func_80800A44_chbottlesfamily(Actor*);
void func_80800A84_chbottlesfamily(Actor*);
s32 func_80800B64_chbottlesfamily(Actor*, s32, s32);
void func_80800BC0_chbottlesfamily(Actor*);
void func_80800C08_chbottlesfamily(Actor*, s32, s32);
void func_80800CA4_chbottlesfamily(Actor*, s32, s32);

void func_80800080_chbottlesfamily(Actor* arg0);
void func_8080086C_chbottlesfamily(Actor* arg0);
void func_80800024_chbottlesfamily(Actor* arg0);
void func_808001B0_chbottlesfamily(Actor* arg0);
void func_80800124_chbottlesfamily(Actor* arg0);
s32 func_8080046C_chbottlesfamily(Actor* arg0, s32 msg, s32 arg2);
void func_80800630_chbottlesfamily(Actor* arg0);
void func_80800600_chbottlesfamily(Actor* arg0);

ActorAnimation D_80800D50_chbottlesfamily[6] = {{0.0f, 0, 0}, {9.1f, ASSET_445_ANIM_MRS_BOTTLES_IDLE, 1}, {9.1f, ASSET_445_ANIM_MRS_BOTTLES_IDLE, 1}, {0.0f, 0, 0}, {0.0f, 0, 0}, {9.1f, ASSET_445_ANIM_MRS_BOTTLES_IDLE, 1}};
ActorAnimation D_80800D80_chbottlesfamily[6] = {
    {0.0f, 0, 0},
    {6.6f, ASSET_4B1_ANIM_SPECCY_IDLE, 0},
    {6.6f, ASSET_4B1_ANIM_SPECCY_IDLE, 0},
    {0.8f, ASSET_4B0_ANIM_SPECCY_WALK, 0},
    {0.8f, ASSET_4B0_ANIM_SPECCY_WALK, 0},
    {6.6f, ASSET_4B1_ANIM_SPECCY_IDLE, 0},
};
ActorAnimation D_80800DB0_chbottlesfamily[6] = {{0.0f, 0, 0}, {6.6f, ASSET_4B7_ANIM_GOGGLES_IDLE, 0}, {6.6f, ASSET_4B7_ANIM_GOGGLES_IDLE, 0}, {0.0f, 0, 0}, {0.0f, 0, 0}, {6.6f, ASSET_4B7_ANIM_GOGGLES_IDLE, 0}};
ActorData D_80800DE0_chbottlesfamily = {MARKER_158_GENERIC, PROP_43B_MRS_BOTTLES, ASSET_90B_MODEL_MRS_BOTTLES, 1, D_80800D50_chbottlesfamily, func_80800080_chbottlesfamily,
    func_80105834, actor_drawWithPreDrawEvent, 0, 0, 1.0f, 0, 0, {{0, 296}}, func_8080086C_chbottlesfamily,
    NULL, 0, 0, func_80800024_chbottlesfamily, actor_new, {{-32768, 1026}}, func_80800720_chbottlesfamily,
    NULL};
ActorData D_80800E28_chbottlesfamily = {MARKER_158_GENERIC, PROP_43C_SPECCY, ASSET_919_MODEL_SPECCY, 1, D_80800D80_chbottlesfamily, func_808001B0_chbottlesfamily,
    func_80105834, actor_drawWithPreDrawEvent, 0, 0, 1.0f, 0, 0, {{4, 289}}, func_8080086C_chbottlesfamily,
    NULL, 0x10, 0, func_80800124_chbottlesfamily, actor_new, {{-32768, 1042}},
    func_8080046C_chbottlesfamily, NULL};
ActorData D_80800E70_chbottlesfamily = {MARKER_158_GENERIC, PROP_43D_GOGGLES, ASSET_91A_MODEL_GOGGLES, 1, D_80800DB0_chbottlesfamily, func_80800630_chbottlesfamily,
    func_80105834, actor_drawWithPreDrawEvent, 0, 0, 1.0f, 0, 0, {{0, 288}}, func_8080086C_chbottlesfamily,
    NULL, 0, 0, func_80800600_chbottlesfamily, actor_new, {{-32768, 1026}}, func_80800720_chbottlesfamily,
    NULL};
#ifdef NON_MATCHING
#define D_80800F08_chbottlesfamily (D_80800F04_chbottlesfamily.unk4)
#else
extern u16 D_80800F08_chbottlesfamily;
#endif

s16 D_80800EB8_chbottlesfamily[10] = {19, SFX_541_CAPTAIN_BLACKEYE_IDLE_1, 1, 300, 1000, 13, 243, 268, 0, 0};
f32 D_80800ECC_chbottlesfamily[4] = {0.43f, 0.62f, 0.68f, -1.0f};
subaddiedialog_UnkStruct0 D_80800EDC_chbottlesfamily = {FLAG_1A7_DIALOG_JV_MRS_BOTTLES, 350, ASSET_14FF_DIALOG_MRS_BOTTLES_MEET, ASSET_1500_DIALOG_MRS_BOTTLES_REPEAT, 513, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_AF_MRS_BOTTLES, 0, 12, 6, 60, 2};
s16 D_80800EF8_chbottlesfamily[6] = {19, SFX_525_BOGGY_KID_HAPPY, 13, 217, 243, 0};
// D_80800F08_chbottlesfamily is its unk4 (see undefined_syms.us.txt).
subaddiedialog_UnkStruct0 D_80800F04_chbottlesfamily = {FLAG_1A8_DIALOG_JV_SPECCY, 350, ASSET_1501_DIALOG_SPECCY_FIRST_MEET, ASSET_1502_DIALOG_SPECCY_REPEAT, 513, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_B0_SPECCY, 0, 12, 2, 60, 2};
s16 D_80800F20_chbottlesfamily[6] = {19, SFX_43A_BANJO_HUIII, 13, 294, 320, 0};
subaddiedialog_UnkStruct0 D_80800F2C_chbottlesfamily = {FLAG_1A9_DIALOG_JV_GOGGLES, 350, ASSET_1503_DIALOG_GOGGLES_FIRST_MEET, ASSET_1504_DIALOG_GOGGLES_REPEAT, 513, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_B1_GOGGLES, 0, 12, 6, 60, 2};
s16 D_80800F48_chbottlesfamily[8] = {774, 19, SFX_67D_SQUEAKY_TOY, 13, 243, 268, 17, 0};
s16 D_80800F58_chbottlesfamily[8] = {19, SFX_5CA_UNKNOWN, 13, 243, 268, 22, 25000, 0};
f32 D_80800F68_chbottlesfamily[4] = {0.82f, 0.87f, 0.9f, -1.0f};
f32 D_80800F78_chbottlesfamily[4] = {0.49f, 0.58f, 0.74f, -1.0f};
f32 D_80800F88_chbottlesfamily[4] = {9e+01f, 1e+02f, 1e+02f, 5e+01f};
f32 D_80800F98_chbottlesfamily[4] = {1.2e+02f, 1.2e+02f, 8e+01f, 5e+01f};
f32 D_80800FA8_chbottlesfamily[6] = {1.4e+02f, 1.1e+02f, 8e+01f, 5e+01f, 0.0f, 0.0f};

ActorData* chbottlesfamily_entrypoint_0(void)
{
    return &D_80800DE0_chbottlesfamily;
}
ActorData* chbottlesfamily_entrypoint_1(void)
{
    return &D_80800E28_chbottlesfamily;
}
ActorData* chbottlesfamily_entrypoint_2(void)
{
    return &D_80800E70_chbottlesfamily;
}
void func_80800024_chbottlesfamily(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale / 3.0f);
    arg0->unk64_20 = TRUE;
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
    }
}

void func_80800080_chbottlesfamily(Actor* arg0)
{
    _sudeflect_entrypoint_0(arg0->position, arg0->scale * 50.0f, arg0->scale * 50.0f, 0xA);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800EB8_chbottlesfamily, D_80800ECC_chbottlesfamily);
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    if (arg0->unk70_10 == 1) {
        func_808009F0_chbottlesfamily(arg0, &D_80800EDC_chbottlesfamily);
    }
}

void func_80800124_chbottlesfamily(Actor* arg0)
{
    BottlesFamilyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, &mem->unk0, arg0->position);
    mem->unkC = rand_fBounded(2.5f, 5.0f);
    arg0->unk58 = rand_fBounded(5.0f, 10.0f);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
    }
}

void func_808001B0_chbottlesfamily(Actor* arg0)
{
    BottlesFamilyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _sudeflect_entrypoint_0(arg0->position, arg0->scale * 50.0f, arg0->scale * 50.0f, 0xA);
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    switch (arg0->unk70_10) {
        case 1:
            func_808005D0_chbottlesfamily(arg0);
            if (!func_808004B4_chbottlesfamily(arg0) && timer_reachedZero_dupe(&arg0->unk58)) {
                func_80800520_chbottlesfamily(arg0);
            }
            break;

        case 2:
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.1f, 4.0f, 120.0f);
            break;

        case 3:
            if (timer_reachedZero(&mem->unkC)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800EF8_chbottlesfamily);
                mem->unkC = rand_fBounded(2.5f, 5.0f);
            }
            func_80105230(arg0, NULL);
            _subaddierouteDll_entrypoint_7(arg0, &mem->unk0, arg0->rotation[1], arg0->unk54, 200.0f, 0x401);
            _subaddierouteDll_entrypoint_6(arg0, &mem->unk0, mem->unk0.flags, 7, 0.7f, 8, 0xC);
            _subaddierouteDll_entrypoint_5(arg0, &mem->unk0, mem->unk0.flags, 0.1f, 4.0f, 120.0f);
            ((BottlesFamilyData*)arg0->actorData)->unkC = func_800F15F8(((BottlesFamilyData*)arg0->actorData)->unkC, 200.0f, time_getDelta() * 300.0f);
            func_8010B990(arg0, 0x1305);
            if (!func_808004B4_chbottlesfamily(arg0) && timer_reachedZero_dupe(&arg0->unk58)) {
                func_80102424(arg0, 1);
                arg0->unk58 = rand_fBounded(5.0f, 10.0f);
            }
            break;

        case 4:
            func_80105230(arg0, NULL);
            func_80102BF8(arg0, 0.1f, 4.0f, 120.0f);
            if (!func_808004B4_chbottlesfamily(arg0) && func_80102CF4(arg0, 10.0f)) {
                func_80102424(arg0, 3);
            }
            break;

        case 5:
            func_808005D0_chbottlesfamily(arg0);
            break;
    }
}

s32 func_8080046C_chbottlesfamily(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        func_80800720_chbottlesfamily(arg0, msg, arg2);
        _subaddierouteDll_entrypoint_1(arg0);
    } else {
        return func_80800720_chbottlesfamily(arg0, msg, arg2);
    }
    return TRUE;
}

s32 func_808004B4_chbottlesfamily(Actor* arg0)
{
    if (flag_getValue(FLAG_03B_KING_JINGALING_REVIVED)) {
        return FALSE;
    }
    if (flag_getValue(FLAG_1A5_DIALOG_JV_KING_JINGALING)) {
        D_80800F08_chbottlesfamily = 0x1539;
    } else {
        D_80800F08_chbottlesfamily = 0x1501;
    }
    return func_808009F0_chbottlesfamily(arg0, &D_80800F04_chbottlesfamily);
}

void func_80800520_chbottlesfamily(Actor* arg0)
{
    BottlesFamilyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk54 = arg0->rotation[1];
    if (!_subaddierouteDll_entrypoint_7(arg0, &mem->unk0, arg0->rotation[1], arg0->rotation[1] + 180.0f, 200.0f, 0x401)) {
        func_80102424(arg0, 3);
    } else {
        func_80102424(arg0, 4);
    }
    arg0->unk58 = rand_fBounded(5.0f, 10.0f);
    ((BottlesFamilyData*)arg0->actorData)->unkC = 0.0f;
}

void func_808005D0_chbottlesfamily(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F20_chbottlesfamily, 0.08f);
}

void func_80800600_chbottlesfamily(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
    }
}

void func_80800630_chbottlesfamily(Actor* arg0)
{
    _sudeflect_entrypoint_0(arg0->position, arg0->scale * 50.0f, arg0->scale * 50.0f, 0xA);
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    if (arg0->unk70_10 == 1) {
        func_808009F0_chbottlesfamily(arg0, &D_80800F2C_chbottlesfamily);
    }
    if (func_80101E4C(arg0, D_80800F68_chbottlesfamily)) {
        if (!arg0->unk5F) {
            arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        }
        sfxsource_runCommandList(arg0->unk5F, arg0->position, D_80800F48_chbottlesfamily);
    }
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800F58_chbottlesfamily, D_80800F78_chbottlesfamily);
}

s32 func_80800720_chbottlesfamily(Actor* arg0, s32 msg, s32 arg2)
{
    ExpressionState *expression;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080088C_chbottlesfamily(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_8080099C_chbottlesfamily(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            func_80800A84_chbottlesfamily(arg0);
            break;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80800B64_chbottlesfamily(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);

        case EVENT_95_ACTOR_SPAWNED:
            expression = _suexpression_entrypoint_7(arg0, 1, func_80800A44_chbottlesfamily(arg0));
            _suexpression_entrypoint_12(expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 1000);
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            modelRender_setAppendageVisibility(3, arg0->unk64_20);
            actor_predrawMethod(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080086C_chbottlesfamily(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
void func_8080088C_chbottlesfamily(Actor* arg0, s32 arg1, s32 arg2)
{
	switch (arg1)
	{
	case ASSET_1503_DIALOG_GOGGLES_FIRST_MEET:
		func_80800BC0_chbottlesfamily(arg0);
		func_8009032C(ABILITY_2B_AMAZE_O_GAZE_GLASSES); //Give Amaze O Gaze
		comusic_playTrack(0xEU);
		break;

	case ASSET_1501_DIALOG_SPECCY_FIRST_MEET:
		func_80800BC0_chbottlesfamily(arg0);
		_glcutDll_entrypoint_6(0x142U, 0x66U);
		break;

	default:
		if (arg0->unk6C_0)
		{
			func_80800BC0_chbottlesfamily(arg0);
		}
		break;
	}
	if (arg0->unk6C_9 == PROP_43C_SPECCY)
	{
		if (rand_percentChance(0.5f) != 0)
		{
			func_80800520_chbottlesfamily(arg0);
			return;
		}
		func_80101FDC(arg0, 1U);
		arg0->unk58 = rand_fBounded(5.0f, 10.0f) * 0.5f;
		return;
	}
	func_80101FDC(arg0, 1U);
}

void func_8080099C_chbottlesfamily(Actor* arg0, s32 arg1, s32 arg2)
{
    if ((arg1 == ASSET_1501_DIALOG_SPECCY_FIRST_MEET || arg1 == ASSET_1539_DIALOG_SPECCY_FIRST_MEET_AFTER_KING) && arg2 == 1 && !func_800C07F4()) {
        func_80800CA4_chbottlesfamily(arg0, 4, 0x2020);
    }
}

s32 func_808009F0_chbottlesfamily(Actor* arg0, subaddiedialog_UnkStruct0 *arg1)
{
    s32 text;

    text = _subaddiedialog_entrypoint_7(arg0, arg0->position, arg1);
    if (text != 0 && text != 0x1208) {
        func_80800C08_chbottlesfamily(arg0, 3, 0);
    }
    return text != 0;
}

s32 func_80800A44_chbottlesfamily(Actor* arg0)
{
    switch (arg0->unk6C_9) {
        case PROP_43C_SPECCY:
            return 0xB0;

        case PROP_43D_GOGGLES:
            return 0xB1;
    }
    return 0xAF;
}

void func_80800A84_chbottlesfamily(Actor* arg0)
{
    f32 position[3];

    switch (arg0->unk6C_9) {
        case PROP_43D_GOGGLES:
            _gcdialogcamera_entrypoint_3(D_80800F88_chbottlesfamily, arg0->scale);
            _gcdialogcamera_entrypoint_5(arg0->rotation);
            break;

        case PROP_43C_SPECCY:
            ml_vec3f_assign_value(position, 0.0f, func_8010CD28(arg0), 0.0f);
            _gcdialogcamera_entrypoint_3(D_80800F98_chbottlesfamily, arg0->scale);
            _gcdialogcamera_entrypoint_5(position);
            break;

        case PROP_43B_MRS_BOTTLES:
            _gcdialogcamera_entrypoint_3(D_80800FA8_chbottlesfamily, arg0->scale * 3.0f);
            _gcdialogcamera_entrypoint_5(arg0->rotation);
            break;
    }
    _gcdialogcamera_entrypoint_4(arg0->position);
}

s32 func_80800B64_chbottlesfamily(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->unk6C_0 != 2) {
            func_80800C08_chbottlesfamily(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800BC0_chbottlesfamily(Actor* arg0)
{
    if (arg0->unk6C_0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

void func_80800C08_chbottlesfamily(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x18, 0);
        case 1:
            _capod_entrypoint_8(1);
            arg0->unk6C_0 = 2;
            func_80800A84_chbottlesfamily(arg0);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void func_80800CA4_chbottlesfamily(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x18, arg2);
        case 2:
            arg0->unk6C_0 = 1;
        case 1:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            break;
    }
}
