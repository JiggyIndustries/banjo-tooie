#include "ch/banjoctrl.h"

typedef struct {
    /* 0x00 */ f32 playerPos[3];
    /* 0x0C */ s32 (*callback)(Actor*);
    /* 0x10 */ f32 timer;
    /* 0x14 */ f32 duration;
    /* 0x18 */ u8 state;
} BanjoCtrlData;

#define BANJOCTRL_DATA(a) ((BanjoCtrlData*)(a)->actorData)

void func_80800098_chbanjoctrl(Actor* arg0);
void func_8080025C_chbanjoctrl(Actor* arg0);
void func_808003F8_chbanjoctrl(Actor* arg0);
void func_80800544_chbanjoctrl(Actor* arg0);
void func_80800684_chbanjoctrl(Actor* arg0, f32 arg1, int (*arg2)(s32), s32 (*arg3)(Actor*));
void func_80800728_chbanjoctrl(Actor* arg0);
s32 func_808007D8_chbanjoctrl(Actor* arg0);
void func_80800ADC_chbanjoctrl(Actor* arg0);
void func_80800B18_chbanjoctrl(Actor* arg0);
void func_80800D04_chbanjoctrl(Actor* arg0);
void func_80800D50_chbanjoctrl(Actor* arg0);
void func_80800DF8_chbanjoctrl(Actor* arg0);
void func_8080102C_chbanjoctrl(Actor* arg0);
void func_80801088_chbanjoctrl(Actor* arg0);
void func_808010FC_chbanjoctrl(Actor* arg0);
void func_808011F4_chbanjoctrl(Actor* arg0);

void func_80800160_chbanjoctrl(Actor* arg0);
void func_8080012C_chbanjoctrl(Actor* arg0);
void func_8080000C_chbanjoctrl(Actor* arg0);

ActorData D_80801270_chbanjoctrl = {MARKER_0B2_BANJO_CTRL, PROP_14D_BANJO_CTRL, 0, 14, NULL, func_80800160_chbanjoctrl, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_8080012C_chbanjoctrl, NULL, 0, 0, func_8080000C_chbanjoctrl,
    actor_new, {{-32768, 1538}}, NULL, NULL};
f32 D_808012B8_chbanjoctrl[3] = {0.0f, 0.0f, 0.0f};
s16 D_808012C4_chbanjoctrl[8] = {19, SFX_593_KAZOOIE_OW_1, 13, 243, 268, 20, 0, 0};
s16 D_808012D4_chbanjoctrl[8] = {19, SFX_510_MUMBO_OW_2, 13, 243, 268, 20, 0, 0};
s16 D_808012E4_chbanjoctrl[8] = {19, SFX_494_BANJO_FREEZING, 24, 13, 302, 312, 20, 0};
f32 D_808012F4_chbanjoctrl[3] = {0.0f, 0.0f, 0.0f};

ActorData* chbanjoctrl_entrypoint_0(void)
{
    return &D_80801270_chbanjoctrl;
}
void func_8080000C_chbanjoctrl(Actor* arg0)
{
    s32 state;

    state = arg0->rotation[1];
    if (state == 3) {
        arg0->position[0] = 0.0f;
        arg0->position[2] = 0.0f;
        if (map_getCurrent() == MAP_12B_HFP_CHILLI_BILLI) {
            arg0->unk64_20 = FALSE;
        } else {
            arg0->unk64_20 = TRUE;
        }
    }
    func_80101FDC(arg0, state);
    func_80800098_chbanjoctrl(arg0);
}

void func_80800098_chbanjoctrl(Actor* arg0)
{
    arg0->unk70_25 = 0;
    switch (arg0->unk70_10) {
        case 2:
            _subaddieDll_entrypoint_1(arg0);
            break;

        case 4:
            func_80800684_chbanjoctrl(arg0, 3.0f, func_800F69E8, _chbanjoctrl_entrypoint_1);
            break;

        case 5:
            func_80800684_chbanjoctrl(arg0, 3.0f, func_800F6968, _chbanjoctrl_entrypoint_2);
            break;
    }
}

