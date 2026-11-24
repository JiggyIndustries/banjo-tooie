#include "ch/hillbilly.h"

typedef struct {
    /* 0x00 */ s16 position[3];
    /* 0x06 */ s16 unk6[3];
} HillbillyCoaster;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} HillbillyData;

#define HILLBILLY_DATA(a) ((HillbillyData*)(a)->actorData)

s32 func_808002F0_chhillbilly(Actor* arg0);
void func_80800348_chhillbilly(Actor* arg0);
s32 func_808003C8_chhillbilly(Actor* arg0);
s32 func_8080042C_chhillbilly(Actor* arg0);
void func_8080046C_chhillbilly(Actor* arg0);
void func_808004D0_chhillbilly(Actor* arg0);
s32 func_808006B4_chhillbilly(Actor* arg0, s32 arg1, s32 arg2);
void func_80800894_chhillbilly(Actor* arg0, s32 state);
void func_80800944_chhillbilly(Actor* arg0);
void func_808009D8_chhillbilly(Actor* arg0, s32 model, s32 arg2);

typedef struct {
    u8 pad0[0x64];
    u32 pad64 : 2;
    u32 joy_control : 1;
    u32 pad64_0 : 29;
    u8 pad68[0x10];
    u32 pad78 : 29;
    u32 disabled : 1;
    u32 pad78_0 : 2;
} HillbillyActor;
typedef struct {
    u8 pad0[0x2A];
    u8 unk2A;
} HillbillyModel;
extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();

void func_80800064_chhillbilly(Actor* arg0);
void func_80800298_chhillbilly(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chhillbilly(Actor* arg0);
s32 func_80800540_chhillbilly(Actor *actor, s32 msg, s32 msg_data);

u32 D_80800B40_chhillbilly[5] = {0x160001, 0xE0001, 0xD0001, 0x100001, 0x160001};
s32 D_80800B54_chhillbilly = 42;
s32 D_80800B58_chhillbilly[20] = {0x3FA00000, 0x2B0000, 0x1E, 0x3FA66666, 0x21C0000,
    0x10, 0x3FA66666, 0x20E0000, 0x1C, 0x3FA66666, 0x10E0000, 0x14, 0x3F99999A, 0x2180000,
    6, 0x3F99999A, 0x20A0000, 1, 0x3FC00000, 0x1120000};
u32 D_80800BA8_chhillbilly[46] = {
    0x0,        0x0,       0x3F19999A, 0x21D0001, 0x3F19999A, 0x21D0001, 0x3FC00000, 0x21A0001,
    0x3F800000, 0x21A0001, 0x3FC00000, 0x21A0001, 0x3FC00000, 0x21A0001, 0x0,        0x0,
    0x3FC00000, 0x21A0001, 0x3F99999A, 0x3E10002, 0x3FC00000, 0x21A0001, 0x3F000000, 0x3E20002,
    0x3FB33333, 0x21B0002, 0x3FB33333, 0x21B0084, 0x3F19999A, 0x21D0001, 0x3FC00000, 0x21A0020,
    0x0,        0x0,       0x3F8CCCCD, 0x21C0001, 0x3FC00000, 0x21A0001, 0x3F666666, 0x2180002,
    0x3F8CCCCD, 0x2190002, 0x3F4CCCCD, 0x21A0001, 0x3F8CCCCD, 0x21C0001};
int D_80800C60_chhillbilly[18] = {0x1A10150,
                                  0x78A0016,
                                  (u32) &D_80800BA8_chhillbilly,
                                  (u32) func_80800064_chhillbilly,
                                  (u32) func_80105834,
                                  (u32) func_80800298_chhillbilly,
                                  0xBB80000,
                                  0x3F800000,
                                  0x0,
                                  0x43050361,
                                  (u32) _sucoaster_entrypoint_1,
                                  (u32) _sucoasterhit_entrypoint_0,
                                  0x0,
                                  (u32) func_8080000C_chhillbilly,
                                  (u32) func_80107C2C,
                                  -0x7BCDABE3,
                                  (u32) func_80800540_chhillbilly,
                                  (u32) &D_80800B40_chhillbilly};
u32 D_80800CA8_chhillbilly[3] = {0x1304CF, 0xD00F3, 0x10C0000};
s32 D_80800CB4_chhillbilly[15] = {0x1D078A, 0x270064, 0xC800C8, 0x190001B, 0xFCE0FD44, 0x150000, 0x66002B, 0x3000400,
    0x2CFF6A, 0x12CFF6A, 0x960190, 0x960007, 0x30004, 0x800016, 0x1820000};
s32 D_80800CF0_chhillbilly[16] = {0x1D06A4, 0x161182, 0x1BFDA8, 0xFDA80027, 0xFDA8FDA8, 0x2580258, 0x2D0096, 0xC80022,
    0xC0019, 0, 0x2B0099, 0xCC0015, 179, 0xB0032, 0x3CFFF6, 0xFFEC0000};

ActorData* chhillbilly_entrypoint_0()
{
    return &D_80800C60_chhillbilly;
}

void func_8080000C_chhillbilly(Actor* arg0)
{
    HillbillyCoaster* coaster;

    if (_sucoaster_entrypoint_0(arg0, 0xC)) {
        coaster = _sucoaster_entrypoint_3(arg0);
        ml_vec3f_to_vec3s(coaster->unk6, arg0->position);
        ml_vec3f_to_vec3s(coaster->position, arg0->position);
    }
}

void func_80800064_chhillbilly(Actor* arg0)
{
    f32 position[3];
    f32 target[3];

    _sucoaster_entrypoint_2(arg0);
    if (arg0->unk7A_2) {
        return;
    }
    _subaddieskeleton_entrypoint_3(arg0->unk0, 4, position);
    ml_vec3f_to_vec3s(_sucoaster_entrypoint_3(arg0), position);
    switch (arg0->unk70_10) {
        case 2:
        case 3:
        case 8:
            if (func_8080042C_chhillbilly(arg0)) {
                _sucoaster_entrypoint_10(arg0, 0x14);
                HILLBILLY_DATA(arg0)->unkC = 0.0f;
            }
            break;

        case 0x13:
            func_80800944_chhillbilly(arg0);
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.2f, 60.0f, 300.0f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800CA8_chhillbilly, 0.2f);
            if (func_80101DDC(arg0)) {
                _sucoaster_entrypoint_10(arg0, arg0->unk74_24 ? 0x12 : arg0->unk64_29 ? 2 : 8);
            }
            break;

        case 0x14:
            _sucoaster_entrypoint_19(arg0);
            if (func_80101DDC(arg0)) {
                func_808009D8_chhillbilly(arg0, 0x78A, 0);
                _sucoaster_entrypoint_10(arg0, 0x16);
            }
            break;

        case 0x15:
            _sucoaster_entrypoint_19(arg0);
            if (!_sucoaster_entrypoint_13(arg0)) {
                if (func_808002F0_chhillbilly(arg0)) {
                    _sucoaster_entrypoint_10(arg0, 0x14);
                    HILLBILLY_DATA(arg0)->unkC = 0.0f;
                    break;
                }
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    ml_vec3s_to_vec3f(target, ((HillbillyCoaster*)_sucoaster_entrypoint_3(arg0))->unk6);
                    arg0->unk54 = func_80102D78(arg0, target);
                }
            }
            _sucoaster_entrypoint_7(arg0, 0x5802, 30.0f);
            break;

        case 0x16:
            if (func_808003C8_chhillbilly(arg0)) {
                func_808009D8_chhillbilly(arg0, 0x789, 0);
                _sucoaster_entrypoint_10(arg0, 0x13);
            }
            break;
    }
}

