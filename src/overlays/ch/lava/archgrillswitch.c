#include "common.h"
#include "ch/switch.h"

extern void _chswitch_entrypoint_11(Actor *);
extern void func_80105834(Actor *);
extern void func_80101870(Actor *, GraphicsBuffers *);
extern CallbackTable *_chswitch_entrypoint_2(void);
extern Actor *func_80107C2C(s32 *, s32, ActorData *, ActorData *(*)(void), Prop *);

void func_80800014_chlavaarchgrillswitch(Actor *arg0);
s32 func_80800000_chlavaarchgrillswitch(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_80800030_chlavaarchgrillswitch = {835, 647, 0x8D9, 1, D_8011A2C0, _chswitch_entrypoint_11, func_80105834,
    func_80101870, 0, 0, 0.0f, 0, 0, {{0, 2184}}, NULL, _chswitch_entrypoint_2, 0,
    0, func_80800014_chlavaarchgrillswitch, func_80107C2C, {{-32768, 8192}}, func_80800000_chlavaarchgrillswitch,
    NULL};

s32 func_80800000_chlavaarchgrillswitch(Actor *arg0, s32 arg1, s32 arg2) 
{
    return 0;
}
void func_80800014_chlavaarchgrillswitch(Actor *arg0) 
{
}
ActorData* chlavaarchgrillswitch_entrypoint_0(void)
{
    return &D_80800030_chlavaarchgrillswitch;
}
