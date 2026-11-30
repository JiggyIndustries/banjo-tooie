#include "core2/hudslots.h"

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

u8 D_801357B0;

// D_80123880
UNKD_80123880 sHudSlots[48] = {{22, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, NULL}, {22, 24, 3, 3, 0,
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
        sHudSlots[i].unk10 = 0;
    }
    for (i = 0; i < sizeof(D_80123DC0); i++) {
        sum += D_80123DC0[i];
    }
    for (i = 0; i < 48; i++) {
        sHudSlots[i].unkA = (sHudSlots[i].unk4 & 1) ? 0 : 1 - sHudSlots[i].unk4;
        sHudSlots[i].unkB = (sHudSlots[i].unk4 & 1) ? sHudSlots[i].unk4 - 2 : 0;
        sHudSlots[i].unkC = 0;
        sHudSlots[i].unk11 = 0;
        sHudSlots[i].unk12 = 0;
        sHudSlots[i].unk6 = sHudSlots[i].unk0 - sHudSlots[i].unkA * sum;
        sHudSlots[i].unk8 = sHudSlots[i].unk2 - sHudSlots[i].unkB * sum;
    }
    D_801357B0 = 1;
}

void func_800FA130(s32 arg0, s32 arg1)
{
    if (arg1 == sHudSlots[arg0].unkC) {
        return;
    }
    sHudSlots[arg0].unkC = arg1;
    switch (arg1) {
        case 1:
            if (sHudSlots[arg0].unk18 == NULL) {
                sHudSlots[arg0].unk18 = _scinfobar_entrypoint_0(sHudSlots[arg0].unkE, sHudSlots[arg0].unk5, sHudSlots[arg0].unk12);
            }
            break;
        case 2:
            if (sHudSlots[arg0].unk6 != sHudSlots[arg0].unk0 || sHudSlots[arg0].unk8 != sHudSlots[arg0].unk2) {
                sHudSlots[arg0].unk6 = sHudSlots[arg0].unk0;
                sHudSlots[arg0].unk8 = sHudSlots[arg0].unk2;
            }
            if (sHudSlots[arg0].unk11 == 0) {
                _scinfobar_entrypoint_6(sHudSlots[arg0].unk18, 1);
            }
            break;
        case 3:
            _scinfobar_entrypoint_6(sHudSlots[arg0].unk18, 0);
            break;
        case 0:
            if (sHudSlots[arg0].unk18 != NULL) {
                _scinfobar_entrypoint_1(sHudSlots[arg0].unk18);
                sHudSlots[arg0].unk18 = NULL;
            }
            break;
    }
}

void func_800FA240(s32 arg0, s32 arg1)
{
    UNKD_80123880* entry = &sHudSlots[arg0];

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
        if (sHudSlots[i].unk10 == 1 && func_800FA874(i, sHudSlots[i].unkE) && sHudSlots[i].unk14 >= 0.0f) {
            sHudSlots[i].unk14 -= dt[0];
            if (sHudSlots[i].unk14 < 0.0f) {
                sHudSlots[i].unk14 = 0.0f;
                func_800FA240(i, 0);
            }
        }
    }
    for (i = 0; i < 48; i++) {
        if (sHudSlots[i].unk18 != NULL) {
            _scinfobar_entrypoint_2(sHudSlots[i].unk18);
        }
        switch (sHudSlots[i].unkC) {
            case 1:
                if (sHudSlots[i].unkD < sizeof(D_80123DC0)) {
                    step = D_80123DC0[sHudSlots[i].unkD];
                    sHudSlots[i].unk6 += sHudSlots[i].unkA * step;
                    sHudSlots[i].unk8 += sHudSlots[i].unkB * step;
                    sHudSlots[i].unkD++;
                }
                if (sHudSlots[i].unkD >= sizeof(D_80123DC0)) {
                    sHudSlots[i].unkD = sizeof(D_80123DC0);
                    func_800FA130(i, 2);
                }
                break;
            case 2:
                if (_scinfobar_entrypoint_21(sHudSlots[i].unk18) && sHudSlots[i].unk11 == 0) {
                    _scinfobar_entrypoint_6(sHudSlots[i].unk18, 1);
                }
                break;
            case 3:
                if (_scinfobar_entrypoint_21(sHudSlots[i].unk18)) {
                    if (sHudSlots[i].unkD > 0) {
                        sHudSlots[i].unkD--;
                        step = D_80123DC0[sHudSlots[i].unkD];
                        sHudSlots[i].unk6 -= sHudSlots[i].unkA * step;
                        sHudSlots[i].unk8 -= sHudSlots[i].unkB * step;
                    }
                    if (sHudSlots[i].unkD <= 0) {
                        sHudSlots[i].unkD = 0;
                        func_800FA130(i, 0);
                    }
                }
                break;
        }
    }
}

