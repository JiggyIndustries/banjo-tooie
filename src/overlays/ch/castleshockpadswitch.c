#include "ch/castleshockpadswitch.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} CastleshockpadswitchData;

#define CASTLESHOCKPADSWITCH_DATA(a) ((CastleshockpadswitchData *) (a)->actorData)

extern ActorAnimation D_8011A270[];

void func_8080000C_chcastleshockpadswitch(Actor* arg0);
s32 func_80800094_chcastleshockpadswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800170_chcastleshockpadswitch = {MARKER_343_SWITCH, PROP_470_CASTLE_SHOCK_PAD_SWITCH, ASSET_752_MODEL_SHOCK_PAD_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080000C_chcastleshockpadswitch,
    actor_new, {{-32768, 11266}}, func_80800094_chcastleshockpadswitch, NULL};

ActorData* chcastleshockpadswitch_entrypoint_0(void)
{
    return &D_80800170_chcastleshockpadswitch;
}

void func_8080000C_chcastleshockpadswitch(Actor* arg0)
{
    MarkerRecord record;

    if (!_subaddiemarker_entrypoint_1(arg0, PROP_4E8_SHOCK_SPRING_PAD_SPAWN, 0x32, &record, 1)) {
        actor_mark_delete(arg0);
    } else {
        ml_vec3f_copy(CASTLESHOCKPADSWITCH_DATA(arg0)->unk0, record.position);
        CASTLESHOCKPADSWITCH_DATA(arg0)->unkC = record.rotation;
        if (_chswitch_entrypoint_7(arg0, FLAG_0A2_IOH_QUAGMIRE_SHOCK_PAD_SWITCH_PRESSED)) {
            actor_queueSpawnCall(arg0, 0);
        }
        _chswitch_entrypoint_9(arg0);
    }
}

s32 func_80800094_chcastleshockpadswitch(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* spawned;

    switch (msg) {
        case EVENT_07_ACTIVATE:
            actor_queueSpawnCall(arg0, 1);
            _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x10);
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            spawned = func_80108528(PROP_210_SHOCK_SPRING_PAD, CASTLESHOCKPADSWITCH_DATA(arg0)->unk0, CASTLESHOCKPADSWITCH_DATA(arg0)->unkC, &arg0);
            if (arg2) {
                _subaddiefade_entrypoint_2(spawned);
                _chappearfx_entrypoint_1(spawned, 0x22, 1, 1.0f);
            }
            break;

        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}
