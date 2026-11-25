#include "ch/lava/traindoor.h"

// TU-NOTE: the overlay .data is defined here in C (from the ROM); its tables point to functions of
// this file, and IDO's assembler schedules them differently otherwise. D_808000F0_chlavatraindoor is int[].
extern void _chdoor_entrypoint_0();
extern void _chdoor_entrypoint_1();

void func_80800000_chlavatraindoor(Actor* arg0);

ActorData D_808000F0_chlavatraindoor = {172, 641, 0x8F6, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chlavatraindoor,
    func_80107C2C, {{-32760, 9234}}, _chdoor_entrypoint_1, NULL};

void func_80800000_chlavatraindoor(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 1007.5f, 0x20, FLAG_1D0_STATION_UNLOCKED_HFPL)) {
        _chdoormake_entrypoint_12(arg0, 0, 0x4D);
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_6(arg0, (arg0->unk74_7 == 0x32) ? 0.8f : 3.5f);
        if (arg0->unk74_7 == 0x32) {
            _chdoormake_entrypoint_9(arg0, 0, 8, 0x910);
        }
    }
}

ActorData* chlavatraindoor_entrypoint_0()
{
    return &D_808000F0_chlavatraindoor;
}
