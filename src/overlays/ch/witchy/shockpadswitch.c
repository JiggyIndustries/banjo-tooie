#include "ch/witchy/shockpadswitch.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} WitchyShockpadswitchData;

#define WITCHYSHOCKPADSWITCH_DATA(a) ((WitchyShockpadswitchData *) (a)->actorData)

extern ActorAnimation D_8011A270[];

void func_8080000C_chwitchyshockpadswitch(Actor* arg0);
s32 func_80800094_chwitchyshockpadswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800170_chwitchyshockpadswitch = {MARKER_343_SWITCH, PROP_4E7_WW_SHOCK_PAD_SWITCH, ASSET_752_MODEL_SHOCK_PAD_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080000C_chwitchyshockpadswitch,
    actor_new, {{-32768, 11266}}, func_80800094_chwitchyshockpadswitch, NULL};

ActorData* chwitchyshockpadswitch_entrypoint_0(void)
{
    return &D_80800170_chwitchyshockpadswitch;
}

void func_8080000C_chwitchyshockpadswitch(Actor* arg0)
{
    MarkerRecord record;

    if (!_subaddiemarker_entrypoint_1(arg0, PROP_4E8_SHOCK_SPRING_PAD_SPAWN, 0x32, &record, 1)) {
        actor_mark_delete(arg0);
    } else {
        ml_vec3f_copy(WITCHYSHOCKPADSWITCH_DATA(arg0)->unk0, record.position);
        WITCHYSHOCKPADSWITCH_DATA(arg0)->unkC = record.rotation;
        if (_chswitch_entrypoint_7(arg0, FLAG_365_WW_SPACE_ZONE_SHOCK_PAD_SWITCH_PRESSED)) {
            actor_queueSpawnCall(arg0, 0);
        }
        _chswitch_entrypoint_9(arg0);
    }
}

s32 func_80800094_chwitchyshockpadswitch(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* spawned;

    switch (msg) {
        case EVENT_07_ACTIVATE:
            actor_queueSpawnCall(arg0, 1);
            _capod_entrypoint_13(arg0->unk0, NULL, 0x8B, 0x10);
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            spawned = func_80108528(PROP_210_SHOCK_SPRING_PAD, WITCHYSHOCKPADSWITCH_DATA(arg0)->unk0, WITCHYSHOCKPADSWITCH_DATA(arg0)->unkC, &arg0);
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
