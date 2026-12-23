#include "ch/mrsboggy.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} MrsBoggyData;

#define MRSBOGGY_DATA(a) ((MrsBoggyData*)((a)->actorData))

void func_808004F4_chmrsboggy(Actor* arg0);
void func_80800568_chmrsboggy(Actor* arg0);
void func_808005D8_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2);
s32 func_8080070C_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80800738_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800790_chmrsboggy(Actor* arg0);
void func_808007CC_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800878_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2, ActorMarker* arg3);
void func_80800910_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80800990_chmrsboggy(void);

typedef union {
    u32 u;
    s32 s;
    s16 h[2];
} MBArg;

void func_80800088_chmrsboggy(Actor* arg0);
void func_80800290_chmrsboggy(Actor* arg0);
void func_8080000C_chmrsboggy(Actor* arg0);
s32 func_808002B0_chmrsboggy(Actor *actor, s32 msg, MBArg arg);

subaddiedialog_UnkStruct1 D_80800A20_chmrsboggy[7] = {
    {1, ASSET_109A_DIALOG_MRS_BOGGY_WW_MEET, 1, 0},
    {1, -1, 2, 0},
    {512, ASSET_110C_DIALOG_MRS_BOGGY_WW_MEET_AS_BANJO, 1, 0},
    {512, -1, 2, 0},
    {0x400, ASSET_110D_DIALOG_MRS_BOGGY_WW_MEET_AS_KAZOOIE, 1, 0},
    {0x400, -1, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80800A58_chmrsboggy[5] = {
    {513, ASSET_109E_DIALOG_MRS_BOGGY_WW_COMPLETE, 1, 0},
    {513, ASSET_109E_DIALOG_MRS_BOGGY_WW_COMPLETE, 2, 0},
    {0x400, ASSET_110E_DIALOG_MRS_BOGGY_WW_COMPLETE_AS_KAZOOIE, 1, 0},
    {0x400, ASSET_110E_DIALOG_MRS_BOGGY_WW_COMPLETE_AS_KAZOOIE, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
f32 D_80800A80_chmrsboggy[4] = {215.0f, 215.0f, 215.0f, 107.5f};
ActorAnimation D_80800A90_chmrsboggy[9] = {
    {0.0f, 0, 0},
    {10.0f, ASSET_FF_ANIM_MRS_BOGGY_IDLE, 1},
    {10.0f, ASSET_FF_ANIM_MRS_BOGGY_IDLE, 1},
    {1.3f, ASSET_102_ANIM_MRS_BOGGY_TALK_ENTER, 2},
    {1.3f, ASSET_103_ANIM_MRS_BOGGY_TALK, 1},
    {5.0f, ASSET_101_ANIM_MRS_BOGGY_PUNISH_GROGGY, 2},
    {2.1f, ASSET_3EE_ANIM_MRS_BOGGY_IDLE_KIDS_RETURNED, 1},
    {2.1f, ASSET_3EE_ANIM_MRS_BOGGY_IDLE_KIDS_RETURNED, 1},
    {0.8f, ASSET_104_ANIM_MRS_BOGGY_WALK, 1},
};
ActorData D_80800AD8_chmrsboggy = {MARKER_191_MRS_BOGGY, PROP_13F_MRS_BOGGY, ASSET_6B7_MODEL_MRS_BOGGY, 1, D_80800A90_chmrsboggy, func_80102EC0, func_80800088_chmrsboggy,
    actor_draw, 0x5DC, 0, 1.75f, 0, 0, {{16388, 289}}, func_80800290_chmrsboggy,
    NULL, 0, 0, func_8080000C_chmrsboggy, actor_new, {{-31728, 29718}}, (s32 (*)(Actor *, s32, s32)) func_808002B0_chmrsboggy,
    NULL};
subaddiedialog_UnkStruct2 D_80800B20_chmrsboggy = {FLAG_08B_DIALOG_WW_MRS_BOGGY, 0, 300, ZOOMBOX_SPRITE_3E_MRS_BOGGY, 0, 14, 6, 60, 7};
subaddiedialog_UnkStruct2 D_80800B30_chmrsboggy = {FLAG_08B_DIALOG_WW_MRS_BOGGY, 0, 300, ZOOMBOX_SPRITE_3E_MRS_BOGGY, 0, 14, 6, 60, 2};

ActorData* chmrsboggy_entrypoint_0(void)
{
    return &D_80800AD8_chmrsboggy;
}

void func_8080000C_chmrsboggy(Actor* arg0)
{
    if (flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3) == 3) {
        if (flag_getValue(FLAG_1CD_WW_MRS_BOGGY_GONE_HOME)) {
            actor_mark_delete(arg0);
            return;
        }
        flag_setValueFalse(FLAG_08B_DIALOG_WW_MRS_BOGGY);
        func_80102424(arg0, 6);
    }
    func_80105A9C(arg0, 350.0f);
    func_80105BAC(arg0);
}

void func_80800088_chmrsboggy(Actor* arg0)
{
    f32* position = arg0->position;
    s32 dialog;

    _sudeflect_entrypoint_1(position, 200.0f, 0.0f, 100.0f, 10);
    if (_suexpression_entrypoint_20(arg0)) {
        _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    }
    switch (arg0->unk70_10) {
        case 1:
            func_80800568_chmrsboggy(arg0);
            break;

        case 6:
            if ((dialog = _subaddiedialog_entrypoint_8(arg0, position, &D_80800B20_chmrsboggy, D_80800A58_chmrsboggy, 5))) {
                if (_subaddiedialog_entrypoint_9(arg0, dialog, D_80800A58_chmrsboggy, 5) != 3) {
                    func_808007CC_chmrsboggy(arg0, 3, 0);
                }
            }
            break;

        case 3:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 4);
            }
            break;

        case 5:
            if (func_80101DDC(arg0)) {
                func_800F82D4(character_getActiveIndex(), 0);
                if (flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3) == 3) {
                    func_80800910_chmrsboggy(arg0, 0x4B, 0x10);
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_109E_DIALOG_MRS_BOGGY_WW_COMPLETE, 0x4E, position, ZOOMBOX_SPRITE_3E_MRS_BOGGY);
                    func_80102424(arg0, 7);
                } else {
                    func_80800878_chmrsboggy(arg0, 0xE, 0x31, _subaddiefind_entrypoint_2(PROP_142_GROGGY, 0)->unk0);
                    func_80102424(arg0, 1);
                }
            }
            break;

        case 8:
            func_80105834(arg0);
            func_80105230(arg0, NULL);
            if (func_80105A5C(arg0)) {
                func_80800790_chmrsboggy(arg0);
                actor_mark_delete(arg0);
            }
            break;
    }
}

