#include "core2/1ED8C80.h"

extern s32 D_80127194;
s32 D_80135A50;

typedef struct {
    u8 pad0[0x70];
    u8 pad70 : 7;
    u8 unk70_0 : 1;
    u8 unk71_7 : 1;
    u8 pad71 : 7;
    u8 pad72[0xA];
    u32 pad7C_0 : 19;
    u32 unk7C_19 : 1;
    u32 pad7C_20 : 12;
} S800FFC90;

s32 D_80124390 = 0;
s32 D_80124394 = 0;

void func_800FF390(void)
{
	D_80135A50 = 0;
	//Create New Actor Vector
	actorList_new();
	//Create new freelist (func_8008B4F4(), 0x20)
	func_80104170();
	//Create new freelist (0x2C,8)
	func_80104350();
	//Create new freelist (0x48,8)
	func_80105410();
	//Create new freelist (0x8,0)
	func_80105C20();
	//Nothing
	func_80106A20();
	//Create new freelist (0x18,0xC)
	func_80106DF0();
	func_80107BB0();
}

void func_800FF3EC(Actor* actor)
{
	ActorData* temp_v0;

	if (!(actor->unk64_26))
	{
		temp_v0 = actor_getActorData(actor);
		if (temp_v0->unk28_func != NULL)
		{
			temp_v0->unk28_func(actor);
		}
		actor->unk64_26 = 1;
	}
}

// actorList_unloadForSection?
void func_800FF44C(void)
{
	s32 actorIterator;
	Actor* actor;

	event_sendToAllActors(0x93, 0);
	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		func_800FF3EC(actor);
		actor = actorList_getNext(&actorIterator);
	}
}

void func_800FF4A4(Actor* actor)
{
	Unk80132ED0* marker;
	s32 i;

	marker = actor->unk0;
	actor_freeModel(actor);
	func_80103938(actor);
	if (actor->unk7C_0)
	{
		func_800D8808(func_80105494(actor)->unk24_6);
		func_80105634(actor);
	}
	marker->unk24_22 = 0;
	func_80104328(actor);
	_subaddieaudioloop_entrypoint_2(actor);
	func_80104504(actor);
	func_80106EE0(actor);
	for (i = 0; i < 3; i++)
	{
		actor_reallocAdditionalMem(actor, i, 0);
	}
}

// func_800FF564
void actorList_unloadAll(void)
{
	s32 actorIterator;
	Actor* actor;

	event_sendToAllActors(0x93, 0);
	for (actor = actorList_getLast(&actorIterator); actor != NULL; actor = actorList_getNext(&actorIterator))
	{
		func_800FF3EC(actor);
		func_800FF4A4(actor);
		if (actor->unk0 != NULL)
		{
			func_800EBFF4(actor->unk0);
		}
		actor->unk0 = NULL;
	}
	D_80135A50 = 0;
	D_80127194 = 0;
	func_801041A0();
	func_80104378();
	func_80105438();
	func_80105C48();
	actorList_free();
	func_80106A28();
	func_80106E18();
	func_8010DF98();
}

void func_800FF62C(void)
{
	Actor* actor;
	ActorData* temp_v0;
	s32 actorIterator;
	f32 sp40[3];
	s32 pad;
	Unk80132ED0* temp_s1;
	s32 var_s3;

	if (func_800BEC1C() != 0)
	{
		var_s3 = 1;
	}
	else
	{
		var_s3 = 0;
		if (1) {}
	}
	func_8010D1E8();
	if (func_800DB9B0() != 0)
	{
		viewport_getPosition_vec3f(sp40);
	}
	else
	{
		func_8010D254(sp40);
	}

	actor = actorList_getLast(&actorIterator);
	//Loop through all actors
	while (actor != NULL)
	{
		temp_s1 = actor->unk0;
		if (!(actor->unk64_17))
		{
			if (actor->unk74_4)
			{
				if (actor_shouldUpdate(actor, sp40) != 0)
				{
					actor_getActorData(actor)->unk10_func(actor);
				}
			}
			else
			{
				func_80100120(actor);
				if (actor_shouldUpdate(actor, sp40) != 0)
				{
					temp_v0 = actor_getActorData(actor);
					//If there is an update function for the actor call it
					if (temp_v0->update_func != NULL)
					{
						temp_v0->update_func(actor);
					}
				}
			}
			if ((actor->unk8C != 0) && (actor->unk74_27))
			{
				//Animate Actors
				func_8008ADE4(func_80104248(actor));
			}
			if (actor->unk90 != 0)
			{
				func_801061D8(actor);
			}
			if (actor->unk79_0)
			{
				_subaddiefade_entrypoint_7(actor);
			}
			if (actor->unk94_20 != 0)
			{
				func_80106F70(actor);
			}
			if (actor->unk8E != 0)
			{
				func_80104780(actor);
			}
			if (actor->unk7A_3)
			{
				_chbounce_entrypoint_8(actor);
				func_80103014(actor);
				if (var_s3 != 0)
				{
					_subaddiezone_entrypoint_0(actor);
				}
			}
			else if (!(actor->unk74_5))
			{
				func_80103014(actor);
				if (var_s3 != 0)
				{
					_subaddiezone_entrypoint_0(actor);
				}
			}
			else
			{
				temp_s1->unk28_23 = ml_normalizeAngle_f(actor->rotation[1]);
				temp_s1->unk24_7 = ml_normalizeAngle_f(actor->rotation[0]);
				temp_s1->unk28_14 = ml_normalizeAngle_f(actor->rotation[2]);
			}
			func_80103040(actor);
		}
		actor = actorList_getNext(&actorIterator);

	}
	func_8010DF3C();
}

