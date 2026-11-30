#include "ba/activemodules.h"

s32 func_8009AD70(void) 
{
    return 0xF;
}

s32 func_8009AD78(PlayerState* self, s32 arg1) {
    return self->unkC4[arg1];
}

void func_8009AD88(PlayerState *arg0) 
{
}

void func_8009AD90(PlayerState* self)
{
	s32 var_v0;
	for (var_v0 = 0; var_v0 != 0xF; var_v0++)
	{
		self->unkC4[var_v0] = 0;
	}
}

void func_8009ADF0(PlayerState* self, s32 arg1, s32 arg2) {
    self->unkC4[arg1] = arg2;
}
