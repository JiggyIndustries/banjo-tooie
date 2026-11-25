#include "ch/sounder.h"

void func_80800000_chsounder(Actor* arg0);
void func_80800078_chsounder(s32 arg0);
void func_80800080_chsounder(s32 arg0);

s16 D_808000A0_chsounder[2] = {19, 1580};
s32 D_808000A4_chsounder[2] = {0x164650, 0};
s16 D_808000AC_chsounder[2] = {19, 1580};
s32 D_808000B0_chsounder[3] = {0x162328, 0x10096, 0x5DC0000};
ActorData D_808000BC_chsounder = {344, 373, 0, 1, NULL, func_80800000_chsounder, func_80105834, func_8010A730, 0xBB8,
    0, 0.0f, 0, 0, {{8, 4}}, func_80800078_chsounder, NULL, 0, 0, func_80800080_chsounder,
    func_80107C2C, {{-32768, 514}}, NULL, NULL};

void func_80800000_chsounder(Actor* arg0)
{
    switch (arg0->unk74_7) {
        case 0x32:
            _subaddieaudioloop_entrypoint_5(arg0, arg0->position, 1, -1, D_808000A0_chsounder);
            break;
        case 0x33:
            _subaddieaudioloop_entrypoint_5(arg0, arg0->position, 1, -1, D_808000AC_chsounder);
            break;
    }
}

void func_80800078_chsounder(s32 arg0) 
{
}
void func_80800080_chsounder(s32 arg0) 
{
}
ActorData* chsounder_entrypoint_0()
{
    return &D_808000BC_chsounder;
}