void func_800FFA3C(Actor* actor)
{
	Unk80132ED0* sp1C;

	sp1C = actor->unk0;
	func_800FF3EC(actor);
	func_800FF4A4(actor);
	actorList_erase(sp1C->unk18_5);
	func_800EBFF4(sp1C);
}


void func_800FFA88(Unk80132ED0* a0)
{
    actor_mark_delete(func_80106790(a0));
}

void actor_mark_delete(Actor* actor)
{
	Actor* temp_v0;
	Unk80132ED0* temp_a2;
	actor->unk64_17 = 1;
	D_80135A50++;
	temp_a2 = actor->unk40;
	if (temp_a2 != 0 && actor->unk6C_9 != 0x243)
	{
		temp_v0 = func_80106790(actor->unk40);
		temp_v0->unk64_17 = 1;
		actor->unk40 = 0;
		temp_v0->unk40 = 0;
		D_80135A50++;
	}
	actor->unk7A_2 = 0;
	actor->unk74_24 = actor->unk7A_2;
}

void func_800FFB74(void)
{
	Actor* actor;
	s32 actorIterator;

	if (D_80135A50 > 0)
	{
		actor = actorList_getLast(&actorIterator);
		while (actor != NULL)
		{
			if (actor->unk64_17)
			{
				func_800FFA3C(actor);
			}
			actor = actorList_getNext(&actorIterator);
		}
		D_80135A50 = 0;
	}
}

void func_800FFBE4(void) {
}

void func_800FFBEC(void)
{
    func_800FFC3C();
    func_8010DEFC();
}

void func_800FFC14(void)
{
    func_800FFC3C();
    func_8010DEFC();
}

void func_800FFC3C(void)
{
	Actor* actor;
	s32 actorIterator;

	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		actor->unk7C_12 = 0;
		actor = actorList_getNext(&actorIterator);
	}
}

void func_800FFC90(void)
{
    S800FFC90 *actor;
    s32 iter;
    actor = (S800FFC90 *) actorList_getLast(&iter);
    if (actor) {
        do {
            if (actor->unk7C_19 && actor->unk70_0) {
                actor->unk71_7 ^= 1;
            }
            actor = (S800FFC90 *) actorList_getNext(&iter);
        }

        while (actor != 0);
    }
}

void func_800FFD10(s32 arg0)
{
	s32 count;
	Actor* actor;

	if (arg0 == 1)
	{
		count = 10;
	}
	else
	{
		count = actorList_getSize();
	}
	actor = func_801068A8(&D_80124390);
	while (actor != NULL && count > 0)
	{
		if (actor->unk70_3 && !func_80103AC0(actor))
		{
			actor_freeModel(actor);
		}
		actor = func_80106920(&D_80124390);
		count--;
	}
}

void func_800FFDBC(void)
{
	Actor* actor;
	s32 actorIterator;

	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		actor_freeModel(actor);
		actor = actorList_getNext(&actorIterator);
	}
}

void func_800FFE08(void)
{
	s32 i;
	Actor* actor;
	Unk80132ED0* marker;

	i = 0;
	actor = func_801068A8(&D_80124394);
	while (actor != NULL && i < 8)
	{
		marker = actor->unk0;
		if (marker->unk4 != NULL)
		{
			marker->unk4 = func_800DC060(marker->unk4);
		}
		actor = func_80106920(&D_80124394);
		i++;
	}
	actorList_defrag();
	func_801041C8();
	func_801043A0();
	func_8010545C();
	func_80105CD0();
	func_80106A60();
	func_80106E50();
	func_80107C10();
}

