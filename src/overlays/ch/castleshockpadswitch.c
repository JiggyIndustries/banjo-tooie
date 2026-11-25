#include "ch/castleshockpadswitch.h"

extern u8 D_8011A270[];

void func_8080000C_chcastleshockpadswitch(Actor* arg0);
s32 func_80800094_chcastleshockpadswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800170_chcastleshockpadswitch = {835, 1136, 0x752, 1, D_8011A270, _chswitch_entrypoint_6, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080000C_chcastleshockpadswitch,
    func_80107C2C, {{-32768, 11266}}, func_80800094_chcastleshockpadswitch, NULL};

ActorData* chcastleshockpadswitch_entrypoint_0()
{
    return &D_80800170_chcastleshockpadswitch;
}

void func_8080000C_chcastleshockpadswitch(Actor* arg0)
{
    MarkerRecord record;

    if (!_subaddiemarker_entrypoint_1(arg0, 0x4E8, 0x32, &record, 1)) {
        actor_mark_delete(arg0);
    } else {
        ml_vec3f_copy((f32*)arg0->actorData, record.position);
        ((f32*)arg0->actorData)[3] = record.rotation;
        if (_chswitch_entrypoint_7(arg0, FLAG_0A2_UNK)) {
            func_80108B04(arg0, 0);
        }
        _chswitch_entrypoint_9(arg0);
    }
}

s32 func_80800094_chcastleshockpadswitch(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* spawned;

    switch (msg) {
        case 7:
            func_80108B04(arg0, 1);
            _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x10);
            break;

        case 0x3D:
            spawned = func_80108528(0x210, (f32*)arg0->actorData, ((f32*)arg0->actorData)[3], &arg0);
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
