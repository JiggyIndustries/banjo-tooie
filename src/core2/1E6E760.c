#include "core2/1E6E760.h"

s32 func_80094E70(void)
{
	return 0x1C;
}

s32 func_80094E78(PlayerState* arg0)
{
    return func_800964D0(arg0);
}

f32 func_80094E98(PlayerState* arg0)
{
    s32 index;

    index = func_80094E78(arg0);
    if (arg0->unk74->unk0[index] != 0)
    {
        return arg0->unk74->unk8[index];
    }
    return func_800D8840(index);
}

s32 func_80094EEC(PlayerState* arg0, s32 arg1)
{
    return func_800964D0(arg0) == arg1;
}

void func_80094F14(PlayerState* arg0, s32 arg1, s32 arg2, f32 arg3)
{
    arg0->unk74->unk0[arg1] = arg2;
    arg0->unk74->unk8[arg1] = arg3;
}

void func_80094F38(PlayerState* arg0)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        arg0->unk74->unk0[i] = 0;
    }
}
