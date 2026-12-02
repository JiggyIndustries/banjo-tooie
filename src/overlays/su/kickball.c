#include "common.h"
#include "core2/sfx/source.h"
#include "core2/huditem.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/baddiemem.h"
#include "core2/actoranctrl.h"
#include "core2/anctrl.h"
#include "core2/rand.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} KickballData;

#define KICKBALL_DATA(a) ((KickballData *) (a)->actorData)

// The additional memory of the controller.
typedef struct {
    /* 0x00 */ f32 sound_timer[2];
    /* 0x08 */ u8 pad8[0x2];
    /* 0x0A */ u8 unkA[4];
    /* 0x0E */ u8 padE[0x2];
    /* 0x10 */ Unk80132ED0 *unk10[4];
    /* 0x20 */ s32 scores[4];
    /* 0x30 */ u8 unk30[4];
    /* 0x34 */ u8 unk34[4];
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 arena;
} KickballMem;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8[3];
    /* 0x14 */ f32 unk14;
} KickballBallMem;

extern CollisionTri *func_800BF340(f32 *, f32 *, f32 *, s32, f32);
typedef struct {
    f32 value[3];
} KickBallVector;
float sukickball_entrypoint_15(s32 slot);

void func_80800000_sukickball(Unk80132ED0 *actor, GraphicsBuffers *unused, f32 *position, f32 scale)
{
    f32 rotation[3] = {0.0f, 0.0f, 0.0f};
    modelRender_setDepthMode(3);
    func_800DE448(position, rotation, scale, NULL, actor_getModel(actor));
}

Vec3f D_8080120C_sukickball = {0.0f, 0.0f, 0.0f};
s32 D_80801218_sukickball[4] = {0x4, 0x2, 0x1, 0x3};
KickBallVector D_80801228_sukickball = {{0.0f, 0.0f, 0.0f}};
f32 D_80801234_sukickball[7] = {2.7e+02f, 9e+01f, 1.8e+02f, 0.0f, 0.0f, 0.0f, 0.0f};

void sukickball_entrypoint_0(Actor *actor, GraphicsBuffers *unk_1)
{
    KickballBallMem *data;
    Vec3f rotation;
    s32 blend;
    f32 spawn_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    // Matching: empty loop is needed for the match.
    do {
    } while (0);
    rotation = D_8080120C_sukickball;
    rotation.f[0] = actor->rotation[0];
    rotation.f[1] = 0.0f;
    rotation.f[2] = actor->rotation[2];
    modelRender_setPreDrawCallback((void (*)(void *)) actor_predrawMethod, actor);
    // Matching: `(*actor).` is needed for the match, not `actor->`.
    blend = (s32) (ml_cos_deg(data->unk14) * (u32) (*actor).alpha);
    if (blend < 0) {
        blend = -blend;
    }
    if (blend >= 97) {
        modelRender_setAppendageVisibility(3, 1);
        modelRender_setAlpha(blend);
        func_800DE448(actor->position, rotation.f, actor->scale, NULL,
                      func_8010347C(actor->unk0));
        if (func_800DF350()) {
            func_800DBEFC(func_80104130(), 4, data->unk8);
        }
    }
    if (blend < 160) {
        modelRender_setAppendageVisibility(3, 2);
        modelRender_setAlpha(actor->alpha - blend);
        func_800DE448(actor->position, rotation.f, actor->scale, NULL,
                      func_8010347C(actor->unk0));
        if (func_800DF350()) {
            func_800DBEFC(func_80104130(), 5, data->unk8);
        }
    }
    if (func_800DF350()) {
        spawn_pos[0] = actor->position[0];
        spawn_pos[1] = actor->position[1] - 30.0f;
        spawn_pos[2] = actor->position[2];
        func_80800000_sukickball(actor->unk3C, unk_1, spawn_pos, 0.4f);
    }
}

void sukickball_entrypoint_1(Actor *actor, GraphicsBuffers *unk_1)
{
    modelRender_setAppendageVisibility(1, D_80801218_sukickball[actor->unk6C_0]);
    actor_draw(actor, unk_1);
    if (actor->unk7C_12) {
        func_80800000_sukickball(actor->unk3C, unk_1, actor->position, 0.5f);
    }
}

