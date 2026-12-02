#include "ch/boxingglove.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
} BoxinggloveData;

#define BOXINGGLOVE_DATA(a) ((BoxinggloveData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 radius;
} BoxingGlovePost;

void func_808002E0_chboxingglove(Actor* arg0, s32 state);
s32 func_808004F8_chboxingglove(Actor* arg0);
s32 func_80800544_chboxingglove(Actor* arg0, f32* pos);
void func_80800630_chboxingglove(Actor* arg0);

void func_80800018_chboxingglove(Actor* arg0);
void func_80800168_chboxingglove(Actor* arg0);
void func_808001CC_chboxingglove(Actor* arg0);
void func_808002AC_chboxingglove(Actor* arg0);

ActorAnimation D_808006E0_chboxingglove[5] = {{0.0f, 0, 0}, {1.5f, ASSET_20B_ANIM_BOXING_GLOVE_PUNCH, 68}, {1.5f, ASSET_20B_ANIM_BOXING_GLOVE_PUNCH, 68}, {1.5f, ASSET_20B_ANIM_BOXING_GLOVE_PUNCH, 2}, {1.5f, ASSET_20B_ANIM_BOXING_GLOVE_PUNCH, 68}};
ActorData D_80800708_chboxingglove = {MARKER_1B4_BOXING_GLOVE, PROP_13E_BOXING_GLOVE, ASSET_776_MODEL_WW_BOXING_GLOVE, 1, D_808006E0_chboxingglove, func_80800018_chboxingglove, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{769, 36}}, NULL, NULL, 0x40, 0, func_80800168_chboxingglove,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80800750_chboxingglove = {MARKER_1AD_BOXING_GLOVE_MOLEHILL, PROP_36E_BOXING_GLOVE_MOLEHILL, ASSET_629_MODEL_MOLEHILL, 1, NULL, func_808001CC_chboxingglove, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2052}}, NULL, NULL, 0, 0, func_808002AC_chboxingglove,
    actor_new, {{-32768, 2}}, NULL, NULL};
s16 D_80800798_chboxingglove[4] = {19, SFX_4D2_UNKNOWN, 0, 0};
s16 D_808007A0_chboxingglove[8] = {19, SFX_508_BOXING_GLOVE_PUNCH, 24, 0, 0, 0, 0, 0};

ActorData* chboxingglove_entrypoint_0(void)
{
    return &D_80800708_chboxingglove;
}
ActorData* chboxingglove_entrypoint_1(void)
{
    return &D_80800750_chboxingglove;
}

void func_80800018_chboxingglove(Actor* arg0)
{
    f32 playerPos[3];

    switch (arg0->unk70_10) {
        case 1:
            if (!func_808004F8_chboxingglove(arg0)) {
                if ((!func_8008FF18() && func_8010D248()) || !arg0->unk64_20) {
                    if (timer_reachedZero_dupe(&arg0->unk58)) {
                        func_8010D254(playerPos);
                        if (playerPos[1] < BOXINGGLOVE_DATA(arg0)->unk10 + 500.0f || !arg0->unk64_20) {
                            func_808002E0_chboxingglove(arg0, 2);
                        }
                    }
                }
            }
            break;

        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_808002E0_chboxingglove(arg0, 3);
            }
            break;

        case 3:
            if (func_80101DDC(arg0)) {
                func_808002E0_chboxingglove(arg0, 4);
            }
            break;

        case 4:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_808002E0_chboxingglove(arg0, 1);
            }
            break;
    }
}

void func_80800168_chboxingglove(Actor* arg0)
{
    Actor* piston;
    s32 iter;

    arg0->unk64_16 = FALSE;
    arg0->unk58 = 1.0f;
    BOXINGGLOVE_DATA(arg0)->unk10 = arg0->position[1];
    piston = _subaddiefind_entrypoint_2(PROP_36E_BOXING_GLOVE_MOLEHILL, &iter);
    arg0->unk3C = piston->unk0;
    piston->unk3C = arg0->unk0;
    func_80800630_chboxingglove(arg0);
}

