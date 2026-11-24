#include "ch/bad/jinjo.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} BadJinjoData;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 home[3];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u8 unk24;
} BadJinjoMem;

#define BADJINJO_DATA(a) ((BadJinjoData*)(a)->actorData)

void func_80800E28_chbadjinjo(Actor* arg0, s32 state);
s32 func_80800F7C_chbadjinjo(Actor* arg0);
void func_80801054_chbadjinjo(Actor* arg0, s16* sfx, f32 frame);
void func_80801090_chbadjinjo(Actor* arg0, s16* sfx);
void func_80801118_chbadjinjo(Actor* arg0);

extern u8 D_8012762C;

typedef struct {
    f32 xyz[3];
} BadJinjoVector;

void func_808003EC_chbadjinjo(Actor *actor);
void func_8080059C_chbadjinjo(Actor* arg0);
void func_80800DF0_chbadjinjo(s32 arg0);
void func_80800358_chbadjinjo(Actor* arg0);
s32 func_80800C90_chbadjinjo(Actor* arg0, s32 msg, s32 arg2);

// TU-NOTE: this overlay's .data is defined here in C. The tables point to functions of this
// file, and IDO's assembler schedules some of them differently unless the tables are in the
// same unit. The extern declarations above are typed to match (D_80801288 int[], D_808012D0 and
// D_808012DC s32[]); values come from the ROM.
u32 D_808011E0_chbadjinjo[5] = {0x10000, 0x80000, 0x80000, 0x90000, 0xA0000};
u32 D_808011F4_chbadjinjo[22] = {0x0,        0x0,       0x3FC00000, 0x2D0044, 0x3FC00000, 0x2D0042,
                                 0x3FC00000, 0x2F0042,  0x3F400000, 0x310042, 0x3F19999A, 0x1AD0401,
                                 0x3F19999A, 0x1AD0001, 0x3FC00000, 0xF70002, 0x3FC00000, 0xF70084,
                                 0x0,        0x0,       0x3FC00000, 0x2D0001};
s32 D_8080124C_chbadjinjo[15] = {42, 0x3F8CCCCD, 0xFD0000, 30, 0x3F400000, 0x21C0000, 16, 0x3F400000, 0x20E0000,
    20, 0x3F400000, 0x2180000, 6, 0x3F400000, 0x20A0000};
int D_80801288_chbadjinjo[18] = {0x231019C,
                                 0x6430001,
                                 (u32) &D_808011F4_chbadjinjo,
                                 (u32) func_8080059C_chbadjinjo,
                                 (u32) func_80105834,
                                 (u32) func_801018A4,
                                 0x7D00000,
                                 0x3F4CCCCD,
                                 0x0,
                                 0x2840321,
                                 (u32) func_80800DF0_chbadjinjo,
                                 (u32) func_80108ED0,
                                 0x280000,
                                 (u32) func_80800358_chbadjinjo,
                                 (u32) func_80107C2C,
                                 -0x7FCDAFF3,
                                 (u32) func_80800C90_chbadjinjo,
                                 (u32) &D_808011E0_chbadjinjo};
s32 D_808012D0_chbadjinjo[3] = {0x1304B0, 0x1655F0, 0x0};
s32 D_808012DC_chbadjinjo[3] = {0x1304AF, 0x1655F0, 0x0};
s16 D_808012E8_chbadjinjo[8] = {19, 1556, 10, 486, 22, 22000, 0, 0};
s16 D_808012F8_chbadjinjo[8] = {19, 1202, 10, 384, 22, 22000, 0, 0};
s16 D_80801308_chbadjinjo[14] = {19, 1039, 22, 22000, 0, 0, 19, 1082, 10, 384, 22, 32767, 0, 0};
s16 D_80801324_chbadjinjo[6] = {19, 1050, 22, 22000, 0, 0};
BadJinjoVector D_80801330_chbadjinjo = {0.0f, 75.0f, 0.0f};
BadJinjoVector D_8080133C_chbadjinjo = {0.0f, 75.0f, 0.0f};
s32 D_80801348_chbadjinjo[10] = {0, 0x3F59999A, 0x3E800000, 0x3F800000, 0x3F000000, 0x3F59999A, 0x3F400000, 0x3F800000,
    0x3F800000, 0x3F59999A};
Vec3f D_80801370_chbadjinjo = {{0.9f, -0.002f, 0.3f}};
f32 D_8080137C_chbadjinjo[2] = {0.6f, -1.0f};
s16 D_80801384_chbadjinjo[14] = {43, 44, 45, 46, 134, 135, 136, 137, 138, 0, 0, 0, 0, 0};

