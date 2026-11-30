#include "core2/deathmatchhealth.h"
#include "rt/light.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_80135530;

Struct_80135530 D_80135530[8];
RtCellList D_80135550;

void func_800F9EC0(s32 arg0, s32 arg1)
{
    if (arg1 < 0)
    {
        func_800FC660(0x74);
    }
    func_800F9F2C(arg0, func_800F9F04(arg0) + arg1);
}

s32 func_800F9F04(s32 arg0)
{
    return D_80135530[arg0].unk0;
}

s32 func_800F9F18(s32 arg0)
{
    return D_80135530[arg0].unk2;
}

void func_800F9F2C(s32 arg0, s32 arg1)
{
    Struct_80135530* ptr;

    if (arg1 < 0)
    {
        ptr = &D_80135530[arg0];
        arg1 = 0;
    }
    else
    {
        ptr = &D_80135530[arg0];
        if (ptr->unk2 < arg1)
        {
            arg1 = ptr->unk2;
        }
    }
    ptr->unk0 = arg1;
}

void func_800F9F74(s32 arg0, s32 arg1)
{
    D_80135530[arg0].unk2 = arg1;
}
