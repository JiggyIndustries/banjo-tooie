#include "ch/eel.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} EelData;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4[9];
    /* 0x28 */ f32 unk28[9];
    /* 0x4C */ f32 unk4C[9];
    /* 0x70 */ f32 unk70[9];
    /* 0x94 */ f32 unk94[9];
    /* 0xB8 */ f32 unkB8[9];
    /* 0xDC */ s32 unkDC;
} EelMem;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ u8 padC[2];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
} EelArea;

#define EEL_DATA(a) ((EelData*)(a)->actorData)

void func_80800168_cheel(Actor* arg0);
s32 func_8080020C_cheel(Actor* arg0);
s32 func_808002A0_cheel(Actor* arg0);
void func_80800D60_cheel(Actor* arg0);
void func_80801120_cheel(Actor* arg0);
void func_80801200_cheel(Actor* arg0, s32 state);

typedef struct {
    u8 pad0[0x24];
    u32 unk24_22 : 10;
    u32 pad24 : 22;
} EelHit;
extern void func_80090460(s32, s32);
typedef struct {
    f32 blend;
} EelBlendTop50;
typedef struct {
    u8 pad_0[0x64];
    u32 pad_1 : 2;
    u32 joystick : 1;
    u32 pad_2 : 29;
} EelControl441;

void func_8080031C_cheel(Actor *param_0);
void func_80800128_cheel(Actor* arg0);
void func_808000B4_cheel(Actor* arg0);
s32 func_80801330_cheel();

u8 D_80801560_cheel[104] = {
    0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x3F, 0x26, 0x66, 0x66, 0x1,  0x7E, 0x0,
    0x0,  0x3F, 0x26, 0x66, 0x66, 0x1,  0x7E, 0x0,  0x0,  0x3F, 0x26, 0x66, 0x66, 0x1,  0x7D,
    0x0,  0x0,  0x3F, 0x26, 0x66, 0x66, 0x1,  0x7D, 0x0,  0x0,  0x3F, 0x26, 0x66, 0x66, 0x1,
    0x7E, 0x0,  0x0,  0x3F, 0x26, 0x66, 0x66, 0x1,  0x7E, 0x0,  0x0,  0x3F, 0x26, 0x66, 0x66,
    0x1,  0x7E, 0x0,  0x0,  0x3E, 0xCC, 0xCC, 0xCD, 0x4,  0xAB, 0x0,  0x2,  0x3F, 0x40, 0x0,
    0x0,  0x4,  0xAC, 0x0,  0x2,  0x3F, 0x40, 0x0,  0x0,  0x4,  0xAC, 0x0,  0x84, 0x3F, 0x26,
    0x66, 0x66, 0x1,  0x7E, 0x0,  0x0,  0x3F, 0x26, 0x66, 0x66, 0x1,  0x7E, 0x0,  0x0};
u8 D_808015C8_cheel[20] = {0x0, 0x1, 0x0, 0x0, 0x0, 0xA, 0x0, 0x0, 0x0, 0xA,
                           0x0, 0x0, 0x0, 0xB, 0x0, 0x0, 0x0, 0xC, 0x0, 0x0};
u32 D_808015DC_cheel[6] = {0x13052E, 0xD0133, 0x1660001, 0x1F407D0, 0x164650, 0};
u8 D_808015F4_cheel[20] = {0x0,  0x13, 0x5, 0xE1, 0x0, 0xA,  0x2,  0x0,  0x0, 0x16,
                           0xFF, 0xFF, 0x0, 0x1,  0x9, 0xC4, 0x13, 0x88, 0x0, 0x0};
s32 D_80801608_cheel[12] = {0x2B0026, 0x330022, 0x8000B3, 0x60013, 0x26FF4C, 0xFF4CFF4C, 0x88400B4, 0xB4002C,
    0xFED4FED4, 0xFED4012C, 0x12C012C, 0};
