#include "common.h"
#include "core1/trig.h"
#include "core2/1E7E9A0.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/rand.h"
#include "gs/propctrl.h"
#include "su/deflect.h"
#include "ca/pod.h"
#include "core1/vimgr.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "core2/nc/camera_nodemanager.h"
#include "gc/cubesearch.h"
#include "pl/su.h"
#include "su/baddieDll.h"
#include "su/baddiefind.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18[3];
} FantasyCannonMem;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} FantasyCannonData;

#define FANTASYCANNON_DATA(a) ((FantasyCannonData *) (a)->actorData)

void func_808009B8_chfantasycannon(Actor *actor);
void func_80800544_chfantasycannon(Actor *actor, s32 state);
void func_808008B0_chfantasycannon(Actor *actor);

int func_80800000_chfantasycannon(Actor *actor);
void func_80800028_chfantasycannon(Actor *actor);
int func_80800050_chfantasycannon(Actor *actor);
void func_808000A4_chfantasycannon(void);
void func_8080010C_chfantasycannon(Actor *actor);
void func_80800228_chfantasycannon(Actor *actor);
void func_80800BA4_chfantasycannon(Actor *actor);
void func_80800BDC_chfantasycannon(Actor *actor);
void func_80800B84_chfantasycannon(Actor *actor, GraphicsBuffers *gfx);

ActorAnimation D_80800CC0_chfantasycannon[7] = {
    {0.0f, 0, 0},
    {0.933f, ASSET_391_ANIM_CCL_CANNON_IDLE, 73},
    {0.933f, ASSET_391_ANIM_CCL_CANNON_IDLE, 9},
    {2.73f, ASSET_392_ANIM_CCL_CANNON_FIRE, 74},
    {2.73f, ASSET_392_ANIM_CCL_CANNON_FIRE, 10},
    {0.933f, ASSET_391_ANIM_CCL_CANNON_IDLE, 73},
    {0.933f, ASSET_391_ANIM_CCL_CANNON_IDLE, 73},
};
s16 D_80800CF8_chfantasycannon[28] = {
    29, ASSET_9DF_SPRITE_PURPLE_SPARKLE, 22, 4608, 27, -1000, -600, 14, 25, 60, 39, 0, 0, 0, 300, 34, 64, 102, 25, 102, 21, 25,
    128, 43, 102, 128, 794, 0
};
ActorData D_80800D30_chfantasycannon = {
    MARKER_158_GENERIC, PROP_47D_CCL_CANNON_PLANT, ASSET_892_MODEL_CCL_CANNON_PLANT, 1, D_80800CC0_chfantasycannon, func_80800228_chfantasycannon, func_80105834,
    actor_draw, 500, 0, 0.0f, 0, 0, {{0, 9}}, NULL, func_80108ED0, 36, 0,
    func_8080010C_chfantasycannon, actor_new, {{-0x8000, 25600}}, NULL, NULL
};
ActorData D_80800D78_chfantasycannon = {MARKER_158_GENERIC, PROP_47E_JELLY_PLATFORM, ASSET_92E_MODEL_JELLY_PLATFORM, 1, NULL, func_80800BDC_chfantasycannon, func_80105834, func_80800B84_chfantasycannon,
    0x258, 0, 0.0f, 0, 0, {{2, 6152}}, NULL, func_80108ED0, 0, 0, func_80800BA4_chfantasycannon,
    actor_new, {{-32768, 1026}}, NULL, NULL};

// Per-instance first-use flag 0x55D + id: read.
int func_80800000_chfantasycannon(Actor *actor)
{
    return flag_getValue(actor->unk74_7 - 0x32 + FLAG_58F_CCL_CANNON_PLANT_1_USED);
}

// Per-instance first-use flag 0x55D + id: set.
void func_80800028_chfantasycannon(Actor *actor)
{
    flag_setValueTrue(actor->unk74_7 - 0x32 + FLAG_58F_CCL_CANNON_PLANT_1_USED);
}

