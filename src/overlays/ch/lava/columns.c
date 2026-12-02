#include "ch/lava/columns.h"

s32 func_80800200_chlavacolumns(Actor* arg0, f32 arg1);

void chlavacolumns_update(Actor* arg0);
void func_80800000_chlavacolumns(Actor* arg0);
s32 chlavacolumns_eventHandler(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800250_chlavacolumns[4] = {19, SFX_4AD_MOVE_LOOP, 2, 0};
s16 D_80800258_chlavacolumns[4] = {19, SFX_4C7_HEAVYDOOR_SLAM, 2, 0};
ActorData D_80800260_chlavacolumns = {MARKER_158_GENERIC, PROP_27F_HFP_LAVA_COLUMNS, ASSET_95F_MODEL_HFP_LAVA_SIDE_COLUMNS, 1, NULL, chlavacolumns_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_80800000_chlavacolumns, actor_new,
    {{-32768, 11778}}, chlavacolumns_eventHandler, NULL};

void func_80800000_chlavacolumns(Actor* arg0)
{
    func_80800200_chlavacolumns(arg0, -400.0f);
    ml_vec3f_clear(arg0->position);
    arg0->position[1] = -400.0f;
    func_80103014(arg0);
}

// func_80800044_chlavacolumns
s32 chlavacolumns_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        if (_glcutDll_entrypoint_19(0x4E)) {
            arg0->position[1] = -400.0f;
            arg0->unk64_16 = TRUE;
            func_80103110(arg0, 1);
            func_80102FE8(arg0, 0);
            _subaddieDll_entrypoint_0(arg0);
            func_80101FDC(arg0, 2);
            func_80800200_chlavacolumns(arg0, -400.0f);
            _capod_entrypoint_13(arg0->unk0, NULL, 0x1A, 0x910);
        } else if (flag_getValue(FLAG_390_HFP_LAVA_SIDE_COLUMNS_RAISED)) {
            arg0->position[1] = 0.0f;
            func_80101FDC(arg0, 3);
            func_80800200_chlavacolumns(arg0, 0.0f);
        } else {
            arg0->position[1] = -400.0f;
            func_80800200_chlavacolumns(arg0, -400.0f);
        }
        func_80103014(arg0);
        return TRUE;
    }
    return FALSE;
}

// func_8080014C_chlavacolumns
void chlavacolumns_update(Actor* arg0)
{
    if (arg0->unk70_10 == 2) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800250_chlavacolumns);
        arg0->position[1] += 100.0f * time_getDelta();
        if (0.0f < arg0->position[1]) {
            arg0->position[1] = 0.0f;
            func_80101FDC(arg0, 3);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800258_chlavacolumns);
            func_80103110(arg0, 0);
        }
    }
}

s32 func_80800200_chlavacolumns(Actor* arg0, f32 arg1)
{
    unkStruct800ECD60 *obj = _idworld_entrypoint_3(0x190);

    if (obj != NULL) {
        func_800EDCB8(obj, arg1);
        return TRUE;
    }
    return FALSE;
}

ActorData* chlavacolumns_entrypoint_0(void)
{
    return &D_80800260_chlavacolumns;
}