void func_8080012C_chbanjoctrl(Actor* arg0)
{
    if (arg0->unk70_10 == 0xB) {
        func_808011F4_chbanjoctrl(arg0);
    }
}

void func_80800160_chbanjoctrl(Actor* arg0)
{
    if (!func_80090128()) {
        return;
    }
    activePlayer_getCoords(BANJOCTRL_DATA(arg0)->playerPos);
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            func_8080025C_chbanjoctrl(arg0);
            break;

        case 3:
            func_808003F8_chbanjoctrl(arg0);
            break;

        case 4:
        case 5:
            func_80800728_chbanjoctrl(arg0);
            break;

        case 6:
            func_80800ADC_chbanjoctrl(arg0);
            break;

        case 7:
            func_80800B18_chbanjoctrl(arg0);
            break;

        case 8:
            func_80800D04_chbanjoctrl(arg0);
            break;

        case 9:
            func_80800D50_chbanjoctrl(arg0);
            break;

        case 10:
            func_80800DF8_chbanjoctrl(arg0);
            break;

        case 11:
            func_808010FC_chbanjoctrl(arg0);
            break;

        case 12:
            func_80801088_chbanjoctrl(arg0);
            break;
    }
}

void func_8080025C_chbanjoctrl(Actor* arg0)
{
    if (func_808007D8_chbanjoctrl(arg0) && BANJOCTRL_DATA(arg0)->playerPos[1] < arg0->position[1]) {
        func_800904C8(0x91);
    }
}

