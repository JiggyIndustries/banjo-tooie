#include "ch/lava/entrancebridge.h"

void chlavaentrancebridge_update(Actor* arg0);
void func_80800000_chlavaentrancebridge(Actor* arg0);
s32 chlavaentrancebridge_eventHandler(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800220_chlavaentrancebridge[4] = {19, SFX_4AD_MOVE_LOOP, 2, 0};
s16 D_80800228_chlavaentrancebridge[4] = {19, SFX_4CC_MOVE_STOP, 2, 0};
ActorData D_80800230_chlavaentrancebridge = {MARKER_158_GENERIC, PROP_38E_HFP_ENTRANCE_BRIDGE, 0, 1, NULL, chlavaentrancebridge_update, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800000_chlavaentrancebridge,
    actor_new, {{-32768, 9218}}, chlavaentrancebridge_eventHandler, NULL};

void func_80800000_chlavaentrancebridge(Actor* arg0)
{
    arg0->unk58 = -2750.0f;
}

// func_80800010_chlavaentrancebridge
s32 chlavaentrancebridge_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(FLAG_391_IOH_HFP_BRIDGE_EXTENDED)) {
                func_80101FDC(arg0, 4);
                return TRUE;
            }
            break;

        case EVENT_60_ENTRANCE_BRIDGE_SWITCH_ON:
            func_80101FDC(arg0, 2);
            return TRUE;

        default:
            return FALSE;
    }
    return TRUE;
}

// func_8080008C_chlavaentrancebridge
void chlavaentrancebridge_update(Actor* arg0)
{
    unkStruct800ECD60 *bridge;
    unkStruct800ECD60 *bridge2;
    f32 height;

    bridge = _idworld_entrypoint_3(0x190);
    bridge2 = _idworld_entrypoint_3(0x191);
    height = -2750.0f;
    switch (arg0->unk70_10) {
        case 2:
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800220_chlavaentrancebridge);
            arg0->unk58 += 450.0f * time_getDelta();
            if (0.0f <= arg0->unk58) {
                arg0->unk58 = 0.0f;
                func_80101FDC(arg0, 4);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800228_chlavaentrancebridge);
                func_800E15CC(0, 20.0f, 0.85f);
                func_80018820(0, 1.0f, 0.4f);
            }
            height = arg0->unk58;
            break;

        case 4:
            height = 0.0f;
            break;
    }
    if (bridge != NULL) {
        func_800EDCEC(bridge, height);
    }
    if (bridge2 != NULL) {
        func_800EDCEC(bridge2, (-1350.0f <= height) ? height : -1350.0f);
    }
}

ActorData* chlavaentrancebridge_entrypoint_0(void)
{
    return &D_80800230_chlavaentrancebridge;
}
