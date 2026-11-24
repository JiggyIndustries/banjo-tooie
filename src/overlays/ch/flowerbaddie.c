#include "ch/flowerbaddie.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
} FlowerBaddieData;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 unkC;
} FlowerBaddieRoute;

#define FLOWERBADDIE_DATA(a) ((FlowerBaddieData*)(a)->actorData)

void func_808006A0_chflowerbaddie(Actor* arg0);
s32 func_808007F0_chflowerbaddie(Actor* arg0);
void func_80800980_chflowerbaddie(Actor* arg0, f32* frames);
s32 func_808009F0_chflowerbaddie(Actor* arg0, FlowerBaddieRoute* route, f32 arg2);

void func_8080005C_chflowerbaddie(Actor* arg0);
void func_80800610_chflowerbaddie(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chflowerbaddie(Actor* arg0);
s32 func_80800380_chflowerbaddie(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800B70_chflowerbaddie[18] = {0x0,        0x0,        0x3FF33333, 0x39D0001,  0x3FF33333,
                                     0x39E0002,  0x3F547AE1, 0x39F0301,  0x3F400000, 0x3A00002,
                                     0x3F75C28F, 0x3A10002,  0x3FF33333, 0x39D0001,  0x0,
                                     0x0,        0x3FF33333, 0x39D0001};
u32 D_80800BB8_chflowerbaddie[5] = {0x10000, 0x60000, 0x60000, 0x70000, 0x80000};
s32 D_80800BCC_chflowerbaddie[18] = {18, 0x3FC00000, 0xFD0000, 1, 0x3FB33333, 0x2030000, 69, 0x3FE66666, 0x460000, 81,
    0x3FE66666, 0x520000, 77, 0x3FE66666, 0x4E0000, 73, 0x3FE66666, 0x4A0000};
int D_80800C14_chflowerbaddie[18] = {0x1A9046B,
                                     0x8950001,
                                     (u32) &D_80800B70_chflowerbaddie,
                                     (u32) func_8080005C_chflowerbaddie,
                                     (u32) func_80105834,
                                     (u32) func_80800610_chflowerbaddie,
                                     0x7D00000,
                                     0x3F19999A,
                                     0x0,
                                     0x3050221,
                                     0x0,
                                     (u32) func_80108ED0,
                                     0x100000,
                                     (u32) func_8080000C_chflowerbaddie,
                                     (u32) func_80107C2C,
                                     -0x7FDDABE3,
                                     (u32) func_80800380_chflowerbaddie,
                                     (u32) &D_80800BB8_chflowerbaddie};
u32 D_80800C5C_chflowerbaddie[3] = {0x1304D5, 0xD00F3, 0x10C0000};
s32 D_80800C68_chflowerbaddie[6] = {0x3F000000, 0x3F800000, 0x3F400000, 0x3E4CCCCD, 0x3F800000, 0x3F800000};
f32 D_80800C80_chflowerbaddie[5] = {0.56f, 0.68f, 0.79f, 0.89f, -1.0f};
f32 D_80800C94_chflowerbaddie[5] = {0.0f, 0.25f, 0.5f, 0.75f, -1.0f};
s32 D_80800CA8_chflowerbaddie[6] = {0, 0x3F800000, 0x3F000000, 0x3E4CCCCD, 0x3F800000, 0x3F800000};
s32 D_80800CC0_chflowerbaddie[3] = {0x130484, 0xD00F3, 0x10C0000};
s32 D_80800CCC_chflowerbaddie[9] = {0x1D09DD, 0x220180, 0x2000200, 0x2800015, 153, 0x190000, 0x7002D, 0x320064, 0};
s32 D_80800CF0_chflowerbaddie[5] = {0x2B0166, 0x199000E, 0x1E003C, 0x20FF80, 0xFFBE0000};
s32 D_80800D04_chflowerbaddie[5] = {0x2B0199, 0x1CC000E, 0x3C0064, 0x2080C0, 0xFFBE0000};
s32 D_80800D18_chflowerbaddie[4] = {0x2B0133, 0x1660020, 0xFFFF40E0, 0};
s16 D_80800D28_chflowerbaddie[12] = {774, 19, 1023, 13, 294, 320, 22, 15000, 3, 0, 0, 0};

ActorData* chflowerbaddie_entrypoint_0()
{
    return &D_80800C14_chflowerbaddie;
}
void func_8080000C_chflowerbaddie(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    FLOWERBADDIE_DATA(arg0)->unkC = 600.0f;
    arg0->unk64_20 = FALSE;
}

void func_8080005C_chflowerbaddie(Actor* arg0)
{
    FlowerBaddieRoute* route;

    route = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk78_2) {
        return;
    }
    func_8010D254(FLOWERBADDIE_DATA(arg0)->target);
    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            if (func_808007F0_chflowerbaddie(arg0)) {
                func_80102424(arg0, 2);
            }
            break;

        case 2:
            if (func_80101F24(arg0) > 0.1f) {
                arg0->unk64_20 = TRUE;
            } else {
                arg0->unk64_20 = FALSE;
            }
            func_80800980_chflowerbaddie(arg0, D_80800C80_chflowerbaddie);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C5C_chflowerbaddie, 0.15f);
            if (func_80101F24(arg0) > 0.5f) {
                if (!func_808009F0_chflowerbaddie(arg0, route, func_800F3780(func_80101F24(arg0), D_80800C68_chflowerbaddie, 3))) {
                    break;
                }
            } else {
                if (arg0->unk64_29) {
                    _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                } else {
                    arg0->unk54 = func_80102D78(arg0, FLOWERBADDIE_DATA(arg0)->target);
                }
                func_80102B2C(arg0, time_getDelta() * 120.0f);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 3);
            }
            break;

        case 3:
            func_80800980_chflowerbaddie(arg0, D_80800C94_chflowerbaddie);
            if (arg0->unk58 > 0.0f) {
                break;
            }
            func_808009F0_chflowerbaddie(arg0, route, func_800F3780(func_80101F24(arg0), D_80800CA8_chflowerbaddie, 3));
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C5C_chflowerbaddie, 0.08f);
            if (func_80101F24(arg0) > 0.7f) {
                arg0->unk64_20 = FALSE;
            } else {
                arg0->unk64_20 = TRUE;
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 1);
            }
            break;

        case 5:
            if (func_80101DDC(arg0)) {
                if (!func_808007F0_chflowerbaddie(arg0)) {
                    func_80102424(arg0, arg0->unk64_20 ? 4 : 1);
                } else {
                    func_80102424(arg0, arg0->unk64_20 ? 3 : 2);
                }
            }
            break;
    }
}