u8 D_80801638_cheel[12] = {0x0, 0x0, 0x0, 0x0, 0x43, 0x48, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
u32 D_80801644_cheel[19] = {0x2E3031E,
                            0x6CB0001,
                            (u32) &D_80801560_cheel,
                            (u32) func_8080031C_cheel,
                            (u32) func_80105834,
                            (u32) func_801018A4,
                            0x1D4C0000,
                            0x0,
                            0x0,
                            0x10069,
                            (u32) func_80800128_cheel,
                            (u32) func_80108ED0,
                            0xE00000,
                            (u32) func_808000B4_cheel,
                            (u32) func_80107C2C,
                            0x80600003,
                            (u32) func_80801330_cheel,
                            (u32) &D_808015C8_cheel,
                            0x0};

void func_80800000_cheel(Actor* arg0)
{
    EelMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 9; i++) {
        mem->unk28[i] = 0.0f;
        mem->unk4[i] = 0.0f;
        mem->unk94[i] = 0.0f;
        mem->unk70[i] = 0.0f;
        mem->unk4C[i] = 0.0f;
        mem->unkB8[i] = 0.0f;
    }
}

void func_808000B4_cheel(Actor* arg0)
{
    func_80800000_cheel(arg0);
    EEL_DATA(arg0)->unk1C = 0.0f;
    func_80801200_cheel(arg0, 1);
    ml_vec3f_copy(EEL_DATA(arg0)->unk10, arg0->position);
    arg0->unk70_0 = 1;
    arg0->unk64_25 = 1;
    EEL_DATA(arg0)->speed = arg0->scale * 1000.0f;
}

void func_80800128_cheel(Actor* arg0)
{
    EelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkDC != 0) {
        func_800C8B84(mem->unkDC);
        mem->unkDC = 0;
    }
}

void func_80800168_cheel(Actor* arg0)
{
    if (arg0->unk64_29) {
        func_80102B6C(arg0, 8.0f);
        func_80102B2C(arg0, 4.0f);
    } else {
        func_80102B6C(arg0, 5.0f);
        func_80102B2C(arg0, 3.0f);
    }
    if ((func_8010B990(arg0, 0x500006) & 0x24) && arg0->unk70_10 != 2) {
        func_80801200_cheel(arg0, 2);
    }
}

