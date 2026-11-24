#include "ch/cablespark.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[0xF];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
} CableSparkData;

typedef struct {
    /* 0x00 */ f32 f[2];
} CableSparkRange;

#define CABLESPARK_DATA(a) ((CableSparkData*)(a)->actorData)

void func_80800590_chcablespark(Actor* arg0, f32 rotation[3]);
void func_80800668_chcablespark(Actor* arg0);
s32 func_808007B8_chcablespark(Actor* arg0);
s32 func_80800828_chcablespark(Actor* arg0);
void func_808008BC_chcablespark(Actor* arg0);
s32 func_80800970_chcablespark(Actor* arg0);
void func_80800A48_chcablespark(Actor* arg0);

extern u8 boot_thread_stack[];

void func_8080000C_chcablespark(Actor* arg0);
void func_8080040C_chcablespark(Actor* arg0, GraphicsBuffers* arg1);
void func_808002BC_chcablespark(Actor* arg0);
void func_8080024C_chcablespark(Actor* arg0);
s32 func_808002E8_chcablespark(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800B70_chcablespark[1][3] = {{0xC0, 0xC0, 0xFF}};
static u32 D_80800B70_chcablespark_rest[3] = {0x80, 0x80, 0xA0};
int D_80800B88_chcablespark[18] = {0x2A4033D,
                                   0x6B90001,
                                   0x0,
                                   (u32) func_8080000C_chcablespark,
                                   (u32) func_80105834,
                                   (u32) func_8080040C_chcablespark,
                                   0x7080000,
                                   0x0,
                                   0x0,
                                   0x0,
                                   (u32) func_808002BC_chcablespark,
                                   0x0,
                                   0x0,
                                   (u32) func_8080024C_chcablespark,
                                   (u32) func_80107C2C,
                                   (u32) ((u8 *) boot_thread_stack + 0x1F23),
                                   (u32) func_808002E8_chcablespark,
                                   0x0};
s16 D_80800BD0_chcablespark[6] = {19, 1292, 13, 268, 281, 0};
CableSparkRange D_80800BDC_chcablespark = {{2.5e+02f, 4e+02f}};

ActorData* chcablespark_entrypoint_0()
{
    return &D_80800B88_chcablespark;
}

void func_8080000C_chcablespark(Actor* arg0)
{
    s32 done;
    s32 far;
    s32 hit;

    arg0->unk64_24 = FALSE;
    if (!func_80800828_chcablespark(arg0)) {
        return;
    }
    arg0->unk64_24 = TRUE;
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, arg0->unk70_10 == 3, D_80800BD0_chcablespark);
    done = timer_reachedZero_dupe(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk64_29) {
                if (done && _subaddiejoy_entrypoint_6(arg0, 1) == 1) {
                    func_80101FDC(arg0, 2);
                    arg0->unk58 = 0.25f;
                }
            } else if (done && !func_808007B8_chcablespark(arg0)) {
                func_80101FDC(arg0, 3);
                arg0->unk58 = rand_fBounded(0.8f, 1.2f);
                func_80800668_chcablespark(arg0);
                func_800C8FE0(CABLESPARK_DATA(arg0)->unk18, 1);
            }
            break;

        case 2:
            if (done) {
                func_80101FDC(arg0, 3);
                arg0->unk58 = 1.0f;
                func_80800668_chcablespark(arg0);
                func_800C8FE0(CABLESPARK_DATA(arg0)->unk18, 1);
            }
            break;

        case 3:
            far = arg0->unk64_29 ? FALSE : func_808007B8_chcablespark(arg0);
            hit = func_80800970_chcablespark(arg0);
            func_800C8E84(CABLESPARK_DATA(arg0)->unk18, D_80800B70_chcablespark[rand_percentChance(0.35f)]);
            if (done || far || hit) {
                func_80101FDC(arg0, 1);
                if (arg0->unk64_29) {
                    arg0->unk58 = rand_fBounded(1.2f, 1.4f);
                } else {
                    arg0->unk58 = 2.0f;
                }
                func_800C8FE0(CABLESPARK_DATA(arg0)->unk18, 0);
            }
            break;
    }
}

