#include "ch/fireicestorm.h"
#include "ca/pod.h"
#include "ch/exploder.h"
#include "core1/bamotor.h"
#include "core2/demo.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/collision/dispatch.h"
#include "core2/time.h"
#include "core2/nc/camera_motor2.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/sfxchannel.h"
#include "core2/rand.h"
#include "id/worldmake.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiemarker.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} FireIcestormData;

#define FIREICESTORM_DATA(a) ((FireIcestormData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} FireIcestormData2;

#define FIREICESTORM2_DATA(a) ((FireIcestormData2 *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} FireIcestormData3;

#define FIREICESTORM3_DATA(a) ((FireIcestormData3 *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} FireIcestormData4;

#define FIREICESTORM4_DATA(a) ((FireIcestormData4 *) (a)->actorData)

void func_8080048C_chfireicestorm(Actor *actor);
void func_80800558_chfireicestorm(Actor *actor, s32 state);
Actor *func_808007EC_chfireicestorm(Actor *actor);
void func_80800940_chfireicestorm(Actor *actor);
int func_80800980_chfireicestorm(Actor *actor, s32 dialog_id, s32 arg);
int func_808009C8_chfireicestorm(Actor *actor);
void func_80800D0C_chfireicestorm(Actor *actor);
void func_80800DC8_chfireicestorm(Actor *actor);
void func_80800E08_chfireicestorm(Actor *actor);
Actor *func_80800608_chfireicestorm(Actor *actor);

void func_80800018_chfireicestorm(Actor *actor);
void func_808001CC_chfireicestorm(Actor *actor);
s32 func_80800384_chfireicestorm(Actor *actor, s32 msg, s32 arg);
void func_80800A40_chfireicestorm(Actor *actor);
void func_80800A50_chfireicestorm(Actor *actor);
s32 func_80800BA4_chfireicestorm(Actor *actor, s32 msg, s32 hit_info);
void func_80800360_chfireicestorm(Actor *arg0);

s16 D_80800E80_chfireicestorm[10] = {19, SFX_601_UNKNOWN, 13, 243, 268, 24, 1, 1000, 5000, 0};
s16 D_80800E94_chfireicestorm[10] = {19, SFX_603_ICE_ROCK_THROW, 13, 243, 268, 24, 1, 1000, 5000, 0};
ActorData D_80800EA8_chfireicestorm = {MARKER_158_GENERIC, PROP_4FC_HFP_FIRE_ICE_STORM_CONTROLLER, 0, 1, NULL, func_808001CC_chfireicestorm, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_80800360_chfireicestorm, NULL, 0, 0, func_80800018_chfireicestorm,
    actor_new, {{-32768, 9730}}, func_80800384_chfireicestorm, NULL};
ActorData D_80800EF0_chfireicestorm = {MARKER_158_GENERIC, PROP_4FD_HFP_FIRE_ICE_STORM_ROCK, 0xFFFF, 1, NULL, func_80800A50_chfireicestorm, func_80102EC0, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108EE8, 0, 0, func_80800A40_chfireicestorm,
    actor_new, {{0, 0}}, func_80800BA4_chfireicestorm, NULL};
s16 D_80800F38_chfireicestorm[10] = {19, SFX_483_FIRE_CRACKING, 22, 16000, 14, 307, 368, 384, 0, 0};
f32 D_80800F4C_chfireicestorm[2] = {0.07f, 0.2f};
s16 D_80800F54_chfireicestorm[10] = {19, SFX_601_UNKNOWN, 10, 217, 24, 1, 1000, 5000, 0, 0};
s16 D_80800F68_chfireicestorm[10] = {19, SFX_5B8_UNKNOWN, 24, 1, 1250, 2500, 13, 307, 332, 0};
s16 D_80800F7C_chfireicestorm[12] = {19, SFX_607_UNKNOWN, 13, 243, 268, 22, 28000, 1, 1250, 2500, 0, 0};
s16 D_80800F94_chfireicestorm[28] = {
    29, ASSET_9CE_SPRITE_FIRE, 22, 4608, 50, 2, 21, 0, 153, 34, 409, 512, 307, 409, 43, 140, 140, 27, 300, 300, 24,
    0, 0, 6400, 6400, 23, 128, 0
};
s16 D_80800FCC_chfireicestorm[24] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4608, 50, 2, 21, 0, 153, 34, 409, 512, 307, 409, 43, 140, 140, 27, 300, 300, 23,
    128, 0, 0
};
s16 D_80800FFC_chfireicestorm[26] = {
    29, ASSET_9E0_SPRITE_BLUE_SPARKLE, 22, 4608, 14, 96, 96, 21, 25, 153, 34, 256, 256, 102, 102, 39, -400, 400, -800, 800,
    43, 76, 128, 0, 0, 0
};

