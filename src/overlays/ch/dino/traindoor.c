#include "ch/dino/traindoor.h"

void func_80800000_chdinotraindoor(Actor* arg0);
s32 chdinotraindoor_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001D0_chdinotraindoor = {MARKER_0AC_DOOR, PROP_49B_TDL_TRAIN_DOOR, 0xFFFF, 1, NULL, _chdoor_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chdinotraindoor,
    actor_new, {{-32760, 11266}}, chdinotraindoor_eventHandler, NULL};

void func_80800000_chdinotraindoor(Actor* arg0)
{
    f32 angle;

    angle = arg0->rotation[1];
    if (arg0->unk74_7 == 0x32) {
        angle += 180.0f;
    }
    ml_vec3f_clear(arg0->position);
    func_80103014(arg0);
    if (_chdoormake_entrypoint_3(arg0, angle, 0.0f, arg0->scale * 600.0f, 0x20, FLAG_164_TDL_TRAIN_STATION_UNLOCKED)) {
        _chdoormake_entrypoint_5(arg0, 3.5f);
        _chdoormake_entrypoint_6(arg0, 4.0f);
        _chdoormake_entrypoint_12(arg0, 0, 0x3C);
        if (arg0->unk74_7 == 0x32) {
            _chdoormake_entrypoint_8(arg0, 5);
            _chdoormake_entrypoint_9(arg0, 0, 0xA, 0x910);
        }
    }
    if (flag_getValue(FLAG_164_TDL_TRAIN_STATION_UNLOCKED) && !_glcutDll_entrypoint_19(0x3C)) {
        actor_mark_delete(arg0);
    }
}

// func_80800120_chdinotraindoor
s32 chdinotraindoor_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_80103140(arg0, (u16)((arg0->unk74_7 == 0x32) ? ASSET_949_MODEL_TDL_TRAIN_STATION_DOOR_1 : ASSET_94A_MODEL_TDL_TRAIN_STATION_DOOR_2), 0);
            break;

        case EVENT_9D_DOOR_OPENED:
            actor_mark_delete(arg0);
            break;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

ActorData* chdinotraindoor_entrypoint_0(void)
{
    return &D_808001D0_chdinotraindoor;
}
