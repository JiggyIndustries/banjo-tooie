#include "ch/fantasy/bounce.h"

// TU-NOTE: the overlay .data is defined in C here (values taken from the ROM); IDO schedules some
// functions differently unless these tables share the unit. The extern declarations at the top
// were adjusted to the object types (same addresses).
extern void func_80102EC0();
extern void func_80101870();
extern void func_80107C2C();

void func_80800000_chfantasybounce(Actor* arg0);

ActorData D_80800060_chfantasybounce = {344, 1222, 0x62C, 1, NULL, func_80102EC0, func_80102EC0, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, func_80800000_chfantasybounce, func_80107C2C,
    {{-32768, 11266}}, NULL, 0, 0};
ActorData D_808000A8_chfantasybounce = {344, 1223, 0x62D, 1, NULL, func_80102EC0, func_80102EC0, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 7180}}, NULL, NULL, 0, 0, NULL, func_80107C2C, {{-32768, 11266}},
    NULL, 0, 0};

void func_80800000_chfantasybounce(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, -11042.553f, 8498.5f, -9508.553f);
}

ActorData* chfantasybounce_entrypoint_0()
{
    return &D_80800060_chfantasybounce;
}
ActorData* chfantasybounce_entrypoint_1()
{
    return &D_808000A8_chfantasybounce;
}