s32 func_8080020C_cheel(Actor* arg0)
{
    f32 pos[3];
    s32 index;

    func_800EEC30(pos, arg0->rotation[0], arg0->rotation[1], 200.0f);
    ml_vec3f_add(pos, arg0->position);
    index = func_800CC338(pos, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (index != -1) {
        arg0->unk70_4 = index + 1;
        return TRUE;
    }
    return FALSE;
}

s32 func_808002A0_cheel(Actor* arg0)
{
    f32 diff;

    diff = func_800F1DCC(arg0->rotation[1], arg0->unk54);
    if (diff < 0.0f) {
        diff = -diff;
    }
    if (diff < 30.0f || position_isWithinRangeOf(EEL_DATA(arg0)->target, 200.0f, arg0->position)) {
        return TRUE;
    }
    return FALSE;
}

// Update: body wave on the bones and the movement state machine.
void func_8080031C_cheel(Actor *param_0)
{
    void *anim;
    s32 i;
    char *state;
    f32 dt;
    state = (char *) actor_getAdditionalMem(param_0, 0);
    dt = time_getDelta();

    anim = (void *) func_8010262C(*(s32 *) ((char *) param_0 + 0x0), 0xA);

    if (anim != 0) {
        if (param_0->unk64_20) {
            if (((EelBlendTop50 *) state)->blend < 1.0f) {
                ((EelBlendTop50 *) state)->blend += dt;
                if (((EelBlendTop50 *) state)->blend > 1.0f) {
                    ((EelBlendTop50 *) state)->blend = 1.0f;
                }
            }
        } else {

if (((EelBlendTop50 *) state)->blend > 0) {
    ((EelBlendTop50 *) state)->blend -= dt;
    if (((EelBlendTop50 *) state)->blend < 0) {
        ((EelBlendTop50 *) state)->blend = 0;
    }
}

}

func_800E0AF0(anim, ((EelBlendTop50 *) state)->blend);

for (i = 8; i >= 0; i--) {
    *(f32 *) (state + 8 + i * 4) +=
        func_800F1DCC(*(f32 *) (state + 4 + i * 4), *(f32 *) (state + 8 + i * 4)) *
        0.25f;

    *(f32 *) (state + 0x74 + i * 4) +=
        func_800F1DCC(*(f32 *) (state + 0x70 + i * 4),
                      *(f32 *) (state + 0x74 + i * 4)) *
        0.25f;
}

*(f32 *) (state + 0x4) = ml_normalizeAngle_f(*(f32 *) (state + 0x4));

*(f32 *) (state + 0x4) += func_800F1DCC(param_0->rotation[1], *(f32 *) (state + 0x4)) * 0.25f;

*(f32 *) (state + 0x28) = func_800F1DCC(*(f32 *) (state + 0x4), param_0->rotation[1]);

*(f32 *) (state + 0x70) = ml_normalizeAngle_f(*(f32 *) (state + 0x70));

*(f32 *) (state + 0x70) += func_800F1DCC(param_0->rotation[0], *(f32 *) (state + 0x70)) * 0.25f;

*(f32 *) (state + 0x94) = -func_800F1DCC(*(f32 *) (state + 0x70), param_0->rotation[0]);

for (i = 1; i < 9; i++) {
    *(f32 *) (state + 0x28 + i * 4) =
        func_800F1DCC(*(f32 *) (state + 4 + i * 4), *(f32 *) (state + i * 4));

    *(f32 *) (state + 0x94 + i * 4) = -func_800F1DCC(
        *(f32 *) (state + 0x70 + i * 4), *(f32 *) (state + 0x6C + i * 4));
}

for (i = 0; i < 9; i++) {
    *(f32 *) (state + 0x4C + i * 4) +=
        func_800F1DCC(*(f32 *) (state + 0x28 + i * 4),
                      *(f32 *) (state + 0x4C + i * 4)) *
        0.25f;

    *(f32 *) (state + 0xB8 + i * 4) +=
        func_800F1DCC(*(f32 *) (state + 0x94 + i * 4),
                      *(f32 *) (state + 0xB8 + i * 4)) *
        0.25f;
}

func_800E0AFC(anim, 3, -1.0f, 0.0f, 0.0f, 0.0f);

func_800E0AFC(anim, 0x2A, 1.0f, *(f32 *) (state + 0xB8), *(f32 *) (state + 0x4C), 0.0f);

func_800E0AFC(anim, 0x2B, 1.0f, *(f32 *) (state + 0xBC), *(f32 *) (state + 0x50), 0.0f);

func_800E0AFC(anim, 0x2C, 1.0f, *(f32 *) (state + 0xC0), *(f32 *) (state + 0x54), 0.0f);

func_800E0AFC(anim, 0x2D, 1.0f, *(f32 *) (state + 0xC4), *(f32 *) (state + 0x58), 0.0f);

func_800E0AFC(anim, 0x2E, 1.0f, *(f32 *) (state + 0xC8), *(f32 *) (state + 0x5C), 0.0f);

func_800E0AFC(anim, 0x2F, 1.0f, *(f32 *) (state + 0xCC), *(f32 *) (state + 0x60), 0);

func_800E0AFC(anim, 0x30, 1.0f, *(f32 *) (state + 0xD0), *(f32 *) (state + 0x64), 0.0f);

func_800E0AFC(anim, 0x31, 1.0f, *(f32 *) (state + 0xD4), *(f32 *) (state + 0x68), 0.0f);

func_800E0AFC(anim, 0x32, 1.0f, *(f32 *) (state + 0xD8), *(f32 *) (state + 0x6C), 0.0f);
}

switch (param_0->unk70_10) {
    case 1:
        func_80800168_cheel(param_0);

        if (!func_8080020C_cheel(param_0)) {
            func_80801200_cheel(param_0, 2);
        } else if (func_8010C500(param_0)) {
            func_80801200_cheel(param_0, 3);

}
else
{
    if ((1000.0f * param_0->scale) < *(f32 *) ((char *) param_0 + 0x24)) {
        *(f32 *) ((char *) param_0 + 0x24) =
            *(f32 *) ((char *) param_0 + 0x24) - (10.0f * param_0->scale);
    }

}

func_80800D60_cheel(param_0);

if (((EelControl441 *) param_0)->joystick) {
    *(f32 *) ((char *) param_0 + 0x24) =
        _subaddiejoy_entrypoint_9(param_0, &param_0->unk54, 3) * 1000.0f * param_0->scale;

if (*(f32 *) ((char *) param_0 + 0x24) < 250.0f * param_0->scale) {
    *(f32 *) ((char *) param_0 + 0x24) = 250.0f * param_0->scale;
}

}
break;

case 2:
    func_80801120_cheel(param_0);

    param_0->unk54 = func_800F1DF4(param_0->position, (char *) param_0 + 0x18);

    param_0->unk50 = func_800F1828(param_0->position, (char *) param_0 + 0x18);

    func_80800168_cheel(param_0);

    if (func_808002A0_cheel(param_0)) {
        if (func_8080020C_cheel(param_0)) {
            func_80801200_cheel(param_0, 1);
        }

}
else
{
    if ((800.0f * param_0->scale) < *(f32 *) ((char *) param_0 + 0x24)) {
        *(f32 *) ((char *) param_0 + 0x24) =
            *(f32 *) ((char *) param_0 + 0x24) - (30.0f * param_0->scale);
    }

}

func_80800D60_cheel(param_0);
break;

case 3: {
    f32 angles[2];
    func_8010CE28(param_0, angles);

    param_0->unk50 = -angles[0];

if (((EelControl441 *) param_0)->joystick) {
    *(f32 *) ((char *) param_0 + 0x24) =
        _subaddiejoy_entrypoint_9(param_0, &param_0->unk54, 3) * 1000.0f * param_0->scale;
    if (*(f32 *) ((char *) param_0 + 0x24) < 250.0f * param_0->scale) {
        *(f32 *) ((char *) param_0 + 0x24) = 250.0f * param_0->scale;
    }
} else {

param_0->unk54 = angles[1];

if (rand_percentChance(0.05f)) {
    param_0->unk54 += rand_fBounded(-90.0f, 90.0f);
}

}

func_80800168_cheel(param_0);

if (!func_8010C500(param_0)) {
    func_80801200_cheel(param_0, 1);
} else if (!func_8080020C_cheel(param_0)) {
    func_80801200_cheel(param_0, 4);

}
else
{
    if (*(f32 *) ((char *) param_0 + 0x24) < (1600.0f * param_0->scale)) {
        *(f32 *) ((char *) param_0 + 0x24) =
            *(f32 *) ((char *) param_0 + 0x24) + (10.0f * param_0->scale);
    }

}

func_80800D60_cheel(param_0);
break;
}
case 4:
    func_80801120_cheel(param_0);

    param_0->unk54 = func_800F1DF4(param_0->position, (char *) param_0 + 0x18);

    param_0->unk50 = func_800F1828(param_0->position, (char *) param_0 + 0x18);

    func_80800168_cheel(param_0);

    if (func_808002A0_cheel(param_0)) {
        if (func_8080020C_cheel(param_0)) {
            func_80801200_cheel(param_0, 1);
        }
    } else {
        if ((800.0f * param_0->scale) < *(f32 *) ((char *) param_0 + 0x24)) {
            *(f32 *) ((char *) param_0 + 0x24) =
                *(f32 *) ((char *) param_0 + 0x24) - (30.0f * param_0->scale);
        }
    }

    func_80800D60_cheel(param_0);
    break;

case 5: {
    f32 angles[2];
    func_8010CE28(param_0, angles);
    param_0->unk50 = angles[0];
    param_0->unk54 = -angles[1];
    func_80800168_cheel(param_0);
    if (!func_8010C500(param_0)) {
        func_80801200_cheel(param_0, 1);
    } else if (!func_8080020C_cheel(param_0)) {
        func_80801200_cheel(param_0, 2);
    } else if (*(f32 *) ((char *) param_0 + 0x24) < 1600.0f * param_0->scale) {
        *(f32 *) ((char *) param_0 + 0x24) += 10.0f * param_0->scale;
    }
    func_80800D60_cheel(param_0);
    break;
}
case 6: {
    f32 angles[2];
    func_8010CE28(param_0, angles);

    param_0->unk50 = angles[0];
    param_0->unk54 = -angles[1];

    func_80800168_cheel(param_0);

    if (param_0->unk58 > 0.0f) {
        param_0->unk58 -= time_getDelta();

if (!func_8080020C_cheel(param_0)) {
    func_80801200_cheel(param_0, 7);
    break;
}

if (*(f32 *) ((char *) param_0 + 0x24) < (1600.0f * param_0->scale)) {
    *(f32 *) ((char *) param_0 + 0x24) =
        *(f32 *) ((char *) param_0 + 0x24) + (10.0f * param_0->scale);
}

}
else
{
    func_80801200_cheel(param_0, 1);
}
break;
}
case 7:
    func_80801120_cheel(param_0);

    param_0->unk54 = func_800F1DF4(param_0->position, (char *) param_0 + 0x18);

    param_0->unk50 = func_800F1828(param_0->position, (char *) param_0 + 0x18);

    func_80800168_cheel(param_0);

    if (param_0->unk58 > 0.0f) {
        param_0->unk58 -= time_getDelta();
    } else {
        func_80801200_cheel(param_0, 1);
    }

    if ((800.0f * param_0->scale) < *(f32 *) ((char *) param_0 + 0x24)) {
        *(f32 *) ((char *) param_0 + 0x24) =
            *(f32 *) ((char *) param_0 + 0x24) - (30.0f * param_0->scale);
    }

    if (func_808002A0_cheel(param_0) && func_8080020C_cheel(param_0)) {
        func_80801200_cheel(param_0, 6);
    }
    break;

case 8:
    if (func_80101DDC(param_0)) {
        func_80801200_cheel(param_0, 2);
    }
    break;

case 9:
    if (func_80101DDC(param_0)) {
        if (!func_80107070(param_0, 2)) {
            actor_mark_delete(param_0);
        }
    }
    }
    }

void func_80800D60_cheel(Actor* arg0)
{
    EelMem* mem;
    f32 bone[3];
    s32 spark1;
    s32 spark2;

    mem = actor_getAdditionalMem(arg0, 0);
    if (actor_getCollision(arg0)) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808015DC_cheel);
        if (!arg0->unk64_29) {
            if (rand_f() < 0.5f && arg0->unk70_10 != 3) {
                actor_disableCollision(arg0);
                arg0->unk64_19 = 0;
            }
        } else if (!_subaddiejoy_entrypoint_6(arg0, 1)) {
            actor_disableCollision(arg0);
            arg0->unk64_19 = 0;
        }
        if (!actor_getCollision(arg0)) {
            if (mem->unkDC != 0) {
                func_800C8B84(mem->unkDC);
                mem->unkDC = 0;
            }
            return;
        }
        if (rand_f() < 0.5f) {
            arg0->unk64_19 = (s32)arg0->unk64_19 ^ 1;
        }
        if (arg0->unk58 > -0.15f) {
            arg0->unk58 -= time_getDelta();
        } else {
            arg0->unk58 = rand_fBounded(0.15f, 0.5f);
            if (arg0->unk7C_12) {
                spark1 = func_800B53A4(4);
                spark2 = func_800B53A4(4);
                func_800DBEFC((void*)arg0->unk0->unk4, 4, bone);
                func_800DBEFC((void*)arg0->unk0->unk4, 5, EEL_DATA(arg0)->unk10);
                func_800BABB8(spark1, arg0->position, 0, 1.0f, D_80801608_cheel);
                func_800BA3FC(spark1, 0x9E7);
                func_800BA1D0(spark1, arg0->position, EEL_DATA(arg0)->unk10, 4);
                func_800BABB8(spark2, EEL_DATA(arg0)->unk10, 0, 1.0f, D_80801608_cheel);
                func_800BA3FC(spark2, 0x9E7);
                func_800BA1D0(spark2, EEL_DATA(arg0)->unk10, bone, 4);
            }
        }
        if (mem->unkDC != 0) {
            if (arg0->unk64_19) {
                func_800C8FB0(mem->unkDC, 0x60, 0x60, 0x80);
            } else {
                func_800C8FB0(mem->unkDC, 0x40, 0x40, 0x60);
            }
            func_800C8CB8(mem->unkDC, EEL_DATA(arg0)->unk10);
        }
    } else {
        if (arg0->unk64_29) {
            if (_subaddiejoy_entrypoint_6(arg0, 1)) {
                actor_enableCollision(arg0);
            }
        } else if (rand_f() < 0.5f || (arg0->unk70_10 == 3 && rand_f() < 0.2f)) {
            actor_enableCollision(arg0);
        }
        if (actor_getCollision(arg0) && mem->unkDC == 0) {
            mem->unkDC = func_800C8A98();
            func_800C8E54(mem->unkDC, 200.0f, 500.0f);
            func_800C8CB8(mem->unkDC, EEL_DATA(arg0)->unk10);
        }
    }
}