ActorData* chfireicestorm_entrypoint_0(void)
{
    return &D_80800EA8_chfireicestorm;
}
ActorData* chfireicestorm_entrypoint_1(void)
{
    return &D_80800EF0_chfireicestorm;
}
void func_80800018_chfireicestorm(Actor *actor)
{
    MarkerRecord marker;
    s32 defeated_flag;
    s32 intro_flag;

    flag_setValueFalse(FLAG3_9FB_HFP_DRAGON_BROTHERS_STORM_ACTIVE);
    if (actor->unk74_7 != 0x32) {
        actor->unk64_20 = 1;
    } else {
        actor->unk64_20 = 0;
    }
    defeated_flag = actor->unk64_20 ? FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED : FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED;
    intro_flag = actor->unk64_20 ? FLAG_43E_DIALOG_HFP_CHILLY_WILLY_INTRO : FLAG_43F_DIALOG_HFP_CHILLI_BILLI_INTRO;
    if (demo_isActive()) {
        flag_setValueFalse(defeated_flag);
        flag_setValueTrue(intro_flag);
    }
    if (flag_getValue(defeated_flag)) {
        actor_mark_delete(actor);
        return;
    }
    if (demo_isActive()) {
        actor->unk58 = 5.0f;
    } else {
        actor->unk58 = 30.0f;
    }
    if (flag_getValue(intro_flag)) {
        func_80800558_chfireicestorm(actor, 3);
    }
    actor->unk64_19 = flag_getValue(FLAG_049_HFP_STONE_BUILDING_BROKEN) != 0 || actor->unk64_20 != 0;
    if (!actor->unk64_19) {
        _subaddiemarker_entrypoint_1(actor, PROP_320_POINT_B_UNKNOWN, 0x32, &marker, 1);
        ml_vec3f_copy(FIREICESTORM_DATA(actor)->unk0, marker.position);
        _subaddiemarker_entrypoint_1(actor, PROP_320_POINT_B_UNKNOWN, 0x33, &marker, 1);
        ml_vec3f_copy(FIREICESTORM_DATA(actor)->unk10, marker.position);
    }
}

void func_808001CC_chfireicestorm(Actor *actor)
{
    s32 player;
    s32 dialog_id;
    player = character_getActiveIndex();
    if (func_800F6478(player) && !((character_getFloorProperties(player) << 2) < 0)) {
        switch (actor->unk70_10) {
            case 1:
                if (timer_reachedZero_dupe(&actor->unk58) && _subaddiedialog_entrypoint_16()) {
                    if (actor->unk64_20) {
                        dialog_id = ASSET_12D0_DIALOG_CHILLY_WILLY_INTRO;
                    } else {
                        dialog_id = ASSET_12CF_DIALOG_CHILLI_BILLI_INTRO;
                    }
                    if (func_80800980_chfireicestorm(actor, dialog_id, 4)) {
                        func_80800940_chfireicestorm(actor);
                        func_80800558_chfireicestorm(actor, 2);
                    }
                }
                break;
            case 3:
                if (timer_reachedZero(&actor->unk58)) {
                    func_80800940_chfireicestorm(actor);
                    func_80800558_chfireicestorm(actor, 4);
                }
                break;
            case 4:
                if (!flag_getValue(FLAG2_6CD_HFP_PLAYER_NEAR_BIGGAFOOT) && !demo_isActive()) {
                    if (timer_reachedZero(&actor->unk58)) {
                        func_80800558_chfireicestorm(actor, 3);
                        return;
                    }
                    if (timer_reachedZero(&FIREICESTORM_DATA(actor)->unkC) &&
                        !func_808009C8_chfireicestorm(actor)) {
                        actor_queueSpawnCall(actor, 0);
                        FIREICESTORM_DATA(actor)->unkC = rand_fBounded(3.0f, 4.0f);
                    }
                }
        }
    }
}

