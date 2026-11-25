#include "ch/zubba.h"
#include "core2/1EE06E0.h"

extern void _sucoasterfly_entrypoint_0(), _sucoasterfly_entrypoint_2(),
    _sucoasterfly_entrypoint_4(), _sucoasterfly_entrypoint_6(), func_80105834(),
    func_8080000C_chzubba();

void func_80800040_chzubba(Actor *param_0);
void func_8080000C_chzubba(Actor* arg0);

// TU-NOTE: the overlay .data is defined here in C; tables holding function pointers must be in
// the same unit, or IDO's assembler schedules those functions differently. D_80800178_chzubba is int[].
ActorAnimation D_808000F0_chzubba[17] = {
    {0.0f, 0, 0},
    {0.65f, 971, 1},
    {0.65f, 971, 1},
    {0.65f, 971, 1},
    {0.65f, 971, 1},
    {0.0f, 0, 0},
    {0.65f, 972, 1},
    {0.65f, 972, 1},
    {0.65f, 971, 1},
    {0.65f, 971, 1},
    {0.5f, 357, 2},
    {0.2f, 973, 1},
    {1.0f, 974, 2},
    {1.0f, 974, 132},
    {0.65f, 971, 1},
    {0.65f, 971, 1},
    {0.65f, 971, 1},
};
ActorData D_80800178_chzubba = {682, 531, 0x85F, 1, D_808000F0_chzubba, func_80800040_chzubba, func_80105834, _sucoasterfly_entrypoint_6,
    0x9C4, 0, 1.0f, 0, 0, {{807, 809}}, _sucoasterfly_entrypoint_2, _sucoasterfly_entrypoint_0,
    0, 0, func_8080000C_chzubba, func_80107C2C, {{-32718, 16413}}, _sucoasterfly_entrypoint_4,
    D_80124564};
s16 D_808001C0_chzubba[2] = {19, 1179};
s32 D_808001C4_chzubba[7] = {0x161770, 0xE00E6, 0x1190180, 0, 0, 0, 0};

ActorData* chzubba_entrypoint_0()
{
    return &D_80800178_chzubba;
}

void func_8080000C_chzubba(Actor* arg0) {
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_8010A3E8(arg0, 0.65f);
}

void func_80800040_chzubba(Actor *param_0)
{
    u32 unk_0;

    _sucoasterfly_entrypoint_3(param_0);

switch (param_0->unk70_10) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        unk_0 = 1;
        break;
    default:
        unk_0 = 0;
}

_subaddieaudioloop_entrypoint_5(param_0, param_0->position, unk_0, -1, ((u8 *)D_808001C0_chzubba));
}
