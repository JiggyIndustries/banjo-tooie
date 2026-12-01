#include "ch/witchy/tents.h"

void func_80800000_chwitchytents(Actor* arg0);

ActorData D_80800050_chwitchytents = {MARKER_158_GENERIC, PROP_4C4_WW_TENT_1, ASSET_85D_MODEL_WW_TENT, 1, NULL, func_80102EC0, func_80102EC0, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, func_80800000_chwitchytents, actor_new,
    {{-32768, 11266}}, NULL, NULL};
ActorData D_80800098_chwitchytents = {MARKER_158_GENERIC, PROP_4C5_WW_TENT_2, ASSET_85D_MODEL_WW_TENT, 1, NULL, func_80102EC0, func_80102EC0, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, func_80800000_chwitchytents, actor_new,
    {{-32768, 11266}}, NULL, NULL};

void func_80800000_chwitchytents(Actor* arg0)
{
    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL)
    {
        func_8010A624(arg0);
    }
}

ActorData* chwitchytents_entrypoint_0(void)
{
    return &D_80800050_chwitchytents;
}
ActorData* chwitchytents_entrypoint_1(void)
{
    return &D_80800098_chwitchytents;
}