void func_80800360_chfireicestorm(Actor *arg0)
{
    flag_setValueFalse(FLAG3_9FB_HFP_DRAGON_BROTHERS_STORM_ACTIVE);
}

s32 func_80800384_chfireicestorm(Actor *actor, s32 msg, s32 arg)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (*(s16 *) &arg) {
                case ASSET_12CF_DIALOG_CHILLI_BILLI_INTRO:
                    flag_setValueTrue(FLAG_43F_DIALOG_HFP_CHILLI_BILLI_INTRO);
                    break;
                case ASSET_12D0_DIALOG_CHILLY_WILLY_INTRO:
                    flag_setValueTrue(FLAG_43E_DIALOG_HFP_CHILLY_WILLY_INTRO);
                    break;
            }
            func_80800558_chfireicestorm(actor, 4);
            return 1;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (arg) {
                case 0:
                    if (!flag_getValue(FLAG2_6CD_HFP_PLAYER_NEAR_BIGGAFOOT)) {
                        func_80800608_chfireicestorm(actor);
                    }
                    break;
                case 1:
                    func_808007EC_chfireicestorm(actor);
                    break;
            }
            break;
        case EVENT_95_ACTOR_SPAWNED:
            func_8080048C_chfireicestorm(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080048C_chfireicestorm(Actor *actor)
{
    s32 remove_self;
    s32 swap_mesh;
    s32 entrance;
    GlIdMake *mesh_a;
    GlIdMake *mesh_b;

    remove_self = 0;
    swap_mesh = 0;
    entrance = map_getCurrentExit();
    if (actor->unk64_20) {
        if (entrance == 6)
            remove_self = 1;
        if (entrance == 10) {
            remove_self = 1;
            swap_mesh = 1;
        }
    }
    if (swap_mesh) {
        mesh_a = func_800BEA88(0);
        mesh_b = func_800BEA88(1);
        if (mesh_a)
            _idworldmake_entrypoint_1(mesh_a, 0x596, 1, 1);
        if (mesh_b)
            _idworldmake_entrypoint_1(mesh_b, 0x65E, 2, 1);
    }
    if (remove_self)
        actor_mark_delete(actor);
}

// Switches the controller state.
void func_80800558_chfireicestorm(Actor *actor, s32 state)
{
    s32 flag_value = 0;

    func_80101FDC(actor, state);
    switch (state) {
        case 3:
            if (demo_isActive())
                actor->unk58 = 5.0f;
            else
                actor->unk58 = 30.0f;
            break;
        case 4:
            flag_value = 1;
            actor->unk58 = 15.0f;
            FIREICESTORM_DATA(actor)->unkC = rand_fBounded(3.0f, 4.0f);
    }
    flag_setValue(FLAG3_9FB_HFP_DRAGON_BROTHERS_STORM_ACTIVE, flag_value);
}

// Spawns a rock 2500 units above the player.
Actor *func_80800608_chfireicestorm(Actor *actor)
{
    Actor *rock;
    f32 player_pos[3];
    f32 spawn_pos[3];

    func_800F5BF0(character_getActiveIndex(), player_pos);
    ml_vec3f_copy(spawn_pos, player_pos);
    spawn_pos[0] += rand_fBounded(-100.0f, 100.0f);
    spawn_pos[1] += 2500.0f;
    spawn_pos[2] += rand_fBounded(-100.0f, 100.0f);
    rock = func_80108528(PROP_4FD_HFP_FIRE_ICE_STORM_ROCK, spawn_pos, 0, &actor);
    rock->unk64_20 = actor->unk64_20;
    func_80102FDC(rock, rand_fBounded(0.95f, 1.25f));
    ml_getdiff_vec3f(FIREICESTORM2_DATA(rock)->unk10, player_pos, spawn_pos);
    ml_vec3f_set_length(FIREICESTORM2_DATA(rock)->unk10, rand_fBounded(2750.0f, 3250.0f));
    ml_vec3f_assign_value(FIREICESTORM2_DATA(rock)->unk0, rand_fBounded(50.0f, 100.0f), 0.0f,
                  rand_fBounded(5.0f, 10.0f));
    func_80103140(rock, actor->unk64_20 ? ASSET_814_MODEL_HFP_ICE_ROCK : ASSET_815_MODEL_HFP_FIRE_ROCK,
                  rock->unk0->unk16);
    func_8010D930(4, rock->unk70_0, spawn_pos,
                  rock->unk64_20
                      ? D_80800E94_chfireicestorm
                      : D_80800E80_chfireicestorm);
    return actor;
}

Actor *func_808007EC_chfireicestorm(Actor *actor)
{
    Actor *rock;
    f32 target_pos[3];
    f32 start_pos[3];

    ml_vec3f_copy(start_pos, FIREICESTORM_DATA(actor)->unk0);
    ml_vec3f_copy(target_pos, FIREICESTORM_DATA(actor)->unk10);
    rock = func_80108528(PROP_4FD_HFP_FIRE_ICE_STORM_ROCK, start_pos, 0, &actor);
    rock->unk3C = actor->unk0;
    rock->unk64_20 = 0;
    rock->unk64_19 = 1;
    func_80102FDC(rock, 2.0f);
    actor_disableCollision(rock);
    _subaddieDll_entrypoint_0(rock);
    ml_getdiff_vec3f(FIREICESTORM3_DATA(rock)->unk10, target_pos, start_pos);
    ml_vec3f_set_length(FIREICESTORM3_DATA(rock)->unk10, 2000.0f);
    ml_vec3f_assign_value(FIREICESTORM3_DATA(rock)->unk0, rand_fBounded(50.0f, 100.0f), 0.0f,
                  rand_fBounded(5.0f, 10.0f));
    func_80103140(rock, ASSET_815_MODEL_HFP_FIRE_ROCK, rock->unk0->unk16);
    if (!rock->unk64_19)
        func_8010D930(4, rock->unk70_0, start_pos,
                      D_80800E80_chfireicestorm);
    _capod_entrypoint_13(rock->unk0, 0, 0x27, 0x10);
    return actor;
}

void func_80800940_chfireicestorm(Actor *actor)
{
    func_800C3FF0(SFX_605_DRAGON_BROTHER_DIE, 0.8f, 0x7FFF);
    func_800C3FF0(SFX_604_DRAGON_BROTHER_HIT, 1.0f, 0x7FFF);
}

int func_80800980_chfireicestorm(Actor *actor, s32 dialog_id, s32 arg)
{
    s32 speaker;

    if (actor->unk64_20) {
        speaker = ZOOMBOX_SPRITE_75_CHILLY_WILLY;
    } else {
        speaker = ZOOMBOX_SPRITE_76_CHILLI_BILLI;
    }
    return _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, arg, 0, speaker);
}

