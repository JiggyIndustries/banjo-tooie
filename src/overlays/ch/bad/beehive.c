#include "ch/bad/beehive.h"

#define BADBEEHIVE_DATA(arg0) ((BadBeehiveActorData*)(arg0->actorData))

void func_808008F8_chbadbeehive(Actor* arg0, s32 state);
s32 func_80800990_chbadbeehive(Actor* arg0);

extern u8 D_8012762C;

void func_80800298_chbadbeehive(Actor* arg0);
void func_808008F0_chbadbeehive(s32 arg0);
void func_808000EC_chbadbeehive(Actor* arg0);
s32 func_8080070C_chbadbeehive(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800A70_chbadbeehive[5] = {0x10000, 0x40000, 0x40000, 0x50000, 0x60000};
u32 D_80800A84_chbadbeehive[14] = {0x0,       0x0,        0x3F266666, 0x540001,   0x3FC00000,
                                   0x1C70401, 0x3FC00000, 0x1C70001,  0x3FC00000, 0x1C70000,
                                   0x0,       0x0,        0x3F266666, 0x540001};
s32 D_80800ABC_chbadbeehive[12] = {3, 0x40400000, 0x2A0000, 42, 0x40333333, 0x2B0000, 43, 0x40266666, 0x2C0000, 44,
    0x4019999A, 0x2D0000};
s32 D_80800AEC_chbadbeehive[4] = {0x130404, 0xD00F3, 0x10C0016, 0x6D600000};
s32 D_80800AFC_chbadbeehive[4] = {0x13040B, 0xA0100, 0x166D60, 0};
s32 D_80800B0C_chbadbeehive[4] = {0x130407, 0xA0100, 0x166D60, 0};
int D_80800B1C_chbadbeehive[18] = {0x22F019A,
                                   0x6150001,
                                   (u32) &D_80800A84_chbadbeehive,
                                   (u32) func_80800298_chbadbeehive,
                                   (u32) func_80105834,
                                   (u32) func_801018A4,
                                   0x7D00000,
                                   0x40000000,
                                   0x0,
                                   0x2048329,
                                   (u32) func_808008F0_chbadbeehive,
                                   (u32) func_80108ED0,
                                   0x1C0000,
                                   (u32) func_808000EC_chbadbeehive,
                                   (u32) func_80107C2C,
                                   -0x7FCDAFE3,
                                   (u32) func_8080070C_chbadbeehive,
                                   (u32) &D_80800A70_chbadbeehive};
f32 D_80800B64_chbadbeehive[4] = {0.45f, 0.55f, 0.6f, -1.0f};
f32 D_80800B74_chbadbeehive[7] = {0.45f, 0.55f, 0.6f, 0.9f, 0.95f, 0.0f, -1.0f};
s32 D_80800B90_chbadbeehive[18] = {0, 0x3E99999A, 0x3D4CCCCD, 0x3F19999A, 0x3E800000, 0x3F99999A, 0x3ECCCCCD, 0x3F19999A,
    0x3EF5C28F, 0x3E99999A, 0x3F051EB8, 0x3F19999A, 0x3F400000, 0x3F99999A, 0x3F733333,
    0x3F19999A, 0x3F800000, 0x3E99999A};
Vec3f D_80800BD8_chbadbeehive = {{2.1f, -0.004f, 0.4f}};
s32 D_80800BE4_chbadbeehive[19] = {0x1D09C9, 0x160238, 0x150013, 0x660020, 0xFAFAFA78, 0x1E000A, 0x14002C, 20, 0, 0x320000,
    0x2B0133, 0x1660022, 0x2000280, 0x4000480, 0x180000, 128, 0x800000, 0, 0};

ActorData* chbadbeehive_entrypoint_0()
{
    return &D_80800B1C_chbadbeehive;
}

f32 func_8080000C_chbadbeehive(void)
{
    switch (D_8012762C) {
        case 0x13:
            return 420.0f;
        case 0x10:
            return 440.0f;
        case 0xF:
            return 460.0f;
        case 0x12:
            return 480.0f;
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
            return 700.0f;
    }
    return 0.0f;
}

void func_808000EC_chbadbeehive(Actor* arg0)
{
    BadBeehiveRoute* route;

    route = actor_getAdditionalMem(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, route, arg0->position);
    BADBEEHIVE_DATA(arg0)->unkC = 0.0f;
    BADBEEHIVE_DATA(arg0)->unk14 = 0.0f;
    ml_vec3f_copy(route->home, arg0->position);
    BADBEEHIVE_DATA(arg0)->unk18 = func_8080000C_chbadbeehive();
}

void func_80800158_chbadbeehive(Actor* arg0)
{
    s32 play;

    play = FALSE;
    switch (func_801022E4(arg0)) {
        case 0x1C7:
            if (func_80101E14(arg0, 0.48f) || func_80101E14(arg0, 0.98f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AEC_chbadbeehive);
            }
            if (func_80101E4C(arg0, D_80800B74_chbadbeehive)) {
                play = TRUE;
            }
            break;

        case 0x54:
            if (func_80101E4C(arg0, D_80800B64_chbadbeehive)) {
                play = TRUE;
            }
            break;
    }
    if (play) {
        func_800C3CE8(arg0->unk5F);
        func_800C301C(arg0->unk5F, 0x447);
        func_800C3058(arg0->unk5F, 12000);
        func_800C31DC(arg0->unk5F, func_80101F24(arg0) + 0.5f);
        func_800C35E8(arg0->unk5F, arg0->position);
        func_800C3584(arg0->unk5F, 300.0f, 1500.0f);
        func_800C330C(arg0->unk5F, 3);
        func_800C3BDC(arg0->unk5F);
    }
}

void func_80800298_chbadbeehive(Actor* arg0)
{
    BadBeehiveRoute* route;
    f32 speed;
    f32 joy;

    route = actor_getAdditionalMem(arg0, 0);
    speed = func_800F3780(func_80101F24(arg0), D_80800B90_chbadbeehive, 9);
    if (arg0->unk7A_2) {
        return;
    }
    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk64_29) {
                if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) > 0.1f) {
                    func_808008F8_chbadbeehive(arg0, 2);
                }
            } else if (func_80800990_chbadbeehive(arg0)) {
                func_808008F8_chbadbeehive(arg0, 2);
            }
            break;

        case 2:
            func_801026CC(arg0, D_80800BD8_chbadbeehive, BADBEEHIVE_DATA(arg0)->unkC);
            func_8010D254(BADBEEHIVE_DATA(arg0)->target);
            if (arg0->unk64_29) {
                joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                BADBEEHIVE_DATA(arg0)->unkC = BADBEEHIVE_DATA(arg0)->unk14;
                func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
                func_8010C3A8(arg0, 0x205015, joy * speed);
                if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) == 0.0f) {
                    func_808008F8_chbadbeehive(arg0, 1);
                }
            } else {
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    arg0->unk54 = func_80102D78(arg0, BADBEEHIVE_DATA(arg0)->target);
                    _subaddierouteDll_entrypoint_7(arg0, route, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                    route->unkC = route->unk6;
                }
                _subaddierouteDll_entrypoint_5(arg0, route, route->unkC, 0.15f, 8.0f, 200.0f);
                BADBEEHIVE_DATA(arg0)->unkC = func_800F15F8(BADBEEHIVE_DATA(arg0)->unkC, BADBEEHIVE_DATA(arg0)->unk14, time_getDelta() * 400.0f);
                func_8010C3A8(arg0, 0x305115, speed);
                if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                    && (!func_8010C9B0(arg0->position, 1000) || !func_8010C500(arg0))) {
                    func_808008F8_chbadbeehive(arg0, 3);
                }
            }
            break;

        case 3:
            func_801026CC(arg0, D_80800BD8_chbadbeehive, BADBEEHIVE_DATA(arg0)->unkC);
            if (func_80800990_chbadbeehive(arg0)) {
                func_808008F8_chbadbeehive(arg0, 2);
            }
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_80102D78(arg0, BADBEEHIVE_DATA(arg0)->target);
                _subaddierouteDll_entrypoint_7(arg0, route, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                route->unkC = route->unk6;
            }
            _subaddierouteDll_entrypoint_5(arg0, route, route->unkC, 0.15f, 8.0f, 200.0f);
            BADBEEHIVE_DATA(arg0)->unkC = func_800F15F8(BADBEEHIVE_DATA(arg0)->unkC, BADBEEHIVE_DATA(arg0)->unk14, time_getDelta() * 400.0f);
            func_8010C3A8(arg0, 0x305115, speed);
            if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                && position_isWithinRangeOf(arg0->position, 100.0f, route->home)) {
                func_808008F8_chbadbeehive(arg0, 1);
            }
            break;
    }
    if ((s32)arg0->unk70_10 < 4) {
        func_8010C908(arg0, arg0->position);
    }
    func_80800158_chbadbeehive(arg0);
}

