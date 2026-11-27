#include "core2/1E6B700.h"

// func_80091E10
s32 baenablemask_getStructSize(void)
{
	return 0x4;
}

// func_80091E18
void baenablemask_free(PlayerState* arg0) 
{
}

// Empties the stack and pushes a mask that enables everything.
// func_80091E20
void baenablemask_init(PlayerState* arg0)
{
    arg0->unk48->unk3 = 0;
    baenablemask_push(arg0, 0x7F);
}

// func_80091E48
void baenablemask_push(PlayerState* arg0, s32 arg1)
{
    arg0->unk48->unk0[arg0->unk48->unk3] = arg1;
    arg0->unk48->unk3++;
}

// func_80091E6C
void baenablemask_pop(PlayerState* arg0)
{
    arg0->unk48->unk3--;
}

// Whether the mask on top of the stack has every bit of mask set.
// func_80091E80
s32 baenablemask_isEnabled(PlayerState* arg0, s32 mask)
{
    return (arg0->unk48->unk0[arg0->unk48->unk3 - 1] & mask) == mask;
}

s32 func_80091EA0(void)
{
	return 0x1;
}

void func_80091EA8(PlayerState* arg0)
{
    func_80091F74(arg0,0);
}

void func_80091EC8(PlayerState* arg0)
{
    arg0->unk4C->unk0 = 0;
    func_80091F74(arg0, 1);
}

void func_80091EF0(PlayerState* arg0)
{
    if (func_80091FE4() != 0)
    {
        func_80091F74(arg0, 3);
    }
    else
    {
        func_80091F74(arg0, 2);
    }
}

void func_80091F30(PlayerState* arg0)
{
    if (arg0->unk4C->unk0 == 2)
    {
        if (func_80091FE4() != 0)
        {
            func_80091F74(arg0, 3);
        }
    }
}

void func_80091F74(PlayerState* arg0, s32 arg1)
{
    if (arg1 == 3)
    {
        if (func_800F8B70() != 0)
        {
            return;
        }
        func_800F9104(1);
        if (event_sendToAllActors(0x96, arg0->unk184) == 0)
        {
            func_800A05DC(arg0);
        }
    }
    arg0->unk4C->unk0 = arg1;
}

s32 func_80091FE4(void)
{
    return !func_800DB9B0();
}
