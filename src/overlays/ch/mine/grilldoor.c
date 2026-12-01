#include "ch/minegrilldoor.h"

void func_80800144_chminegrilldoor(Actor* arg0);
void func_80800000_chminegrilldoor(Actor* arg0);
s32 func_80800068_chminegrilldoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800190_chminegrilldoor = {MARKER_0AC_DOOR, PROP_4C2_MINE_GRILL_DOOR, ASSET_96B_MODEL_IOH_CLIFF_TOP_GRILL_DOOR, 1, NULL, func_80800144_chminegrilldoor, func_80105834, actor_draw,
    0x7D0, 0, 0.0f, FLAG_43B_IOH_CLIFF_TOP_GATE_OPEN, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chminegrilldoor,
    actor_new, {{-32768, 9218}}, func_80800068_chminegrilldoor, NULL};

void func_80800000_chminegrilldoor(Actor* arg0)
{
    arg0->unk6C_0 = 0;
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 220.0f, 4, FLAG_43B_IOH_CLIFF_TOP_GATE_OPEN)) {
        _chdoormake_entrypoint_8(arg0, 2);
    }
}

s32 func_80800068_chminegrilldoor(Actor* arg0, s32 msg, s32 arg2)
{
    s32 idx;
    s32 bit;

    if (!flag_getValue(FLAG_43B_IOH_CLIFF_TOP_GATE_OPEN) && msg >= 0x79 && msg < 0x7D) {
        idx = msg - 0x79;
        bit = (idx & 2) ? 2 : 1;
        arg0->unk6C_0 = (arg0->unk6C_0 & (3 - bit)) + (idx & 1) * bit;
        if (arg0->unk6C_0 == 3) {
            flag_setValueTrue(FLAG_43B_IOH_CLIFF_TOP_GATE_OPEN);
            _capod_entrypoint_13(arg0->unk0, NULL, 8, 0x10);
        }
        return TRUE;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

void func_80800144_chminegrilldoor(Actor* arg0)
{
    if (arg0->unk6C_0 == 3) {
        _chdoor_update(arg0);
    }
}

ActorData* chminegrilldoor_entrypoint_0(void) {
    return &D_80800190_chminegrilldoor;
}

