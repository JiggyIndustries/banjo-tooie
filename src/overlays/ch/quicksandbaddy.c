#include "ch/quicksandbaddy.h"

#define QUICKSANDBADDY_DATA(a) ((QuicksandBaddyData*)(a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ f32 unk1C;
} QuicksandBaddyData;

typedef struct {
    /* 0x00 */ f32 unk0[3][3];
} QuicksandBaddyMem;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 pad2[6];
} QuicksandBaddyEntry;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
} QuicksandBaddyConfig;

extern QuicksandBaddyEntry D_808012A4_chquicksandbaddy[];

f32 func_80800CC0_chquicksandbaddy(Actor* arg0);
s32 func_80800CFC_chquicksandbaddy(Actor* arg0, f32 arg1[3], f32 arg2[3]);
s32 func_80800DBC_chquicksandbaddy(Actor* arg0);
void func_80800FC8_chquicksandbaddy(f32 arg0[3], f32 arg1, s32 arg2);
s32 func_808010A0_chquicksandbaddy(u8 arg0[4]);

typedef struct {
    f32 unk_0;
    u16 unk_4;
    u16 unk_6;
} QuicksandAnimation;
typedef struct {
    f32 time;
    f32 unk_4;
} QuicksandSoundEvent;
typedef struct {
    u8 pad_0[0x78];
    u32 p78 : 8;
    u32 attempt : 4;
    u32 rest : 20;
} QS78;
extern u8 boot_thread_stack[];

int func_80801154_chquicksandbaddy(Actor *actor, f32 *out_pos);
void func_80800140_chquicksandbaddy(Actor *actor);
void func_80800000_chquicksandbaddy(Actor* arg0);

QuicksandAnimation D_808012A0_chquicksandbaddy[8] = {
    0.0f, 0x0,   0x0,  0.0f, 0x0, 0x0, 0.0f, 0x0,   0x0,  0.0f, 0x0,   0x0,
    4.5f, 0x1E4, 0x4A, 0.0f, 0x0, 0x0, 4.5f, 0x1E4, 0x4A, 4.5f, 0x1E4, 0xA};
s16 D_808012E0_chquicksandbaddy[8] = {19, 1180, 10, 256, 22, 30000, 0, 0};
s16 D_808012F0_chquicksandbaddy[8] = {19, 1489, 10, 358, 22, 32000, 0, 0};
s16 D_80801300_chquicksandbaddy[8] = {19, 1182, 10, 153, 22, 25000, 0, 0};
f32 D_80801310_chquicksandbaddy[4] = {0.17f, 0.29f, 0.44f, -1.0f};
QuicksandSoundEvent D_80801320_chquicksandbaddy[10] = {0.0f,  1.0f,  0.4f, 0.95f, 0.8f,  0.9f, 1.2f,
                                                       0.85f, 1.6f,  0.8f, 2.0f,  0.75f, 2.4f, 0.7f,
                                                       2.5f,  -2.0f, 2.8f, 0.65f, 5.5f,  -1.0f};
s32 D_80801370_chquicksandbaddy[8] = {0x1D09DB, 0x161001, 0x2B0280, 0x3000015,
                                      0x4000C0, 0x220080, 0x800180, 0x2000000};
u8 D_80801390_chquicksandbaddy[4] = {0, 0, 0, 0x8C};
s16 D_80801394_chquicksandbaddy[32] = {
    29, 2521, 27, -1000, -900, 45, 300, 400, 22, 4096, 35, 30, 21, 12, 230, 43, 1024, 1024, 47, 128,
    128, 0, 51, 89, 0, 153, 49, -10, 0, 7, 1, 0
};
u8 D_808013D4_chquicksandbaddy[4] = {0, 0, 0, 0xFF};
ActorData D_808013D8_chquicksandbaddy = {
    344, 495, 0x66E, 1, D_808012A0_chquicksandbaddy, func_80800140_chquicksandbaddy, func_80105834,
    func_80101870, 0x1F40, 0, 0.0f, 0, 0, {{0, 33}}, NULL, NULL, 0, 0,
    func_80800000_chquicksandbaddy, func_80107C2C, {{-0x8000, 25602}}, NULL, NULL
};

