#include "ch/stadiumdoors.h"

void func_808000FC_chstadiumdoors(Actor* arg0);
void func_80800000_chstadiumdoors(Actor* arg0);

s16 D_80800270_chstadiumdoors[8] = {19, SFX_4AD_MOVE_LOOP, 22, 25000, 1, 250, 2700, 0};
ActorData D_80800280_chstadiumdoors = {MARKER_255_STADIUM_DOORS, PROP_172_STADIUM_DOORS, ASSET_65D_MODEL_MT_MAYAN_KICKBALL_STADIUM_DOOR, 1, NULL, func_808000FC_chstadiumdoors, func_80105834, actor_draw,
    0x1388, 0, 0.0f, 0, 0, {{8, 2052}}, NULL, NULL, 0, 0, func_80800000_chstadiumdoors,
    actor_new, {{-32760, 2}}, NULL, NULL};

void func_80800000_chstadiumdoors(Actor* arg0)
{
    switch (arg0->unk74_7) {
        case 0x33:
            if (flag_getValue(FLAG_576_MT_MAYAN_KICKBALL_QUARTERFINAL_DOOR_OPEN)) {
                arg0->unk70_10 = 3;
                arg0->rotation[1] = -85.0f;
                _gcfrontend_entrypoint_9(0x60);
            }
            break;

        case 0x34:
            if (flag_getValue(FLAG_05E_MT_MAYAN_KICKBALL_QUARTERFINAL_WON)) {
                arg0->unk70_10 = 3;
                arg0->rotation[1] = -85.0f;
                _gcfrontend_entrypoint_9(0x61);
            }
            break;

        case 0x35:
            if (flag_getValue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON)) {
                arg0->unk70_10 = 3;
                arg0->rotation[1] = -85.0f;
                _gcfrontend_entrypoint_9(0x62);
            }
            break;
    }
}

void func_808000FC_chstadiumdoors(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            switch (arg0->unk74_7) {
                case 0x33:
                    if (flag_getValue(FLAG_576_MT_MAYAN_KICKBALL_QUARTERFINAL_DOOR_OPEN)) {
                        arg0->unk70_10 = 2;
                        arg0->unk54 = -85.0f;
                    }
                    break;

                case 0x34:
                    if (flag_getValue(FLAG_05E_MT_MAYAN_KICKBALL_QUARTERFINAL_WON)) {
                        arg0->unk70_10 = 2;
                        arg0->unk54 = -85.0f;
                    }
                    break;

                case 0x35:
                    if (flag_getValue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON)) {
                        arg0->unk70_10 = 2;
                        arg0->unk54 = -85.0f;
                    }
                    break;
            }
            break;

        case 2:
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800270_chstadiumdoors);
            if (!func_80102CF4(arg0, 1.0f)) {
                func_80102B2C(arg0, 1.0f);
            } else {
                sfx_playFadeShorthand(0x66519000 + SFX_4CC_MOVE_STOP, arg0->position, 0x138809C4);
                arg0->unk70_10 = 3;
            }
            break;
    }
}

ActorData* chstadiumdoors_entrypoint_0(void)
{
    return &D_80800280_chstadiumdoors;
}
