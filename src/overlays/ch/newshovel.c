#include "ch/newshovel.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 gravity;
} NewShovelData;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ s16 unk10;
} NewShovelMem;

#define NEWSHOVEL_DATA(a) ((NewShovelData*)(a)->actorData)

void func_80800570_chnewshovel(Actor* arg0);
s32 func_80800610_chnewshovel(Actor* arg0);
s32 func_808006B0_chnewshovel(Actor* arg0, s32 state);
s32 func_808007F8_chnewshovel(Actor* arg0, s32 arg1);
s32 func_80800930_chnewshovel(Actor* arg0);
s32 func_80800A50_chnewshovel(Actor* arg0);
s32 func_80800B5C_chnewshovel(Actor* arg0);
s32 func_80800BC0_chnewshovel(Actor* arg0);
s32 func_80800C58_chnewshovel(Actor* arg0);
void func_80800CC4_chnewshovel(Actor* arg0);
void func_80800D18_chnewshovel(Actor* arg0);
s32 func_80800DC8_chnewshovel(Actor* arg0);

void func_8080004C_chnewshovel(Actor* arg0);
void func_80800310_chnewshovel(Actor* arg0);
void func_8080000C_chnewshovel(Actor* arg0);
s32 func_80800330_chnewshovel(Actor* arg0, s32 msg, s32 arg2);

// TU-NOTE: the overlay's .data is defined in C here, values taken from the ROM. The tables point to
// functions of this file, and IDO's assembler schedules some of them differently unless the tables
// are in the same unit. D_80800FB4_chnewshovel is declared as int[], D_80801064_chnewshovel as s32[],
// D_808010B0_chnewshovel as u32[] to match the object.
u8 D_80800F50_chnewshovel[80] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0,  0x3F, 0x70, 0xA3, 0xD7, 0x1, 0xB8, 0x0, 0x44,
    0x3F, 0x70, 0xA3, 0xD7, 0x1, 0xB8, 0x0, 0x42, 0x3F, 0x19, 0x99, 0x9A, 0x1, 0xB9, 0x0, 0x42,
    0x3F, 0x66, 0x66, 0x66, 0x1, 0xBA, 0x0, 0x2,  0x40, 0x40, 0x0,  0x0,  0x1, 0xBB, 0x0, 0x2,
    0x3F, 0x19, 0x99, 0x9A, 0x1, 0xB9, 0x0, 0x42, 0x3F, 0x70, 0xA3, 0xD7, 0x1, 0xB8, 0x0, 0x44,
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0,  0x3F, 0x70, 0xA3, 0xD7, 0x1, 0xB8, 0x0, 0x44};
u8 D_80800FA0_chnewshovel[20] = {0x0, 0x1, 0x0, 0x0, 0x0, 0x7, 0x0, 0x0, 0x0, 0x7,
                                 0x0, 0x0, 0x0, 0x8, 0x0, 0x0, 0x0, 0x9, 0x0, 0x0};
int D_80800FB4_chnewshovel[18] = {0xA011A,
                                  0x66F0001,
                                  (u32) &D_80800F50_chnewshovel,
                                  (u32) func_8080004C_chnewshovel,
                                  (u32) func_80102EC0,
                                  (u32) func_801018A4,
                                  0x7D00000,
                                  0x3F19999A,
                                  0x0,
                                  0x43050321,
                                  (u32) func_80800310_chnewshovel,
                                  (u32) func_80108ED0,
                                  0x140000,
                                  (u32) func_8080000C_chnewshovel,
                                  (u32) func_80107C2C,
                                  -0x7FDFEBE3,
                                  (u32) func_80800330_chnewshovel,
                                  (u32) &D_80800FA0_chnewshovel};