int func_808009C8_chfireicestorm(Actor *actor)
{
    if (actor->unk64_19)
        return 0;
    if (flag_getValue(FLAG3_A24_HFP_PLAYER_NEAR_STONE_BUILDING)) {
        func_80101FDC(actor, 5);
        actor_queueSpawnCall(actor, 1);
        actor->unk64_19 = 1;
        return 1;
    }
    return 0;
}

void func_80800A40_chfireicestorm(Actor *actor)
{
    actor->unk58 = 8.0f;
}

void func_80800A50_chfireicestorm(Actor *actor)
{
    CollisionTri *hit;
    f32 velocity[3];
    f32 new_pos[3];
    f32 rot_delta[3];
    f32 hit_normal[3];
    f32 dt;

    if (actor->unk70_10 == 1) {
        dt = time_getDelta();
        ml_getScaledVec3f(velocity, FIREICESTORM4_DATA(actor)->unk10, dt);
        ml_vec3f_sum(new_pos, actor->position, velocity);
        hit = func_800C6A7C(actor->position, new_pos, hit_normal, 0x20020);
        ml_vec3f_copy(actor->position, new_pos);
        if (actor->unk64_19)
            _subaddieaudioloop_entrypoint_5(actor, actor->position, 1, 1500,
                                            D_80800F38_chfireicestorm);
        if (hit) {
            if (actor->unk64_19)
                event_sendToActorsOfType(PROP_4A4_HFP_EXPLODE_BUILDING, EVENT_40_ACTOR_KILLED, 0);
            func_80800D0C_chfireicestorm(actor);
        } else if (timer_reachedZero(&actor->unk58)) {
            _subaddiefade_entrypoint_3(actor);
        }
        ml_getScaledVec3f(rot_delta, FIREICESTORM4_DATA(actor)->unk0, dt);
        ml_vec3f_add(actor->rotation, rot_delta);
        if (actor->unk64_20)
            func_80800E08_chfireicestorm(actor);
        else
            func_80800DC8_chfireicestorm(actor);
    }
}

