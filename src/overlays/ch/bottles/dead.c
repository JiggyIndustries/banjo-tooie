#include "ch/bottles/dead.h"

void func_80800034_chbottlesdead(Actor* arg0);
void func_80800054_chbottlesdead(Actor* arg0, void* arg1);
void func_80800000_chbottlesdead(Actor* arg0);

u32 D_808000B0_chbottlesdead[4] = {0x0, 0x0, 0x40000000, 0x4600084};
ActorData D_808000C0_chbottlesdead = {344, 1212, 0x8C3, 1, D_808000B0_chbottlesdead, func_80800034_chbottlesdead, func_80105834,
    func_80800054_chbottlesdead, 0x12C, 0, 9.333333f, 0x3B, 0, {{0, 0}}, NULL, NULL,
    0, 0, func_80800000_chbottlesdead, func_80107C2C, {{-32768, 13318}}, NULL, 0,
    0};

void func_80800000_chbottlesdead(Actor* arg0) 
{
    func_80102FDC(arg0, arg0->scale * 0.15f);
}
void func_80800034_chbottlesdead(Actor* arg0)
{
    func_8010C964(arg0);
}

void func_80800054_chbottlesdead(Actor* arg0, void* arg1) 
{
    func_800DF744(3, 0);
    func_80101870(arg0, arg1);
}

ActorData* chbottlesdead_entrypoint_0()
{
    return &D_808000C0_chbottlesdead;
}
