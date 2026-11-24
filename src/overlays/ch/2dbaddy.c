#include "ch/2dbaddy.h"

#define BADDY_DATA(a) ((Ch2dBaddyData*)(a)->actorData)

s32 func_808003C4_ch2dbaddy(Actor* arg0);
s32 func_8080041C_ch2dbaddy(Actor* arg0);
s32 func_80800468_ch2dbaddy(Actor* arg0);
void func_808004A8_ch2dbaddy(Actor* arg0);
void func_808004F4_ch2dbaddy(Actor* arg0);
s32 func_80800564_ch2dbaddy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800700_ch2dbaddy(Actor* arg0, s32 state);
void func_80800820_ch2dbaddy(Actor* arg0);
void func_80800850_ch2dbaddy(Actor* arg0);

extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();

void func_808000A0_ch2dbaddy(Actor* arg0);
void func_8080000C_ch2dbaddy(Actor* arg0);
s32 func_808002A8_ch2dbaddy(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800970_ch2dbaddy[5] = {0x130001, 0xE0001, 0xD0001, 0x100001, 0x130003};
u32 D_80800984_ch2dbaddy[46] = {
        0x0,        0x0,       0x40A66666, 0x3800001, 0x40A66666, 0x3800001, 0x3F800000, 0x37C0001,
        0x3F800000, 0x37C0001, 0x3F800000, 0x37C0001, 0x3F800000, 0x37C0001, 0x0,        0x0,
        0x3F800000, 0x37C0001, 0x3F35C28F, 0x37D0002, 0x3F800000, 0x37C0001, 0x3F000000, 0x37F0002,
        0x3FB33333, 0x1EA0002, 0x3FB33333, 0x1EA0084, 0x40A66666, 0x3800001, 0x3F800000, 0x37C0020,
        0x0,        0x0,       0x3FA00000, 0x37B0044, 0x3F800000, 0x37C0001, 0x3FA00000, 0x37B0044,
        0x3FA00000, 0x37B0002, 0x3F800000, 0x37C0001, 0x3F8F5C29, 0x37E0002};
s32 D_80800A3C_ch2dbaddy = 18;
s32 D_80800A40_ch2dbaddy[23] = {0x40666666, 0x130000, 0x1C, 0x3FE66666, 0x1E0000,
    0xE, 0x3FE66666, 0x100000, 0x2B, 0x400CCCCD, 0x1E0000, 0x2A, 0x400CCCCD, 0x100000,
    0x1A, 0x400CCCCD, 0x2180000, 0xC, 0x400CCCCD, 0x20A0000, 0x46, 0x40733333, 0x2440000};
int D_80800A9C_ch2dbaddy[18] = {0x2F70464,
                                    0x13,
                                    (u32) &D_80800984_ch2dbaddy,
                                    (u32) func_808000A0_ch2dbaddy,
                                    (u32) func_80105834,
                                    (u32) _sucoaster_entrypoint_20,
                                    0xBB80000,
                                    0x0,
                                    0x0,
                                    0x43070329,
                                    (u32) _sucoaster_entrypoint_1,
                                    (u32) _sucoasterhit_entrypoint_0,
                                    0x0,
                                    (u32) func_8080000C_ch2dbaddy,
                                    (u32) func_80107C2C,
                                    -0x7BCDABE3,
                                    (u32) func_808002A8_ch2dbaddy,
                                    (u32) &D_80800970_ch2dbaddy};
s32 D_80800AE4_ch2dbaddy[4] = {0x130520, 0xD00F3, 0x10C0018, 0};
u32 D_80800AF4_ch2dbaddy[3] = {0x1305EC, 0xD00F3, 0x10C0000};
s16 D_80800B00_ch2dbaddy[8] = {2072, 2073, 2074, 0, 0, 0, 0, 0};

ActorData* ch2dbaddy_entrypoint_0()
{
    return &D_80800A9C_ch2dbaddy;
}

void func_8080000C_ch2dbaddy(Actor* arg0)
{
    Ch2dBaddyCoaster* coaster;

    if (_sucoaster_entrypoint_0(arg0, 0xA)) {
        func_8010A3E8(arg0, 0.55f);
        func_80102FDC(arg0, arg0->scale * 0.6f);
        coaster = _sucoaster_entrypoint_3(arg0);
        func_80800850_ch2dbaddy(arg0);
        ml_vec3f_to_vec3s(coaster->position, arg0->position);
        arg0->unk64_16 = FALSE;
        actor_disableCollision(arg0);
    }
}

void func_808000A0_ch2dbaddy(Actor* arg0)
{
    f32 position[3];

    _sucoaster_entrypoint_2(arg0);
    if (arg0->unk7A_2) {
        return;
    }
    switch (arg0->unk70_10) {
        case 2:
        case 3:
        case 8:
            if (func_80800468_ch2dbaddy(arg0)) {
                _sucoaster_entrypoint_10(arg0, 0x16);
                BADDY_DATA(arg0)->unkC = 0.0f;
            }
            break;

        case 0x13:
            _sucoaster_entrypoint_19(arg0);
            if (func_8080041C_ch2dbaddy(arg0)) {
                func_80800700_ch2dbaddy(arg0, 0x14);
            }
            break;

        case 0x14:
            func_80800820_ch2dbaddy(arg0);
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.2f, 60.0f, 300.0f);
            actor_setCollision(arg0, arg0->unk64_20);
            arg0->unk64_20 = TRUE;
            if (func_80101DDC(arg0)) {
                _sucoaster_entrypoint_10(arg0, arg0->unk64_29 ? 2 : 8);
            }
            break;

        case 0x16:
            _sucoaster_entrypoint_19(arg0);
            if (func_80101F24(arg0) > 0.6f) {
                actor_disableCollision(arg0);
            }
            if (func_80101DDC(arg0)) {
                func_80800700_ch2dbaddy(arg0, 0x13);
            }
            break;

        case 0x15:
            _sucoaster_entrypoint_19(arg0);
            if (!_sucoaster_entrypoint_13(arg0)) {
                if (func_808003C4_ch2dbaddy(arg0)) {
                    _sucoaster_entrypoint_10(arg0, 0x16);
                    BADDY_DATA(arg0)->unkC = 0.0f;
                    break;
                }
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    ml_vec3s_to_vec3f(position, _sucoaster_entrypoint_3(arg0));
                    arg0->unk54 = func_80102D78(arg0, position);
                }
            }
            _sucoaster_entrypoint_7(arg0, 0x5802, 30.0f);
            break;
    }
}

