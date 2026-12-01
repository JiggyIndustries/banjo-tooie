#include "ch/flysaucerdoor.h"
#include "ch/switch.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800018_chflysaucerdoor(Actor* arg0);
void func_80800140_chflysaucerdoor(Actor *arg0);
s32 func_8080006C_chflysaucerdoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800160_chflysaucerdoor = {MARKER_2D1_SAUCER_OF_PERIL_DOOR, PROP_30C_SAUCER_OF_PERIL_DOOR, ASSET_76A_MODEL_WW_SAUCER_OF_PERIL_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0x5DC,
    0, 0.0f, FLAG_0B3_WW_SAUCER_OF_PERIL_DOOR_OPEN, 0, {{8, 3076}}, NULL, NULL, 0, 0, func_80800018_chflysaucerdoor,
    actor_new, {{-32768, 8194}}, _chdoor_eventHandler, NULL};
ActorData D_808001A8_chflysaucerdoor = {MARKER_2D2_SAUCER_OF_PERIL_DOOR_SWITCH, PROP_30D_SAUCER_OF_PERIL_DOOR_SWITCH, ASSET_685_MODEL_SWITCH, 1, D_8011A298, _chswitch_entrypoint_13, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, _chswitch_entrypoint_0, 0,
    0, func_80800140_chflysaucerdoor, actor_new, {{-32768, 11264}}, func_8080006C_chflysaucerdoor,
    NULL};

ActorData* chflysaucerdoor_entrypoint_0(void)
{
    return &D_80800160_chflysaucerdoor;
}
ActorData* chflysaucerdoor_entrypoint_1(void)
{
    return &D_808001A8_chflysaucerdoor;
}
void func_80800018_chflysaucerdoor(Actor* arg0)
{
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, 300.0f, 0x45, WW_SPECIFIC_FLAG_8_SAUCER_OF_PERIL_SWITCH_PRESSED);
    _chdoormake_entrypoint_5(arg0, 3.5f);
    _chdoormake_entrypoint_8(arg0, 0x10);
}

s32 func_8080006C_chflysaucerdoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (!flag_getAndSetValue(FLAG_0B3_WW_SAUCER_OF_PERIL_DOOR_OPEN, 1)) {
                _glcutDll_entrypoint_6(0xD6, 0x25);
                _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x830);
                _subaddieDll_entrypoint_4(arg0, 1);
            }
            return event_sendToActorsOfType(PROP_30C_SAUCER_OF_PERIL_DOOR, msg, arg2);

        case EVENT_0B_CAMERA_PATH_ENDED:
            _glcutDll_entrypoint_17();
            if (flag_getValue(FLAG_091_GGM_SAUCER_CRATE_AT_DOOR)) {
                _glcutDll_entrypoint_6(0xCA, 0x16);
                return 3;
            }
            _capod_entrypoint_14();
            return 4;
    }
    return 0;
}

void func_80800140_chflysaucerdoor(Actor *arg0)
{
    _chswitch_entrypoint_14(arg0,WW_SPECIFIC_FLAG_8_SAUCER_OF_PERIL_SWITCH_PRESSED);
}