s32 func_808002A4_chbanjoctrl(f32 arg0)
{
    s32 i;

    for (i = 0; i < 360; i += 90) {
        if (func_800F2094(i, arg0) < 6.0f) {
            return FALSE;
        }
    }
    for (i = 45; i < 405; i += 90) {
        if (func_800F2094(i, arg0) < 7.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

f32 func_80800360_chbanjoctrl(f32 arg0)
{
    f32 angle;
    f32 step;
    s32 done;

    step = 1.0f;
    done = FALSE;
    do {
        angle = arg0 + step;
        if (func_808002A4_chbanjoctrl(angle)) {
            return angle;
        }
        angle = arg0 - step;
        if (func_808002A4_chbanjoctrl(angle)) {
            return angle;
        }
        step += 2.0f;
    } while (!done);
    return arg0;
}

void func_808003F8_chbanjoctrl(Actor* arg0)
{
    s32 player;
    f32 target[3];
    f32 yaw;

    if (BANJOCTRL_DATA(arg0)->playerPos[1] <= arg0->position[1]
        && func_8010CB0C(D_808012B8_chbanjoctrl, 0xC1C, -0x8C, -0xFA)
        && character_isStable(player = character_getActiveIndex())
        && func_800F6478(player)) {
        yaw = func_8010CD28(arg0);
        yaw = func_80800360_chbanjoctrl(yaw);
        func_800EFCD8(target, yaw, 3100.0f);
        target[1] = 0.0f;
        if (func_800F7D90(character_getActiveIndex(), 0x52, target, 1) == 2) {
            if (arg0->unk64_20) {
                func_80800544_chbanjoctrl(arg0);
            } else {
                _chhotwaterpoolbits_entrypoint_5(arg0, 1.0f);
            }
        }
    }
}

s32 chbanjoctrl_entrypoint_1(Actor* arg0)
{
    if (func_800F7B9C(character_getActiveIndex(), 0x51) == 2) {
        _chhotwaterpoolbits_entrypoint_5(arg0, 1.0f);
        return TRUE;
    }
    return FALSE;
}

void func_80800544_chbanjoctrl(Actor* arg0)
{
    switch (character_getTransform(character_getActiveIndex())) {
        case TRANSFORM_B_KAZOOIE:
            sfx_playCommandList(arg0->position, D_808012C4_chbanjoctrl);
            break;

        case TRANSFORM_D_MUMBO:
            sfx_playCommandList(arg0->position, D_808012D4_chbanjoctrl);
            break;

        default:
            sfx_playCommandList(arg0->position, D_808012E4_chbanjoctrl);
            break;
    }
    func_800F7620(character_getActiveIndex(), 1.0f, 0.5f, 0.4f);
}

s32 chbanjoctrl_entrypoint_2(Actor* arg0)
{
    if (func_800F798C(character_getActiveIndex(), 0xD, 3)) {
        func_80800544_chbanjoctrl(arg0);
        return TRUE;
    }
    return FALSE;
}

void func_80800638_chbanjoctrl(Actor* arg0, s32 state)
{
    if (state == 2 && BANJOCTRL_DATA(arg0)->callback(arg0)) {
        BANJOCTRL_DATA(arg0)->timer = BANJOCTRL_DATA(arg0)->duration;
    }
    BANJOCTRL_DATA(arg0)->state = state;
}

void func_80800684_chbanjoctrl(Actor* arg0, f32 arg1, int (*arg2)(s32), s32 (*arg3)(Actor*))
{
    BANJOCTRL_DATA(arg0)->callback = arg3;
    *(int (**)(s32))&arg0->unk50 = arg2;
    BANJOCTRL_DATA(arg0)->state = 1;
    BANJOCTRL_DATA(arg0)->duration = arg1;
    BANJOCTRL_DATA(arg0)->timer = 0.0f;
}

int func_808006A8_chbanjoctrl(Actor* arg0)
{
    s32 player;

    player = character_getActiveIndex();
    return !character_inBanSackState(player) && !character_inBanShackState(player) && !character_includedInTransformMask(player, ALLOW_VAN) && (*(int (**)(s32))&arg0->unk50)(player);
}

void func_80800728_chbanjoctrl(Actor* arg0)
{
    switch (BANJOCTRL_DATA(arg0)->state) {
        case 1:
            if (func_808006A8_chbanjoctrl(arg0)) {
                func_80800638_chbanjoctrl(arg0, 2);
            }
            break;

        case 2:
            timer_reachedZero(&BANJOCTRL_DATA(arg0)->timer);
            if (BANJOCTRL_DATA(arg0)->timer == 0.0f) {
                if (func_808006A8_chbanjoctrl(arg0)) {
                    func_80800638_chbanjoctrl(arg0, 2);
                } else {
                    func_80800638_chbanjoctrl(arg0, 1);
                }
            }
            break;
    }
}

s32 func_808007D8_chbanjoctrl(Actor* arg0)
{
    s32 id;

    id = arg0->unk70_25;
    if (id == 0) {
        return TRUE;
    }
    return func_800CC338(BANJOCTRL_DATA(arg0)->playerPos, id - 1, 0) != -1;
}

void func_80800824_chbanjoctrl(Actor* arg0, s32 player)
{
    f32 velocity[3];

    character_get_velocity_vec3f(player, velocity);
    if (velocity[1] <= 0.0f && BANJOCTRL_DATA(arg0)->playerPos[1] <= arg0->position[1] + 200.0f) {
        if (BANJOCTRL_DATA(arg0)->playerPos[1] <= arg0->position[1]) {
            func_8080025C_chbanjoctrl(arg0);
        } else if (func_800F6720(player)) {
            func_800F7B9C(character_getActiveIndex(), 0x18);
        }
    }
}

void func_808008D8_chbanjoctrl(f32 vec[3], f32 x, f32 z)
{
    ml_vec3f_assign_value(vec, vec[0] + x, vec[1], vec[2] + z);
}

void func_8080091C_chbanjoctrl(Actor* arg0, s32 player)
{
    f32 push[3];
    f32 min[3];
    f32 max[3];
    s32 moved;
    f32 target[3];

    moved = FALSE;
    ml_vec3f_clear(push);
    func_800F586C(character_getActiveIndex(), min, max);
    min[0] += 1200.0f;
    max[0] -= 1200.0f;
    max[1] -= 1200.0f;
    min[2] += 1200.0f;
    max[2] -= 1200.0f;
    if (max[1] < BANJOCTRL_DATA(arg0)->playerPos[1]) {
        BANJOCTRL_DATA(arg0)->playerPos[1] = max[1];
        moved = TRUE;
    }
    if (BANJOCTRL_DATA(arg0)->playerPos[0] < min[0]) {
        BANJOCTRL_DATA(arg0)->playerPos[0] = min[0];
        func_808008D8_chbanjoctrl(push, 1.0f, 0.0f);
    } else if (max[0] < BANJOCTRL_DATA(arg0)->playerPos[0]) {
        BANJOCTRL_DATA(arg0)->playerPos[0] = max[0];
        func_808008D8_chbanjoctrl(push, -1.0f, 0.0f);
    }
    if (BANJOCTRL_DATA(arg0)->playerPos[2] < min[2]) {
        BANJOCTRL_DATA(arg0)->playerPos[2] = min[2];
        func_808008D8_chbanjoctrl(push, 0.0f, 1.0f);
    } else if (max[2] < BANJOCTRL_DATA(arg0)->playerPos[2]) {
        BANJOCTRL_DATA(arg0)->playerPos[2] = max[2];
        func_808008D8_chbanjoctrl(push, 0.0f, -1.0f);
    }
    if (ml_vec3f_is_not_zero(push)) {
        moved = TRUE;
        if (func_800F6720(player)) {
            ml_vec3f_set_length(push, 100.0f);
            ml_getdiff_vec3f(target, BANJOCTRL_DATA(arg0)->playerPos, push);
            func_800F7700(player, 0xA, target);
        }
    }
    if (moved) {
        func_800F8418(player, BANJOCTRL_DATA(arg0)->playerPos);
    }
}

void func_80800ADC_chbanjoctrl(Actor* arg0)
{
    s32 player;

    player = character_getActiveIndex();
    func_80800824_chbanjoctrl(arg0, player);
    func_8080091C_chbanjoctrl(arg0, player);
}

void func_80800B18_chbanjoctrl(Actor* arg0)
{
    f32 radius;
    s32 player;
    f32 target[3];
    s32 pad;
    f32 dx;
    f32 dz;

    radius = arg0->unk74_7;
    player = character_getActiveIndex();
    if (character_getTransform(player) == TRANSFORM_1_BK) {
        return;
    }
    if (BANJOCTRL_DATA(arg0)->playerPos[0] < arg0->position[0] - radius
        || arg0->position[0] + radius <= BANJOCTRL_DATA(arg0)->playerPos[0]
        || BANJOCTRL_DATA(arg0)->playerPos[1] < arg0->position[1] - radius
        || arg0->position[1] + radius - 100.0f <= BANJOCTRL_DATA(arg0)->playerPos[1]
        || BANJOCTRL_DATA(arg0)->playerPos[2] < arg0->position[2] - radius
        || arg0->position[2] + radius <= BANJOCTRL_DATA(arg0)->playerPos[2]) {
        return;
    }
    func_800F7E3C(player, 0);
    ml_vec3f_assign_value(target, BANJOCTRL_DATA(arg0)->playerPos[0], arg0->position[1] + radius, BANJOCTRL_DATA(arg0)->playerPos[2]);
    dx = arg0->position[0] + radius - target[0];
    if (radius < dx) {
        dx -= radius + radius;
    }
    dz = arg0->position[2] + radius - target[2];
    if (radius < dz) {
        dz -= radius + radius;
    }
    if (mlAbsF(dx) < mlAbsF(dz)) {
        target[0] += dx;
    } else {
        target[2] += dz;
    }
    func_800F7814(player, target);
}

void func_80800D04_chbanjoctrl(Actor* arg0)
{
    if (arg0->position[1] < BANJOCTRL_DATA(arg0)->playerPos[1]) {
        BANJOCTRL_DATA(arg0)->playerPos[1] = arg0->position[1];
        func_800F8418(character_getActiveIndex(), BANJOCTRL_DATA(arg0)->playerPos);
    }
}

void func_80800D50_chbanjoctrl(Actor* arg0)
{
    if (timer_reachedZero_dupe(&arg0->unk58)
        && func_800F56AC(character_getActiveIndex()) == 0x19
        && !character_inBanSackState(character_getActiveIndex())
        && character_isStable(character_getActiveIndex())
        && func_800F7B9C(character_getActiveIndex(), 0x51) == 2) {
        arg0->unk58 = 3.0f;
    }
}

void func_80800DF8_chbanjoctrl(Actor* arg0)
{
    s32 player;
    f32 pos[3];
    s32 i;
    f32 last;
    f32 yaw;
    f32 first;
    f32 dist;

    if (!globalTimer_getTimeMasked(4)) {
        return;
    }
    player = character_getActiveIndex();
    if (func_800F7058(player) == 2) {
        return;
    }
    if (character_inClimbingState(player)) {
        return;
    }
    if (character_inStiltState(player)) {
        return;
    }
    if (character_inBanSackState(player)) {
        return;
    }
    if (character_inBanShackState(player)) {
        return;
    }
    if (func_800F56AC(player) != 0x14) {
        return;
    }
    if (func_800F6AA4(player)) {
        return;
    }
    if (character_getFloorMarker(player)) {
        return;
    }
    if (!func_800F6478(player)) {
        return;
    }
    if (!func_800F6438(player)) {
        return;
    }
    if (!character_isStable(player)) {
        return;
    }
    first = 0.0f;
    last = 0.0f;
    yaw = func_800F1DF4(D_808012F4_chbanjoctrl, BANJOCTRL_DATA(arg0)->playerPos);
    for (i = 0; i < 600; i += 100) {
        dist = i + 3200.0f;
        ml_vec3f_getVecFromYaw(pos, yaw, dist);
        pos[1] = -3000.0f;
        if (func_800C696C(pos, 100.0f, -100.0f, 0, &pos[1])) {
            if (-3020.0f < pos[1] && pos[1] < -2980.0f) {
                last = dist;
                if (first == 0.0f) {
                    first = dist;
                }
            }
        }
    }
    ml_vec3f_getVecFromYaw(pos, yaw, (first + last) * 0.5f);
    pos[1] = -3000.0f;
    func_800F7D90(character_getActiveIndex(), 0x52, pos, 1);
}

void func_8080102C_chbanjoctrl(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800FECB8(3);
        func_800FCAE0(0x4A, 0, 2000);
        func_800FCA90(0x4A);
        arg0->unk64_20 = FALSE;
    }
}

void func_80801088_chbanjoctrl(Actor* arg0)
{
    s32 player;

    player = character_getActiveIndex();
    if (func_800F6720(player)) {
        func_800F4F34(player, arg0->position, 0.0f, arg0->unk74_7);
    }
}

void func_808010FC_chbanjoctrl(Actor* arg0)
{
    f32 pos[3];
    f32 t;

    activePlayer_getCoords(pos);
    if (arg0->position[1] < pos[1]) {
        if (!arg0->unk64_20) {
            func_800FEC60(3);
            arg0->unk64_20 = TRUE;
        }
        t = ml_map_f(pos[1] - arg0->position[1], 0.0f, 2000.0f, 1.0f, 0.0f);
        func_800FEC1C(t);
        if (!comusic_isTrackQueued(0x4A)) {
            comusic_playTrack(0x4A);
        }
        func_800FCAE0(0x4A, (s32)((1.0f - t) * 20000.0f), 2000);
    } else {
        func_8080102C_chbanjoctrl(arg0);
    }
}

void func_808011F4_chbanjoctrl(Actor* arg0)
{
    func_8080102C_chbanjoctrl(arg0);
}
