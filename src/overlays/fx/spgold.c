#include "fx/spgold.h"

extern u8 D_80127115[];

s32 D_80800090_fxspgold[1] = {0x1BFF06};
static u32 D_80800090_fxspgold_rest[11] = {0xFF060015, 0x6600CC,   0x220038, 0x380007,
                                           0x70027,    0xC8,       0xF0,     0x2B00B3,
                                           0xB30016,   0x10000000, 0x0};

void fxspgold_entrypoint_0(void)
{
    func_800B58D4(D_80127115[0xB]);
}

void fxspgold_entrypoint_1(void)
{
    D_80127115[0xB] = func_800B5758(0x14);
}

s32 fxspgold_entrypoint_2(f32 arg0[3])
{
    return func_800BABB8(func_800B56D0(D_80127115[0xB]), arg0, NULL, 1.0f, D_80800090_fxspgold);
}