ActorData* chbadjinjo_entrypoint_0()
{
    return &D_80801288_chbadjinjo;
}
void func_8080000C_chbadjinjo(s32 handle, f32* position, s32 arg2)
{
    func_800BA3FC(handle, ASSET_9EA_DARK_ORANGE_SPARKLE);
    func_800BA450(handle, 0, -250, 0, 0, -250, 0);
    func_800BA594(handle, 0.4f, 0.8f);
    func_800BA75C(handle, position);
    func_800BA7FC(handle, 0.03f, 0.03f);
    func_800BA834(handle, 0, 0, 200, 0, 0, 240);
    func_800BA8F8(handle, 0.7f, 0.7f);
    func_800BA5A8(handle, 0x1000);
    func_800BA7C4(handle, 0.5f, 0.5f);
}

void func_8080010C_chbadjinjo(f32* position, f32 yaw, s32 arg2)
{
    s32 handle;

    handle = func_800B53A4(10);
    func_8080000C_chbadjinjo(handle, position, arg2);
    func_800BA994(handle, -15, -60.0f + yaw, 350, -5, 60.0f + yaw, 450);
    func_800BA22C(handle, 10);
}

void func_808001B0_chbadjinjo(Actor* arg0, f32* position, f32 yaw, s32 arg3)
{
    s32 handle;

    handle = func_800B53A4(4);
    func_8080000C_chbadjinjo(handle, position, arg3);
    func_800BA994(handle, -15, -60.0f + yaw, 50, -5, 60.0f + yaw, 150);
    func_800BA22C(handle, 4);
    if (rand_percentChance(0.1f)) {
        func_80801090_chbadjinjo(arg0, D_808012D0_chbadjinjo);
    }
}

f32 func_80800278_chbadjinjo(void)
{
    switch (D_8012762C) {
        case 0x13:
            return 420.0f;
        case 0x10:
            return 440.0f;
        case 0xF:
            return 460.0f;
        case 0x12:
            return 450.0f;
        case 0x14:
            return 500.0f;
        case 0x15:
            return 550.0f;
        case 0x16:
            return 600.0f;
        case 0x17:
            return 650.0f;
        case 0x18:
            return 700.0f;
        case 0x19:
            return 630.0f;
        case 0x1A:
            return 600.0f;
    }
    return 0.0f;
}

void func_80800358_chbadjinjo(Actor* arg0)
{
    BadJinjoMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_800D395C()) {
        actor_mark_delete(arg0);
        return;
    }
    _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
    BADJINJO_DATA(arg0)->unkC = 0.0f;
    BADJINJO_DATA(arg0)->unk14 = 0.0f;
    ml_vec3f_copy(mem->home, arg0->position);
    mem->unk24 = rand_iBounded(0, 9);
    BADJINJO_DATA(arg0)->unk18 = func_80800278_chbadjinjo();
}

// Attack/particle tick: cooldown, then burst attack if the player is near.
void func_808003EC_chbadjinjo(Actor *actor)
{
    u8 *data;
    data = actor_getAdditionalMem(actor, 0);
    if (*(f32 *) (data + 0x1C) > 0.0f) {
        *(f32 *) (data + 0x1C) -= time_getDelta();
        return;
    } else {
        *(f32 *) (data + 0x1C) = 0.5f;
    }
    if (func_800F2094(actor->rotation[1], func_8010CD28(actor)) > 120.0f) {
        return;
    }
    // within 250 units: burst attack
    if (func_8010C9B0(actor->position, 250)) {
        u8 *attack_data = actor_getAdditionalMem(actor, 0);
        BadJinjoVector emit_pos = D_80801330_chbadjinjo;
        ml_vec3f_add(emit_pos.xyz, actor->position);
        func_8080010C_chbadjinjo(emit_pos.xyz, func_8010CD28(actor), attack_data[0x24]);
        func_80801090_chbadjinjo(actor, &D_808012D0_chbadjinjo);
        actor->unk58 = 0.5f;
        *(f32 *) (attack_data + 0x20) = 0.5f;
        func_80800E28_chbadjinjo(actor, 6);
    } else {
        u8 *wander_data = actor_getAdditionalMem(actor, 0);
        BadJinjoVector emit_pos = D_8080133C_chbadjinjo;
        ml_vec3f_add(emit_pos.xyz, actor->position);
        func_808001B0_chbadjinjo(actor, emit_pos.xyz, actor->rotation[1], wander_data[0x24]);
        if (func_8001210C(7)) {
            func_80801090_chbadjinjo(actor, &D_808012DC_chbadjinjo);
        }
    }
}

