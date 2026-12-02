#include "ch/lagoon/billdrillcover.h"

void func_8080024C_chlagoonbilldrillcover(Actor* arg0);

void chlagoonbilldrillcover_update(Actor* arg0);
void func_8080000C_chlagoonbilldrillcover(Actor* arg0);
s32 chlagoonbilldrillcover_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800330_chlagoonbilldrillcover = {MARKER_305_JRL_BILL_DRILL_COVER, PROP_36B_JRL_BILL_DRILL_COVER, ASSET_764_MODEL_JRL_BILL_DRILL_COVER, 1, NULL, chlagoonbilldrillcover_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_8080000C_chlagoonbilldrillcover,
    actor_new, {{-32768, 11264}}, chlagoonbilldrillcover_eventHandler, NULL};
s16 D_80800378_chlagoonbilldrillcover[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 153, 25, 0, 7, 45, 50, 75, 32, -32,
    -32648, 11, 50, 80, -5, 5, 0
};
s16 D_808003B0_chlagoonbilldrillcover[16] = {19, SFX_4F4_SMASH, 13, 153, 179, 22, 28000, 1, 1250, 2500, 0, 0, 0, 0, 0, 0};

ActorData* chlagoonbilldrillcover_entrypoint_0(void)
{
    return &D_80800330_chlagoonbilldrillcover;
}

void func_8080000C_chlagoonbilldrillcover(Actor* arg0)
{
    if (flag_getValue(arg0->unk74_7 - 0x32 + FLAG_3F4_JRL_GROUND_1_DRILLED)) {
        if ((s32)arg0->unk74_7 >= 0x35) {
            actor_disableCollision(arg0);
            func_8010A624(arg0);
            arg0->unk64_16 = FALSE;
            actor_queueSpawnCall(arg0, 0);
        } else {
            actor_mark_delete(arg0);
        }
    }
}

// func_80800094_chlagoonbilldrillcover
void chlagoonbilldrillcover_update(Actor* arg0)
{
    if (arg0->unk70_10 == 2) {
        if (_subaddieDll_entrypoint_6(arg0, 0xB)) {
            func_8080024C_chlagoonbilldrillcover(arg0);
        }
    }
}

// func_808000DC_chlagoonbilldrillcover
s32 chlagoonbilldrillcover_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    s32 pad[2];
    f32 pos[3];
    s32 id;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            if (_subaddieDll_entrypoint_5(arg0, *(Unk80132ED0 **)&arg2)) {
                func_80103110(arg0, 1);
                func_80101FDC(arg0, 2);
            } else {
                func_8080024C_chlagoonbilldrillcover(arg0);
            }
            break;

        case EVENT_90_EXPLODER_CREATED:
            _chexploder_entrypoint_12(actorList_getFromMarker(event_getPointer()), 0x28);
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            id = arg0->unk74_7 - 0x32;
            ml_vec3f_copy(pos, arg0->position);
            pos[1] -= 100.0f;
            actor_mark_delete(arg0);
            switch (id) {
                case 0:
                case 1:
                case 2:
                    func_800D10D4(id + 0x13, TYPE_7_DOUBLOON, pos, 3, NULL);
                    break;

                case 3:
                    actor_spawnWithYaw_f32(PROP_210_SHOCK_SPRING_PAD, pos, 0x10E);
                    break;

                case 4:
                    actor_spawnWithYaw_f32(PROP_210_SHOCK_SPRING_PAD, pos, 0);
                    break;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080024C_chlagoonbilldrillcover(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] -= 200.0f;
    _chexploder_entrypoint_3(arg0, pos, 5);
    func_800BBCB8(arg0->position, pos, 1.0f, 3, D_80800378_chlagoonbilldrillcover);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808003B0_chlagoonbilldrillcover);
    func_8010A624(arg0);
    arg0->unk64_16 = FALSE;
    actor_queueSpawnCall(arg0, 0);
    flag_setValueTrue(arg0->unk74_7 - 0x32 + FLAG_3F4_JRL_GROUND_1_DRILLED);
}
