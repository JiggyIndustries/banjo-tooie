#include "ch/pufferfish.h"

typedef struct {
    /* 0x00 */ f32 targetSpeed;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ f32 scale;
} PufferfishData;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ u8 padC[2];
    /* 0x0E */ s16 unkE;
} PufferfishArea;

#define PUFFERFISH_DATA(a) ((PufferfishData*)(a)->actorData)

void func_80800274_chpufferfish(Actor* arg0, s32 state);
void func_80800518_chpufferfish(Actor* arg0);
void func_8080086C_chpufferfish(Actor* arg0, s32 state);
void func_8080093C_chpufferfish(Actor* arg0, s32 arg1);
void func_80800AB0_chpufferfish(Actor* arg0, s32 flags, f32 minSpeed, f32 maxSpeed);
void func_80800E20_chpufferfish(Actor* arg0);
void func_80800F30_chpufferfish(Actor* arg0);

void func_80800040_chpufferfish(Actor* arg0);
void func_80800000_chpufferfish(Actor* arg0);
s32 func_808003C8_chpufferfish(u8 *actor, s32 msg, s32 arg);

u32 D_80801160_chpufferfish[5] = {0x10000, 0x10000, 0x10000, 0x10000, 0x10000};
u32 D_80801174_chpufferfish[10] = {0x0,       0x0,        0x3F800000, 0x1C80049,  0x3FB33333,
                                   0x1C9000A, 0x3F400000, 0x1CA0049,  0x3FB33333, 0x1C90012};
s32 D_8080119C_chpufferfish[13] = {0x1D09DD, 0x2B0200, 0x4000022, 0x1800200, 0x4800600, 0x150000, 0x260019, 7, 0x2D0032,
    0x640020, 0xDEDEDEDE, 0xE0096, 0x960000};
s32 D_808011D0_chpufferfish[13] = {0x1D06E7, 0x140016, 0x1404002D, 0x1C20226, 0x1B0000, 34, 0x1000100, 0x800099, 0x1E0014,
    0x14000E, 0x960096, 0x150000, 0xFD0000};
s32 D_80801204_chpufferfish[13] = {0x1D06F0, 0x140016, 0x1404002D, 0x1C20226, 0x1B0000, 34, 0xCC0099, 0x66004C, 0x1E0014,
    0x14000E, 0x960096, 0x150000, 0xFD0000};
s32 D_80801238_chpufferfish[20] = {0x1D09D9, 0x161004, 0x1B0096, 0x960015, 204, 0x2B0200, 0x300002C, 0, 0, 0x640000,
    0x20FFFF, 0xFEFF0022, 0xC0017, 0xC0017, 0xE0064, 0xC8002F, 0x400040, 0, 0xA000000,
    0x330000};
s32 D_80801288_chpufferfish[4] = {0x1304FB, 0xA00CC, 0x167530, 0x1B0000};
s16 D_80801298_chpufferfish[8] = {19, 1457, 27, 1, 1000, 3000, 0, 0};
int D_808012A8_chpufferfish[18] = {0x130029A,
                                   0x6E60001,
                                   (u32) &D_80801174_chpufferfish,
                                   (u32) func_80800040_chpufferfish,
                                   (u32) func_80105834,
                                   (u32) func_80101870,
                                   0x17700000,
                                   0x0,
                                   0x0,
                                   0x200161,
                                   0x0,
                                   (u32) func_80108ED0,
                                   0x0,
                                   (u32) func_80800000_chpufferfish,
                                   (u32) func_80107C2C,
                                   -0x7FBFABF3,
                                   (u32) func_808003C8_chpufferfish,
                                   (u32) &D_80801160_chpufferfish};

void func_80800000_chpufferfish(Actor* arg0)
{
    if (!_subaddieDll_entrypoint_1(arg0)) {
        actor_mark_delete(arg0);
    } else {
        PUFFERFISH_DATA(arg0)->scale = arg0->scale;
    }
}

