#include "ch/fantasy/bounce.h"

extern void func_80102EC0(Actor *);
extern void func_80101870(Actor *, GraphicsBuffers *);
extern Actor *func_80107C2C(s32 *, s32, ActorData *, ActorData *(*)(void), Prop *);

void func_80800000_chfantasybounce(Actor* arg0);

ActorData D_80800060_chfantasybounce = {344, 1222, 0x62C, 1, NULL, func_80102EC0, func_80102EC0, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, func_80800000_chfantasybounce, func_80107C2C,
    {{-32768, 11266}}, NULL, NULL};
ActorData D_808000A8_chfantasybounce = {344, 1223, 0x62D, 1, NULL, func_80102EC0, func_80102EC0, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, NULL, func_80107C2C, {{-32768, 11266}},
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
