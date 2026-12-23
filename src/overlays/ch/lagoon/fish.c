#include "common.h"
#include "core1/init.h"
#include "ba/activeplayer.h"
#include "core2/gc/bound.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actormove.h"
#include "core2/rand.h"
#include "su/baddiesect.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 unk1C;
} LagoonFishData;

#define LAGOONFISH_DATA(a) ((LagoonFishData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 rot[3];
    /* 0x18 */ f32 target[3];
    /* 0x24 */ f32 scale;
    /* 0x28 */ f32 speed;
    /* 0x2C */ u8 model_idx;
} LagoonFish;

extern u8 D_8012762C;
void func_80800A44_chlagoonfish(Actor *actor, s32 state);

void chlagoonfish_update(Actor *actor);
void func_80800908_chlagoonfish(Actor *actor, GraphicsBuffers *param_1);
void func_80800264_chlagoonfish(Actor *actor);
void func_808001A0_chlagoonfish(Actor *actor);
s32 chlagoonfish_eventHandler(Actor *actor, s32 msg, s32 arg);

ActorData D_80800B70_chlagoonfish = {MARKER_2E4_JRL_FISH, PROP_31F_JRL_FISH, ASSET_73F_MODEL_FISH_1, 1, NULL, chlagoonfish_update, func_80105834, func_80800908_chlagoonfish,
    0x1D4C, 0, 0.0f, 0, 0, {{0, 1025}}, func_80800264_chlagoonfish, NULL, 0, 0, func_808001A0_chlagoonfish,
    actor_new, {{-32768, 17410}}, chlagoonfish_eventHandler, NULL};

// Spawns the per-fish buffer with random start positions.
void func_80800000_chlagoonfish(Actor *actor)
{
    LagoonFish *fish;
    u32 i;
    f32 unk_0;
    f32 unk_1;
    actor_reallocAdditionalMem(actor, 0, actor->unk6C_0 * sizeof(LagoonFish));
    fish = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++, fish++) {
        ml_vec3f_copy(fish->pos, actor->position);
        unk_0 = rand_fBounded(-45.0f, 45.0f);
        unk_1 = rand_fBounded(180.0f, 360.0f);
        ml_translateAngleDist_3D(fish->pos, unk_0, unk_1, rand_fBounded(50.0f, 250.0f));
        fish->scale = rand_fBounded(actor->scale * 0.4f, actor->scale);
        fish->model_idx = rand_iBounded(0, 3);
        fish->target[0] = rand_fBounded(-400.0f, 400.0f);
        fish->target[1] = rand_fBounded(-400.0f, 400.0f);
        fish->target[2] = rand_fBounded(-400.0f, 400.0f);
        fish->speed = 400.0f;
    }
}

void func_808001A0_chlagoonfish(Actor *actor)
{
    s32 variant;
    variant = actor->unk74_7;
    if (variant < 0x33) {
        actor_mark_delete(actor);
    } else {
        actor->unk6C_0 = variant - 0x32;
        func_80800000_chlagoonfish(actor);
        func_80800A44_chlagoonfish(actor, 1);
        LAGOONFISH_DATA(actor)->unkC = actor->scale * 600.0f;
        LAGOONFISH_DATA(actor)->unk1C = _subaddiesect_entrypoint_1(actor);
    }
}

void func_80800240_chlagoonfish(Actor *actor)
{
    actor_reallocAdditionalMem(actor, 0, 0);
}

void func_80800264_chlagoonfish(Actor *actor)
{
    func_80800240_chlagoonfish(actor);
}

void func_80800284_chlagoonfish(Actor *actor)
{
    func_80102B6C(actor, 2.0f);
    func_80102B2C(actor, 2.0f);

    if ((func_8010B990(actor, 0x500106) & 0x24) && actor->unk70_10 != 2) {
        func_80800A44_chlagoonfish(actor, 2);
    }
}

s32 func_808002F8_chlagoonfish(Actor *actor)
{
    f32 pos[3];
    s32 route_idx;

    func_800EEC30(pos, actor->rotation[0], actor->rotation[1], 200.0f);
    ml_vec3f_add(pos, actor->position);
    route_idx = func_800CC338(pos, actor->unk70_25 - 1,
                              actor->unk70_4 - 1);

    if (route_idx != -1) {
        actor->unk70_4 = route_idx + 1;
        return 1;
    }

    return 0;
}