void func_80800298_chhillbilly(Actor* arg0, GraphicsBuffers* arg1)
{
    func_800DF744(3, arg0->unk0->unk28_13 ? 0 : 1);
    _sucoaster_entrypoint_20(arg0, arg1);
}

s32 func_808002F0_chhillbilly(Actor* arg0)
{
    f32 position[3];

    ml_vec3s_to_vec3f(position, ((HillbillyCoaster*)_sucoaster_entrypoint_3(arg0))->unk6);
    return func_800EFC7C(arg0->position, position) < 10000.0f;
}

void func_80800348_chhillbilly(Actor* arg0)
{
    f32 position[3];

    if (arg0->unk70_10 == 0x16) {
        ml_vec3f_copy(position, arg0->position);
    } else {
        ml_vec3s_to_vec3f(position, _sucoaster_entrypoint_3(arg0));
    }
    func_800BBCB8(position, NULL, arg0->scale, 1, D_80800CB4_chhillbilly);
}

s32 func_808003C8_chhillbilly(Actor* arg0)
{
    if (arg0->unk64_29) {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    if (arg0->unk74_24) {
        return TRUE;
    }
    return _sucoaster_entrypoint_13(arg0) == 1;
}

s32 func_8080042C_chhillbilly(Actor* arg0)
{
    if (arg0->unk64_29) {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return FALSE;
}

void func_8080046C_chhillbilly(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 0x15:
            _sucoaster_entrypoint_10(arg0, 3);
            break;

        case 0x16:
            func_808009D8_chhillbilly(arg0, 0x789, 0);
            _sucoaster_entrypoint_10(arg0, 0x13);
            break;
    }
}

void func_808004D0_chhillbilly(Actor* arg0)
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

// Message handler.
s32 func_80800540_chhillbilly(Actor *actor, s32 msg, s32 msg_data)
{
    s32 result;
    s32 unk_0;

switch (msg) {
    case 1:
    case 2:
        result = _sucoaster_entrypoint_21(actor, msg, msg_data);
        if (!((HillbillyActor *) actor)->disabled) {
            if (((HillbillyActor *) actor)->joy_control) {
                func_8080046C_chhillbilly(actor);
            } else {
                func_808004D0_chhillbilly(actor);
            }
            return 1;
        }
        break;
    case 0x42:
        result = func_808006B4_chhillbilly(actor, ((s16 *) &msg_data)[0], ((u8 *) &msg_data)[2]);
        break;
    case 0x8F:
        unk_0 = msg_data;
        if (unk_0 == 0 || unk_0 == 4) {
            func_808009D8_chhillbilly(actor, 0x78A, 0);
            ((HillbillyModel *) actor->unk0)->unk2A &= ~0x20;
        }
        result = 1;
        break;
    case 0x95:
        func_808009D8_chhillbilly(
            actor, (actor->unk70_10 == 0x16 || actor->unk70_10 == 0x10) ? 0x78A : 0x789, 1);
        result = _sucoaster_entrypoint_21(actor, msg, msg_data);
        break;
    case 0x38:
        func_80101074(((u8 *)&D_80800B54_chhillbilly));
        return 7;
    default:
        result = _sucoaster_entrypoint_21(actor, msg, msg_data);
}

return result;

}

s32 func_808006B4_chhillbilly(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg2) {
        case 0:
            if (arg0->unk70_10 == 0x16) {
                return FALSE;
            }
            switch (arg1) {
                case 2:
                case 3:
                    func_80800894_chhillbilly(arg0, (arg0->unk0->unk14 == 0x78A) ? 0x16 : 0x15);
                    return FALSE;

                case 4:
                    func_80800894_chhillbilly(arg0, 0x15);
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
            func_80800894_chhillbilly(arg0, 0x15);
            return FALSE;

        case 3:
            arg0->unk6C_0 = func_800D9058(2.0f);
            func_8010297C(arg0, arg0->unk54, 70.0f, 120.0f);
            if (arg0->unk70_10 == 8) {
                func_80800894_chhillbilly(arg0, 0x15);
            }
            return FALSE;

        case 4:
            if (arg0->unk0->unk14 == 0x789) {
                return TRUE;
            }
            break;

        case 1:
        case 6:
            return TRUE;

        case 5:
            func_80800894_chhillbilly(arg0, 0xC);
            return FALSE;

        case 8:
            if (arg1 == 0x11) {
                func_808009D8_chhillbilly(arg0, 0x78A, 0);
                func_801020DC(arg0, 0);
            }
            arg0->unk0->unk28_13 = FALSE;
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

void func_80800894_chhillbilly(Actor* arg0, s32 state)
{
    switch (state) {
        case 0xC:
            func_80800348_chhillbilly(arg0);
            func_808009D8_chhillbilly(arg0, 0x789, 0);
            actor_disableCollision(arg0);
            _sucoaster_entrypoint_10(arg0, 0xC);
            arg0->unk0->unk28_13 = TRUE;
            break;

        case 0x15:
            _sucoaster_entrypoint_10(arg0, 0x15);
            _sucoaster_entrypoint_6(arg0, 200.0f);
            break;

        case 0x16:
            _sucoaster_entrypoint_10(arg0, 0x16);
            break;
    }
}

void func_80800944_chhillbilly(Actor* arg0)
{
    f32 end[3];
    f32 start[3];

    if (arg0->unk7C_12 && !func_8001210C(1)) {
        ml_vec3s_to_vec3f(start, _sucoaster_entrypoint_3(arg0));
        ml_vec3f_copy(end, start);
        end[1] -= 20.0f;
        func_800BBCB8(start, end, 1.0f, 3, D_80800CF0_chhillbilly);
    }
}

void func_808009D8_chhillbilly(Actor* arg0, s32 model, s32 arg2)
{
    if (arg2) {
        func_801032B0(arg0, model, arg0->unk0->unk16);
    } else {
        func_80103140(arg0, model, arg0->unk0->unk16);
    }
    switch (model) {
        case 0x789:
            func_8010A3E8(arg0, 0.75f);
            break;

        case 0x78A:
            func_8010A3E8(arg0, 1.0f);
            break;
    }
}
