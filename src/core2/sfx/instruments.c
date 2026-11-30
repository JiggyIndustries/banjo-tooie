#include "core2/sfx/instruments.h"

unkStructD_8012C800 D_8012C800;

void func_800DC380(void)
{
    D_8012C800.unk0 = 0x32;
    D_8012C800.unk4 = 0x100;
    D_8012C800.unk10 = 0x40;
    D_8012C800.unk8 = 0x18;
    D_8012C800.unkC = audioManager_getALHeapInfo();
    n_alSndpNew(&D_8012C800);
}

void func_800DC3D4(s32 arg0, f32 arg1, u16 arg2, u8 arg3, u8 arg4, struct46s *arg5)
{
    n_alSndpPlaySound(arg0 + 1, arg2, arg3, arg1, arg4, 0, &arg5->unk0);
}

void func_800DC42C(SndState *arg0, f32 arg1)
{
    n_alSndpPostEvent(arg0, 0x10, *(s32*)&arg1);
}

void func_800DC454(SndState *arg0, u16 arg1)
{
    s32 var_a2;

    var_a2 = arg1;
    if (var_a2 >= 0x8000) {
        var_a2 = 0x7FFF;
    }
    n_alSndpPostEvent(arg0, 0x8, var_a2);
}

void func_800DC48C(SndState *arg0,s32 arg1)
{
    n_alSndpPostEvent(arg0,0x100,arg1);
}

void func_800DC4B0(SndState *arg0,s32 arg1)
{
    n_alSndpPostEvent(arg0,0x4,arg1);
}

void func_800DC4D4(SndState *arg0)
{
    if (arg0 != NULL && func_80020760(arg0)) {
        func_80020A60(arg0);
    }
}

void func_800DC508(SndState *arg0)
{
    func_80020760(arg0);
}

void func_800DC528(void)
{
    func_800E9054(0);
}

s32 func_800DC548(s32 arg0, s32 arg1)
{
    if (func_800E9320(arg0, arg1)->unk4 == -1) {
        return TRUE;
    }
    return FALSE;
}