void func_8080059C_chbadjinjo(Actor* arg0)
{
    BadJinjoMem* mem;
    f32 speed;
    f32 targetYaw;
    f32 diff;
    f32 target[3];
    f32 dt;
    f32 joy;

    mem = actor_getAdditionalMem(arg0, 0);
    speed = 1.0f;
    dt = time_getDelta();
    if (arg0->unk78_2) {
        func_80801118_chbadjinjo(arg0);
        return;
    }
    if (mem->unk20 > 0.0f) {
        mem->unk20 -= dt;
        arg0->unk0->unk24_22 = 0x232;
    } else {
        arg0->unk0->unk24_22 = 0x231;
    }
    timer_reachedZero(&arg0->unk58);
    func_8010D254(target);
    func_800F1E6C(arg0->position, target, &targetYaw);
    diff = func_800F1DCC(arg0->rotation[1], targetYaw);
    if (arg0->unk8C != 0) {
        speed = func_800F3780(func_80101F24(arg0), D_80801348_chbadjinjo, 5);
    }
    switch (arg0->unk70_10) {
        case 1:
            if (rand_f() < 0.015f) {
                if (func_800901CC(arg0->position, 55.0f)) {
                    func_80102424(arg0, 3);
                } else {
                    func_80102424(arg0, 2);
                }
            }
            if (func_80800F7C_chbadjinjo(arg0)) {
                func_80800E28_chbadjinjo(arg0, 5);
            }
            break;

        case 2:
            func_80801054_chbadjinjo(arg0, D_80801308_chbadjinjo, 0.2f);
            if (func_80101E14(arg0, 0.999f)) {
                func_80800E28_chbadjinjo(arg0, 1);
            }
            break;

        case 3:
            func_80801054_chbadjinjo(arg0, D_80801324_chbadjinjo, 0.2f);
            if (func_80101E14(arg0, 0.999f)) {
                func_80800E28_chbadjinjo(arg0, 1);
            }
            break;

        case 4:
            func_80105230(arg0, D_8080137C_chbadjinjo);
            if (func_80101E14(arg0, 0.999f)) {
                func_80800E28_chbadjinjo(arg0, 1);
            } else if (diff >= 0.0f) {
                arg0->rotation[1] -= 80.0f * time_getDelta();
            } else {
                arg0->rotation[1] += 80.0f * time_getDelta();
            }
            break;

        case 5:
            func_8010D254(BADJINJO_DATA(arg0)->target);
            if (arg0->unk64_29) {
                joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                BADJINJO_DATA(arg0)->unkC = BADJINJO_DATA(arg0)->unk14;
                func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
                func_8010C3A8(arg0, 0x205015, joy * speed);
                if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) < 0.05f) {
                    func_80800E28_chbadjinjo(arg0, 1);
                }
                func_808003EC_chbadjinjo(arg0);
            } else {
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    arg0->unk54 = func_80102D78(arg0, BADJINJO_DATA(arg0)->target);
                    _subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                    mem->unkC = mem->unk6;
                }
                _subaddierouteDll_entrypoint_5(arg0, mem, mem->unkC, 0.15f, 8.0f, 200.0f);
                BADJINJO_DATA(arg0)->unkC = func_800F15F8(BADJINJO_DATA(arg0)->unkC, BADJINJO_DATA(arg0)->unk14, time_getDelta() * 400.0f);
                func_801026CC(arg0, D_80801370_chbadjinjo, BADJINJO_DATA(arg0)->unkC);
                func_8010C3A8(arg0, 0x305115, speed);
                func_808003EC_chbadjinjo(arg0);
                if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                    && (!func_8010C9B0(arg0->position, 1000) || !func_8010C500(arg0))) {
                    func_80800E28_chbadjinjo(arg0, 6);
                }
            }
            break;

        case 6:
            if (func_80800F7C_chbadjinjo(arg0)) {
                func_80800E28_chbadjinjo(arg0, 5);
            }
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_80102D78(arg0, BADJINJO_DATA(arg0)->target);
                _subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                mem->unkC = mem->unk6;
            }
            _subaddierouteDll_entrypoint_5(arg0, mem, mem->unkC, 0.15f, 8.0f, 200.0f);
            BADJINJO_DATA(arg0)->unkC = func_800F15F8(BADJINJO_DATA(arg0)->unkC, BADJINJO_DATA(arg0)->unk14, time_getDelta() * 400.0f);
            func_801026CC(arg0, D_80801370_chbadjinjo, BADJINJO_DATA(arg0)->unkC);
            func_8010C3A8(arg0, 0x305115, speed);
            if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                && position_isWithinRangeOf(arg0->position, 100.0f, mem->home)) {
                func_80800E28_chbadjinjo(arg0, 1);
            }
            break;

        case 7:
            if (func_80101DDC(arg0)) {
                _subaddieDll_entrypoint_4(arg0, 0);
                if (!func_80107070(arg0, 2)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            }
            break;
    }
    if (func_801022E4(arg0) == 0x1AD) {
        func_80105230(arg0, NULL);
    }
    if (!arg0->unk64_29 && (s32)arg0->unk70_10 < 4 && (diff > 45.0f || diff < -45.0f)) {
        func_80102424(arg0, 4);
    }
    if ((s32)arg0->unk70_10 < 8) {
        func_8010D690(arg0);
    }
    func_80801118_chbadjinjo(arg0);
}

