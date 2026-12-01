#include "ch/mayaentrydoor.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800000_chmayaentrydoor(Actor* arg0);

ActorData D_808000E0_chmayaentrydoor = {MARKER_0AC_DOOR, PROP_391_MT_ENTRY_DOOR, ASSET_967_MODEL_IOH_MT_DOOR_ENTRANCE, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, FLAG_392_MT_OPEN, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chmayaentrydoor,
    actor_new, {{-32768, 9218}}, _chdoor_eventHandler, NULL};

void func_80800000_chmayaentrydoor(Actor* arg0)
{
    s32 sp2C;
    if ((_glcutDll_entrypoint_19(0x67) == 0) && (_sujiggy_entrypoint_20(0) != 0))
    {
        flag_setValueTrue(FLAG_392_MT_OPEN);
    }
    
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(0x7A) == 0))
    {
        sp2C = -1;
        func_80101FDC(arg0, 4U);
    }
    else
    {
        sp2C = 0x392;
    }
    _chdoormake_entrypoint_3(arg0, 0, 90.0f, arg0->scale * 220.0f, 1, sp2C);
    _chdoormake_entrypoint_8(arg0, 0xD);
    _chdoormake_entrypoint_5(arg0, 0);
}

ActorData* chmayaentrydoor_entrypoint_0(void) {
    return &D_808000E0_chmayaentrydoor;
}
