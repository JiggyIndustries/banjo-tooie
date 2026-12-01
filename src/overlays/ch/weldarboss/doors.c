#include "ch/weldarboss/doors.h"

void func_80800140_chweldarbossdoors(Actor* arg0, GraphicsBuffers *arg1);
void func_80800018_chweldarbossdoors(Actor* arg0);
s32 func_808000E0_chweldarbossdoors(Actor* arg0, s32 msg, s32 arg2);
void func_80800194_chweldarbossdoors(Actor* arg0);

ActorData D_80800270_chweldarbossdoors = {MARKER_0AC_DOOR, PROP_341_GI_WELDAR_BOSS_DOOR, 0xFFFF, 1, NULL, _chdoor_update, func_80105834, func_80800140_chweldarbossdoors,
    0, 0, 0.0f, 0, 0, {{0, 1024}}, NULL, NULL, 0, 0, func_80800018_chweldarbossdoors,
    actor_new, {{-32760, 9234}}, func_808000E0_chweldarbossdoors, NULL};
ActorData D_808002B8_chweldarbossdoors = {MARKER_0AC_DOOR, PROP_431_GI_WELDAR_BASEMENT_DOOR, ASSET_880_MODEL_GI_BASEMENT_DOOR, 4, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_80800194_chweldarbossdoors,
    actor_new, {{-32760, 9234}}, _chdoor_eventHandler, NULL};

ActorData* chweldarbossdoors_entrypoint_0(void)
{
    return &D_80800270_chweldarbossdoors;
}
ActorData* chweldarbossdoors_entrypoint_1(void)
{
    return &D_808002B8_chweldarbossdoors;
}

void func_80800018_chweldarbossdoors(Actor* arg0)
{
    f32 angle;
    s32 isAlt;

    angle = arg0->rotation[1];
    isAlt = FALSE;
    if (arg0->unk74_7 == 0x32) {
        isAlt = TRUE;
        angle += 180.0f;
    }
    _subaddiefade_entrypoint_14(arg0);
    if (_chdoormake_entrypoint_3(arg0, angle + 90.0f, 0.0f, 750.0f, 0x102, -1)) {
        _chdoormake_entrypoint_5(arg0, 8.5f);
        _chdoormake_entrypoint_6(arg0, 1.0f);
        if (isAlt) {
            _chdoormake_entrypoint_8(arg0, 8);
        }
    }
}

s32 func_808000E0_chweldarbossdoors(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        func_80103140(arg0, (u16)(arg0->unk74_7 + 0x837), 0);
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

void func_80800140_chweldarbossdoors(Actor* arg0, GraphicsBuffers *arg1)
{
    modelRender_setAppendageVisibility(1, (arg0->unk70_10 == 1) ? 0 : 1);
    actor_draw(arg0, arg1);
}

void func_80800194_chweldarbossdoors(Actor* arg0)
{
    s32 open;

    open = flag_getValue(FLAG_174_HAS_ENTERED_WELDAR_FIGHT) && !flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED) && character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK);
    if (open || _glcutDll_entrypoint_20()) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 350.0f, 2, -1)) {
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.15f);
        _chdoormake_entrypoint_8(arg0, 4);
    }
}