void func_80800040_chpufferfish(Actor* arg0)
{
    func_80800518_chpufferfish(arg0);
    func_8010D690(arg0);
    switch (arg0->unk79_4) {
        case 0:
            if (arg0->unk64_29) {
                func_80800F30_chpufferfish(arg0);
            } else {
                func_80800AB0_chpufferfish(arg0, 1, 300.0f, 300.0f);
                func_80800E20_chpufferfish(arg0);
                if (func_8010BA80(arg0, 0x26, 0x10)) {
                    arg0->unk54 += 10.0f;
                }
                if (func_8010C500(arg0) && arg0->unk58 == 0.0f) {
                    if (func_8008FCC8((s32)arg0->unk0) == 0x14) {
                        func_80800274_chpufferfish(arg0, 2);
                    } else {
                        func_80800274_chpufferfish(arg0, 1);
                    }
                }
            }
            break;

        case 1:
            func_80800AB0_chpufferfish(arg0, 2, 600.0f, 600.0f);
            func_80800E20_chpufferfish(arg0);
            if (func_8010BA80(arg0, 0x26, 0x10)) {
                arg0->unk54 += 10.0f;
            }
            if (!func_8010C500(arg0)) {
                func_80800274_chpufferfish(arg0, 0);
            }
            break;

        case 2:
            func_80800AB0_chpufferfish(arg0, 4, 450.0f, 550.0f);
            func_80800E20_chpufferfish(arg0);
            if (func_8010BA80(arg0, 0x26, 0x10)) {
                arg0->unk54 += 10.0f;
            }
            if ((!func_8010C500(arg0) || func_8008FCC8((s32)arg0->unk0) != 0x14) && arg0->unk58 == 0.0f) {
                func_80800274_chpufferfish(arg0, 0);
            }
            break;

        case 3:
        case 4:
            break;
    }
}

void func_80800274_chpufferfish(Actor* arg0, s32 state)
{
    switch (state) {
        case 0:
            arg0->unk58 = 5.0f;
            break;

        case 1:
            break;

        case 3:
            func_8080086C_chpufferfish(arg0, 2);
            func_80101CDC(arg0, 0.5f);
            actor_disableCollision(arg0);
            break;

        case 4:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801288_chpufferfish);
            func_800BBCB8(arg0->position, arg0->position, arg0->scale, 0xA, D_80801238_chpufferfish);
            func_800BBCB8(arg0->position, arg0->position, arg0->scale, 2, D_8080119C_chpufferfish);
            func_800BBCB8(arg0->position, arg0->position, arg0->scale, 0x10, D_808011D0_chpufferfish);
            func_800BBCB8(arg0->position, arg0->position, arg0->scale, 6, D_80801204_chpufferfish);
            if (!func_80107070(arg0, 3)) {
                actor_mark_delete(arg0);
            }
            break;
    }
    arg0->unk79_4 = state;
}

s32 func_808003C8_chpufferfish(u8 *actor, s32 msg, s32 arg)
{
    u32 bits;

    switch (msg) {
        case 0x3E:
            bits = *(u32 *) ((s8 *) actor + 0x70);
            func_80102924(
                actor,
                func_80102D78(actor, func_800CC63C((bits >> 0x19) - 1,
                                                     (s32) ((u32) (bits << 0x16) >> 0x1A) - 1)));
            func_80800274_chpufferfish(actor, 2);
            return 1;
        case 0x40:
            func_80800274_chpufferfish(actor, 3);
            return 1;
        case 0x8F:
            if ((arg == 1) || ((arg != 2) && (arg != 3) && (arg == 4))) {
                func_80800274_chpufferfish(actor, 0);
                func_8080086C_chpufferfish(actor, 1);
            }
            return 1;
        case 0x1:
            func_80800274_chpufferfish(actor, 0);
            if ((s32) ((u32) (u16) *(u16 *) ((s8 *) actor + 0x72) >> 0xA) != 1) {
                func_8080086C_chpufferfish(actor, 4);
            }
            *(f32 *) ((s8 *) actor + 0x2C) = 2.0f;
            return 1;
        case 0x2:
            func_80800274_chpufferfish(actor, 0);
            func_80107070(actor, 1);
            return 1;
        default:
            return 0;
    }
}