s32 D_80800FFC_chnewshovel[3] = {0x130407, 0xD00F3, 0x10C0000};
u32 D_80801008_chnewshovel[4] = {0x13041D, 0xD014C, 0x1660016, 0x3A980000};
u32 D_80801018_chnewshovel[3] = {0x3E19999A, 0x3ECCCCCD, 0xBF800000};
u32 D_80801024_chnewshovel[4] = {0x1303FF, 0xD00B3, 0xCC0016, 0x3E800000};
s32 D_80801034_chnewshovel[6] = {0, 0x3E19999A, 0x3F000000, 0x3F800000, 0x3F800000, 0x3E19999A};
s32 D_8080104C_chnewshovel[6] = {0, 0, 0x3F000000, 0x3F800000, 0x3F59999A, 0};
s32 D_80801064_chnewshovel[4] = {0x21000D, 0xF3010C, 0x164650, 0};
s32 D_80801074_chnewshovel[15] = {0x1D06A4, 0x161000, 0x1BFDA8, 0xFDA80027, 0xFDA8FDA8, 0x2580258, 0x2D0096, 0xC80022,
    0xC0019, 0, 0x2B0099, 0xCC0015, 179, 0xE000A, 0xF0000};
s32 D_808010B0_chnewshovel[8] = {3, 0x3F800000, 0x10000, 107, 0x3FB33333, 0x2120000, 0, 0};

ActorData* chnewshovel_entrypoint_0()
{
    return &D_80800FB4_chnewshovel;
}
void func_8080000C_chnewshovel(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    func_808007F8_chnewshovel(arg0, 0);
}

void func_8080004C_chnewshovel(Actor* arg0)
{
    s32 flags;
    NewShovelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk78_2) {
        return;
    }
    _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    flags = func_80800930_chnewshovel(arg0);
    func_80800570_chnewshovel(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (func_80800610_chnewshovel(arg0)) {
                func_808006B0_chnewshovel(arg0, 2);
            }
            break;

        case 2:
            if (func_80101DDC(arg0)) {
                func_808006B0_chnewshovel(arg0, func_80800610_chnewshovel(arg0) ? 3 : 1);
            }
            break;

        case 3:
            func_80800BC0_chnewshovel(arg0);
            if (func_80800610_chnewshovel(arg0)) {
                character_getCoords(func_8010D290(0x10000), NEWSHOVEL_DATA(arg0)->target);
                if (mem->unkC == 2) {
                    func_808006B0_chnewshovel(arg0, func_80800C58_chnewshovel(arg0) ? 4 : 3);
                }
            } else if (mem->unkC == 2) {
                func_808006B0_chnewshovel(arg0, 6);
            }
            break;

        case 4:
            if (func_80800610_chnewshovel(arg0)) {
                character_getCoords(func_8010D290(0x10000), NEWSHOVEL_DATA(arg0)->target);
            }
            if (flags & 8) {
                NEWSHOVEL_DATA(arg0)->speed = 0.0f;
            }
            if (mem->unkC == 2) {
                func_808006B0_chnewshovel(arg0, 5);
            }
            break;

        case 5:
            if (func_80101DDC(arg0)) {
                func_808006B0_chnewshovel(arg0, func_80800610_chnewshovel(arg0) ? 3 : func_80800B5C_chnewshovel(arg0) ? 1 : 6);
            }
            break;

        case 6:
            if (func_80800610_chnewshovel(arg0)) {
                if (mem->unkC == 2) {
                    func_808006B0_chnewshovel(arg0, 3);
                }
            } else {
                if (func_80800B5C_chnewshovel(arg0)) {
                    NEWSHOVEL_DATA(arg0)->speed *= 0.9f;
                }
                if (mem->unkC == 2) {
                    func_808006B0_chnewshovel(arg0, func_80800B5C_chnewshovel(arg0) ? 1 : 6);
                }
            }
            break;
    }
}

