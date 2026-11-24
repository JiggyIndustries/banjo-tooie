#include "ch/digger/bossdeflect.h"

extern void func_80102EC0();
extern void func_8010A730();
extern void func_80107C2C();

void func_80800020_chdiggerbossdeflect(s32 arg0);
void func_8080000C_chdiggerbossdeflect(Actor* arg0);
s32 func_80800028_chdiggerbossdeflect(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800040_chdiggerbossdeflect = {344, 1279, 0, 1, NULL, func_80800020_chdiggerbossdeflect, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chdiggerbossdeflect,
    func_80107C2C, {{-32768, 6150}}, func_80800028_chdiggerbossdeflect, 0, 0};

ActorData* chdiggerbossdeflect_entrypoint_0()
{
    return &D_80800040_chdiggerbossdeflect;
}

void func_8080000C_chdiggerbossdeflect(Actor* arg0)
{
    arg0->unk68_16 = arg0->unk68_0 = arg0->unk62 = 500;
}

void func_80800020_chdiggerbossdeflect(s32 arg0) 
{
}

s32 func_80800028_chdiggerbossdeflect(Actor* arg0, s32 msg, s32 arg2)
{
    return FALSE;
}