void func_80800290_chmrsboggy(Actor* arg0)
{
    func_80800548_chmrsboggy(arg0);
}

// Message handler.
s32 func_808002B0_chmrsboggy(Actor *actor, s32 msg, MBArg arg)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808005D8_chmrsboggy(actor, arg.h[0], arg.h[1]);
            return 1;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_8080070C_chmrsboggy(actor, arg.h[0], arg.h[1]);
        case EVENT_31_RETURNED:
            if (actor->unk70_10 == 2)
                return 0;
            flag_setValueTrue(FLAG_08B_DIALOG_WW_MRS_BOGGY);
            func_80102424(actor, 3);
            func_808007CC_chmrsboggy(actor, 3, 1);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_109D_DIALOG_MRS_BOGGY_WW_GROGGY_RETURNED, 6, actor->position, ZOOMBOX_SPRITE_3E_MRS_BOGGY);
            func_800F82D4(character_getActiveIndex(), 2);
            return 1;
        case EVENT_29_MODEL_LOADED:
            func_808004F4_chmrsboggy(actor);
            return 1;
        case EVENT_2A_MODEL_UNLOADED:
            func_80800548_chmrsboggy(actor);
            return 1;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800A80_chmrsboggy, actor->scale);
            return 1;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80800738_chmrsboggy(actor, arg.s & 0xFFFF,
                                            (arg.u & 0xFFFF0000) >> 16);
        case EVENT_4F_FINISHED:
            func_80800790_chmrsboggy(actor);
            return 1;
        case EVENT_B8_GET_DIALOG_ID:
            return func_80800990_chmrsboggy() ? 0x109C : 0x109B;
        case EVENT_95_ACTOR_SPAWNED:
            MRSBOGGY_DATA(actor)->unk14 = _glsplinefind_entrypoint_0(PROP_357_TERRY_BABY_PATH_START, MRSBOGGY_DATA(actor)->unk0);
            break;
        case EVENT_23_UNKNOWN:
            if (flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3) == 3) {
                flag_setValueFalse(FLAG_08B_DIALOG_WW_MRS_BOGGY);
                func_80102424(actor, 6);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_808004F4_chmrsboggy(Actor* arg0)
{
    ExpressionState *expression;

    if (!_suexpression_entrypoint_20(arg0)) {
        expression = _suexpression_entrypoint_7(arg0, 1, 0x3E);
        _suexpression_entrypoint_12(expression, 60.0f, 20.0f);
        _suexpression_entrypoint_17(expression, 1000);
    }
}

void func_80800548_chmrsboggy(Actor* arg0)
{
    _suexpression_entrypoint_8(arg0, 1);
}

void func_80800568_chmrsboggy(Actor* arg0)
{
    s32 dialog;

    if ((dialog = _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800B30_chmrsboggy, D_80800A20_chmrsboggy, 7))) {
        if (_subaddiedialog_entrypoint_9(arg0, dialog, D_80800A20_chmrsboggy, 7) != 3) {
            func_808007CC_chmrsboggy(arg0, 3, 0);
        }
    }
}