s32 func_808002A8_ch2dbaddy(Actor* arg0, s32 msg, s32 arg2)
{
    Ch2dBaddyCoaster* coaster;
    s32 ret;

    switch (msg) {
        case 1:
        case 2:
            ret = _sucoaster_entrypoint_21(arg0, msg, arg2);
            if (!arg0->unk7A_2) {
                if (arg0->unk64_29) {
                    func_808004A8_ch2dbaddy(arg0);
                } else {
                    func_808004F4_ch2dbaddy(arg0);
                }
                return TRUE;
            }
            break;

        case 0x42:
            ret = func_80800564_ch2dbaddy(arg0, ((s16*)&arg2)[0], ((u8*)&arg2)[2]);
            break;

        case 0x95:
            coaster = _sucoaster_entrypoint_3(arg0);
            func_801032B0(arg0, coaster->unk6, 0);
            ret = _sucoaster_entrypoint_21(arg0, msg, arg2);
            break;

        case 0x38:
            func_80101074(&D_80800A3C_ch2dbaddy);
            return 8;

        default:
            ret = _sucoaster_entrypoint_21(arg0, msg, arg2);
            break;
    }
    return ret;
}

s32 func_808003C4_ch2dbaddy(Actor* arg0)
{
    f32 position[3];

    ml_vec3s_to_vec3f(position, _sucoaster_entrypoint_3(arg0));
    return func_800EFC7C(arg0->position, position) < 10000.0f;
}