int func_80800050_chfantasycannon(Actor *actor)
{
    s32 player;
    if (!func_8010C500(actor)) {
        return 0;
    }
    player = character_getActiveIndex();
    if (func_800F64DC(player) == 0) {
        return 0;
    }
    return 1;
}

// Spawns a particle effect at the player, 60 units up.
void func_808000A4_chfantasycannon(void)
{
    f32 pos[3];
    Emitter *emitter;

    emitter = func_800B5BE4(0x1A);
    character_getCoords(character_getActiveIndex(), pos);
    pos[1] += 60.0f;
    func_800BABB8(emitter, pos, NULL, 1.0f, D_80800CF8_chfantasycannon);
}

// Spawn callback: finds the target prop (cube prop 0x47E with matching id) and aims at it.
void func_8080010C_chfantasycannon(Actor *actor)
{
    Prop *props[20];
    s32 found = 0;
    s32 prop_count;
    s32 i;
    prop_count = _gccubesearch_entrypoint_9(PROP_47E_JELLY_PLATFORM, props, 20);
    if (!_subaddieDll_entrypoint_1(actor)) {
        actorMarker_mark_delete(actor->unk0);
        return;
    }
    for (i = 0; i < prop_count; i++) {
        if (_gspropctrl_entrypoint_8(props[i]) == actor->unk74_7) {
            _gspropctrl_entrypoint_11(props[i], FANTASYCANNON_DATA(actor)->unk0);
            ml_translateAngleDist(FANTASYCANNON_DATA(actor)->unk0,
                          func_800F1DF4(FANTASYCANNON_DATA(actor)->unk0, actor->position), -70.0f);
            FANTASYCANNON_DATA(actor)->unk0[1] += 60.0f;
            found = 1;
            break;
        }
    }
    if (!found) {
        actorMarker_mark_delete(actor->unk0);
        return;
    }
    func_808009B8_chfantasycannon(actor);
    actor->unk64_19 = 0;
}

// Cannon state machine: 1 idle, 2 wait, 3 fire anim, 4 flight, 5 landing, 6 reset.
void func_80800228_chfantasycannon(Actor *actor)
{
    s32 pad0;
    f32 pos[3];
    f32 t;

    switch (actor->unk70_10) {
        case 1:
            if (func_80800050_chfantasycannon(actor)) {
                func_80800544_chfantasycannon(actor, 3);
                return;
            }
            _sudeflect_entrypoint_0(actor->position, actor->scale * 226.0f * 0.75f,
                                    actor->scale * 226.0f * 0.75f, 14);
            return;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk54)) {
                func_80800544_chfantasycannon(actor, 3);
            }
            return;
        case 3:
            if (func_80101E14(actor, 0.47f)) {
                func_800C3F48(0x7FFB5800 + SFX_60D_CCL_CANNON_SHOOT);
                func_80800544_chfantasycannon(actor, 4);
            }
            if (func_80101E14(actor, 0.16f)) {
                func_800F4CEC(character_getActiveIndex(), 0x2E);
                actor->unk64_20 = 0;
            }
            if (func_80101E14(actor, 0.01f)) {
                func_800C3F48(0x665B5800 + SFX_60C_CCL_CANNON_LOAD);
            }
            if (func_80101F24(actor) <= 0.3f) {
                t = ml_map_f(func_80101F24(actor), 0.0f, 0.16f, 0.0f, 1.0f);
                ml_vec3f_interpolate(pos, FANTASYCANNON_DATA(actor)->unk10, actor->position, t);
                pos[1] += ml_sin_deg(t * 180.0f) * 300.0f;
                func_800F8294(character_getActiveIndex(), pos);
            }
            break;
        case 4:
            if (func_80101DDC(actor)) {
                func_80800544_chfantasycannon(actor, 5);
            } else if (func_80101F24(actor) >= 0.5f) {
                func_808000A4_chfantasycannon();
                if (!actor->unk64_20 && func_80101E14(actor, 0.5f)) {
                    actor->unk64_20 = 1;
                    func_800F4CC0(character_getActiveIndex());
                }
            }
            func_800F7B9C(character_getActiveIndex(), 140);
            func_808008B0_chfantasycannon(actor);
            return;
        case 5:
            func_808000A4_chfantasycannon();
            if (character_isStable(character_getActiveIndex())) {
                func_80800544_chfantasycannon(actor, 6);
            }
            func_800F7B9C(character_getActiveIndex(), 140);
            func_808008B0_chfantasycannon(actor);
            return;
        case 6:
            if (timer_reachedZero_dupe(&actor->unk54)) {
                func_80800544_chfantasycannon(actor, 1);
                return;
            }
            func_808008B0_chfantasycannon(actor);
    }
}