void sukickball_entrypoint_2(Actor *actor, f32 unk_1, f32 unk_2)
{
    KickballBallMem *data;

    data = actor_getAdditionalMem(actor, 0);
    if (KICKBALL_DATA(actor)->unkC > 0.5f) {
        if (func_801022E4(actor) == 0x63) {
            anctrl_setIndex(func_80104248(actor), ASSET_1D7_ANIM_STONY_RUN);
            anctrl_start(func_80104248(actor));
        }
        func_80101CDC(actor,
                      ml_map_f(KICKBALL_DATA(actor)->unkC, unk_1, unk_2, 1.0f, 0.5f));
    } else if (func_801022E4(actor) != 0x63) {
        anctrl_setIndex(func_80104248(actor), ASSET_63_ANIM_BSSTONEHEAD_IDLE);
        func_80101CDC(actor, 8.0f);
        anctrl_start(func_80104248(actor));
    }
    if (data->unk4 <= 0.0f && (func_80101E14(actor, 0.5f) || func_80101E14(actor, 0.0f))) {
        sfx_playFadeShorthand(0xE627D000 + SFX_4AE_STEP, actor->position, 0x3E800640);
        data->unk4 = 1.0f;
    }
}

// Returns the arena id for the current map.
s32 sukickball_entrypoint_3(void)
{
    switch (map_getCurrent()) {
        case 0xC6:
        case 0x12E:
            return 0;
        case 0xC8:
        case 0x12F:
            return 1;
        case 0xC9:
        case 0x130:
            return 2;
        case 0x17F:
        case 0x180:
            return 4;
        case 0xBB:
            return 3;
    }
    return 0;
}

// Sets the goal-line coordinate and clamps the other axis; random if out of range.
void sukickball_entrypoint_4(s32 goal, f32 *pos)
{
    pos[1] = 0.0f;
    switch (goal) {
        case 0:
            pos[0] = 846.0f;
            if (pos[2] < -108.0f || pos[2] > 108.0f)
                pos[2] = rand_fBounded(-108.0f, 108.0f);
            break;
        case 2:
            if (pos[0] < -108.0f || pos[0] > 108.0f)
                pos[0] = rand_fBounded(-108.0f, 108.0f);
            pos[2] = 846.0f;
            break;
        case 1:
            pos[0] = -846.0f;
            if (pos[2] < -108.0f || pos[2] > 108.0f)
                pos[2] = rand_fBounded(-108.0f, 108.0f);
            break;
        case 3:
            if (pos[0] < -108.0f || pos[0] > 108.0f)
                pos[0] = rand_fBounded(-108.0f, 108.0f);
            pos[2] = -846.0f;
    }
}

// Clamps the ball to the arena walls and bounces it off obstacles; returns 1 if moved.
s32 sukickball_entrypoint_5(Actor *actor, f32 *prev_pos)
{
    f32 hit[3];
    f32 delta[3];
    f32 pos[3];
    s32 clamped = 0;
    f32 unused;
    f32 push[3];

    ml_getdiff_vec3f(delta, actor->position, prev_pos);
    ml_vec3f_copy(pos, actor->position);
    if (func_800BF340(prev_pos, pos, hit, 0x20020, 30.0f)) {
        func_800EFDE8(push, delta, hit);
        push[1] = 0.0f;
        ml_vec3f_getVectorOfMagnitude(push, push, 5.0f);
        ml_vec3f_sum(actor->position, pos, push);
        ml_vec3f_copy(prev_pos, actor->position);
        return 1;
    }
    if (actor->position[2] > 690.0f) {
        if (actor->position[0] > -159.0f && actor->position[0] < 159.0f) {
            if (actor->position[2] > 822.0f) {
                clamped = 1;
                actor->position[2] = 816.0f;
            }
        } else {
            actor->position[2] = 690.0f;
            clamped = 1;
        }
    }
    if (actor->position[2] < -696.0f) {
        if (actor->position[0] > -159.0f && actor->position[0] < 159.0f) {
            if (actor->position[2] < -822.0f) {
                clamped = 1;
                actor->position[2] = -816.0f;
            }
        } else {
            clamped = 1;
            actor->position[2] = -690.0f;
        }
    }
    if (actor->position[0] < -696.0f) {
        if (actor->position[2] < 159.0f && actor->position[2] > -159.0f) {
            if (actor->position[0] < -822.0f) {
                clamped = 1;
                actor->position[0] = -816.0f;
            }
        } else {
            clamped = 1;
            actor->position[0] = -690.0f;
        }
    }
    if (actor->position[0] > 696.0f) {
        if (actor->position[2] > -159.0f && actor->position[2] < 159.0f) {
            if (actor->position[0] > 822.0f) {
                clamped = 1;
                actor->position[0] = 816.0f;
            }
        } else {
            actor->position[0] = 690.0f;
            clamped = 1;
        }
    }
    if (clamped) {
        ml_vec3f_copy(actor->position, prev_pos);
    }
    return clamped;
}

