#include "core2/1EDC7B0.h"

s32 func_800CC338_4arg();

void func_80102EC0(s32 arg0) 
{
}
// Returns whether the actor is inside the zone.
s32 func_80102EC8(Actor* actor, f32 param_1[3])
{
    s32 unk_0;
    u32 unk_1;
    u32 packed;
    packed = *(u32 *) ((char *) ((u8 *)actor) + 0x70);
    unk_1 = packed >> 0x19;
    // Matching: empty block steers IDO's register allocation.
    if (1) {
    }
    unk_0 = unk_1 == 0;
    unk_1 = packed >> 0x19;
    if (unk_0 == 0) {
        unk_0 = 0;
        return (func_800CC338_4arg(((s32)param_1), unk_1 - 1, ((u32) (packed << 0x16) >> 0x1A) - 1,
                              unk_1) +
                1) != unk_0;
    }
}

s32 func_80102F14(Actor* arg0)
{
	if (arg0->unk74_18)
	{
		return TRUE;
	}
	arg0->unk74_18 = TRUE;
	return FALSE;
}

s32 func_80102F44(Actor* arg0)
{
	if (arg0->unk78_18)
	{
		return TRUE;
	}
	arg0->unk78_18 = TRUE;
	return FALSE;
}

s32 func_80102F74(Actor* arg0, s32 arg1)
{
	return func_80102FA0(actor_getActorData(arg0), arg1);
}

s32 func_80102FA0(ActorData* arg0, s32 arg1)
{
	s32 var_v0;
	s32 returnValue;

	if (arg1 & 0x80000000)
	{
		var_v0 = arg0->unk3Cw;
	}
	else
	{
		var_v0 = arg0->unk24w;
	}
	if (var_v0 & 0x7FFFFFFF & arg1)
	{
		returnValue = 1;
	}
	else
	{
		returnValue = 0;
	}
	return returnValue;
}

void func_80102FDC(Actor* arg0, f32 arg1)
{
	arg0->scale = arg1;
}

void func_80102FE8(Actor* arg0, s32 arg1)
{
	if (arg1)
	{
		arg0->unk74_5 = TRUE;
	}
	else
	{
		arg0->unk74_5 = FALSE;
	}
}

void func_80103014(Actor* arg0)
{
	func_800EC124(arg0->position, arg0->unk0, arg0->rotation);
}

void func_80103040(Actor* arg0)
{
	Actor* other;
	ActorData* data;

	if (!arg0->unk74_20)
	{
		return;
	}
	if (arg0->unk7C_12)
	{
		data = actor_getActorData(arg0);
		_chbadshad_entrypoint_1(arg0, arg0->position, arg0->scale * data->unk1C);
	}
	else if (arg0->unk40 != NULL)
	{
		other = func_80106790(arg0->unk40);
		if (other->unk7C_12 || !other->unk64_16)
		{
			data = actor_getActorData(arg0);
			_chbadshad_entrypoint_1(arg0, arg0->position, arg0->scale * data->unk1C);
		}
	}
}

void func_80103110(Actor* arg0, u32 arg1)
{
	if (arg1)
	{
		arg0->unk7C_14 = TRUE;
	}
	else
	{
		arg0->unk7C_14 = FALSE;
	}
}