void func_808001CC_chboxingglove(Actor* arg0)
{
    s32 moving;

    moving = FALSE;
    switch (arg0->unk70_10) {
        case 2:
            timer_reachedZero_dupe(&arg0->unk58);
            arg0->position[1] = BOXINGGLOVE_DATA(arg0)->unk10 - ml_map_f(arg0->unk58, 0.0f, 1.5f, 0.0f, 70.0f);
            moving = TRUE;
            break;

        case 4:
            timer_reachedZero_dupe(&arg0->unk58);
            arg0->position[1] = BOXINGGLOVE_DATA(arg0)->unk10 - ml_map_f(arg0->unk58, 0.0f, 1.5f, 70.0f, 0.0f);
            moving = TRUE;
            break;
    }
    if (moving || (!moving && arg0->unk5F)) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, moving, D_80800798_chboxingglove);
    }
}

void func_808002AC_chboxingglove(Actor* arg0)
{
    arg0->unk64_16 = FALSE;
    BOXINGGLOVE_DATA(arg0)->unk10 = arg0->position[1];
    arg0->position[1] -= 70.0f;
    arg0->unk58 = 1.0f;
}

void func_808002E0_chboxingglove(Actor* arg0, s32 state)
{
    Actor* piston;
    f32 target[3];
    f32 playerPos[3];

    piston = actorList_getFromMarker(arg0->unk3C);
    switch (state) {
        case 1:
            arg0->unk58 = rand_fBounded(2.0f, 3.0f);
            func_80102424(arg0, 1);
            func_80101FDC(piston, state);
            piston->unk64_16 = FALSE;
            break;

        case 2:
            if (arg0->unk64_20) {
                func_8010D09C(character_getActiveIndex(), target, 1.5f);
                if (!func_80800544_chboxingglove(arg0, target)) {
                    func_8010D254(target);
                    if (!func_80800544_chboxingglove(arg0, target)) {
                        return;
                    }
                }
                arg0->position[0] = piston->position[0] = target[0];
                arg0->position[2] = piston->position[2] = target[2];
            } else {
                arg0->unk64_20 = TRUE;
            }
            arg0->unk58 = 1.5f;
            piston->unk58 = 1.5f;
            func_80102424(arg0, state);
            func_80101FDC(piston, state);
            piston->unk64_16 = TRUE;
            break;

        case 3:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808007A0_chboxingglove);
            func_80102424(arg0, state);
            func_80101FDC(piston, state);
            actor_enableCollision(arg0);
            arg0->unk64_16 = TRUE;
            func_8010D254(playerPos);
            func_800F1E6C(playerPos, arg0->position, &arg0->rotation[1]);
            break;

        case 4:
            piston->unk58 = arg0->unk58 = 1.5f;
            func_80102424(arg0, state);
            func_80101FDC(piston, state);
            actor_disableCollision(arg0);
            arg0->unk64_16 = FALSE;
            func_808004F8_chboxingglove(arg0);
            break;
    }
}

s32 func_808004F8_chboxingglove(Actor* arg0)
{
    if (flag_getValue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_0_ALL_PATCHES_BURST)) {
        actor_mark_delete(arg0);
        actorMarker_mark_delete(arg0->unk3C);
        return TRUE;
    }
    return FALSE;
}

s32 func_80800544_chboxingglove(Actor* arg0, f32* pos)
{
    f32 top[3];
    f32 bottom[3];
    f32 hit[3];
    s32 pad[2];
    BoxingGlovePost* posts;
    s32 i;

    posts = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 4; i++) {
        if (ml_vec3f_within_horizontal_distance(pos, posts[i].radius, posts[i].position)) {
            return FALSE;
        }
    }
    ml_vec3f_copy(top, pos);
    ml_vec3f_copy(bottom, pos);
    top[1] = BOXINGGLOVE_DATA(arg0)->unk10 + 200.0f;
    bottom[1] = BOXINGGLOVE_DATA(arg0)->unk10 - 50.0f;
    return mapModel_intersectLine(top, bottom, hit, arg0->unk14) ? TRUE : FALSE;
}

void func_80800630_chboxingglove(Actor* arg0)
{
    Actor* found[4];
    s32 count;
    s32 i;
    BoxingGlovePost* posts;

    posts = actor_getAdditionalMem(arg0, 0);
    count = _subaddiefind_entrypoint_4(PROP_34D_SPOTLIGHT, found, 4);
    for (i = 0; i < count; i++) {
        ml_vec3f_copy(posts[i].position, found[i]->position);
        posts[i].radius = found[i]->scale * 150.0f;
    }
}