void func_80801120_cheel(Actor* arg0)
{
    EelArea* area;

    area = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (area->position[1] + area->unkE <= arg0->position[1] || arg0->position[1] <= area->position[1] - area->unkE) {
        EEL_DATA(arg0)->target[1] = area->position[1];
    }
    if ((ml_vec3f_distance_sq(arg0->position, area->position) == 0.0f) < area->unk10) {
        EEL_DATA(arg0)->target[0] = area->position[0];
        EEL_DATA(arg0)->target[2] = area->position[2];
    }
}

void func_80801200_cheel(Actor* arg0, s32 state)
{
    arg0->unk64_20 = 1;
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            arg0->unk54 = arg0->rotation[1] + rand_fBounded(-90.0f, 90.0f);
            arg0->unk50 = arg0->rotation[0] + rand_fBounded(-90.0f, 90.0f);
            break;
        case 2:
            func_80801120_cheel(arg0);
            break;
        case 3:
            if (activePlayer_getTransformation() == TRANSFORM_C_SUB) {
                arg0->unk70_10 = 5;
            }
            break;
        case 4:
            func_80801120_cheel(arg0);
            break;
        case 8:
            actor_disableCollision(arg0);
            break;
        case 6:
            actor_disableCollision(arg0);
            arg0->unk64_19 = 0;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
            actor_disableCollision(arg0);
            arg0->unk64_20 = 0;
            break;
    }
}

