#include "ch/hagstraindoor.h"

void func_80800000_chhagstraindoor(Actor* arg0);
s32 func_808000D4_chhagstraindoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800150_chhagstraindoor = {MARKER_371_HAGS_TRAIN_DOOR, PROP_38C_HAGS_TRAIN_DOOR, 0xFFFF, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chhagstraindoor,
    actor_new, {{-32768, 11266}}, func_808000D4_chhagstraindoor, NULL};

void func_80800000_chhagstraindoor(Actor* arg0)
{
    f32 angle;

    angle = 0.0f;
    ml_vec3f_clear(arg0->position);
    func_80103014(arg0);
    if (arg0->unk74_7 == 0x32) {
        angle = 180.0f;
    }
    if (_chdoormake_entrypoint_3(arg0, angle, 0.0f, 600.0f, 0x21, FLAG_403_IOH_TRAIN_STATION_UNLOCKED)) {
        _chdoormake_entrypoint_6(arg0, 4.4f);
        _chdoormake_entrypoint_5(arg0, 3.0f);
        if (arg0->unk74_7 == 0x32) {
            _chdoormake_entrypoint_8(arg0, 0xD);
            _chdoormake_entrypoint_9(arg0, 0, 1, 0x10);
        }
    }
}

s32 func_808000D4_chhagstraindoor(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        func_80103140(arg0, (u16)((arg0->unk74_7 == 0x32) ? ASSET_94F_MODEL_IOH_TRAIN_STATION_DOOR_1 : ASSET_950_MODEL_IOH_TRAIN_STATION_DOOR_2), 0);
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

ActorData* chhagstraindoor_entrypoint_0(void)
{
    return &D_80800150_chhagstraindoor;
}