s32 func_8080070C_chbadbeehive(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];
    Actor* other;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            arg0->unk5F = func_800C2E04();
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case 0x40:
            ml_vec3s_to_vec3f(pos, &((Unk80132ED0*)arg2)->unk0->unk4);
            pos[1] = arg0->position[1];
            _chexploder_entrypoint_3(arg0, pos, 0x20);
            break;

        case 0x90:
            other = func_80106790(func_80101080());
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AFC_chbadbeehive);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800B0C_chbadbeehive);
            func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_80800BE4_chbadbeehive);
            if (!func_80107070(arg0, 3)) {
                actor_mark_delete(arg0);
            }
            _chexploder_entrypoint_15((s32)other, 2, 1.0f);
            _chexploder_entrypoint_9(other, 3, 2);
            break;

        case 1:
            func_808008F8_chbadbeehive(arg0, 2);
            break;

        case 2:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                if (!func_80107070(arg0, 1)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            } else {
                func_808008F8_chbadbeehive(arg0, 3);
            }
            break;

        case EVENT_1F_ACTOR_ONSCREEN:
            func_801015D0(arg0);
            func_800DF744(3, 2);
            break;

        case 0x38:
            func_80101074(D_80800ABC_chbadbeehive);
            return 4;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808008F0_chbadbeehive(s32 arg0)
{
}

void func_808008F8_chbadbeehive(Actor* arg0, s32 state)
{
    BadBeehiveRoute* route;

    route = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            break;

        case 2:
            BADBEEHIVE_DATA(arg0)->unk14 = BADBEEHIVE_DATA(arg0)->unk18;
            break;

        case 3:
            ml_vec3f_copy(BADBEEHIVE_DATA(arg0)->target, route->home);
            BADBEEHIVE_DATA(arg0)->unk14 *= 0.5f;
            break;
    }
}

s32 func_80800990_chbadbeehive(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    if (_subaddierouteDll_entrypoint_4(arg0)) {
        if (func_8010C9B0(arg0->position, 1000) && _suchase_entrypoint_1(arg0) && func_8010C500(arg0)) {
            return TRUE;
        }
    }
    return FALSE;
}