s32 func_80800380_chflowerbaddie(Actor* arg0, s32 msg, s32 arg2)
{
    s32 i;
    s16 ids[18];
    Actor* exploder;
    Unk80132ED0* other;
    f32 pos[3];

    switch (msg) {
        case 0x3E:
            arg0->unk58 = 1.0f;
            break;

        case 0x3F:
            if (arg0->unk70_10 != 5 && !arg0->unk78_2) {
                _subaddieaudioloop_entrypoint_2(arg0);
                func_80102424(arg0, 5);
                arg0->unk58 = 1.0f;
            }
            break;

        case 0x40:
            other = *(Unk80132ED0**)&arg2;
            _chexploder_entrypoint_4(arg0, &other->unk0->unk4, 4);
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800CC0_chflowerbaddie);
            break;

        case 0x90:
            exploder = func_80106790(func_80101080());
            for (i = 0x44; i < 0x53; i++) {
                ids[i - 0x44] = i;
            }
            ids[i++ - 0x44] = 0x5B;
            ids[i++ - 0x44] = 0x5C;
            ids[i - 0x44] = -1;
            _chexploder_entrypoint_9(exploder, 2, 0);
            _chexploder_entrypoint_9(exploder, 3, 0);
            _chexploder_entrypoint_9(exploder, 4, 1);
            _chexploder_entrypoint_9(exploder, 5, 2);
            _chexploder_entrypoint_9(exploder, 6, 1);
            _chexploder_entrypoint_10(exploder, ids);
            _chexploder_entrypoint_6(exploder, 600.0f, 800.0f);
            _chexploder_entrypoint_7(exploder, -800.0f, -600.0f);
            _chexploder_entrypoint_8(exploder, 80.0f, 160.0f);
            func_808006A0_chflowerbaddie(arg0);
            if (!func_80107070(arg0, 3)) {
                actor_mark_delete(arg0);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case 0x38:
            func_80101074(D_80800BCC_chflowerbaddie);
            return 6;

        case 0x97:
            ml_vec3f_assign_value(pos, 0.0f, 300.0f, 0.0f);
            func_80101010(pos);
            break;

        case 2:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                func_80107070(arg0, 1);
                arg0->unk64_20 = FALSE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800610_chflowerbaddie(Actor* arg0, GraphicsBuffers* arg1)
{
    func_800DF744(3, arg0->unk64_20 ? 1 : 0);
    func_800DF744(4, arg0->unk64_20 ? 2 : 1);
    func_800DF744(5, 1);
    func_800DF744(6, 0);
    func_80101870(arg0, arg1);
}

void func_808006A0_chflowerbaddie(Actor* arg0)
{
    f32 pos[3];
    s32 fx;

    func_80103DFC(arg0, pos);
    fx = func_800B53A4(1);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800D18_chflowerbaddie);
    func_800BA22C(fx, 1);
    fx = func_800B53A4(2);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800CF0_chflowerbaddie);
    func_800BA22C(fx, 2);
    fx = func_800B53A4(4);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(fx, pos, pos, arg0->scale, D_80800D04_chflowerbaddie);
    func_800BA22C(fx, 4);
    arg0->unk64_20 = FALSE;
}