void func_80800000_chquicksandbaddy(Actor* arg0)
{
    Prop* props[3];
    s32 count;
    s32 i;
    QuicksandBaddyMem* mem;

    count = _gccubesearch_entrypoint_9(0x510, props, 3);
    if (count != 0) {
        mem = (QuicksandBaddyMem*)func_80100074(arg0, 1, sizeof(QuicksandBaddyMem));
        for (i = 0; i < count; i++) {
            _gspropctrl_entrypoint_11(props[i], mem->unk0[i]);
        }
        for (; i < 3; i++) {
            ml_vec3f_clear(mem->unk0[i]);
        }
    }
    if (!_subaddieDll_entrypoint_1(arg0)) {
        func_800FFA88(arg0->unk0);
        return;
    }
    QUICKSANDBADDY_DATA(arg0)->unk1C = arg0->position[1];
    arg0->unk58 = 0.2f;
    QUICKSANDBADDY_DATA(arg0)->unkC = 0.0f;
    arg0->unk54 = 0.0f;
    arg0->unk54 = arg0->position[1] - func_80800CC0_chquicksandbaddy(arg0);
    QUICKSANDBADDY_DATA(arg0)->unk10 = rand_fBounded(20.0f, 30.0f);
    arg0->unk64_16 = FALSE;
}