// func_800FA508
void hudSlots_draw(GraphicsBuffers* gfx)
{
    s32 hide;
    s32 i;
    s32 other;

    if (D_801357B0) {
        hide = demo_isActive() || func_800DB9B0();
        for (i = 0; i < 48; i++) {
            if (sHudSlots[i].unk18 != NULL) {
                other = i != 11 && i != 10 && i != 45;
                if (!hide || !other) {
                    _scinfobar_entrypoint_24(gfx, sHudSlots[i].unk18, sHudSlots[i].unk6, sHudSlots[i].unk8);
                }
            }
        }
    }
}

void func_800FA608(void)
{
    s32 i;

    for (i = 0; i < 48; i++) {
        if (sHudSlots[i].unk18 != NULL) {
            sHudSlots[i].unk18 = defrag(sHudSlots[i].unk18);
        }
    }
}

void func_800FA660(void)
{
    s32 i;

    for (i = 0; i < 48; i++) {
        if (sHudSlots[i].unk18 != NULL) {
            _scinfobar_entrypoint_1(sHudSlots[i].unk18);
            sHudSlots[i].unk18 = NULL;
        }
    }
}

void func_800FA6B8(s32 arg0, u32 arg1, u32 arg2)
{
    _scinfobar_entrypoint_3(sHudSlots[arg0].unk18, arg1);
    _scinfobar_entrypoint_8(sHudSlots[arg0].unk18, arg2);
}

s32 func_800FA708(u32 amount, s32 positionSlot, s32 icon, u32 style)
{
    if ((icon != sHudSlots[positionSlot].unkE) || (style != sHudSlots[positionSlot].unk12))
    {
        if ((sHudSlots[positionSlot].unk18 != 0) && (_scinfobar_entrypoint_23(sHudSlots[positionSlot].unk18) != 0))
        {
            return 0;
        }
        if ((sHudSlots[positionSlot].unk18 != 0) && (_scinfobar_entrypoint_7(sHudSlots[positionSlot].unk18, icon) == 0))
        {
            return 0;
        }
    }

    sHudSlots[positionSlot].unk11 = 0;
    sHudSlots[positionSlot].unkE = icon;
    sHudSlots[positionSlot].unk12 = style;

    func_800FA240(positionSlot, 1);
    sHudSlots[positionSlot].unk14 = 2.0f;
    if ((_scinfobar_entrypoint_16(sHudSlots[positionSlot].unk18) != icon) && (_scinfobar_entrypoint_22(sHudSlots[positionSlot].unk18) != 0))
    {
        _scinfobar_entrypoint_6(sHudSlots[positionSlot].unk18, 0);
    }
    func_800FA6B8(positionSlot, style, amount);
    return 1;
}

s32 func_800FA818(s32 arg0, s32 arg1)
{
    if (sHudSlots[arg0].unk18 == NULL || arg1 != sHudSlots[arg0].unkE) {
        return 0;
    }
    func_800FA240(arg0, 0);
    return 1;
}

int func_800FA874(s32 arg0, s32 arg1)
{
    if (sHudSlots[arg0].unk18 == NULL || arg1 != sHudSlots[arg0].unkE) {
        return 0;
    }
    return sHudSlots[arg0].unkC == 2 && _scinfobar_entrypoint_22(sHudSlots[arg0].unk18);
}

s32 func_800FA8E8(s32 arg0, s32 arg1)
{
    if (sHudSlots[arg0].unk18 == NULL || arg1 != sHudSlots[arg0].unkE) {
        return -1;
    }
    return sHudSlots[arg0].unkC != 0;
}

int func_800FA934(s32 arg0, s32 arg1)
{
    if (sHudSlots[arg0].unk18 == NULL || arg1 != sHudSlots[arg0].unkE) {
        return -1;
    }
    return sHudSlots[arg0].unkC == 2 && _scinfobar_entrypoint_21(sHudSlots[arg0].unk18);
}

void func_800FA9A8(s32 arg0)
{
    D_801357B0 = arg0;
}

void func_800FA9B4(s32 arg0, u32 arg1)
{
    if (sHudSlots[arg0].unk18 != NULL) {
        _scinfobar_entrypoint_9(sHudSlots[arg0].unk18, arg1);
    }
}

void func_800FA9F4(s32 arg0, s32 arg1)
{
    if (sHudSlots[arg0].unk18 != NULL) {
        _scinfobar_entrypoint_4(sHudSlots[arg0].unk18, arg1);
    }
}

void func_800FAA34(s32 arg0)
{
    if (sHudSlots[arg0].unk18 != NULL) {
        _scinfobar_entrypoint_5(sHudSlots[arg0].unk18, 1);
    }
}

void func_800FAA74(s32 arg0)
{
    if (sHudSlots[arg0].unk18 != NULL) {
        _scinfobar_entrypoint_5(sHudSlots[arg0].unk18, 2);
    }
}

s32 func_800FAAB4(s32 arg0, s32 arg1)
{
    UNKD_80123880* entry = &sHudSlots[arg0];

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
