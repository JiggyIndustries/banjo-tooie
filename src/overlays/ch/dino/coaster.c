#include "ch/dino/coaster.h"

typedef struct {
	/* 0x00 */ u8 pad0[0xC];
	/* 0x0C */ f32 unkC;
	/* 0x10 */ f32 targetRoll;
	/* 0x14 */ f32 targetYaw;
} DinoCoasterData;

#define COASTER_DATA(a) ((DinoCoasterData*)(a)->actorData)

void func_808002CC_chdinocoaster(Actor* arg0);

extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();

void func_80800064_chdinocoaster(Actor* arg0);
void func_8080000C_chdinocoaster(Actor* arg0);
s32 func_808001C8_chdinocoaster(Actor* arg0, s32 arg1, s32 arg2);

u32 D_808003C0_chdinocoaster[42] = {
    0x0,        0x0,        0x410547AE, 0x4010001,  0x410547AE, 0x4010001,  0x3F800000,
    0x4070001,  0x3FB33333, 0x4030001,  0x3F800000, 0x4070001,  0x3F800000, 0x4070001,
    0x3F35C28F, 0x4020002,  0x3FB33333, 0x4030001,  0x3F90A3D7, 0x4040002,  0x3FB33333,
    0x4030001,  0x3F07AE14, 0x4050002,  0x3F9AE148, 0x4060002,  0x3F9AE148, 0x4060084,
    0x410547AE, 0x4010001,  0x3FB33333, 0x4030020,  0x0,        0x0,        0x410547AE,
    0x4010001,  0x3FB33333, 0x4030001,  0x410547AE, 0x4010001,  0x3F800000, 0x4070001};
s32 D_80800468_chdinocoaster = 42;
s32 D_8080046C_chdinocoaster[29] = {0x3F8CCCCD, 0x10000, 0x1E, 0x3F400000, 0x21C0000,
    0x10, 0x3F400000, 0x20E0000, 0x14, 0x3F400000, 0x2180000, 6, 0x3F400000, 0x20A0000,
    1, 0x3FE66666, 0x120000, 0x2C, 0x3F8CCCCD, 0x22B0000, 0x44, 0x3F99999A, 0x2010000,
    0x48, 0x3FC00000, 0x2010000, 0x4E, 0x3F99999A, 0x2010000};
ActorData D_808004E0_chdinocoaster = {766, 923, 0x706, 1, D_808003C0_chdinocoaster, func_80800064_chdinocoaster, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 1.5f, 0, 0, {{17285, 801}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chdinocoaster, func_80107C2C,
    {{-31694, 20509}}, func_808001C8_chdinocoaster, -32750, 17744};
s32 D_80800528_chdinocoaster = 0xE701F4;
s32 D_8080052C_chdinocoaster[6] = {0x17B817B9, 0x20000, 0, 0x580000, 0xE0000, 0x13000000};
f32 D_80800544_chdinocoaster[7] = {1.2e+02f, 8e+01f, 1.6e+02f, 2e+01f, 0.0f, 0.0f, 0.0f};

ActorData* chdinocoaster_entrypoint_0()
{
    return &D_808004E0_chdinocoaster;
}

void func_8080000C_chdinocoaster(Actor* arg0)
{
	_sucoaster_entrypoint_0(arg0, 0);
	func_80102FDC(arg0, arg0->scale * 1.25f);
	arg0->unk50 = 0.0f;
	COASTER_DATA(arg0)->targetRoll = 0.0f;
}

void func_80800064_chdinocoaster(Actor* arg0)
{
	f32 dt;

	switch (arg0->unk70_10)
	{
		case 0x13:
			arg0->unk54 = func_8010CD28(arg0);
			func_80102BF8(arg0, 0.1f, 1.5f, 400.0f);
			_sucoaster_entrypoint_22(arg0);
			break;
		case 0x14:
			dt = time_getDelta();
			arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], COASTER_DATA(arg0)->targetYaw, 0.12f, dt * 8.0f, dt * 200.0f);
			if (func_800F20BC(arg0->rotation[1], COASTER_DATA(arg0)->targetYaw, 4.0f))
			{
				_sucoaster_entrypoint_10(arg0, 3);
			}
			_sucoaster_entrypoint_22(arg0);
			break;
		case 9:
			if (func_80101E14(arg0, 0.4f))
			{
				COASTER_DATA(arg0)->unkC = 800.0f;
			}
			_sucoaster_entrypoint_2(arg0);
			break;
		default:
			if (!_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_80800528_chdinocoaster))
			{
				_sucoaster_entrypoint_2(arg0);
			}
			else
			{
				COASTER_DATA(arg0)->targetYaw = arg0->rotation[1];
				actor_disableCollision(arg0);
			}
			break;
	}
	func_808002CC_chdinocoaster(arg0);
}

s32 func_808001C8_chdinocoaster(Actor* arg0, s32 arg1, s32 arg2)
{
	f32 sp2C[3];
	s16* split = (s16*)&arg2;
	switch (arg1)
	{
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			func_80101FDC(arg0, 0x14U);
			actor_enableCollision((s32)arg0);
			if (split[0] == 0x17B8)
			{
				func_8009032C(0x20);
			}
			break;
		case 0x38:
			func_80101074(&D_80800468_chdinocoaster);
			return 0xA;
		case 0x52:
			ml_vec3f_assign_value(sp2C, 0.0f, func_8010CD28(arg0), 0.0f);
			_gcdialogcamera_entrypoint_3(D_80800544_chdinocoaster, arg0->scale);
			_gcdialogcamera_entrypoint_5(sp2C);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			arg0->unk64_20 = 0;
		default:
			return _sucoaster_entrypoint_21(arg0, arg1, arg2);
	}
	return 1;
}

void func_808002CC_chdinocoaster(Actor* arg0)
{
	f32 sp34[3];
	f32 sp28[3];
	f32 dt;

	func_801051C8(arg0, sp28);
	if (func_800F1B78(sp34, sp28, arg0->rotation[1], 1.0f))
	{
		arg0->unk50 = sp34[0];
		COASTER_DATA(arg0)->targetRoll = sp34[2];
	}
	else
	{
		arg0->unk50 = 0.0f;
		COASTER_DATA(arg0)->targetRoll = 0.0f;
	}
	if (!arg0->unk64_20)
	{
		arg0->unk64_20 = TRUE;
		arg0->rotation[0] = arg0->unk50;
		arg0->rotation[2] = COASTER_DATA(arg0)->targetRoll;
	}
	else
	{
		dt = time_getDelta();
		arg0->rotation[0] = func_800F1F38(arg0->rotation[0], arg0->unk50, dt * 30.0f);
		arg0->rotation[2] = func_800F1F38(arg0->rotation[2], COASTER_DATA(arg0)->targetRoll, dt * 30.0f);
	}
}