// Matching: the line breaks in this function are needed for the match.
void func_80800140_chquicksandbaddy(Actor *actor)
{
    extern s16 D_808012E0_chquicksandbaddy[8];
    extern s16 D_808012F0_chquicksandbaddy[8];
    extern s16 D_80801300_chquicksandbaddy[8];
    extern f32 D_80801310_chquicksandbaddy[4];
    extern QuicksandAnimation D_808012A0_chquicksandbaddy[];
    extern QuicksandSoundEvent D_80801320_chquicksandbaddy[];

    switch (actor->unk70_10) {
        case 1: {
            f32 unk_0[3];
            f32 look_pos[3];
            func_8010D254(unk_0);
            if (timer_reachedZero_dupe(&QUICKSANDBADDY_DATA(actor)->unk10)) {
                func_800E3980(look_pos);
                actor->rotation[1] = func_800F1DF4(actor->position, look_pos);
                func_80102424(actor, 6);
            }
            if (func_80800DBC_chquicksandbaddy(actor)) {
                if (func_800F6AA4(character_getActiveIndex())) {
                    QUICKSANDBADDY_DATA(actor)->unk14 = 1;
                } else {
                    QUICKSANDBADDY_DATA(actor)->unk14 = 0;
                }
                if (func_800F7B9C(character_getActiveIndex(), 0x34)) {
                    ml_vec3f_copy(actor->position, unk_0);
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                    D_808012E0_chquicksandbaddy);
                    _subaddieDll_entrypoint_4(actor, 1);
                    character_getCoords(character_getActiveIndex(), actor->position);
                    actor->position[1] = character_getGroundHeight(character_getActiveIndex()) + actor->unk54;
                    if (activePlayer_getCurrentHealth() == 1) {
                        func_80102424(actor, 5);
                        actor->unk58 = 0.0f;
                        QUICKSANDBADDY_DATA(actor)->unk10 = 0.0f;
                    } else {
                        func_80102424(actor, 2);
                        actor->unk58 = 0.5f;
                    }
                }
            } else if (QUICKSANDBADDY_DATA(actor)->unk1C < unk_0[1]) {
                actor->unk58 = 0.2f;
                if (timer_reachedZero_dupe(&QUICKSANDBADDY_DATA(actor)->unkC)) {
                    QUICKSANDBADDY_DATA(actor)->unkC = 0.5f;
                    if (func_800F56AC(character_getActiveIndex()) != 0x14 &&
                        character_isStable(character_getActiveIndex())) {
                        unk_0[1] = character_getGroundHeight(character_getActiveIndex());
                        ml_vec3f_copy(QUICKSANDBADDY_DATA(actor)->unk0, unk_0);
                        actor->unk64_20 = 1;
                    }
                }
            } else {
                actor->unk58 = 0.2f;
            }
            break;
        }
        case 2: {
            f32 landing_pos[3];
            if (timer_reachedZero_dupe(&actor->unk58)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                D_808012F0_chquicksandbaddy);
                if ((map_getCurrent() == 0xB9 || map_getCurrent() == 0xC4) &&
                    func_80800CFC_chquicksandbaddy(actor, actor->position,
                QUICKSANDBADDY_DATA(actor)->unk0)) {
                    func_800F7D90(character_getActiveIndex(), 0x52, QUICKSANDBADDY_DATA(actor)->unk0,
                    QUICKSANDBADDY_DATA(actor)->unk14 ? 0 : 1);
                    actor->unk64_19 = 1;
                } else if (func_80801154_chquicksandbaddy(actor, landing_pos) != -1) {
                    func_800F7D90(character_getActiveIndex(), 0x52, landing_pos,
                    QUICKSANDBADDY_DATA(actor)->unk14 ? 0 : 1);
                    actor->unk64_19 = 1;
                } else {
                    func_800F7C58(character_getActiveIndex(), 0x6A,
                    QUICKSANDBADDY_DATA(actor)->unk14 ? 0 : 1);
                    actor->unk64_19 = 0;
                }
                actor->unk74_30 = 0;
                actor->unk79_4 = 0;
                actor->unk50 = 0.0f;
                actor->unk58 = 1.0f;
                func_80102424(actor, 3);
            }
            break;
        }
        case 3: {
            f32 look_pos[3];
            if (timer_reachedZero_dupe(&actor->unk58)) {
                f32 *spot;
                if (actor->unk64_19) {
                    character_getCoords(character_getActiveIndex(), look_pos);
                } else {
                    func_800E3980(look_pos);
                }
                actor->rotation[1] = func_800F1DF4(actor->position, look_pos);
                func_80102424(actor, 4);
                if (!(actor->unk74_30 && actor->unk79_4 >= 6)) {
                    spot = func_800CC63C(
                        actor->unk70_25 - 1,
                    actor->unk70_4 - 1);
                    ml_vec3f_copy(actor->position, spot);
                    actor->position[1] = func_80800CC0_chquicksandbaddy(actor);
                }
            } else if (!(actor->unk74_30 && actor->unk79_4 >= 6)) {
                s32 i;
                f32 ray_start[3];
                f32 ray_end[3];
                f32 hit[3];
                f32 candidate[3];
                f32 angle;
                actor->unk74_30 = 1;
                for (i = 0; i < 3; i++) {
                    angle = actor->unk79_4 * 60.0f;
                    ml_vec3f_copy(ray_start, actor->position);
                    ray_start[1] += 60.0f;
                    ml_vec3f_getVecFromYaw(ray_end, angle, func_80103EAC(actor));
                    ml_vec3f_add(ray_end, ray_start);
                    ml_vec3f_copy(candidate, ray_end);
                    if (func_800C6A7C(ray_start, ray_end, hit, 0)) {
                        ml_vec3f_apply_scale(hit, 300.0f);
                        ml_vec3f_add(hit, ray_end);
                        ml_getdiff_vec3f(candidate, ray_end, candidate);
                        ml_vec3f_add(actor->position, candidate);
                        actor->position[1] = func_80800CC0_chquicksandbaddy(actor);
                        actor->unk74_30 = 0;
                        actor->unk79_4 = 0;
                        break;
                    } else if (func_800CC338(ray_end,
                    actor->unk70_25 - 1,
                    actor->unk70_4 - 1) == -1) {
                        ml_vec3f_getVecFromYaw(hit,
                        func_800F1DF4(actor->position, func_800CC63C(
                            actor->unk70_25 - 1,
                        actor->unk70_4 - 1)),
                        func_80103EAC(actor));
                        ml_vec3f_add(actor->position, hit);
                        actor->position[1] = func_80800CC0_chquicksandbaddy(actor);
                        actor->unk74_30 = 0;
                        actor->unk79_4 = 0;
                        break;
                    } else {
                        ((QS78 *)actor)->attempt += 1; // Matching: bitfield access and the "& 1" below are needed for the match.
                        actor->unk74_30 = (s32)actor->unk74_30 & 1;
                    }
                }
            }
            func_80103014(actor);
            break;
        }
        case 4:
        func_800F4F34(character_getActiveIndex(), actor->position,
        actor->scale * 50.0f, actor->scale * 150.0f);
        _subaddieaudioquick_entrypoint_4(actor, actor->position,
        D_80801300_chquicksandbaddy, D_80801310_chquicksandbaddy);
        if (func_80101E14(actor, 0.6f)) {
            func_800C4140(0x7FFB5DB2, actor->position, 0x0BB80190);
        } else if (func_80101E14(actor, 0.69f)) {
            func_800C4140(0x797B5DB2, actor->position, 0x0BB80190);
        } else if (func_80101E14(actor, 0.78f)) {
            func_800C4140(0x731B5DB2, actor->position, 0x0BB80190);
        } else if (func_80101E14(actor, 0.87f)) {
            func_800C4140(0x6CBB5DB2, actor->position, 0x0BB80190);
        }
        if (func_80101DDC(actor)) {
            QUICKSANDBADDY_DATA(actor)->unk10 = rand_fBounded(20.0f, 30.0f);
            func_80102424(actor, 1);
            _subaddieDll_entrypoint_4(actor, 0);
            actor->unk58 = 0.2f;
        }
        break;
        case 5: {
            QuicksandSoundEvent *event;
            QUICKSANDBADDY_DATA(actor)->unk10 = actor->unk58;
            timer_countUp(&actor->unk58);
            event = D_80801320_chquicksandbaddy; do { // Matching: init and "do" must stay on one line (as1 line priority).
                if (event->time < actor->unk58 &&
                    QUICKSANDBADDY_DATA(actor)->unk10 <= event->time) {
                    if (event->unk_4 == -1.0f) {
                        func_800F7B9C(character_getActiveIndex(), 0x26);
                    } else if (event->unk_4 == -2.0f) {
                        func_800FC660(0xB);
                    } else {
                        f32 value = event->unk_4;
                        func_800C4140(((u16)(u32)(value * 1023.0f) << 21) + 0x1B5DB2,
                        actor->position, 0x0BB80190);
                    }
                    break;
                }
                event++;
            } while (event != (QuicksandSoundEvent *)D_80801370_chquicksandbaddy);
            break;
        }
        case 6:
        if (func_80101E14(actor, 0.09f)) {
            func_80101EE4(actor, 0.91f);
            func_80102424(actor, 7);
        }
        break;
        case 7:
        if (func_80101DDC(actor)) {
            QUICKSANDBADDY_DATA(actor)->unk10 = rand_fBounded(20.0f, 30.0f);
            func_80102424(actor, 1);
        }
        break;
    }

    if (D_808012A0_chquicksandbaddy[actor->unk70_10].unk_4 == 0x1E4) {
        actor->unk64_16 = 1;
        if (func_80101E14(actor, 0.07f) || func_80101E14(actor, 0.92f)) {
            f32 ground_y;
            ground_y = func_800C6920(actor->position, 500.0f, -500.0f, 0)
                + actor->unk54;
            func_80800FC8_chquicksandbaddy(actor->position, ground_y, 5);
            actor->position[1] = ground_y;
            chquicksandbaddy_entrypoint_0(0, actor->position);
        } else if (func_80101F24(actor) > 0.2f &&
            func_80101F24(actor) < 0.55f && rand_f() < 0.5f) {
            f32 bone_pos[3];
            _subaddieskeleton_entrypoint_0(actor, 0x4D, bone_pos);
            func_80800FC8_chquicksandbaddy(bone_pos,
            func_800C6920(bone_pos, 500.0f, -500.0f, 0) + actor->unk54, 1);
        }
    } else {
        actor->unk64_16 = 0;
    }
}

