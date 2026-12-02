#include "ch/dodgemdoors.h"

void func_8080026C_chdodgemdoors(Actor* arg0);
void func_80800000_chdodgemdoors(Actor* arg0);
s32 func_808000A0_chdodgemdoors(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800360_chdodgemdoors[10] = {19, SFX_51C_UNKNOWN, 10, 256, 22, 28000, 1, 500, 5000, 0};
ActorData D_80800374_chdodgemdoors = {MARKER_0AC_DOOR, PROP_307_DODGEM_DOORS, ASSET_767_MODEL_WW_DODGEMS_1V1_DOOR, 1, NULL, func_8080026C_chdodgemdoors, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{8, 4100}}, NULL, NULL, 0, 0, func_80800000_chdodgemdoors,
    actor_new, {{-32760, 18}}, func_808000A0_chdodgemdoors, NULL};

void func_80800000_chdodgemdoors(Actor* arg0)
{
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    arg0->position[2] = -645.0f;
    func_80103140(arg0, (u16)(arg0->unk74_7 + 0x767), arg0->unk0->unk16);
    func_8010A63C(arg0);
    if (flag_getValue(arg0->unk74_7 + FLAG_0AB_WW_DODGEMS_1V1_DOOR_OPEN)) {
        func_80101FDC(arg0, 3);
        arg0->position[1] = 275.0f;
    }
}

s32 func_808000A0_chdodgemdoors(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            if (flag_getValue(FLAG_0A5_WW_DODGEMS_PAID) && flag_getValue(arg0->unk74_7 + FLAG_0A8_WW_DODGEMS_1V1_DOOR_UNLOCKED) && !flag_getValue(arg0->unk74_7 + FLAG_0AB_WW_DODGEMS_1V1_DOOR_OPEN)) {
                func_80101FDC(arg0, 2);
                _capod_entrypoint_13(arg0->unk0, NULL, arg0->unk74_7 * 2 + 3, 0x2010);
                flag_setValueTrue(arg0->unk74_7 + FLAG_0AB_WW_DODGEMS_1V1_DOOR_OPEN);
                switch (arg0->unk74_7) {
                    case 0:
                        _gcfrontend_entrypoint_9(0x64);
                        break;

                    case 1:
                        _gcfrontend_entrypoint_9(0x65);
                        break;

                    case 2:
                        _gcfrontend_entrypoint_9(0x66);
                        break;
                }
            }
            if (arg0->unk74_7 == 2 && flag_getValue(FLAG_0B0_WW_DODGEMS_3V1_WON) && !collectable_isSpawned(JIGGY_16_WW_DODGEMS, TYPE_1_JIGGY)) {
                func_800D10D4(JIGGY_16_WW_DODGEMS, TYPE_1_JIGGY, NULL, 1, NULL);
                _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x10);
            }
            break;

        case EVENT_0A_TRIGGER:
            if (arg0->unk74_7 == 0) {
                flag_setValueTrue(arg0->unk74_7 + FLAG_0AB_WW_DODGEMS_1V1_DOOR_OPEN);
                func_80101FDC(arg0, 2);
                _capod_entrypoint_13(arg0->unk0, NULL, arg0->unk74_7 * 2 + 3, 0x2010);
                _gcfrontend_entrypoint_9(0x64);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080026C_chdodgemdoors(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            if (!arg0->unk74_30) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800360_chdodgemdoors);
                arg0->unk74_30 = TRUE;
            }
            if (arg0->position[1] < 275.0f) {
                arg0->position[1] += 175.0f * time_getDelta();
            } else {
                func_80101FDC(arg0, 3);
                flag_setValueTrue(arg0->unk74_7 + FLAG_0AB_WW_DODGEMS_1V1_DOOR_OPEN);
            }
            break;

        case 3:
            break;
    }
}

ActorData* chdodgemdoors_entrypoint_0(void)
{
    return &D_80800374_chdodgemdoors;
}