s32 func_80801330_cheel(param_0, param_1, param_2)
Actor *param_0;
s32 param_1;
s32 param_2;
{
    switch (param_1) {
        case 0x97:
            // Matching: empty block steers IDO.
            if (1) {
            }
            func_80101010(D_80801638_cheel);
            break;
        case 0x1F:
            func_800DF744(3, param_0->unk64_19);
            if (param_0->unk64_19) {
                func_800DF5D8(0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                func_800DF5D8(0x60, 0x60, 0x60, 0xFF);
            }
            func_801015D0(param_0);
            break;
        case 0x3F:
            if (((EelHit *) param_2)->unk24_22 == 0x26E) {
                func_80801200_cheel(param_0, 6);
                param_0->unk58 = 10.0f;
            } else {
                func_80801200_cheel(param_0, 8);
            }
            break;
        case 0x3E:
            if (((EelHit *) param_2)->unk24_22 == 0) {
                if (activePlayer_getTransformation() == 0xC) {
                    func_800904C8(0x54);
                } else {
                    func_80090460(0xF, *((s32 *) (((char *) param_0) + 0x0)));
                }
            }
            break;
        case 0x40:
            _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_808015F4_cheel);
            func_80801200_cheel(param_0, 9);
            break;
        case 0x8F:
            if (param_2 == 4) {
                func_80800000_cheel(param_0);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* cheel_entrypoint_0()
{
    return &D_80801644_cheel;
}