f32 func_80800CC0_chquicksandbaddy(Actor* arg0)
{
    f32 y;

    y = func_800C6920(arg0->position, 500.0f, -500.0f, 0) + arg0->unk54;
    return y;
}

s32 func_80800CFC_chquicksandbaddy(Actor* arg0, f32 arg1[3], f32 arg2[3])
{
    f32 sp1C[3];

    if (!arg0->unk64_20) {
        return FALSE;
    }
    if (ml_vec3f_distance_sq(arg1, arg2) > 4000000.0f) {
        return FALSE;
    }
    if (mlAbsF(arg2[1] - arg1[1]) > 500.0f) {
        return FALSE;
    }
    if (func_800C6A7C(arg1, arg2, sp1C, 0)) {
        return FALSE;
    }
    return TRUE;
}

s32 func_80800DBC_chquicksandbaddy(Actor* arg0)
{
    f32 playerPos[3];
    Actor* actors[20];
    s32 count;
    s32 i;
    f32 dist;

    if (!func_8010C500(arg0)) {
        return FALSE;
    }
    if (func_800F55D0(character_getActiveIndex())) {
        return FALSE;
    }
    if (!func_800F6E00(character_getActiveIndex())) {
        return FALSE;
    }
    if (!character_isStable(character_getActiveIndex())) {
        return FALSE;
    }
    count = _subaddiefind_entrypoint_4(0x1EF, actors, 20);
    character_getCoords(character_getActiveIndex(), playerPos);
    for (i = 0; i < count; i++) {
        if (arg0 != actors[i] && arg0->unk70_25 == actors[i]->unk70_25) {
            dist = ml_vec3f_distance_sq(playerPos, arg0->position);
            if (ml_vec3f_distance_sq(playerPos, actors[i]->position) < dist) {
                return FALSE;
            }
        }
    }
    return !timer_reachedZero_dupe(&arg0->unk58);
}

