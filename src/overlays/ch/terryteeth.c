#include "ch/terryteeth.h"

void func_80800000_chterryteeth(Actor* arg0);
s32 func_8080006C_chterryteeth(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800150_chterryteeth[32] = {
    1552, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 1562, 0
};
s16 D_80800190_chterryteeth[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 6500, 6500, 0};
ActorData D_808001A4_chterryteeth = {MARKER_0AC_DOOR, PROP_396_TERRY_TEETH, ASSET_970_MODEL_IOH_TDL_TEETH_ENTRANCE, 1, NULL, NULL, func_80105834, actor_draw, 0, 0, 0.0f, FLAG_396_TDL_OPEN,
    0, {{2, 3072}}, NULL, NULL, 0, 0, func_80800000_chterryteeth, actor_new,
    {{-32768, 9218}}, func_8080006C_chterryteeth, NULL};

void func_80800000_chterryteeth(Actor* arg0)
{
    if (_sujiggy_entrypoint_20(4U) != 0)
    {
        flag_setValueTrue(FLAG_396_TDL_OPEN);
        actor_mark_delete(arg0);
        return;
    }
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(0x7EU) == 0))
    {
        actor_mark_delete(arg0);
    }
}

s32 func_8080006C_chterryteeth(Actor* arg0, s32 arg1, s32 arg2) 
{
    Actor* temp_v0;

    switch (arg1)
    {

    case EVENT_07_ACTIVATE:
        _chexploder_entrypoint_3(arg0, arg0->position, 8U);
        break;
    case EVENT_90_EXPLODER_CREATED:
        temp_v0 = actorList_getFromMarker(event_getPointer());
        _chexploder_entrypoint_13(temp_v0, 6U);
        _chexploder_entrypoint_15(temp_v0, 2U, 1.0f);
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800150_chterryteeth);
        sfx_playCommandList(arg0->position, D_80800190_chterryteeth);
        flag_setValueTrue(FLAG_396_TDL_OPEN);
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* chterryteeth_entrypoint_0(void)
{
    return &D_808001A4_chterryteeth;
}
