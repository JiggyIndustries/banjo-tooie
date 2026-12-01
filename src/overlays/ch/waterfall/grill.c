#include "ch/waterfall/grill.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} WaterfallGrillData;

#define WATERFALLGRILL_DATA(a) ((WaterfallGrillData *) (a)->actorData)

void chwaterfallgrill_update(Actor* arg0);
void func_8080008C_chwaterfallgrill(Actor* arg0);
s32 chwaterfallgrill_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800330_chwaterfallgrill = {MARKER_0AC_DOOR, PROP_11B_WATERFALL_GRILL, ASSET_681_MODEL_GGM_WATERFALL_CAVERN_GATE, 1, NULL, chwaterfallgrill_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_8080008C_chwaterfallgrill,
    actor_new, {{-32760, 9218}}, chwaterfallgrill_eventHandler, NULL};

// func_80800000_chwaterfallgrill
void chwaterfallgrill_update(Actor* arg0)
{
    _chdoor_update(arg0);
    if (arg0->unk70_10 == 4 && func_8010CB0C(WATERFALLGRILL_DATA(arg0)->unk0, 0xB4, 0xC8, -0x15E)) {
        flag_setValueTrue(FLAG_503_GGM_WATERFALL_CAVERN_GATE_OPEN);
        func_800CE928(0, NULL, NULL);
        func_800CE88C(0, 0);
        func_800FC660(0x10);
        func_80103110(arg0, 0);
    }
}

void func_8080008C_chwaterfallgrill(Actor* arg0)
{
    if (flag_getValue(FLAG_503_GGM_WATERFALL_CAVERN_GATE_OPEN)) {
        flag_setValueTrue(FLAG3_9F2_GGM_WATERFALL_CAVERN_GATE_DOOR_OPEN);
    } else if (!func_800CEAA8(0) || func_800CE95C(0) != _chwaterfallgrill_entrypoint_0) {
        flag_setValueFalse(FLAG3_9F2_GGM_WATERFALL_CAVERN_GATE_DOOR_OPEN);
    }
    ml_vec3f_copy(WATERFALLGRILL_DATA(arg0)->unk0, arg0->position);
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 440.0f, 0x408A, FLAG3_9F2_GGM_WATERFALL_CAVERN_GATE_DOOR_OPEN)) {
        _chdoormake_entrypoint_8(arg0, 2);
        _chdoormake_entrypoint_5(arg0, 2.5f);
        _chdoormake_entrypoint_9(arg0, 0, 0, 0x10);
        _chdoormake_entrypoint_10(arg0, 0, 0x501);
        _chdoormake_entrypoint_11(arg0, 0, 0.94999695f);
        _chdoormake_entrypoint_9(arg0, 1, 2, 0x10);
        _chdoormake_entrypoint_10(arg0, 1, 0x502);
        _chdoormake_entrypoint_11(arg0, 1, 0.25f);
    }
    if (flag_getValue(FLAG_503_GGM_WATERFALL_CAVERN_GATE_OPEN) || !flag_getValue(FLAG3_9F2_GGM_WATERFALL_CAVERN_GATE_DOOR_OPEN)) {
        func_80103110(arg0, 0);
    }
}

// func_808001E0_chwaterfallgrill
s32 chwaterfallgrill_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (flag_getValue(FLAG_503_GGM_WATERFALL_CAVERN_GATE_OPEN)) {
                return FALSE;
            }
            if (func_800CEAA8(0)) {
                func_800CE8D8(0, 35.0f, 0x23);
                func_800CE928(0, _chwaterfallgrill_entrypoint_0, NULL);
            }
            func_80103110(arg0, 1);
            break;

        case EVENT_9D_DOOR_OPENED:
            func_800CE8D8(0, 35.0f, 0x23);
            func_800CE928(0, _chwaterfallgrill_entrypoint_0, NULL);
            func_800CE88C(0, 1);
            break;

        case EVENT_9E_DOOR_CLOSED:
            func_80103110(arg0, 0);
            break;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

void chwaterfallgrill_entrypoint_0(s32 arg0, Unk80132ED0 *arg1)
{
    if (map_getCurrent() == MAP_C7_GGM_GLITTER_GULCH_MINE) {
        event_sendToActorsOfType(PROP_11B_WATERFALL_GRILL, EVENT_08_DEACTIVATE, 0);
    } else {
        flag_setValueFalse(FLAG3_9F2_GGM_WATERFALL_CAVERN_GATE_DOOR_OPEN);
    }
}

ActorData* chwaterfallgrill_entrypoint_1(void)
{
    return &D_80800330_chwaterfallgrill;
}
