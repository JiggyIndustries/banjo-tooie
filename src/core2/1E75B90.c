#include "core2/1E75B90.h"
extern s16 D_80117F02[][2];

u32 D_80117F00[12] = {0xFFFF,  0x10007, 0x20006, 0x30005, 0x40004, 0x50008,
                      0x6000D, 0x7000A, 0x80009, 0x9000B, 0xA000A, 0x0};

void func_8009C2A0(UNKfunc_800DBEB0_ARG0 *arg0, s32 arg1, f32 *arg2) 
{
    func_800DBEFC(arg0, (s32)D_80117F02[arg1][0], (void*)arg2);
}