void func_80800518_chpufferfish(Actor* arg0)
{
    f32 inflate;
    f32 deflate;

    switch (arg0->unk70_10) {
        case 1:
            if (func_80101F24(arg0) > 0.1f && func_80101F24(arg0) < 0.7f && rand_f() < 0.5f) {
                func_8080093C_chpufferfish(arg0, 1);
            }
            if (arg0->unk64_29) {
                if (timer_reachedZero_dupe(&PUFFERFISH_DATA(arg0)->unk14) && _subaddiejoy_entrypoint_6(arg0, 1)) {
                    func_8080086C_chpufferfish(arg0, 2);
                }
            } else if (timer_reachedZero_dupe(&arg0->unk58) && func_8010C9B0(arg0->position, 500)) {
                func_8080086C_chpufferfish(arg0, 2);
            }
            break;

        case 3:
            if (func_80101F24(arg0) > 0.1f && func_80101F24(arg0) < 0.7f && rand_f() < 0.5f) {
                func_8080093C_chpufferfish(arg0, 1);
            }
            if (arg0->unk64_29) {
                if (_subaddiejoy_entrypoint_6(arg0, 0)) {
                    func_8080086C_chpufferfish(arg0, 4);
                }
            } else if (func_80101E14(arg0, 0.999f)) {
                func_8080086C_chpufferfish(arg0, 4);
            }
            break;

        case 2:
            inflate = func_80101F24(arg0);
            arg0->scale = ml_mapNormal_f(inflate, PUFFERFISH_DATA(arg0)->scale, PUFFERFISH_DATA(arg0)->scale + PUFFERFISH_DATA(arg0)->scale);
            if (func_80101DDC(arg0)) {
                _subaddieaudioloop_entrypoint_2(arg0);
                if (arg0->unk79_4 == 3) {
                    func_80800274_chpufferfish(arg0, 4);
                } else {
                    func_8080086C_chpufferfish(arg0, 3);
                }
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80801298_chpufferfish);
                _subaddieaudioloop_entrypoint_0(arg0, ml_mapNormal_f(inflate, 0.8f, 1.4f));
            }
            break;

        case 4:
            deflate = func_80101F24(arg0);
            arg0->scale = ml_mapNormal_f(deflate, PUFFERFISH_DATA(arg0)->scale, PUFFERFISH_DATA(arg0)->scale + PUFFERFISH_DATA(arg0)->scale);
            if (func_80101E14(arg0, 0.1f)) {
                _subaddieaudioloop_entrypoint_2(arg0);
                func_8080086C_chpufferfish(arg0, 1);
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80801298_chpufferfish);
                _subaddieaudioloop_entrypoint_0(arg0, ml_mapNormal_f(deflate, 0.8f, 1.4f));
            }
            func_8080093C_chpufferfish(arg0, 1);
            break;
    }
}

void func_8080086C_chpufferfish(Actor* arg0, s32 state)
{
    s32 prev;

    prev = arg0->unk70_10;
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            arg0->scale = PUFFERFISH_DATA(arg0)->scale;
            break;

        case 2:
            if (prev == 1) {
                func_80101EE4(arg0, 0.0f);
            }
            break;

        case 3:
            arg0->scale = PUFFERFISH_DATA(arg0)->scale + PUFFERFISH_DATA(arg0)->scale;
            break;

        case 4:
            if (prev == 3) {
                func_80101EE4(arg0, 0.999f);
            }
            arg0->unk58 = 5.0f;
            PUFFERFISH_DATA(arg0)->unk14 = 2.0f;
            break;
    }
}

void func_8080093C_chpufferfish(Actor* arg0, s32 arg1)
{
    f32 pos[3];
    s32 bubble;

    if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, pos)) {
        ml_vec3f_assign_value(pos, pos[0] + rand_fBounded(-20.0f, 20.0f), pos[1] + rand_fBounded(-20.0f, 20.0f), pos[2] + rand_fBounded(-20.0f, 20.0f));
        bubble = _fxairbub_entrypoint_1(pos, 1.0f, pos[1] + 1000.0f, arg0->scale);
        func_800BA994((unkStruct800BA198*)bubble, arg0->rotation[0], arg0->rotation[1] - 35.0f, PUFFERFISH_DATA(arg0)->speed * 1.5f,
            arg0->rotation[0], arg0->rotation[1] + 35.0f, PUFFERFISH_DATA(arg0)->speed + PUFFERFISH_DATA(arg0)->speed);
        func_800BA22C(bubble, arg1);
    }
}

