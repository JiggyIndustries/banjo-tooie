#include "ch/digger/bossdeflect.h"

extern void func_80102EC0(Actor *);
extern void func_8010A730(Actor *, GraphicsBuffers *);
extern Actor *actor_new(s32 *, s32, ActorData *, ActorData *(*)(void), Prop *);

void func_80800020_chdiggerbossdeflect(Actor *arg0);
void func_8080000C_chdiggerbossdeflect(Actor* arg0);
s32 func_80800028_chdiggerbossdeflect(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800040_chdiggerbossdeflect = {MARKER_158_GENERIC, PROP_4FF_HAG_1_BOSS_DEFLECT, 0, 1, NULL, func_80800020_chdiggerbossdeflect, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chdiggerbossdeflect,
    actor_new, {{-32768, 6150}}, func_80800028_chdiggerbossdeflect, NULL};

ActorData* chdiggerbossdeflect_entrypoint_0(void)
{
    return &D_80800040_chdiggerbossdeflect;
}

void func_8080000C_chdiggerbossdeflect(Actor* arg0)
{
    arg0->unk68_16 = arg0->unk68_0 = arg0->unk62 = 500;
}

void func_80800020_chdiggerbossdeflect(Actor *arg0) 
{
}

s32 func_80800028_chdiggerbossdeflect(Actor* arg0, s32 msg, s32 arg2)
{
    return FALSE;
}
