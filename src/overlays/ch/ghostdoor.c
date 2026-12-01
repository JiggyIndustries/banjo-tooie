#include "ch/ghostdoor.h"

extern ActorAnimation D_8011A248[];

void func_80800018_chghostdoor(Actor* arg0);
s32 func_808000F4_chghostdoor(Actor* arg0, s32 msg, s32 arg2);
void func_80800190_chghostdoor(Actor *arg0);
s32 func_808001BC_chghostdoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800220_chghostdoor = {MARKER_0AC_DOOR, PROP_344_WW_TRAIN_STATION_DOOR, 0xFFFF, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800018_chghostdoor, actor_new,
    {{-32760, 11266}}, func_808000F4_chghostdoor, NULL};
ActorData D_80800268_chghostdoor = {MARKER_343_SWITCH, PROP_348_WW_TRAIN_STATION_DOOR_SWITCH, ASSET_86D_MODEL_CHUFFY_SWITCH, 1, D_8011A248, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2060}}, NULL, NULL, 0, 0, func_80800190_chghostdoor,
    actor_new, {{-32760, 11282}}, func_808001BC_chghostdoor, NULL};

ActorData* chghostdoor_entrypoint_0(void)
{
    return &D_80800220_chghostdoor;
}
ActorData* chghostdoor_entrypoint_1(void)
{
    return &D_80800268_chghostdoor;
}

void func_80800018_chghostdoor(Actor* arg0)
{
    f32 angle;
    s32 isAlt;

    angle = arg0->rotation[1];
    isAlt = FALSE;
    if (arg0->unk74_7 == 0x32) {
        isAlt = TRUE;
        angle += 180.0f;
    }
    ml_vec3f_clear(arg0->position);
    func_80103014(arg0);
    if (_chdoormake_entrypoint_3(arg0, angle, 0.0f, 650.0f, 0x20, 0x96)) {
        _chdoormake_entrypoint_5(arg0, 3.5f);
        _chdoormake_entrypoint_6(arg0, 2.0f);
        if (isAlt) {
            _chdoormake_entrypoint_8(arg0, 0xF);
        }
    }
    if (flag_getValue(FLAG_096_WW_TRAIN_STATION_UNLOCKED)) {
        actor_mark_delete(arg0);
    }
}

s32 func_808000F4_chghostdoor(Actor* arg0, s32 msg, s32 arg2)
{
    s32 sfx;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            sfx = (arg0->unk74_7 == 0x32) ? ASSET_782_MODEL_WW_TRAIN_STATION_DOOR_1 : ASSET_783_MODEL_WW_TRAIN_STATION_DOOR_2;
            func_80103140(arg0, (u16)sfx, arg0->unk0->unk16);
            break;

        case EVENT_9D_DOOR_OPENED:
            actor_mark_delete(arg0);
            return TRUE;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

void func_80800190_chghostdoor(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_096_WW_TRAIN_STATION_UNLOCKED);
    _chswitch_entrypoint_9(arg0);
}

s32 func_808001BC_chghostdoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x10);
            event_sendToActorsOfType(PROP_344_WW_TRAIN_STATION_DOOR, EVENT_07_ACTIVATE, 0);
            break;
        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}