void func_80800544_chfantasycannon(Actor *actor, s32 state)
{
    FantasyCannonMem *cam;
    f32 target[3];
    f32 eye[3];
    Actor *ccl_actor;
    f32 speed;
    f32 gravity;
    Actor *ccl_actor2;
    f32 target_pos[3];
    f32 offset[3];
    f32 aim_pos[3];
    f32 max_speed;

    cam = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 1:
            _subaddieDll_entrypoint_4(actor, 0);
            func_800F7F98(character_getActiveIndex(), 0);
            if (actor->unk64_19) {
                actor->unk64_19 = 0;
                _capod_entrypoint_3(0);
            }
            break;
        case 2:
            actor->unk54 = 1.0f;
            break;
        case 3:
            if (flag_getValue(FLAG_1E1_CCL_RAINBOW_SPAWNED)) {
                ccl_actor = _subaddiefind_entrypoint_2(PROP_40E_RAINBOW, 0);
                if (ccl_actor)
                    func_8010A624(ccl_actor);
            }
            _subaddieDll_entrypoint_4(actor, 1);
            func_8010FFB0(character_getCamera(character_getActiveIndex()), eye, target);
            _capod_entrypoint_2(actor->unk0, 45, 0x10804);
            _capod_entrypoint_8(0);
            _capod_entrypoint_1(eye, target);
            if (func_80800000_chfantasycannon(actor)) {
                ml_vec3f_copy(cam->unk0, eye);
                ml_vec3f_copy(cam->unkC, target);
            }
            func_800F7F98(character_getActiveIndex(), 1);
            actor->unk64_19 = 1;
            character_getCoords(character_getActiveIndex(), FANTASYCANNON_DATA(actor)->unk10);
            actor->unk50s = viMgr_getRetracesPerFrame();
            viMgr_setRetracesPerFrame(4);
            break;
        case 4:
            if (func_80800000_chfantasycannon(actor)) {
                func_800EEC30(offset, 45.0f, func_800F1DF4(FANTASYCANNON_DATA(actor)->unk0, actor->position), 1250.0f);
                ml_vec3f_assign_value(target_pos, FANTASYCANNON_DATA(actor)->unk0[0] + offset[0],
                              FANTASYCANNON_DATA(actor)->unk0[1] + offset[1],
                              FANTASYCANNON_DATA(actor)->unk0[2] + offset[2]);
                func_800F8294(character_getActiveIndex(), target_pos);
                gravity = -1250.0f;
                speed = 50.0f;
            } else {
                gravity = -800.0f;
                ml_vec3f_assign_value(aim_pos, actor->position[0], actor->position[1] + 350.0f,
                              actor->position[2]);
                func_800F8294(character_getActiveIndex(), aim_pos);
                max_speed = 1700.0f;
                speed = max_speed * max_speed -
                          (FANTASYCANNON_DATA(actor)->unk0[1] - aim_pos[1]) * (gravity + gravity);
                if (speed > 0.0f) {
                    speed = sqrtf(speed);
                } else {
                    speed = max_speed;
                }
            }
            func_800F78EC(character_getActiveIndex(), FANTASYCANNON_DATA(actor)->unk0, speed, gravity);
            break;
        case 6:
            actor->unk54 = 0.25f;
            viMgr_setRetracesPerFrame(actor->unk50s);
            func_80800028_chfantasycannon(actor);
            if (flag_getValue(FLAG_1E1_CCL_RAINBOW_SPAWNED)) {
                ccl_actor2 = _subaddiefind_entrypoint_2(PROP_40E_RAINBOW, 0);
                if (ccl_actor2)
                    func_8010A63C(ccl_actor2);
            }
    }
    func_80102424(actor, state);
}