s32 sukickball_entrypoint_6(Actor *actor, s32 slot)
{
    return ((KickballMem *) actor_getAdditionalMem(actor, 0))->unkA[slot] == 2;
}

s32 sukickball_entrypoint_7(Actor *actor, s32 slot)
{
    return ((KickballMem *) actor_getAdditionalMem(actor, 0))->unkA[slot] == 1;
}

Unk80132ED0 *sukickball_entrypoint_8(Actor *actor, s32 slot)
{
    KickballMem *data = actor_getAdditionalMem(actor, 0);

    return data->unk10[slot];
}

// Applies a score event to a team and plays the goal sound.
void sukickball_entrypoint_9(Actor *actor, s32 team, s32 event)
{
    KickballMem *data;
    s32 goal_sound;
    data = actor_getAdditionalMem(actor, 0);
    goal_sound = 0;
    if (4 == (s32) actor->unk70_10) {
        switch (event) {
            case 1:
                data->scores[team] += 2;
                if ((!team && data->arena != 4) ||
                    (data->arena == 4 && rand_percentChance(0.5f))) {
                    goal_sound = 2;
                } else {
                    goal_sound = 1;
                }
                break;
            case 5:
                data->scores[team] += 4;
                if ((!team && data->arena != 4) ||
                    (data->arena == 4 && rand_percentChance(0.5f))) {
                    goal_sound = 2;
                } else {
                    goal_sound = 1;
                }
                break;
            case 2:
                data->scores[team]--;
                if (data->scores[team] < 0) {
                    data->scores[team] = 0;
                }
                if ((!team && data->arena != 4) ||
                    (data->arena == 4 && rand_percentChance(0.5f))) {
                    goal_sound = 1;
                } else {
                    goal_sound = 2;
                }
                break;
            case 4:
                data->scores[team] -= 2;
                if (data->scores[team] < 0) {
                    data->scores[team] = 0;
                }
                if ((!team && data->arena != 4) ||
                    (data->arena == 4 && rand_percentChance(0.5f))) {
                    goal_sound = 1;
                } else {
                    goal_sound = 2;
                }
        }
        switch (goal_sound) {
            case 1:
                if (data->sound_timer[0] <= 0.0f) {
                    sfx_playFadeShorthand(0x7FFF4000 + SFX_53A_CROWD_BOO, actor->position, 0x3E800640);
                    data->sound_timer[0] = 1.0f;
                }
                break;
            case 2:
                if (data->sound_timer[1] <= 0.0f) {
                    sfx_playFadeShorthand(0x7FFF4000 + SFX_53B_CROWD_CHEER, actor->position, 0x3E800640);
                    data->sound_timer[1] = 1.0f;
                }
        }
    }
}

void sukickball_entrypoint_10(Actor *actor, s32 slot, s32 value)
{
    KickballMem *data;
    data = actor_getAdditionalMem(actor, 0);
    data->unk34[slot] = value;
}

void sukickball_entrypoint_11(Actor *actor, s32 slot)
{
    ((KickballMem *) actor_getAdditionalMem(actor, 0))->unk34[slot] = 0;
}

int sukickball_entrypoint_12(Actor *actor, s32 slot)
{
    KickballMem *data;

    data = actor_getAdditionalMem(actor, 0);
    return data->unk34[slot];
}

