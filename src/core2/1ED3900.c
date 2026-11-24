#include "core2/1ED3900.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    s16 unk6;
    s16 unk8;
    s8 unkA;
    s8 unkB;
    u8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    s8 unk13;
    f32 unk14;
    Infobar* unk18;
}UNKD_80123880;

extern u8 D_801357B0;

UNKD_80123880 D_80123880[48] = {{22, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {22, 24, 3, 3, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282, 24, 2, 2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282, 50, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0.0f, NULL}, {282, 76, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f,
    NULL}, {282, 102, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282,
    128, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282, 154, 2, 2,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282, 180, 2, 2, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282, 206, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0.0f, NULL}, {135, 206, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0.0f, NULL}, {22, 206, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL},
    {22, 24, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {97, 24, 3, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {172, 24, 3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {247, 24, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0.0f, NULL}, {134, 115, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0.0f, NULL}, {22, 63, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL},
    {22, 89, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {22, 115, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {22, 141, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {22, 167, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0.0f, NULL}, {282, 63, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0.0f, NULL}, {282, 89, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL},
    {282, 115, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282, 141,
    2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282, 167, 2, 2, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {28, 63, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0.0f, NULL}, {28, 99, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0.0f, NULL}, {28, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL},
    {28, 171, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {276, 63, 2,
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {276, 99, 2, 2, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {276, 135, 2, 2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0.0f, NULL}, {276, 171, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0.0f, NULL}, {247, 206, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL},
    {22, 206, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {134, 206, 1,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {22, 206, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {247, 206, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0.0f, NULL}, {97, 206, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0.0f, NULL}, {172, 206, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL},
    {278, 170, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {22, 206, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {282, 206, 2, 2, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {22, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0.0f, NULL}, {22, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0.0f, NULL}, {135, 115, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}};
s8 D_80123DC0[10] = {21, 17, 13, 10, 7, 5, 3, 2, -1, -1};
// TU-NOTE: zero padding after D_80123DC0.
static u32 D_80123DC0_rest[5] = {0x0, 0x0, 0x0, 0x0, 0x0};

void func_800FA010(void)
{
    s32 i;
    f32 sum;

    sum = 0.0f;
    for (i = 0; i < 48; i++) {
        D_80123880[i].unk10 = 0;
    }
    for (i = 0; i < sizeof(D_80123DC0); i++) {
        sum += D_80123DC0[i];
    }
    for (i = 0; i < 48; i++) {
        D_80123880[i].unkA = (D_80123880[i].unk4 & 1) ? 0 : 1 - D_80123880[i].unk4;
        D_80123880[i].unkB = (D_80123880[i].unk4 & 1) ? D_80123880[i].unk4 - 2 : 0;
        D_80123880[i].unkC = 0;
        D_80123880[i].unk11 = 0;
        D_80123880[i].unk12 = 0;
        D_80123880[i].unk6 = D_80123880[i].unk0 - D_80123880[i].unkA * sum;
        D_80123880[i].unk8 = D_80123880[i].unk2 - D_80123880[i].unkB * sum;
    }
    D_801357B0 = 1;
}

void func_800FA130(s32 arg0, s32 arg1)
{
    if (arg1 == D_80123880[arg0].unkC) {
        return;
    }
    D_80123880[arg0].unkC = arg1;
    switch (arg1) {
        case 1:
            if (D_80123880[arg0].unk18 == NULL) {
                D_80123880[arg0].unk18 = _scinfobar_entrypoint_0(D_80123880[arg0].unkE, D_80123880[arg0].unk5, D_80123880[arg0].unk12);
            }
            break;
        case 2:
            if (D_80123880[arg0].unk6 != D_80123880[arg0].unk0 || D_80123880[arg0].unk8 != D_80123880[arg0].unk2) {
                D_80123880[arg0].unk6 = D_80123880[arg0].unk0;
                D_80123880[arg0].unk8 = D_80123880[arg0].unk2;
            }
            if (D_80123880[arg0].unk11 == 0) {
                _scinfobar_entrypoint_6(D_80123880[arg0].unk18, 1);
            }
            break;
        case 3:
            _scinfobar_entrypoint_6(D_80123880[arg0].unk18, 0);
            break;
        case 0:
            if (D_80123880[arg0].unk18 != NULL) {
                _scinfobar_entrypoint_1(D_80123880[arg0].unk18);
                D_80123880[arg0].unk18 = NULL;
            }
            break;
    }
}

void func_800FA240(s32 arg0, s32 arg1)
{
    UNKD_80123880* entry = &D_80123880[arg0];

    entry->unk10 = arg1;
    switch (arg1) {
        case 0:
            if (entry->unkC != 0) {
                func_800FA130(arg0, 3);
            }
            break;
        case 1:
            if (entry->unkC != 2) {
                func_800FA130(arg0, 1);
            }
            break;
    }
}

void func_800FA2C0(void)
{
    s32 i;
    f32 dt[1];
    s32 step;

    dt[0] = time_getDelta();
    for (i = 0; i < 48; i++) {
        if (D_80123880[i].unk10 == 1 && func_800FA874(i, D_80123880[i].unkE) && D_80123880[i].unk14 >= 0.0f) {
            D_80123880[i].unk14 -= dt[0];
            if (D_80123880[i].unk14 < 0.0f) {
                D_80123880[i].unk14 = 0.0f;
                func_800FA240(i, 0);
            }
        }
    }
    for (i = 0; i < 48; i++) {
        if (D_80123880[i].unk18 != NULL) {
            _scinfobar_entrypoint_2(D_80123880[i].unk18);
        }
        switch (D_80123880[i].unkC) {
            case 1:
                if (D_80123880[i].unkD < sizeof(D_80123DC0)) {
                    step = D_80123DC0[D_80123880[i].unkD];
                    D_80123880[i].unk6 += D_80123880[i].unkA * step;
                    D_80123880[i].unk8 += D_80123880[i].unkB * step;
                    D_80123880[i].unkD++;
                }
                if (D_80123880[i].unkD >= sizeof(D_80123DC0)) {
                    D_80123880[i].unkD = sizeof(D_80123DC0);
                    func_800FA130(i, 2);
                }
                break;
            case 2:
                if (_scinfobar_entrypoint_21(D_80123880[i].unk18) && D_80123880[i].unk11 == 0) {
                    _scinfobar_entrypoint_6(D_80123880[i].unk18, 1);
                }
                break;
            case 3:
                if (_scinfobar_entrypoint_21(D_80123880[i].unk18)) {
                    if (D_80123880[i].unkD > 0) {
                        D_80123880[i].unkD--;
                        step = D_80123DC0[D_80123880[i].unkD];
                        D_80123880[i].unk6 -= D_80123880[i].unkA * step;
                        D_80123880[i].unk8 -= D_80123880[i].unkB * step;
                    }
                    if (D_80123880[i].unkD <= 0) {
                        D_80123880[i].unkD = 0;
                        func_800FA130(i, 0);
                    }
                }
                break;
        }
    }
}

void func_800FA508(GraphicsBuffers* gfx)
{
    s32 hide;
    s32 i;
    s32 other;

    if (D_801357B0) {
        hide = func_800A9C98() || func_800DB9B0();
        for (i = 0; i < 48; i++) {
            if (D_80123880[i].unk18 != NULL) {
                other = i != 11 && i != 10 && i != 45;
                if (!hide || !other) {
                    _scinfobar_entrypoint_24(gfx, D_80123880[i].unk18, D_80123880[i].unk6, D_80123880[i].unk8);
                }
            }
        }
    }
}

void func_800FA608(void)
{
    s32 i;

    for (i = 0; i < 48; i++) {
        if (D_80123880[i].unk18 != NULL) {
            D_80123880[i].unk18 = defrag(D_80123880[i].unk18);
        }
    }
}

void func_800FA660(void)
{
    s32 i;

    for (i = 0; i < 48; i++) {
        if (D_80123880[i].unk18 != NULL) {
            _scinfobar_entrypoint_1(D_80123880[i].unk18);
            D_80123880[i].unk18 = NULL;
        }
    }
}

void func_800FA6B8(s32 arg0, u32 arg1, u32 arg2)
{
    _scinfobar_entrypoint_3(D_80123880[arg0].unk18, arg1);
    _scinfobar_entrypoint_8(D_80123880[arg0].unk18, arg2);
}

s32 func_800FA708(u32 amount, s32 positionSlot, s32 icon, u32 style)
{
    if ((icon != D_80123880[positionSlot].unkE) || (style != D_80123880[positionSlot].unk12))
    {
        if ((D_80123880[positionSlot].unk18 != 0) && (_scinfobar_entrypoint_23(D_80123880[positionSlot].unk18) != 0))
        {
            return 0;
        }
        if ((D_80123880[positionSlot].unk18 != 0) && (_scinfobar_entrypoint_7(D_80123880[positionSlot].unk18, icon) == 0))
        {
            return 0;
        }
    }

    D_80123880[positionSlot].unk11 = 0;
    D_80123880[positionSlot].unkE = icon;
    D_80123880[positionSlot].unk12 = style;

    func_800FA240(positionSlot, 1);
    D_80123880[positionSlot].unk14 = 2.0f;
    if ((_scinfobar_entrypoint_16(D_80123880[positionSlot].unk18) != icon) && (_scinfobar_entrypoint_22(D_80123880[positionSlot].unk18) != 0))
    {
        _scinfobar_entrypoint_6(D_80123880[positionSlot].unk18, 0);
    }
    func_800FA6B8(positionSlot, style, amount);
    return 1;
}

s32 func_800FA818(s32 arg0, s32 arg1)
{
    if (D_80123880[arg0].unk18 == NULL || arg1 != D_80123880[arg0].unkE) {
        return 0;
    }
    func_800FA240(arg0, 0);
    return 1;
}

int func_800FA874(s32 arg0, s32 arg1)
{
    if (D_80123880[arg0].unk18 == NULL || arg1 != D_80123880[arg0].unkE) {
        return 0;
    }
    return D_80123880[arg0].unkC == 2 && _scinfobar_entrypoint_22(D_80123880[arg0].unk18);
}

s32 func_800FA8E8(s32 arg0, s32 arg1)
{
    if (D_80123880[arg0].unk18 == NULL || arg1 != D_80123880[arg0].unkE) {
        return -1;
    }
    return D_80123880[arg0].unkC != 0;
}

int func_800FA934(s32 arg0, s32 arg1)
{
    if (D_80123880[arg0].unk18 == NULL || arg1 != D_80123880[arg0].unkE) {
        return -1;
    }
    return D_80123880[arg0].unkC == 2 && _scinfobar_entrypoint_21(D_80123880[arg0].unk18);
}

void func_800FA9A8(s32 arg0)
{
    D_801357B0 = arg0;
}

void func_800FA9B4(s32 arg0, u32 arg1)
{
    if (D_80123880[arg0].unk18 != NULL) {
        _scinfobar_entrypoint_9(D_80123880[arg0].unk18, arg1);
    }
}

void func_800FA9F4(s32 arg0, s32 arg1)
{
    if (D_80123880[arg0].unk18 != NULL) {
        _scinfobar_entrypoint_4(D_80123880[arg0].unk18, arg1);
    }
}

void func_800FAA34(s32 arg0)
{
    if (D_80123880[arg0].unk18 != NULL) {
        _scinfobar_entrypoint_5(D_80123880[arg0].unk18, 1);
    }
}

void func_800FAA74(s32 arg0)
{
    if (D_80123880[arg0].unk18 != NULL) {
        _scinfobar_entrypoint_5(D_80123880[arg0].unk18, 2);
    }
}

s32 func_800FAAB4(s32 arg0, s32 arg1)
{
    UNKD_80123880* entry = &D_80123880[arg0];

    if (entry->unk18 == NULL) {
        return 0;
    }
    entry->unkE = arg1;
    func_800FA240(arg0, 1);
    if (!_scinfobar_entrypoint_7(entry->unk18, arg1)) {
        return 0;
    }
    entry->unk14 = 2.0f;
    _scinfobar_entrypoint_6(entry->unk18, 0);
    entry->unk11 = 1;
    return 1;
}
