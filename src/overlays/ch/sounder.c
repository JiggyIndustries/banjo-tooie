#include "ch/sounder.h"

void func_80800000_chsounder(Actor* arg0);
void func_80800078_chsounder(Actor *arg0);
void func_80800080_chsounder(Actor *arg0);

s16 D_808000A0_chsounder[6] = {19, SFX_62C_UNKNOWN, 22, 18000, 0, 0};
s16 D_808000AC_chsounder[8] = {19, SFX_62C_UNKNOWN, 22, 9000, 1, 150, 1500, 0};
ActorData D_808000BC_chsounder = {MARKER_158_GENERIC, PROP_175_SOUNDER, 0, 1, NULL, func_80800000_chsounder, func_80105834, func_8010A730, 0xBB8,
    0, 0.0f, 0, 0, {{8, 4}}, func_80800078_chsounder, NULL, 0, 0, func_80800080_chsounder,
    actor_new, {{-32768, 514}}, NULL, NULL};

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

void func_80800078_chsounder(Actor *arg0) 
{
}
void func_80800080_chsounder(Actor *arg0) 
{
}
ActorData* chsounder_entrypoint_0(void)
{
    return &D_808000BC_chsounder;
}