// func_800FFECC
void* __actor_reallocAdditionalMem(Actor* actor, u32 index, u32 size)
{
	s32 alignedSize;
	u32* mem;
	s32 i;
	s32 pad;
	s32 oldSize;

	if (size != 0)
	{
		alignedSize = (size + 3) & 0x7FFFFFFC;
		if (actor->unk82[index] != 0)
		{
			oldSize = handle_getSize(actor->unk82[index]);
			mem = handle_realloc(actor->unk82[index], alignedSize);
			if (oldSize < alignedSize)
			{
				for (i = (alignedSize >> 2) - 1; i >= (oldSize >> 2); i--)
				{
					mem[i] = 0;
				}
			}
		}
		else
		{
			actor->unk82[index] = handle_alloc(4, alignedSize);
			mem = handle_getPointer(actor->unk82[index]);
			for (i = (alignedSize >> 2) - 1; i >= 0; i--)
			{
				mem[i] = 0;
			}
		}
	}
	else if (actor->unk82[index] != 0)
	{
		handle_free(actor->unk82[index]);
		actor->unk82[index] = 0;
	}
	if (actor->unk82[index] != 0)
	{
		return handle_getPointer(actor->unk82[index]);
	}
	return NULL;
}

// func_80100074
void *actor_reallocAdditionalMem(Actor* a0, s32 a1, u32 a2)
{
    return __actor_reallocAdditionalMem(a0,a1,a2);
}

void* actor_getAdditionalMem(Actor* actor, u32 arg1)
{

    if (actor->unk82[arg1] != 0)
    {
        return handle_getPointer(actor->unk82[arg1]);
    }
    return NULL;
}

// func_801000D8
struct BaddieItem *actor_getOrAllocAdditionalMem(Actor* actor, s32 arg1, s32 arg2)
{
	if (actor_getAdditionalMem(actor, arg1) == NULL)
	{
		actor_reallocAdditionalMem(actor, arg1, arg2);
	}
	return actor_getAdditionalMem(actor, arg1);
}

void func_80100120(Actor* actor)
{
	void (*func)(Actor*);

	if (actor->unk74_21)
	{
		return;
	}
	func = actor_getActorData(actor)->unk34_func;
	if (func != NULL)
	{
		if (actor->unk70_3 && func_80102F74(actor, 0x80080000))
		{
			actor_freeModel(actor);
		}
		func(actor);
		if (actor->unk64_17)
		{
			actor->unk7C_15 = 1;
			actor->unk7C_14 = 0;
		}
	}
	actor->unk74_21 = 1;
}

void func_801001D8(void)
{
	s32 actorIterator;
	Actor* actor;

	func_8010D1E8();
	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		func_80100120(actor);
		actor = actorList_getNext(&actorIterator);
	}
	func_800FFB74();
}

s32 func_80100230(Actor* actor, f32* pos)
{
	if (!actor->unk7C_14)
	{
		return 0;
	}
	if (!actor->unk7C)
	{
		return 1;
	}
	return actor->unk7C * actor->unk7C < ml_vec3f_distance_sq(pos, actor->position);
}

void func_801002C0(void)
{
	s32 actorIterator;
	Actor* actor;
	f32 pos[3];

	func_801001D8();
	_suautobaddies_entrypoint_1();
	func_800FFB74();
	character_getCoords(character_getActiveIndex(), pos);
	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		if (func_80100230(actor, pos) && func_80081D34(actor->pointerToSyscallEntry))
		{
			func_800819B4((Syscall*)actor->pointerToSyscallEntry);
		}
		actor = actorList_getNext(&actorIterator);
	}
}

ActorData* actor_getActorData(Actor* arg0)
{
    return (*arg0->pointerToSyscallEntry)();
}

// func_8010038C
int actor_shouldUpdate(Actor* actor, f32* arg1)
{

	if (!actor->unk7C_15)
	{
		actor->unk7C_15 = 1;
		event_sendToActor(actor, EVENT_95_ACTOR_SPAWNED, 0);
		if (actor->unk64_17)
		{
			return 0;
		}
		if (actor->unk7A_5)
		{
			func_80081D34(actor->pointerToSyscallEntry);
		}
	}
	if (!(actor->unk7C_14))
	{
		return 0;
	}
	if (!actor->unk7C)
	{
		return 1;
	}
	if ((actor->unk7C_13) && (actor->unk7C_12))
	{
		return 1;
	}
	return position_isWithinRangeOf(actor->position, (s32)actor->unk7C, arg1);
}
