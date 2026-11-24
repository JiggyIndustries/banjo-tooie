#include "ch/fire/imp.h"

extern void _sucoasterfly_entrypoint_6();
extern void _sucoasterfly_entrypoint_2();
extern void _sucoasterfly_entrypoint_0();
extern void _sucoasterfly_entrypoint_4();

void func_8080005C_chfireimp(Actor* arg0);
void func_8080000C_chfireimp(Actor* arg0);

u32 D_80800170_chfireimp[34] = {0x0,        0x0,       0x40000000, 0x15A0001, 0x40800000, 0x1890001,
                                0x40800000, 0x1890001, 0x40800000, 0x1890001, 0x0,        0x0,
                                0x40C00000, 0x1000001, 0x40C00000, 0x1000001, 0x40000000, 0x15A0001,
                                0x40000000, 0x15A0001, 0x3F000000, 0x1650002, 0x3E4CCCCD, 0x3CD0001,
                                0x40000000, 0xF70002,  0x40000000, 0xF70084,  0x0,        0x0,
                                0x40800000, 0x1890001, 0x40800000, 0x1890001};
ActorData D_808001F8_chfireimp = {685, 1122, 0x6B8, 1, D_80800170_chfireimp, func_8080005C_chfireimp, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 1.0f, 0, 0, {{807, 4905}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_8080000C_chfireimp, func_80107C2C, {{-32718,
    16477}}, _sucoasterfly_entrypoint_4, -32750, 17764};
s32 D_80800240_chfireimp = 0x13063C;
s32 D_80800244_chfireimp[7] = {0xD00F3, 0x10C0001, 0x1900708, 0, 0, 0, 0};

ActorData* chfireimp_entrypoint_0()
{
    return &D_808001F8_chfireimp;
}

void func_8080000C_chfireimp(Actor* arg0) {
    if (_sucoasterfly_entrypoint_1(arg0, 4)) {
        *_sucoasterfly_entrypoint_5(arg0) = 3.4f;
    }
    func_8010A3E8(arg0, 0.65f);
}

void func_8080005C_chfireimp(Actor* arg0) {
    f32* timer;
    s32 active;
    f32 playerPos[3];

    timer = _sucoasterfly_entrypoint_5(arg0);
    active = TRUE;
    _sucoasterfly_entrypoint_3(arg0);
    switch (arg0->unk70_10) {
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            active = FALSE;
            break;
    }
    if (active && timer_reachedZero_dupe(timer)) {
        func_8010D640(playerPos);
        if (position_isWithinRangeOf(arg0->position, 1800.0f, playerPos)) {
            *timer = rand_fBounded(2.4f, 3.4f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800240_chfireimp);
        }
    }
}