void func_80800310_chnewshovel(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_80800330_chnewshovel(Actor* arg0, s32 msg, s32 arg2)
{
    s32 expression;
    s32 handle;
    Unk80132ED0* other;
    f32 pos[3];

    switch (msg) {
        case EVENT_1F_ACTOR_ONSCREEN:
            func_801015D0(arg0);
            func_800DF744(3, 1);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            expression = _suexpression_entrypoint_7(arg0, 1, 0x5A);
            _suexpression_entrypoint_12((void*)expression, 70.0f, 10.0f);
            _suexpression_entrypoint_14((void*)expression, 1.0f, 1.0f);
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case 0x40:
            other = *(Unk80132ED0**)&arg2;
            _chskeletonexplode_entrypoint_8(arg0, &other->unk0->unk4);
            actor_disableCollision(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800FFC_chnewshovel);
            _subaddiejoy_entrypoint_10(arg0, 1.0, 0.25f);
            arg0->unk64_24 = FALSE;
            break;

        case 0xF:
            _chskeletonexplode_entrypoint_3(func_80106790(func_80101080()), 3, 2);
            if (!func_80107070(arg0, 3)) {
                actor_mark_delete(arg0);
            }
            break;

        case 0x8F:
            if (!*(s32*)&arg2) {
                func_808006B0_chnewshovel(arg0, 1);
            }
            break;

        case 2:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                if (!func_80107070(arg0, 1)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            } else {
                func_808006B0_chnewshovel(arg0, 6);
            }
            break;

        case 0x38:
            return func_80800DC8_chnewshovel(arg0);

        case 0x94:
            handle = _suexpression_entrypoint_20(arg0);
            if (!handle) {
                return FALSE;
            }
            ml_vec3f_clear(pos);
            _suexpression_entrypoint_13((void*)handle, &pos[1], pos);
            func_80101010(pos);
            break;

        case 1:
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800570_chnewshovel(Actor* arg0)
{
    switch (func_801022E4(arg0)) {
        case 0x1BB:
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801008_chnewshovel, D_80801018_chnewshovel);
            if (func_80101E14(arg0, 0.7f)) {
                func_80800CC4_chnewshovel(arg0);
                func_80800D18_chnewshovel(arg0);
            }
            break;

        case 0x1BA:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801024_chnewshovel, 0.4f);
            break;
    }
}

s32 func_80800610_chnewshovel(Actor* arg0)
{
    s32 player;

    if (arg0->unk64_29) {
        return TRUE;
    }
    player = func_8010D290(0x10000);
    if (player == -1) {
        return FALSE;
    }
    if (!func_800F6478(player)) {
        return FALSE;
    }
    if (!func_8010C550(arg0, player)) {
        return FALSE;
    }
    if (!_suchase_entrypoint_1(arg0)) {
        return FALSE;
    }
    return TRUE;
}

s32 func_808006B0_chnewshovel(Actor* arg0, s32 state)
{
    ((NewShovelMem*)actor_getAdditionalMem(arg0, 0))->unk10 = 0;
    switch (state) {
        case 1:
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 0);
            break;

        case 2:
            func_80102424(arg0, state);
            break;

        case 3:
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 1);
            break;

        case 4:
            character_getCoords(func_8010D290(0x10000), NEWSHOVEL_DATA(arg0)->target);
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 3);
            break;

        case 5:
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 0);
            break;

        case 6:
            func_80107B70(arg0, NEWSHOVEL_DATA(arg0)->target);
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 1);
            break;

        default:
            func_80102424(arg0, state);
            break;
    }
    return TRUE;
}

s32 func_808007F8_chnewshovel(Actor* arg0, s32 arg1)
{
    NewShovelMem* mem;
    f32 velocity;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0:
            NEWSHOVEL_DATA(arg0)->speed = 0;
            NEWSHOVEL_DATA(arg0)->velocity[1] = 0;
            break;

        case 1:
            velocity = arg0->scale * 450.0f;
            ml_vec3f_assign_value(NEWSHOVEL_DATA(arg0)->velocity, 0.0f, velocity, 0.0f);
            NEWSHOVEL_DATA(arg0)->gravity = (-velocity - velocity) / 0.6f;
            break;

        case 2:
            func_80800D18_chnewshovel(arg0);
            func_80800CC4_chnewshovel(arg0);
            NEWSHOVEL_DATA(arg0)->speed = 0;
            NEWSHOVEL_DATA(arg0)->velocity[1] = 0;
            break;

        case 3:
            velocity = arg0->scale * 550.0f;
            ml_vec3f_assign_value(NEWSHOVEL_DATA(arg0)->velocity, 0.0f, velocity, 0.0f);
            NEWSHOVEL_DATA(arg0)->gravity = (-velocity - velocity) / 0.765f;
            break;
    }
    mem->unkC = arg1;
    return TRUE;
}