// Pushes two overlapping balls apart; returns 1 if they overlapped.
int sukickball_entrypoint_13(f32 *ball_a, f32 *ball_b, f32 radius)
{
    KickBallVector diff;
    f32 saved_a[3];
    f32 saved_b[3];
    f32 b_y;
    f32 a_y;
    if (ml_vec3f_within_horizontal_distance(ball_a, radius, ball_b)) {
        diff = *&D_80801228_sukickball;
        b_y = ball_b[1];
        a_y = ball_a[1];
        ml_vec3f_copy(saved_a, ball_a);
        ml_vec3f_copy(saved_b, ball_b);
        if (ball_b[0] == ball_a[0] && ball_b[2] == ball_a[2]) {
            ball_b[0] += rand_fBounded(-5.0f, 5.0f);
            ball_b[2] += rand_fBounded(-5.0f, 5.0f);
        }
        diff.value[0] = ball_a[0] - ball_b[0];
        diff.value[1] = ball_a[1] - ball_b[1];
        diff.value[2] = ball_a[2] - ball_b[2];
        ml_vec3f_set_length(diff.value, radius * 1.1f);
        ml_getdiff_vec3f(ball_b, saved_a, diff.value);
        ml_vec3f_sum(ball_a, saved_b, diff.value);
        ball_b[1] = b_y;
        ball_a[1] = a_y;
        return 1;
    }
    return 0;
}

void sukickball_entrypoint_14(Actor *actor)
{
    actor->unk54 = func_80102D78(actor, KICKBALL_DATA(actor)->unk0);
    if (actor->unk70_10 == 3) {
        actor->unk54 = sukickball_entrypoint_15(actor->unk6C_0);
    }
    if (!func_80102CF4(actor, 8.0f)) {
        func_80102B2C(actor, 8.0f);
    }
}

float sukickball_entrypoint_15(s32 slot)
{
    return D_80801234_sukickball[slot];
}

// Writes the player start position for a goal.
void sukickball_entrypoint_16(s32 goal, f32 *pos)
{
    switch (goal) {
        case 0:
            pos[1] = 0.0f;
            pos[2] = 0.0f;
            pos[0] = 720.0f;
            return;
        case 2:
            pos[0] = 0.0f;
            pos[1] = 0.0f;
            pos[2] = 720.0f;
            return;
        case 1:
            pos[1] = 0.0f;
            pos[2] = 0.0f;
            pos[0] = -720.0f;
            return;
        case 3:
            pos[0] = 0.0f;
            pos[1] = 0.0f;
            pos[2] = -720.0f;
    }
}

// Places the players at their goals.
void sukickball_entrypoint_17(Actor *actor)
{
    s32 i;
    s32 unused;
    f32 pos[3];
    KickballMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (data->arena != 3) {
        for (i = 0; i < 4; i++) {
            if (sukickball_entrypoint_6(actor, i)) {
                sukickball_entrypoint_16(i, pos);
                func_800F8294(i, pos);
            }
        }
    }
}

// Sets up the HUD score items.
void sukickball_entrypoint_18(Actor *actor)
{
    KickballMem *data;
    data = actor_getAdditionalMem(actor, 0);
    switch (data->arena) {
        case 0:
        case 1:
        case 2:
            func_800D2748(0xC3, 0x2D);
            break;
        case 4:
            func_800D2748(0xC3, 0x1F);
    }
    func_800D2748(0xC4, 0x20);
    func_800D2748(0xC5, 0x21);
    func_800D2748(0xC6, 0x22);
}

// Updates the HUD score items.
void sukickball_entrypoint_19(Actor *actor, s32 unk_1, s32 count)
{
    KickballMem *data;
    s32 i;
    s32 item_id;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < count; i++) {
        item_id = i + 0xC3;
        if (data->unk38 == 0) {
            func_800D2770(item_id, 0);
        } else {
            func_800D24E8(item_id, data->scores[i], 0);
        }
        if (unk_1 && data->unk30[i])
            func_800D28A0(item_id);
    }
    data->unk38 = 1;
}