void func_8080024C_chcablespark(Actor* arg0)
{
    CABLESPARK_DATA(arg0)->unk0 = 0;
    arg0->unk58 = rand_fBounded(0.0f, 2.0f);
    if (arg0->unk74_7 == 0x35 && func_80800828_chcablespark(arg0)) {
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    func_808008BC_chcablespark(arg0);
}

void func_808002BC_chcablespark(Actor* arg0)
{
    if (CABLESPARK_DATA(arg0)->unk0) {
        func_800E87E0(CABLESPARK_DATA(arg0)->unk0);
    }
}

s32 func_808002E8_chcablespark(Actor* arg0, s32 msg, s32 arg2)
{
    f32 vec[3];
    f32 inv;

    switch (msg) {
        case 0xA:
            arg0->unk64_24 = func_80800828_chcablespark(arg0);
            if (arg0->unk74_7 == 0x35) {
                arg0->unk64_24 = FALSE;
                if (func_80800828_chcablespark(arg0)) {
                    _subaddieDll_entrypoint_4(arg0, 1);
                    return TRUE;
                }
            }
            break;

        case 0x95:
            func_80800A48_chcablespark(arg0);
            return TRUE;

        case 0x97:
            inv = 1.0f / arg0->scale;
            ml_vec3f_getVecFromYaw(vec, arg0->rotation[1], 150.0f * inv);
            vec[1] += 175.0f * inv;
            func_80101010(vec);
            return TRUE;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080040C_chcablespark(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 rotation[3];

    arg0->unk64_20 = (s32)arg0->unk64_20 ^ 1;
    func_800DF830(1);
    func_800DF744(4, func_80800828_chcablespark(arg0) ? 1 : 2);
    func_800DE448(arg0->position, arg0->rotation, arg0->scale, NULL, (s32)asset_load(0x6BC));
    arg0->unk7C_12 = func_800DF350();
    if (arg0->unk70_10 == 3) {
        func_80800590_chcablespark(arg0, rotation);
        func_800DF744(1, rand_iBounded(0, 4));
        func_800DF47C(func_801015D0, arg0);
        func_800DE448(arg0->position, rotation, arg0->scale, NULL, func_8010347C(arg0->unk0));
        if (func_800E88E4(CABLESPARK_DATA(arg0)->unk0) == 1 && arg0->unk64_20 && arg0->unk7C_12) {
            func_800E3A58((Vec3f*)rotation);
            func_800DF830(0);
            func_800DE448(arg0->position, rotation, arg0->scale, NULL, (s32)asset_load(0x6BB));
        }
    }
}

void func_80800590_chcablespark(Actor* arg0, f32 rotation[3])
{
    f32 target[3];
    f32 diff[3];
    f32 dir[3];
    f32 normal[3];
    f32 yaw;

    yaw = 0.0f;
    func_800E3980(target);
    ml_getdiff_vec3f(diff, arg0->position, target);
    func_800EEC30(dir, CABLESPARK_DATA(arg0)->unk14, CABLESPARK_DATA(arg0)->unk10, 100.0f);
    if (arg0->position[1] < target[1]) {
        ml_vec3f_cross_product(normal, dir, diff);
    } else {
        ml_vec3f_cross_product(normal, diff, dir);
    }
    func_800F1884(normal, &yaw);
    rotation[0] = CABLESPARK_DATA(arg0)->unk14;
    rotation[1] = CABLESPARK_DATA(arg0)->unk10;
    rotation[2] = ml_normalizeAngle_f(yaw - 90.0f);
}

void func_80800668_chcablespark(Actor* arg0)
{
    f32 target[3];
    f32 angles[2];
    f32 pitch;
    f32 yaw;

    func_800E3980(target);
    func_800F18FC(arg0->position, target, angles);
    angles[1] = func_800F1DCC(arg0->rotation[1], angles[1]);
    angles[0] = -angles[0];
    yaw = (mlAbsF(angles[1]) > 45.0f) ? 0.0f : (angles[1] > 0.0f) ? 15.0f : -15.0f;
    pitch = (mlAbsF(angles[0]) > 45.0f) ? 0.0f : (angles[0] < 0) ? 15.0f : -15.0f;
    CABLESPARK_DATA(arg0)->unk10 = ml_normalizeAngle_f(arg0->rotation[1] + yaw);
    CABLESPARK_DATA(arg0)->unk14 = ml_normalizeAngle_f(pitch);
}

s32 func_808007B8_chcablespark(Actor* arg0)
{
    f32 position[3];

    if (arg0->unk74_7 == 0x35) {
        return FALSE;
    }
    func_8010D254(position);
    return ml_vec3f_distance_sq(arg0->position, position) > 1000000.0f;
}

s32 func_80800828_chcablespark(Actor* arg0)
{
    switch (arg0->unk74_7 - 0x32) {
        case 1:
            if (!flag_getValue(FLAG_0EB_MAGIC_POWER_SAUCER_OF_PERIL)) {
                return FALSE;
            }
            break;

        case 2:
            if (!flag_getValue(FLAG_0EC_MAGIC_POWER_DODGEM_DOME)) {
                return FALSE;
            }
            break;

        case 3:
            if (!flag_getValue(FLAG_18C_UNK)) {
                return FALSE;
            }
            break;
    }
    return TRUE;
}

void func_808008BC_chcablespark(Actor* arg0)
{
    f32 front[3];
    f32 back[3];
    f32 hit[3];

    ml_vec3f_copy(front, arg0->position);
    ml_translateAngleDist(front, arg0->rotation[1], 100.0f);
    ml_vec3f_copy(back, arg0->position);
    ml_translateAngleDist(back, arg0->rotation[1], -50.0f);
    if (func_800BEF00(front, back, hit, arg0->unk14)) {
        ml_vec3f_copy(arg0->position, back);
        ml_translateAngleDist(arg0->position, arg0->rotation[1], arg0->scale * 5.0f);
        func_80103014(arg0);
    }
}

s32 func_80800970_chcablespark(Actor* arg0)
{
    f32 position[3];
    f32 range;
    f32 playerPos[3];
    f32 radius;
    s32 player;

    player = character_getActiveIndex();
    if (!func_800F6478(player)) {
        return FALSE;
    }
    radius = func_800F57F0(player, playerPos);
    ml_vec3f_copy(position, arg0->position);
    ml_translateAngleDist(position, arg0->rotation[1], arg0->scale * 40.0f);
    range = arg0->scale * 50.0f;
    if (func_800F0008(position, range, playerPos, radius) && func_800F7B9C(player, 0x51) == 2) {
        _chelectricfence_entrypoint_1(arg0, playerPos);
        return TRUE;
    }
    return FALSE;
}

void func_80800A48_chcablespark(Actor* arg0)
{
    CableSparkRange range;

    range = D_80800BDC_chcablespark;
    range.f[0] *= arg0->scale;
    range.f[1] *= arg0->scale;
    CABLESPARK_DATA(arg0)->unk18 = func_800C8A98();
    func_800C8E84(CABLESPARK_DATA(arg0)->unk18, D_80800B70_chcablespark[0]);
    func_800C8CB8(CABLESPARK_DATA(arg0)->unk18, arg0->position);
    func_800C8F64(CABLESPARK_DATA(arg0)->unk18, 0xB);
    func_800C8D4C(CABLESPARK_DATA(arg0)->unk18, range.f);
    func_800C8FE0(CABLESPARK_DATA(arg0)->unk18, arg0->unk70_10 == 3);
    CABLESPARK_DATA(arg0)->unk0 = func_800E8714(1);
    func_800E8830(CABLESPARK_DATA(arg0)->unk0, arg0->position);
    arg0->unk64_24 = func_80800828_chcablespark(arg0);
    if (arg0->unk74_7 == 0x35) {
        arg0->unk64_24 = FALSE;
    }
}
