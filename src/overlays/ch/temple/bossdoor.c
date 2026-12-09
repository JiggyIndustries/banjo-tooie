#include "ch/temple/bossdoor.h"

void func_8080000C_chtemplebossdoor(Actor* arg0);
s32 chtemplebossdoor_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001C0_chtemplebossdoor = {MARKER_0AC_DOOR, PROP_2B4_MT_TEMPLE_BOSS_DOOR, ASSET_83F_MODEL_MT_TARGITZAN_TEMPLE_BOSS_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_8080000C_chtemplebossdoor,
    actor_new, {{-32768, 11266}}, chtemplebossdoor_eventHandler, NULL};

ActorData* chtemplebossdoor_entrypoint_0(void)
{
    return &D_808001C0_chtemplebossdoor;
}

void func_8080000C_chtemplebossdoor(Actor* arg0)
{
    s32 count;
    s32 arg;

    arg = 0;
    switch (arg0->unk74_7 - 0x32) {
        case 0:
            count = 10;
            break;

        case 1:
            count = 20;
            arg = 2;
            break;
    }
    if (collectable_getCollectedTotal(TYPE_5_JADE_TOTEM) < count) {
        if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 190.0f, 0x40, -1)) {
            _chdoormake_entrypoint_5(arg0, 1.5f);
            _chdoormake_entrypoint_8(arg0, 5);
            _chdoormake_entrypoint_9(arg0, 0, arg, 0x30);
        }
    } else {
        actorMarker_mark_delete(arg0->unk0);
    }
}

// func_808000E8_chtemplebossdoor
s32 chtemplebossdoor_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    s32 index;

    switch (msg) {
        case EVENT_07_ACTIVATE:
            index = arg0->unk74_7 - 0x32;
            if (arg2 != index) {
                return FALSE;
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, index ? ASSET_F3B_DIALOG_TARGITZAN_REALLY_SACRED_CHAMBER_OPEN : ASSET_F3A_DIALOG_TARGITZAN_SLIGHTLY_SACRED_CHAMBER_OPEN, 0x106, arg0->position, ZOOMBOX_SPRITE_B2_TARGITZAN);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            actor_queueSpawnCall2(arg0, 0);
            return TRUE;

        case EVENT_59_SPAWN_QUEUE_CALL_2:
            _capod_entrypoint_14();
            actorMarker_mark_delete(arg0->unk0);
            return TRUE;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}
