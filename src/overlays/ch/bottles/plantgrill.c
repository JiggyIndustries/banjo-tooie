#include "ch/bottles/plantgrill.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_8080000C_chbottlesplantgrill(Actor* arg0);

ActorData D_808000F0_chbottlesplantgrill = {MARKER_0AC_DOOR, PROP_4EA_BOTTLES_PLANT_GRILL, ASSET_781_MODEL_JV_GRILL, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_8080000C_chbottlesplantgrill,
    actor_new, {{-32760, 9218}}, _chdoor_eventHandler, NULL};

ActorData* chbottlesplantgrill_entrypoint_0(void)
{
    return &D_808000F0_chbottlesplantgrill;
}

void func_8080000C_chbottlesplantgrill(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 250.0f, 0, -1)) {
        _chdoormake_entrypoint_6(arg0, 1.0f);
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_12(arg0, 0, 0x65);
        _chdoormake_entrypoint_9(arg0, 0, 3, 0x2900);
    }
    func_8010A800(arg0, 0);
    if (!_glcutDll_entrypoint_19(0x65) && (flag_getValue(FLAG_1A5_DIALOG_JV_KING_JINGALING) || flag_getValue(FLAG_03B_KING_JINGALING_REVIVED))) {
        actor_mark_delete(arg0);
    }
}
