#include "ch/lava/fall.h"

void func_8080000C_chlavafall(Actor* arg0);
s32 func_80800020_chlavafall(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000B0_chlavafall = {777, 1282, 0x946, 1, NULL, func_80102EC0, func_80102EC0, func_80101870, 0, 0x1B58,
    0.0f, 0, 0, {{2, 5120}}, NULL, func_80108ED0, 0, 0, func_8080000C_chlavafall,
    func_80107C2C, {{-32768, 3072}}, func_80800020_chlavafall, NULL};

ActorData* chlavafall_entrypoint_0(void)
{
    return &D_808000B0_chlavafall;
}

void func_8080000C_chlavafall(Actor* arg0)
{
    arg0->unk7A_14 = 2;
}

s32 func_80800020_chlavafall(Actor* arg0, s32 msg, s32 arg2)
{
    Unk80132ED0* other;

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            other = *(Unk80132ED0**)&arg2;
            if (other->unk24_22 == 0 && !func_800F6AA4(other->unk18_5)) {
                func_800F79DC(other->unk18_5, 4, arg0->unk0);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
