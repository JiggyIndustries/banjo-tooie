#include "fx/mumbo.h"

s16 D_80800060_fxmumbo[2] = {29, 2537};
static u32 D_80800060_fxmumbo_rest[19] = {0x150033,  0x660022,  0xC000C,    0x190019,   0x270000,
                                          0x1900000, 0x1B80016, 0x1000002B, 0x4C0059,   0x2CFFE7,
                                          0x28FFE7,  0x190050,  0x19001B,   0xFF9CFF9C, 0xC0008,
                                          0x0,       0x0,       0x0,        0x0};

void fxmumbo_entrypoint_0(f32* arg0, s32 arg1) {
    s32 sp24;
    s32 temp_v0;

    temp_v0 = func_800B5BE4(0xD);
    sp24 = temp_v0;
    func_800BABB8(temp_v0, arg0, NULL, 1.0f, D_80800060_fxmumbo);
    func_800BA22C(sp24, arg1);
}