void chquicksandbaddy_entrypoint_0(s32 arg0, f32* arg1)
{
    Emitter *particle;

    if (rand_f() < 0.75f && func_808010A0_chquicksandbaddy(D_80801390_chquicksandbaddy) && func_8001210C(3)) {
        particle = func_800B53A4(1);
        func_800BABB8(particle, arg1, NULL, 2.0f, D_80801370_chquicksandbaddy);
        func_800BAB80(particle, D_80801390_chquicksandbaddy);
        func_800BA22C(particle, 1);
    }
}

void func_80800FC8_chquicksandbaddy(f32 arg0[3], f32 arg1, s32 arg2)
{
    Emitter *particle;

    if (func_808010A0_chquicksandbaddy(D_808013D4_chquicksandbaddy)) {
        particle = func_800B53A4(arg2);
        func_800BABB8(particle, arg0, arg0, 1.0f, D_80801394_chquicksandbaddy);
        if (arg2 >= 2) {
            func_800BA714(particle, 0x32, 0x64);
        }
        func_800BAB80(particle, D_808013D4_chquicksandbaddy);
        func_800BA4D0(particle, (s32)arg1);
        func_800BA544(particle, _chquicksandbaddy_entrypoint_0);
        func_800BA22C(particle, arg2);
    }
}

s32 func_808010A0_chquicksandbaddy(u8 arg0[4])
{
    switch (map_getCurrent()) {
        case MAP_B9_MT_PRISON_COMPOUND:
        case MAP_C4_MT_JADE_SNAKE_GROVE:
            arg0[0] = 200;
            arg0[1] = 160;
            arg0[2] = 50;
            return TRUE;

        case MAP_100_GI_OUTSIDE:
        case MAP_10F_GI_BASEMENT:
        case MAP_15C_IOH_QUAGMIRE:
            arg0[0] = 180;
            arg0[1] = 180;
            arg0[2] = 180;
            return TRUE;

        case MAP_106_GI_FLOOR_2:
            arg0[0] = 50;
            arg0[1] = 160;
            arg0[2] = 50;
            return TRUE;
    }
    return FALSE;
}

// Finds the landing point nearest to the actor, copies it to out_pos and returns its index (-1 if none).
int func_80801154_chquicksandbaddy(Actor *actor, f32 *out_pos)
{
    // Matching: one-element array keeps the holder in memory.
    f32(*points[1])[3];
    void *points_base;
    f32 *point;
    f32 best_dist;
    f32 dist;
    s32 i;
    s32 best;

    points_base = actor_getAdditionalMem(actor, 1);
    if (points_base) {
        best = -1;
        best_dist = 0.0f;
        i = 0;
        point = points_base;
        points[0] = points_base;
        for (; i != 3; i++, point += 3) {
            // Matching: empty block at loop-body start is needed for the match.
            if (1) {
            }
            if (!ml_vec3f_is_not_zero(point)) {
                break;
            }
            if (best != -1) {
                dist = ml_vec3f_distance_sq(actor->position, point);
                if (dist < best_dist) {
                    best_dist = dist;
                    best = i;
                }
            } else {
                best_dist = ml_vec3f_distance_sq(actor->position, point);
                best = i;
            }
        }
        if (best != -1) {
            ml_vec3f_copy(out_pos, points[0][best]);
        }
        return best;
    }
    return -1;
}

ActorData* chquicksandbaddy_entrypoint_1()
{
    return &D_808013D8_chquicksandbaddy;
}