s32 func_80800930_chnewshovel(Actor* arg0)
{
    NewShovelMem* mem;
    s32 flags;

    mem = actor_getAdditionalMem(arg0, 0);
    flags = 0;
    switch (mem->unkC) {
        case 0:
            break;

        case 1:
            NEWSHOVEL_DATA(arg0)->speed = func_800F3780(func_80101F24(arg0), D_80801034_chnewshovel, 3) * 550.0f;
            flags = func_80800A50_chnewshovel(arg0);
            if (func_80101DDC(arg0) && (flags & 8)) {
                func_808007F8_chnewshovel(arg0, 2);
            }
            break;

        case 2:
            break;

        case 3:
            NEWSHOVEL_DATA(arg0)->speed = func_800F3780(func_80101F24(arg0), D_8080104C_chnewshovel, 3) * 600.0f;
            flags = func_80800A50_chnewshovel(arg0);
            if (func_80101DDC(arg0) && (flags & 8)) {
                func_808007F8_chnewshovel(arg0, 2);
            }
            break;
    }
    return flags;
}

s32 func_80800A50_chnewshovel(Actor* arg0)
{
    s32 result;
    NewShovelMem* mem;
    f32 joy;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_29) {
        joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102BF8(arg0, 0.12f, 5.0f, 180.0f);
        result = func_8010C3A8(arg0, 0x200025, joy);
        result |= func_8010B990(arg0, 0x4004);
    } else {
        arg0->unk54 = func_80102D78(arg0, NEWSHOVEL_DATA(arg0)->target);
        _subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->unk54, 200.0f, 0x5000);
        func_80102BF8(arg0, 0.12f, 5.0f, 180.0f);
        result = func_8010B990(arg0, 0x325);
        result |= func_8010B990(arg0, 0x4004);
    }
    return result;
}

s32 func_80800B5C_chnewshovel(Actor* arg0)
{
    f32 pos[3];

    if (func_80107B70(arg0, pos)) {
        return ml_vec3f_distance_sq(arg0->position, pos) < 10000.0f;
    }
    return FALSE;
}

s32 func_80800BC0_chnewshovel(Actor* arg0)
{
    NewShovelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!arg0->unk64_29) {
        return FALSE;
    }
    if (_subaddiejoy_entrypoint_6(arg0, 0) == 1 || _subaddiejoy_entrypoint_6(arg0, 1) == 1 || _subaddiejoy_entrypoint_7(arg0, 0) == 1) {
        mem->unk10 = 1;
    }
    return mem->unk10;
}

s32 func_80800C58_chnewshovel(Actor* arg0)
{
    if (arg0->unk64_29) {
        return func_80800BC0_chnewshovel(arg0);
    }
    if (ml_vec3f_distance_sq(arg0->position, NEWSHOVEL_DATA(arg0)->target) > 40000.0f) {
        return FALSE;
    }
    return TRUE;
}

void func_80800CC4_chnewshovel(Actor* arg0)
{
    func_800C4B7C(rand_percentChance(0.5f) ? 0x517 : 0x518);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801064_chnewshovel);
}

void func_80800D18_chnewshovel(Actor* arg0)
{
    f32 pos[3];
    u8 color[4];
    s32 emitter;

    if (arg0->unk7C_12) {
        func_800F2EA0(color, &arg0->unk98);
        color[3] = 0xFF;
        ml_vec3f_copy(pos, arg0->position);
        pos[1] -= 20.0f;
        emitter = func_800B53A4(3);
        func_800BABB8(emitter, arg0->position, pos, 0.8f, D_80801074_chnewshovel);
        func_800BAB60(emitter, color);
        func_800BA22C(emitter, 3);
    }
}

s32 func_80800DC8_chnewshovel(Actor* arg0)
{
    func_80101074(D_808010B0_chnewshovel);
    return 2;
}