s32 func_80800BA4_chfireicestorm(Actor *actor, s32 msg, s32 hit_info)
{
    Actor *rock;
    s32 player;
    s32 i;
    Unk80132ED0 *hit;

    switch (msg) {
        case EVENT_90_EXPLODER_CREATED:
            rock = actorList_getFromMarker(event_getPointer());
            _chexploder_entrypoint_9(rock, 1, 2);
            _subaddiefade_entrypoint_3(rock);
            return 1;
        case EVENT_3E_ACTOR_TOUCHED:
            hit = *(Unk80132ED0 **) &hit_info;
            func_80800D0C_chfireicestorm(actor);
            if (hit->unk24_22 == 0) {
                player = hit->unk18_5;
                if (func_800F6438(player) && func_800F6478(player)) {
                    func_800F7B9C(player, 0x51);
                }
            }
            break;
        case EVENT_0E_CAMERA_UPDATE:
            for (i = 0; i < 2; i++) {
                if (_capod_entrypoint_17(D_80800F4C_chfireicestorm[i])) {
                    func_8010D930(4, actor->unk70_0, actor->position,
                                  D_80800F54_chfireicestorm);
                    return 3;
                }
            }
            return 3;
        case EVENT_0B_CAMERA_PATH_ENDED:
            func_80800558_chfireicestorm(actorList_getFromMarker(actor->unk3C), 4);
            actor_mark_delete(actor);
            return 3;
        default:
            return 0;
    }

    return 1;
}

// Rock explosion: debris, camera shake, rumble, sound.
void func_80800D0C_chfireicestorm(Actor *actor)
{
    s32 particle_count;

    particle_count = 20;

    if (!actor->unk64_19) {
        particle_count = 28;
    }

    _chexploder_entrypoint_3(actor, actor->position, particle_count);
    func_800E1610(2, 150.0f, 0.85f, actor->position);
    func_80018820(0, 2.0f, 0.3f);
    func_8010D930(4, actor->unk70_0, actor->position,
                  actor->unk64_20 ? D_80800F68_chfireicestorm : D_80800F7C_chfireicestorm);
    func_80101FDC(actor, 2);
}

void func_80800DC8_chfireicestorm(Actor *actor)
{
    func_800BBCB8(actor->position, 0, actor->scale, 1, D_80800F94_chfireicestorm);
}

void func_80800E08_chfireicestorm(Actor *actor)
{
    func_800BBCB8(actor->position, 0, actor->scale, 1, D_80800FCC_chfireicestorm);
    func_800BBCB8(actor->position, 0, actor->scale, 2, D_80800FFC_chfireicestorm);
}