// func_8080038C_chlagoonfish
void chlagoonfish_update(Actor *actor)
{
    LagoonFish *fish;
    f32 player_vec[3];
    f32 player_speed;
    f32 unk_0;
    s32 parity;
    u32 i;
    f32 steer[3];
    f32 angle_diff;
    f32 target_dir[3];

    if (actor_getAdditionalMem(actor, 0) == NULL) {
        func_80800000_chlagoonfish(actor);
    }

    switch (actor->unk70_10) {
        case 1:
            func_80800284_chlagoonfish(actor);
            if (!func_808002F8_chlagoonfish(actor)) {
                func_80800A44_chlagoonfish(actor, 2);
            } else if (LAGOONFISH_DATA(actor)->unkC > 600.0f * actor->scale) {
                LAGOONFISH_DATA(actor)->unkC -= 5.0f * actor->scale;
            }
            if (rand_f() < 0.2f) {
                actor->unk50 += rand_fBounded(-15.0f, 15.0f);
            }
            if (rand_f() < 0.2f) {
                actor->unk54 += rand_fBounded(-15.0f, 15.0f);
            }
            break;
        case 2:
            actor->unk54 = func_800F1DF4(actor->position, LAGOONFISH_DATA(actor)->unk0);
            actor->unk50 = func_800F1828(actor->position, LAGOONFISH_DATA(actor)->unk0);
            func_80800284_chlagoonfish(actor);
            if (position_isWithinRangeOf(LAGOONFISH_DATA(actor)->unk0, 200.0f, actor->position)) {
                if (func_808002F8_chlagoonfish(actor)) {
                    func_80800A44_chlagoonfish(actor, 1);
                }
            } else if (LAGOONFISH_DATA(actor)->unkC > 600.0f * actor->scale) {
                LAGOONFISH_DATA(actor)->unkC -= 15.0f * actor->scale;
            }
    }

    unk_0 = time_getDelta();
    parity = globalTimer_getTimeMasked(1);
    fish = actor_getAdditionalMem(actor, 0);
    activePlayer_get_velocity_vec3f(player_vec);
    player_speed = mlAbsF(player_vec[0]) + mlAbsF(player_vec[1]) + mlAbsF(player_vec[2]);
    activePlayer_getCoords(player_vec);
    for (i = 0; i < actor->unk6C_0; i++) {
        ml_translateAngleDist_3D(fish->pos, fish->rot[0], fish->rot[1], fish->speed * unk_0);

        if ((parity && (i & 1)) || (!parity && !(i & 1))) {
            if (position_isWithinRangeOf(fish->pos, player_speed * 0.5f, player_vec)) {
                func_800F18FC(player_vec, fish->pos, steer);
                if (fish->speed < 400.0f * actor->scale) {
                    fish->speed += 50.0f * actor->scale;
                }
            } else {
                ml_vec3f_sum(target_dir, actor->position, fish->target);
                func_800F18FC(fish->pos, target_dir, steer);
                if (fish->speed > 400.0f * actor->scale) {
                    fish->speed -= 50.0f * actor->scale;
                }
            }
            if (rand_f() < 0.02f) {
                fish->target[0] = rand_fBounded(-400.0f, 400.0f);
                fish->target[1] = rand_fBounded(-400.0f, 400.0f);
                fish->target[2] = rand_fBounded(-400.0f, 400.0f);
            }
            angle_diff = mlDiffDegF(steer[1], fish->rot[1]);
            if (angle_diff > 1.0f) {
                if (fish->rot[2] < 8.0f) {
                    fish->rot[2] += 2.0f;
                }
                fish->rot[1] += fish->rot[2] * 0.5f;
                fish->rot[2] *= 0.9f;
            } else if (angle_diff < -1.0f) {
                if (-8.0f < fish->rot[2]) {
                    fish->rot[2] -= 2.0f;
                }
                fish->rot[1] += fish->rot[2] * 0.5f;
                fish->rot[2] *= 0.9f;
            }
            angle_diff = mlDiffDegF(steer[0], fish->rot[0]);
            if (angle_diff > 1.0f) {
                if (fish->rot[0] < 10.0f) {
                    fish->rot[0] += 1.0f;
                }
            } else if (angle_diff < -1.0f) {
                if (-10.0f < fish->rot[0]) {
                    fish->rot[0] -= 1.0f;
                }
            }
        }

        fish++;
    }
}

void func_80800908_chlagoonfish(Actor *actor, GraphicsBuffers *param_1)
{
    s32 i;
    LagoonFish *fish;
    void *models[3];

    fish = actor_getAdditionalMem(actor, 0);
    if (fish != NULL) {
        for (i = 0; i < 3; i++) {
            models[i] = asset_load(actor->unk0->unk14 + i);
        }
        for (i = 0; i < actor->unk6C_0; i++, fish++) {
            if (models[fish->model_idx] != NULL) {
                modelRender_setDepthMode(1);
                func_800DE448(fish->pos, fish->rot, fish->scale, NULL,
                              models[fish->model_idx]);
            }
        }
    }
}

void func_808009FC_chlagoonfish(Actor *actor)
{
    ml_vec3f_copy(LAGOONFISH_DATA(actor)->unk0, func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1));
}

void func_80800A44_chlagoonfish(Actor *actor, s32 state)
{
    func_80101FDC(actor, state);
    switch (state) {
        case 1:
            actor->unk54 = actor->rotation[1] + rand_fBounded(-90.0f, 90.0f);
            actor->unk50 = actor->rotation[0] + rand_fBounded(-90.0f, 90.0f);
            break;
        case 2:
            func_808009FC_chlagoonfish(actor);
    }
}

// func_80800AE0_chlagoonfish
s32 chlagoonfish_eventHandler(Actor *actor, s32 msg, s32 arg)
{
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        if (D_8012762C == LEVEL_15_TERRYDACTYLAND) {
            func_80103140(actor, ASSET_698_MODEL_TDL_FISH, actor->unk0->unk16);
        }
    } else {
        return 0;
    }
    return 1;
}

ActorData* chlagoonfish_entrypoint_0(void)
{
    return &D_80800B70_chlagoonfish;
}
