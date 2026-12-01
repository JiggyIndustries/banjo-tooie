#include "ch/fantasy/trashcanbits.h"
#include "ch/switch.h"

void func_808000EC_chfantasytrashcanbits(Actor* arg0);
void func_80800000_chfantasytrashcanbits(Actor* arg0);
void func_808001A8_chfantasytrashcanbits(Actor* arg0);
s32 func_808001D8_chfantasytrashcanbits(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800240_chfantasytrashcanbits = {MARKER_0AC_DOOR, PROP_40C_CCL_TRASH_CAN_DOOR_OUTSIDE, ASSET_8CC_MODEL_CCL_TRASH_CAN_DOOR, 1, NULL, func_808000EC_chfantasytrashcanbits, func_80105834, actor_draw,
    0x9C4, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800000_chfantasytrashcanbits,
    actor_new, {{-32768, 9218}}, _chdoor_eventHandler, NULL};
ActorData D_80800288_chfantasytrashcanbits = {MARKER_343_SWITCH, PROP_40B_TRASH_CAN_KAZOOIE_SWITCH, ASSET_7B9_MODEL_KAZOOIE_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_808001A8_chfantasytrashcanbits,
    actor_new, {{-32768, 11266}}, func_808001D8_chfantasytrashcanbits, NULL};

void func_80800000_chfantasytrashcanbits(Actor* arg0)
{
    if (map_getCurrentExit() == 0x11) {
        func_80101FDC(arg0, 4);
    } else {
        func_80101FDC(arg0, 1);
    }
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, arg0->scale * 325.0f, 0x80A, 0);
    _chdoormake_entrypoint_8(arg0, 2);
    _chdoormake_entrypoint_5(arg0, 2.0f);
    _chdoormake_entrypoint_9(arg0, 0, 7, 0x10);
    if (!character_includedInTransformMask(character_getActiveIndex(), ALLOW_KAZOOIE) && arg0->unk70_10 == 4) {
        event_sendToActor(arg0, EVENT_08_DEACTIVATE, 0);
    }
}

void func_808000EC_chfantasytrashcanbits(Actor* arg0)
{
    f32 playerPos[3];

    switch (arg0->unk70_10) {
        case 4:
            character_getCoords(character_getActiveIndex(), playerPos);
            _subaddieDll_entrypoint_4(arg0, 1);
            if (ml_vec3f_horizontal_distance_squared_zero_likely(arg0->position, playerPos) > 4000000.0f) {
                event_sendToActor(arg0, EVENT_08_DEACTIVATE, 0);
            }
            break;

        case 1:
            _subaddieDll_entrypoint_4(arg0, 0);
            break;
    }
    _chdoor_update(arg0);
}

ActorData* chfantasytrashcanbits_entrypoint_0(void)
{
    return &D_80800240_chfantasytrashcanbits;
}
void func_808001A8_chfantasytrashcanbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG3_9FF_CCL_TRASH_CAN_KAZOOIE_SWITCH_PRESSED);
    _chswitch_entrypoint_8(arg0, 0x400);
}

s32 func_808001D8_chfantasytrashcanbits(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_40C_CCL_TRASH_CAN_DOOR_OUTSIDE, msg, arg2);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

ActorData* chfantasytrashcanbits_entrypoint_1(void)
{
    return &D_80800288_chfantasytrashcanbits;
}