s32 func_8080041C_ch2dbaddy(Actor* arg0)
{
    if (arg0->unk64_29) {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return _sucoaster_entrypoint_13(arg0) == 1;
}

s32 func_80800468_ch2dbaddy(Actor* arg0)
{
    if (arg0->unk64_29) {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return FALSE;
}

void func_808004A8_ch2dbaddy(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 0x15:
            _sucoaster_entrypoint_10(arg0, 3);
            break;

        case 0x13:
            func_80800700_ch2dbaddy(arg0, 0x14);
            break;
    }
}

void func_808004F4_ch2dbaddy(Actor* arg0)
{
    s32 state;

    switch (arg0->unk70_10) {
        case 2:
        case 3:
        case 8:
            state = _subaddieDll_entrypoint_3(arg0) ? 0x15 : 0xE;
            _sucoaster_entrypoint_6(arg0, 200.0f);
            _sucoaster_entrypoint_10(arg0, state);
            break;
    }
}

s32 func_80800564_ch2dbaddy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg2) {
        case 0:
            if (arg0->unk70_10 == 0x13) {
                return FALSE;
            }
            switch (arg1) {
                case 2:
                case 3:
                    func_80800700_ch2dbaddy(arg0, 0x15);
                    return FALSE;

                case 4:
                    func_80800700_ch2dbaddy(arg0, 0x15);
                    return FALSE;

                case 5:
                case 8:
                case 9:
                case 0x12:
                    return TRUE;

                case 7:
                    _sucoaster_entrypoint_10(arg0, 8);
                    return FALSE;
            }
            break;

        case 2:
        case 7:
            func_80800700_ch2dbaddy(arg0, 0x15);
            return FALSE;

        case 3:
            arg0->unk6C_0 = func_800D9058(2.0f);
            func_8010297C(arg0, arg0->unk54, 70.0f, 120.0f);
            if (arg0->unk70_10 == 8) {
                func_80800700_ch2dbaddy(arg0, 0x15);
            }
            return FALSE;

        case 4:
            if (arg0->unk70_10 != 0x13) {
                return TRUE;
            }
            break;

        case 1:
        case 6:
            return TRUE;

        case 5:
            func_80800700_ch2dbaddy(arg0, 0xC);
            return FALSE;

        case 8:
            if (arg1 == 0x11) {
                func_801020DC(arg0, 0);
            }
            return TRUE;

        case 9:
            if (arg0->unk64_29) {
                _sucoaster_entrypoint_10(arg0, 2);
                return FALSE;
            }
            return TRUE;
    }
    return FALSE;
}

void func_80800700_ch2dbaddy(Actor* arg0, s32 state)
{
    Ch2dBaddyCoaster* coaster;

    coaster = _sucoaster_entrypoint_3(arg0);
    switch (state) {
        case 0xC:
            actor_disableCollision(arg0);
            _sucoaster_entrypoint_10(arg0, state);
            break;

        case 0x15:
            _sucoaster_entrypoint_10(arg0, state);
            _sucoaster_entrypoint_6(arg0, 200.0f);
            break;

        case 0x13:
            _sucoaster_entrypoint_10(arg0, state);
            actor_disableCollision(arg0);
            if (!arg0->unk64_29) {
                func_80800850_ch2dbaddy(arg0);
                func_801032B0(arg0, coaster->unk6, 0);
            }
            arg0->unk64_16 = FALSE;
            break;

        case 0x14:
            _sucoaster_entrypoint_10(arg0, state);
            arg0->unk64_16 = TRUE;
            arg0->unk64_20 = FALSE;
            actor_disableCollision(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AE4_ch2dbaddy);
            break;
    }
}

void func_80800820_ch2dbaddy(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800AF4_ch2dbaddy, 0.1f);
}

void func_80800850_ch2dbaddy(Actor* arg0)
{
    Ch2dBaddyCoaster* coaster;

    coaster = _sucoaster_entrypoint_3(arg0);
    coaster->unk6 = D_80800B00_ch2dbaddy[rand_iBounded(0, 3)];
}
