#include "core2/actorplayer.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} Unk80136F50;

typedef struct {
    /* 0x00 */ s32 list[8];
    /* 0x20 */ s32 count;
    /* 0x24 */ s32 index;
} Unk80136F68;

Unk80136F50 D_80136F50;
s32 D_80136F60;
s32 D_80136F64;
Unk80136F68 D_80136F68;

s32 func_8010C500(Actor* arg0)
{
    if (arg0->unk70_25 == 0) {
        return TRUE;
    }
    return func_800CC338(D_80136F50.position, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1;
}

s32 func_8010C550(Actor* arg0, s32 arg1)
{
    f32 sp1C[3];

    if (arg0->unk70_25 == 0) {
        return TRUE;
    }
    character_getCoords(arg1, sp1C);
    return func_800CC338(sp1C, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1;
}

int func_8010C5C0(Actor* arg0, f32 arg1)
{
    if (arg0->unk70_25 == 0) {
        return TRUE;
    }
    return D_80136F50.position[1] < arg0->position[1] + arg1
        && arg0->position[1] - arg1 < D_80136F50.position[1]
        && func_800CC338(D_80136F50.position, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1;
}

int func_8010C668(Actor* arg0, f32* arg1, f32 arg2, f32 arg3)
{
    if (arg0->unk70_25 == 0) {
        return TRUE;
    }
    return D_80136F50.position[1] < arg1[1] + arg2
        && arg1[1] + arg3 < D_80136F50.position[1]
        && func_800CC338(D_80136F50.position, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1;
}

s32 func_8010C710(Actor* arg0)
{
    f32 diff[3];

    ml_getdiff_vec3f(diff, arg0->position, D_80136F50.position);
    return ml_vec3f_dot_product(diff, diff);
}

s32 func_8010C754(Actor* arg0)
{
    return sqrtf(func_8010C710(arg0));
}

void func_8010C788(f32* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    s32 active;
    s32 i;

    active = character_getActiveIndex();
    arg3 -= 30.0f;
    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
        i = _character_findCharOfTransform(TRANSFORM_A_BANJO);
        if (i >= 0) {
            func_800F4EC8(i, arg0, arg1, arg2, arg3);
        }
    }
    func_800F4EC8(active, arg0, arg1, arg2, arg3);
}

void func_8010C820(Actor* arg0, s32 arg1, s32 arg2)
{
    func_8010C788(arg0->position, arg1, 0.0f, arg2 + 30);
}

void func_8010C878(Actor* arg0, f32* arg1, f32 arg2)
{
    f32 x;
    f32 y;
    f32 z;

    x = arg0->unk8A * arg0->scale;
    y = arg0->unk88 * arg0->scale;
    z = arg0->scale * arg0->unk60_0 * arg2;
    if (arg0->unk60_0 != 0) {
        func_8010C788(arg1, x, y, z);
    }
}

void func_8010C908(Actor* arg0, f32* arg1)
{
    func_8010C878(arg0, arg1, func_8010A40C(arg0));
}

void func_8010C93C(Actor* arg0, f32* arg1, f32 arg2)
{
    func_8010C878(arg0, arg1, arg2);
}

void func_8010C964(Actor* arg0)
{
    f32 sp24[3];
    s32 pad;
    f32 sp1C;

    sp1C = func_80103F38(arg0, sp24);
    func_8008FB58(sp24, 0.0f, func_8010A40C(arg0) * sp1C);
}

s32 func_8010C9B0(f32 arg0[3], s32 arg1)
{
    if (D_80136F50.unkE == 0) {
        return FALSE;
    }
    return position_isWithinRangeOf(arg0, arg1, D_80136F50.position);
}

s32 func_8010C9FC(f32 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    if (D_80136F50.unkE == 0) {
        return FALSE;
    }
    return func_800F00A4(arg0, arg1, arg2, arg3, D_80136F50.position);
}

s32 func_8010CA74(f32* arg0, s32 arg1)
{
    if (D_80136F50.unkE == 0) {
        return FALSE;
    }
    return ml_vec3f_within_horizontal_distance(arg0, arg1, D_80136F50.position);
}

s32 func_8010CAC0(f32* arg0, s32 arg1)
{
    if (D_80136F50.unkC == 0) {
        return FALSE;
    }
    return position_isWithinRangeOf(arg0, arg1, D_80136F50.position);
}

s32 func_8010CB0C(f32 arg0[3], s32 arg1, s32 arg2, s32 arg3)
{
    if (D_80136F50.unkC == 0) {
        return FALSE;
    }
    return func_800F00A4(arg0, arg1, arg2, arg3, D_80136F50.position);
}

s32 func_8010CB84(f32* arg0, s32 arg1)
{
    if (D_80136F50.unkC == 0) {
        return FALSE;
    }
    return ml_vec3f_within_horizontal_distance(arg0, arg1, D_80136F50.position);
}

f32 func_8010CBD0(s32 arg0, f32 arg1[3])
{
    character_getCoords(arg0, arg1);
    arg1[1] += 60.0f;
    return 90.0f;
}

s32 func_8010CC10(f32 arg0[3], f32 arg1)
{
    s32 i;
    f32 range;
    f32 sp34[3];

    D_80136F68.count = 0;
    D_80136F68.index = 0;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (func_800F6438(i)) {
            range = func_8010CBD0(i, sp34);
            if (position_isWithinRangeOf(arg0, arg1 + range, sp34)) {
                D_80136F68.list[D_80136F68.count] = i;
                D_80136F68.count++;
            }
        }
    }
    return D_80136F68.count;
}

void func_8010CCE0(void)
{
    D_80136F68.index = 0;
}

s32 func_8010CCEC(void)
{
    if (D_80136F68.index >= D_80136F68.count) {
        return -1;
    }
    return D_80136F68.list[D_80136F68.index++];
}

f32 func_8010CD28(Actor* arg0)
{
    return func_800F1DF4(arg0->position, D_80136F50.position);
}

f32 func_8010CD50(Actor* arg0, u32 arg1)
{
    f32 sp1C[3];

    character_getCoords(arg1, sp1C);
    return func_800F1DF4(arg0->position, sp1C);
}

int func_8010CD88(Actor* arg0, f32 arg1, f32 arg2)
{
    f32 sp20[2];

    func_8010CE28(arg0, sp20);
    sp20[0] = mlAbsF(ml_absNormalizeAngle_f(arg0->rotation[0] - sp20[0]));
    return mlAbsF(ml_absNormalizeAngle_f(arg0->rotation[1] - sp20[1])) < arg2 && sp20[0] < arg1;
}

void func_8010CE28(Actor* arg0, f32* arg1)
{
    func_800F18FC(arg0->position, D_80136F50.position, arg1);
    arg1[0] = 360.0f - arg1[0];
}

s32 func_8010CE70(Actor* arg0, s32 arg1, s32 arg2)
{
    return func_80102844(arg0, arg1, arg2, D_80136F50.position);
}

void func_8010CEAC(Actor* arg0)
{
    f32 sp1C[3];

    func_8010D600(sp1C);
    arg0->unk54 = func_80102D78(arg0, sp1C);
    func_80102BF8(arg0, 0.1f, 4.0f, 180.0f);
}

s32 func_8010CEF8(Actor* arg0, s32 arg1)
{
    f32 sp54[3];
    s32 active;
    s32 count;
    s32 i;

    active = character_getActiveIndex();
    count = func_800F57C0(active);
    for (i = 0; i < count; i++) {
        if (func_800F0008(arg0->position, arg1, sp54, func_800F5794(active, sp54, i))) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_8010CFBC(f32* arg0, s32 arg1, s32 arg2)
{
    s32 active;
    s32 count;
    f32 sp54[3];
    s32 i;
    f32 sp44[3];

    active = character_getActiveIndex();
    count = func_800F57C0(active);
    ml_vec3f_copy(sp44, arg0);
    sp44[1] += arg1;
    for (i = 0; i < count; i++) {
        if (func_800F0008(sp44, arg2, sp54, func_800F5794(active, sp54, i))) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_8010D09C(s32 arg0, f32* arg1, f32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];
    f32 inv;

    inv = 1.0f / time_getDelta();
    character_getCoords(arg0, sp28);
    func_800F5A2C(arg0, 8, sp34);
    ml_getdiff_vec3f(sp1C, sp28, sp34);
    ml_vec3f_apply_scale(sp1C, arg2 * inv);
    ml_vec3f_sum(arg1, sp28, sp1C);
}

void func_8010D12C(s32 arg0, f32* arg1, f32 arg2, s32 arg3)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 inv;

    inv = 1.0f / time_getDelta();
    character_getCoords(arg0, sp38);
    func_800F5A2C(arg0, 8, sp44);
    func_800F5A2C(arg0, arg3, sp20);
    ml_vec3f_subtract(sp20, sp38);
    ml_getdiff_vec3f(sp2C, sp38, sp44);
    ml_vec3f_apply_scale(sp2C, arg2 * inv);
    ml_vec3f_sum(arg1, sp38, sp2C);
    ml_vec3f_add(arg1, sp20);
}

void func_8010D1E8(void)
{
    activePlayer_getCoords(D_80136F50.position);
    D_80136F50.unkC = func_80090128();
    D_80136F50.unkE = func_80090150();
    D_80136F60 = activePlayer_getTransformation();
    D_80136F64 = func_8008FF6C();
}

s32 func_8010D23C(void)
{
    return D_80136F50.unkC;
}

s32 func_8010D248(void)
{
    return D_80136F50.unkE;
}

void func_8010D254(f32* arg0)
{
    ml_vec3f_copy(arg0, D_80136F50.position);
}

s32 func_8010D278(void)
{
    return D_80136F60;
}

s32 func_8010D284(void)
{
    return D_80136F64;
}

s32 func_8010D290(s32 arg0)
{
    s32 active;
    s32 i;

    active = character_getActiveIndex();
    if (active == -1) {
        return -1;
    }
    if (func_800F6438(active) && !character_includedInTransformMask(active, arg0)) {
        return active;
    }
    for (i = 0; i < 8; i++) {
        if (i == active) {
            continue;
        }
        if (func_800F6438(i) && !character_includedInTransformMask(i, arg0)) {
            return i;
        }
    }
    return -1;
}

s32 func_8010D350(f32 arg0[3], f32 arg1[3], f32 arg2, s32 arg3)
{
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 sp78[3];
    s32 pad;
    f32 var_f24;
    s32 i;

    ml_vec3f_copy(sp90, arg0);
    ml_vec3f_copy(sp84, arg1);
    var_f24 = 120.0f;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (func_800F6438(i) && i != arg3) {
            character_getCoords(i, sp9C);
            var_f24 += arg2 * 2;
            sp9C[1] -= arg2;
            if (func_800F0734(sp90, sp84, sp9C, 55.0f + arg2, var_f24, sp78, sp78)) {
                return i;
            }
        }
    }
    return -1;
}

// Nearest player in the cone from origin, or -1.
s32 func_8010D490(f32 *origin, f32 *dir, f32 unk_0, f32 unk_1, s32 skip_player)
{
    s32 best;
    f32 unk_2;
    f32 pos[3];
    f32 to_player[3];
    f32 dist;
    f32 best_dist;
    s32 i;
    f32 dir_copy[3];
    ml_vec3f_copy(dir_copy, dir);
    // Matching: dead reassignment needed for the match.
    dir = &dist;
    unk_2 = func_800F0C68(origin, dir_copy, unk_0, unk_1);
    best = -1;
    best_dist = 1e+08f;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (func_800F6438(i) && i != skip_player) {
            func_800F5BF0(i, pos);
            ml_getdiff_vec3f(to_player, pos, origin);
            dist = ml_vec3f_magnitude_sq(to_player);
            if (dist < best_dist && func_800F0BD0(to_player, dir_copy, unk_0, unk_2)) {
                best = i;
                best_dist = dist;
            }
        }
    }
    if (best == -1)
        return -1;
    return best;
}

// func_8010D5DC
s32 actor_sendGotoDone(Unk80132ED0 *arg0,s32 arg1)
{
    return event_sendToActorByMarker(arg0,EVENT_32_PLAYER_GOTO_DONE,arg1);
}

void func_8010D600(f32* arg0)
{
    if (func_8010D23C()) {
        activePlayer_getCoords(arg0);
    } else {
        viewport_getPosition_vec3f(arg0);
    }
}

void func_8010D640(f32 arg0[3])
{
    if (func_8010D23C() && !func_800DB9B0()) {
        activePlayer_getCoords(arg0);
    } else {
        viewport_getPosition_vec3f(arg0);
    }
}

void func_8010D690(Actor* arg0)
{
    f32 sp24[3];
    s32 pad;
    f32 sp1C;

    sp1C = func_80103F38(arg0, sp24);
    func_8010D6E0(arg0, sp24, 0.0f, func_8010A40C(arg0) * sp1C);
}

void func_8010D6E0(Actor* arg0, f32* arg1, f32 arg2, f32 arg3)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i) && (!func_800F682C(i) || func_80109EE0(arg0, 1))) {
            func_800F4F34(i, arg1, arg2, arg3);
        }
    }
}