void func_80800AB0_chpufferfish(Actor* arg0, s32 flags, f32 minSpeed, f32 maxSpeed)
{
    f32 rotation[3];
    s32 atEdge;
    PufferfishArea* area;

    area = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (area->position[1] + area->unkE <= arg0->position[1]) {
        atEdge = TRUE;
        func_80102950(arg0, 355.0f);
    } else if (arg0->position[1] <= area->position[1] - area->unkE) {
        atEdge = TRUE;
        func_80102950(arg0, 5.0f);
    } else {
        atEdge = FALSE;
    }
    if (flags & 6) {
        func_8010CE28(arg0, rotation);
        if (flags & 2) {
            func_80102924(arg0, rotation[1]);
        } else {
            func_80102924(arg0, ml_normalizeAngle_f(rotation[1] - 180.0f));
        }
        rotation[0] = ml_normalizeAngle_f(-rotation[0]);
        if (rotation[0] > 25.0f && rotation[0] < 180.0f) {
            rotation[0] = 25.0f;
        } else if (rotation[0] < 335.0f && rotation[0] > 180.0f) {
            rotation[0] = 335.0f;
        }
        func_80102950(arg0, rotation[0]);
    }
    if (timer_reachedZero_dupe(&PUFFERFISH_DATA(arg0)->unk8)) {
        PUFFERFISH_DATA(arg0)->unk8 = PUFFERFISH_DATA(arg0)->unk10 = rand_fBounded(2.0f, 4.0f);
        PUFFERFISH_DATA(arg0)->targetSpeed = rand_fBounded(minSpeed, maxSpeed);
        if (!atEdge) {
            func_80102950(arg0, rand_fBounded(-8.333333f, 8.333333f));
        }
        if (flags & 5) {
            func_80102924(arg0, rand_fBounded(-35.0f, 35.0f) + arg0->rotation[1]);
        }
    }
    if (!_subaddieDll_entrypoint_11(arg0, arg0->unk54, arg0->scale * 3.0f * PUFFERFISH_DATA(arg0)->speed)) {
        func_80102924(arg0, func_80102D78(arg0, area->position));
        PUFFERFISH_DATA(arg0)->unk8 = PUFFERFISH_DATA(arg0)->unk10 = rand_fBounded(2.0f, 4.0f);
    }
    PUFFERFISH_DATA(arg0)->unk4 = ml_normalizeAngle_f(ml_map_f(func_800F1DCC(arg0->rotation[1], arg0->unk54), -180.0f, 180.0f, -15.0f, 15.0f));
    func_80102BAC(arg0, 0.05f, 0.05f, 4.0f);
    func_80102C58(arg0, 0.05f, 0.01f, 0.5f);
    arg0->rotation[2] = func_800F1FF0(arg0->rotation[2], PUFFERFISH_DATA(arg0)->unk4, 0.01f, 0.005f, 0.1f);
}

void func_80800E20_chpufferfish(Actor* arg0)
{
    f32 t;
    f32 target;

    t = ml_map_f(PUFFERFISH_DATA(arg0)->unk8, PUFFERFISH_DATA(arg0)->unk10, 0.0f, 0.0f, 1.0f);
    if (t < 0.2f) {
        target = ml_map_f(t, 0.0f, 0.2f, 0.0f, PUFFERFISH_DATA(arg0)->targetSpeed);
    } else if (t < 0.5f) {
        target = ml_map_f(t, 0.2f, 0.5f, PUFFERFISH_DATA(arg0)->targetSpeed, PUFFERFISH_DATA(arg0)->targetSpeed * 0.75f);
    } else {
        target = ml_map_f(t, 0.5f, 1.0f, PUFFERFISH_DATA(arg0)->targetSpeed * 0.75f, 0.0f);
    }
    PUFFERFISH_DATA(arg0)->speed = func_800F15F8(PUFFERFISH_DATA(arg0)->speed, target, 4.0f);
}

void func_80800F30_chpufferfish(Actor* arg0)
{
    f32 target[3];
    f32 speed;

    speed = _subaddiejoy_entrypoint_3(arg0) * 300.0f;
    func_8010D254(target);
    arg0->unk50 = func_800F1828(arg0->position, target);
    if (30.0f < arg0->unk50 && arg0->unk50 <= 180.0f) {
        arg0->unk50 = 30.0f;
    } else if (180.0f < arg0->unk50 && arg0->unk50 <= 330.0f) {
        arg0->unk50 = 330.0f;
    }
    if (PUFFERFISH_DATA(arg0)->speed <= speed) {
        PUFFERFISH_DATA(arg0)->speed = speed;
    } else {
        PUFFERFISH_DATA(arg0)->speed -= PUFFERFISH_DATA(arg0)->speed * 0.02f;
        if (PUFFERFISH_DATA(arg0)->speed < 30.0f) {
            PUFFERFISH_DATA(arg0)->speed = 0.0f;
        }
    }
    PUFFERFISH_DATA(arg0)->targetSpeed = PUFFERFISH_DATA(arg0)->speed;
    PUFFERFISH_DATA(arg0)->unk4 = ml_normalizeAngle_f(ml_map_f(func_800F1DCC(arg0->rotation[1], arg0->unk54), -180.0f, 180.0f, -15.0f, 15.0f));
    func_80102BAC(arg0, 0.5, 0.5f, 5.0f);
    func_80102C58(arg0, 0.5, 0.5f, 5.0f);
    arg0->rotation[2] = func_800F1FF0(arg0->rotation[2], PUFFERFISH_DATA(arg0)->unk4, 0.01f, 0.005f, 0.1f);
    func_8010BA80(arg0, 0x200006, 0x20);
}

ActorData* chpufferfish_entrypoint_0()
{
    return &D_808012A8_chpufferfish;
}
