#include "ch/witchy/tents.h"

void func_80800000_chwitchytents(Actor* arg0);

ActorData D_80800050_chwitchytents = {344, 1220, 0x85D, 1, NULL, func_80102EC0, func_80102EC0, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, func_80800000_chwitchytents, func_80107C2C,
    {{-32768, 11266}}, NULL, NULL};
ActorData D_80800098_chwitchytents = {344, 1221, 0x85D, 1, NULL, func_80102EC0, func_80102EC0, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, func_80800000_chwitchytents, func_80107C2C,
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
