#include "ch/lava/fall.h"

void func_8080000C_chlavafall(Actor* arg0);
s32 chlavafall_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000B0_chlavafall = {MARKER_309_LAVA_FALL, PROP_502_LAVA_FALL, ASSET_946_MODEL_HFP_LAVA_WATERFALL, 1, NULL, func_80102EC0, func_80102EC0, actor_draw, 0, 0x1B58,
    0.0f, 0, 0, {{2, 5120}}, NULL, func_80108ED0, 0, 0, func_8080000C_chlavafall,
    actor_new, {{-32768, 3072}}, chlavafall_eventHandler, NULL};

ActorData* chlavafall_entrypoint_0(void)
{
    return &D_808000B0_chlavafall;
}

void func_8080000C_chlavafall(Actor* arg0)
{
    arg0->unk7A_14 = 2;
}

// func_80800020_chlavafall
s32 chlavafall_eventHandler(Actor* arg0, s32 msg, s32 arg2)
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
