#include "ch/fantasy/bounce.h"

extern void func_80102EC0(Actor *);
extern void actor_draw(Actor *, GraphicsBuffers *);
extern Actor *actor_new(s32 *, s32, ActorData *, ActorData *(*)(void), Prop *);

void func_80800000_chfantasybounce(Actor* arg0);

ActorData D_80800060_chfantasybounce = {MARKER_158_GENERIC, PROP_4C6_CCL_BOUNCE_1, ASSET_62C_MODEL_CCL_BOUNCE_1, 1, NULL, func_80102EC0, func_80102EC0, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, func_80800000_chfantasybounce, actor_new,
    {{-32768, 11266}}, NULL, NULL};
ActorData D_808000A8_chfantasybounce = {MARKER_158_GENERIC, PROP_4C7_CCL_BOUNCE_2, ASSET_62D_MODEL_CCL_BOUNCE_2, 1, NULL, func_80102EC0, func_80102EC0, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 11266}},
    NULL, NULL};

void func_80800000_chfantasybounce(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, -11042.553f, 8498.5f, -9508.553f);
}

ActorData* chfantasybounce_entrypoint_0(void)
{
    return &D_80800060_chfantasybounce;
}
ActorData* chfantasybounce_entrypoint_1(void)
{
    return &D_808000A8_chfantasybounce;
}
