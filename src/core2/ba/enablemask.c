#include "ba/enablemask.h"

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
