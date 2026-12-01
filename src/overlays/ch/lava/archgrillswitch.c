#include "common.h"
#include "ch/switch.h"

extern void _chswitch_entrypoint_11(Actor *);
extern void func_80105834(Actor *);
extern void actor_draw(Actor *, GraphicsBuffers *);
extern CallbackTable *_chswitch_entrypoint_2(void);
extern Actor *actor_new(s32 *, s32, ActorData *, ActorData *(*)(void), Prop *);

void func_80800014_chlavaarchgrillswitch(Actor *arg0);
s32 func_80800000_chlavaarchgrillswitch(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_80800030_chlavaarchgrillswitch = {MARKER_343_SWITCH, PROP_287_HFP_ARCH_GRILL_SWITCH, ASSET_8D9_MODEL_HFP_ARCH_GRILL_SWITCH, 1, D_8011A2C0, _chswitch_entrypoint_11, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2184}}, NULL, _chswitch_entrypoint_2, 0,
    0, func_80800014_chlavaarchgrillswitch, actor_new, {{-32768, 8192}}, func_80800000_chlavaarchgrillswitch,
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