void func_808005D8_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 result;

    if (arg1 == 0x109D) {
        func_80102424(_subaddiefind_entrypoint_2(PROP_142_GROGGY, 0), 0xE);
        func_80102424(arg0, 5);
        func_80800878_chmrsboggy(arg0, 0x99, 0x30, NULL);
        return;
    }
    result = _subaddiedialog_entrypoint_9(arg0, arg1, D_80800A58_chmrsboggy, 5);
    if (result != 3 && result != 0) {
        func_80102FE8(arg0, 0);
        func_80102424(arg0, 8);
        _subaddieDll_entrypoint_4(arg0, 1);
        collectable_spawnItem(JIGGY_1B_WW_MRS_BOGGY, TYPE_1_JIGGY, arg0->position, 0, NULL);
        flag_setValueTrue(FLAG_1CD_WW_MRS_BOGGY_GONE_HOME);
        flag_setValueFalse(FLAG_0B8_DIALOG_WW_MOGGY);
        flag_setValueFalse(FLAG_0B9_DIALOG_WW_SOGGY);
        flag_setValueFalse(FLAG_0BA_DIALOG_WW_GROGGY);
        flag_setValueFalse(FLAG_08B_DIALOG_WW_MRS_BOGGY);
        func_80800878_chmrsboggy(arg0, 0xE, 0x31, NULL);
        return;
    }
    if (MRSBOGGY_DATA(arg0)->unk10 != 0) {
        func_80800790_chmrsboggy(arg0);
    }
    func_80102424(arg0, 1);
}

s32 func_8080070C_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    return 3 - func_80800990_chmrsboggy();
}

s32 func_80800738_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0) {
        if (MRSBOGGY_DATA(arg0)->unk10 != 2) {
            func_808007CC_chmrsboggy(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800790_chmrsboggy(Actor* arg0)
{
    if (MRSBOGGY_DATA(arg0)->unk10 != 0) {
        _capod_entrypoint_3(0);
        MRSBOGGY_DATA(arg0)->unk10 = 0;
    }
}

void func_808007CC_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (MRSBOGGY_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x12, 0);
        case 1:
        case 3:
            _capod_entrypoint_8(1);
            MRSBOGGY_DATA(arg0)->unk10 = 2;
            _gcdialogcamera_entrypoint_3(D_80800A80_chmrsboggy, arg0->scale);
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_5(arg0->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            return;
    }
}

void func_80800878_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2, ActorMarker* arg3)
{
    if (arg3 == NULL) {
        arg3 = arg0->unk0;
    }
    switch (MRSBOGGY_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x12, arg2);
        case 2:
        case 3:
            MRSBOGGY_DATA(arg0)->unk10 = 1;
        case 1:
            _capod_entrypoint_6(arg3, arg1, arg2);
            return;
    }
}

void func_80800910_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (MRSBOGGY_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x12, arg2);
        case 1:
        case 2:
            MRSBOGGY_DATA(arg0)->unk10 = 1;
        case 3:
            _capod_entrypoint_20(arg0->unk0, arg1, arg2);
            return;
    }
}

s32 func_80800990_chmrsboggy(void)
{
    return flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3);
}