s32 func_80800C90_chbadjinjo(Actor* arg0, s32 msg, s32 arg2)
{
    BadJinjoMem* mem;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            mem = actor_getAdditionalMem(arg0, 0);
            _subaddierouteDll_entrypoint_1(arg0);
            func_80103140(arg0, 0x643, mem->unk24 + 0xC31);
            break;

        case 0x40:
            func_80801090_chbadjinjo(arg0, D_808012E8_chbadjinjo);
            func_80800E28_chbadjinjo(arg0, 7);
            break;

        case 1:
            func_80800E28_chbadjinjo(arg0, 5);
            break;

        case 2:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                if (!func_80107070(arg0, 1)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            } else {
                func_80800E28_chbadjinjo(arg0, 6);
            }
            break;

        case EVENT_1F_ACTOR_ONSCREEN:
            func_801015D0(arg0);
            func_800DF744(3, 2);
            break;

        case 0x38:
            func_80101074(D_8080124C_chbadjinjo);
            return 5;

        case 0x4D:
            if (!func_80107070(arg0, 3)) {
                return FALSE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800DF0_chbadjinjo(s32 arg0) 
{
}
s32 func_80800DF8_chbadjinjo(Actor* arg0)
{
    BadJinjoMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    return D_80801384_chbadjinjo[mem->unk24];
}

void func_80800E28_chbadjinjo(Actor* arg0, s32 state)
{
    BadJinjoMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            break;

        case 5:
            if (!func_800DA9E4(FLAG_057_FTT_MINJO, 1)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0xCE8, 3, arg0->position, func_80800DF8_chbadjinjo(arg0));
            }
            func_80801090_chbadjinjo(arg0, D_808012F8_chbadjinjo);
            BADJINJO_DATA(arg0)->unk14 = BADJINJO_DATA(arg0)->unk18;
            break;

        case 6:
            ml_vec3f_copy(BADJINJO_DATA(arg0)->target, mem->home);
            BADJINJO_DATA(arg0)->unk14 *= 0.5f;
            break;

        case 7:
            arg0->unk70_4 = 0;
            arg0->unk70_25 = arg0->unk70_4;
            arg0->unk64_30 = FALSE;
            arg0->unk64_31 = arg0->unk64_30;
            actor_disableCollision(arg0);
            _subaddieDll_entrypoint_4(arg0, 1);
            break;
    }
}

s32 func_80800F7C_chbadjinjo(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    if (arg0->unk64_29) {
        if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) > 0.1f) {
            return TRUE;
        }
        return FALSE;
    }
    if (_subaddierouteDll_entrypoint_4(arg0)) {
        if (func_8010C9B0(arg0->position, 1000) && _suchase_entrypoint_1(arg0) && func_8010C500(arg0)) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_80801054_chbadjinjo(Actor* arg0, s16* sfx, f32 frame)
{
    if (func_80101E14(arg0, frame)) {
        func_80801090_chbadjinjo(arg0, sfx);
    }
}

void func_80801090_chbadjinjo(Actor* arg0, s16* sfx)
{
    if (arg0->unk5F == 0) {
        arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        func_800C330C(arg0->unk5F, 3);
    }
    func_800C3058(arg0->unk5F, 22000);
    func_800C31DC(arg0->unk5F, 1.0f);
    func_800C4350(arg0->unk5F, arg0->position, sfx);
    func_800C3BDC(arg0->unk5F);
}

void func_80801118_chbadjinjo(Actor* arg0)
{
    if (arg0->unk5F != 0) {
        if (!func_800C3D78(arg0->unk5F)) {
            func_800C2FDC(arg0->unk5F);
            arg0->unk5F = 0;
        }
    }
}