// Updates the follow camera (_capod) while the player is in or flying from the cannon.
void func_808008B0_chfantasycannon(Actor *actor)
{
    f32 unk_0[3];
    f32 unk_1[3];
    f32 player_pos[3];
    FantasyCannonMem *cam;

    cam = actor_getAdditionalMem(actor, 0);
    if (func_80800000_chfantasycannon(actor)) {
        if ((s32) actor->unk70_10 < 4) {
            _capod_entrypoint_1(cam->unk0, cam->unkC);
        } else {
            func_800A516C(unk_0, FANTASYCANNON_DATA(actor)->unk0, cam->unk18);
            _capod_entrypoint_1(cam->unk18, unk_0);
        }
    } else {
        character_getCoords(character_getActiveIndex(), player_pos);
        ml_vec3f_interpolate(unk_1, cam->unk18, cam->unk0,
                      ml_vec3f_distance_sq(player_pos, FANTASYCANNON_DATA(actor)->unk0) /
                          ml_vec3f_distance_sq(actor->position, FANTASYCANNON_DATA(actor)->unk0));
        func_800A516C(unk_0, player_pos, unk_1);
        _capod_entrypoint_1(unk_1, unk_0);
    }
}

void func_808009B8_chfantasycannon(Actor *actor)
{
    f32 *ray_end;
    f32 offset[3];
    f32 hit[3];
    f32 yaw;
    FantasyCannonMem *out;
    s32 step;
    out = actor_getAdditionalMem(actor, 0);
    yaw = func_800F1DF4(actor->position, FANTASYCANNON_DATA(actor)->unk0) - 180.0f;
    ray_end = out->unk18;
    for (step = 5; step >= 0; step++) {
        func_800EEC30(offset, rand_f() * 10.0f + 25.0f, step * 12 + yaw, 2000.0f);
        ml_vec3f_sum(ray_end, FANTASYCANNON_DATA(actor)->unk0, offset);
        if (!mapModel_intersectLine(actor->position, ray_end, hit, 0))
            break;
        func_800EEC30(offset, rand_f() * 10.0f + 25.0f, step * -12 + yaw, 2000.0f);
        ml_vec3f_sum(ray_end, FANTASYCANNON_DATA(actor)->unk0, offset);
        if (!mapModel_intersectLine(actor->position, ray_end, hit, 0))
            break;
    }
    ml_vec3f_sum(out->unk0, ray_end, actor->position);
    ml_vec3f_apply_scale(out->unk0, 0.5f);
}

ActorData* chfantasycannon_entrypoint_0(void)
{
    return &D_80800D30_chfantasycannon;
}

void func_80800B84_chfantasycannon(Actor *actor, GraphicsBuffers *gfx)
{
    actor_draw(actor, gfx);
}

void func_80800BA4_chfantasycannon(Actor *actor)
{
    actor->rotation[1] = 0.0f;
    if (actor->unk74_7 == 0x38) {
        actor_mark_delete(actor);
    }
}

void func_80800BDC_chfantasycannon(Actor *actor)
{
    s32 standing_on;
    standing_on = _marker_getCharacterOnTop(actor->unk0);
    if (!standing_on && timer_reachedZero_dupe(&actor->unk58) && !actor->unk64_20) {
        func_800C3F48(0x731C5000 + SFX_699_LAND);
        actor->unk58 = 0.5f;
    }
    actor->unk64_20 = !standing_on;
}

ActorData* chfantasycannon_entrypoint_1(void)
{
    return &D_80800D78_chfantasycannon;
}