s32 func_808007F0_chflowerbaddie(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    if (arg0->unk64_29) {
        return TRUE;
    }
    if (func_801072A8(arg0)) {
        return FALSE;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return FALSE;
    }
    if (!func_8010C9FC(arg0->position, 1000, 500, -50)) {
        return FALSE;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return FALSE;
    }
    return _suchase_entrypoint_0() == arg0->unk0;
}

s32 func_808008D4_chflowerbaddie(Actor* arg0)
{
    if (arg0->unk64_29) {
        return FALSE;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return FALSE;
    }
    if (!func_8010C9FC(arg0->position, 1000, 500, -50)) {
        return TRUE;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return TRUE;
    }
    return _suchase_entrypoint_0() != arg0->unk0;
}

void func_80800980_chflowerbaddie(Actor* arg0, f32* frames)
{
    if (func_80101E4C(arg0, frames)) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            func_800C4350(arg0->unk5F, arg0->position, D_80800D28_chflowerbaddie);
        }
        func_800C3BDC(arg0->unk5F);
    }
}

s32 func_808009F0_chflowerbaddie(Actor* arg0, FlowerBaddieRoute* route, f32 arg2)
{
    f32 dt;
    f32 joy;

    dt = time_getDelta();
    if (arg0->unk64_29) {
        joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102B2C(arg0, dt * 120.0f);
        func_8010C3A8(arg0, 0x205025, joy * arg2);
    } else {
        if (_subaddierouteDll_entrypoint_4(arg0)) {
            arg0->unk54 = func_80102D78(arg0, FLOWERBADDIE_DATA(arg0)->target);
            _subaddierouteDll_entrypoint_7(arg0, route, arg0->rotation[1], arg0->unk54, 350.0f, 0x5000);
            route->unkC = route->unk6;
        }
        func_80102B2C(arg0, dt * 120.0f);
        func_8010C3A8(arg0, 0x5325, arg2);
    }
    if (func_808008D4_chflowerbaddie(arg0)) {
        _subaddieaudioloop_entrypoint_2(arg0);
        func_80102424(arg0, 4);
        return FALSE;
    }
    return TRUE;
}
