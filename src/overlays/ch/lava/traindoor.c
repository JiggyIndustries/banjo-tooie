#include "ch/lava/traindoor.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800000_chlavatraindoor(Actor* arg0);

ActorData D_808000F0_chlavatraindoor = {MARKER_0AC_DOOR, PROP_281_HFP_LAVA_TRAIN_DOOR, ASSET_8F6_MODEL_HFP_LAVA_TRAIN_STATION_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chlavatraindoor,
    actor_new, {{-32760, 9234}}, _chdoor_eventHandler, NULL};

void func_80800000_chlavatraindoor(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 1007.5f, 0x20, FLAG_1D0_HFP_LAVA_TRAIN_STATION_UNLOCKED)) {
        _chdoormake_entrypoint_12(arg0, 0, 0x4D);
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_6(arg0, (arg0->unk74_7 == 0x32) ? 0.8f : 3.5f);
        if (arg0->unk74_7 == 0x32) {
            _chdoormake_entrypoint_9(arg0, 0, 8, 0x910);
        }
    }
}

ActorData* chlavatraindoor_entrypoint_0(void)
{
    return &D_808000F0_chlavatraindoor;
}
