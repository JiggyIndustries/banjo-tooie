#include "ch/dino/coaster.h"
#include "ch/newfreezy.h"
#include "core2/actorrespawn.h"

typedef struct {
	/* 0x00 */ u8 pad0[0xC];
	/* 0x0C */ f32 unkC;
	/* 0x10 */ f32 targetRoll;
	/* 0x14 */ f32 targetYaw;
} DinoCoasterData;

#define COASTER_DATA(a) ((DinoCoasterData*)(a)->actorData)

void func_808002CC_chdinocoaster(Actor* arg0);

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_80800064_chdinocoaster(Actor* arg0);
void func_8080000C_chdinocoaster(Actor* arg0);
s32 func_808001C8_chdinocoaster(Actor* arg0, s32 arg1, s32 arg2);

ActorAnimation D_808003C0_chdinocoaster[21] = {
    {0.0f, 0, 0},
    {8.33f, ASSET_401_ANIM_DINO_COASTER_IDLE, 1},
    {8.33f, ASSET_401_ANIM_DINO_COASTER_IDLE, 1},
    {1.0f, ASSET_407_ANIM_DINO_COASTER_WALK, 1},
    {1.4f, ASSET_403_ANIM_DINO_COASTER_RUN, 1},
    {1.0f, ASSET_407_ANIM_DINO_COASTER_WALK, 1},
    {1.0f, ASSET_407_ANIM_DINO_COASTER_WALK, 1},
    {0.71f, ASSET_402_ANIM_DINO_COASTER_ALERT, 2},
    {1.4f, ASSET_403_ANIM_DINO_COASTER_RUN, 1},
    {1.13f, ASSET_404_ANIM_DINO_COASTER_ATTACK, 2},
    {1.4f, ASSET_403_ANIM_DINO_COASTER_RUN, 1},
    {0.53f, ASSET_405_ANIM_DINO_COASTER_OW, 2},
    {1.21f, ASSET_406_ANIM_DINO_COASTER_DIE, 2},
    {1.21f, ASSET_406_ANIM_DINO_COASTER_DIE, 132},
    {8.33f, ASSET_401_ANIM_DINO_COASTER_IDLE, 1},
    {1.4f, ASSET_403_ANIM_DINO_COASTER_RUN, 32},
    {0.0f, 0, 0},
    {8.33f, ASSET_401_ANIM_DINO_COASTER_IDLE, 1},
    {1.4f, ASSET_403_ANIM_DINO_COASTER_RUN, 1},
    {8.33f, ASSET_401_ANIM_DINO_COASTER_IDLE, 1},
    {1.0f, ASSET_407_ANIM_DINO_COASTER_WALK, 1},
};
FreezyConfig D_80800468_chdinocoaster[10] = {
    {42, 1.1f, 0, 1},
    {30, 0.75f, 2, 28},
    {16, 0.75f, 2, 14},
    {20, 0.75f, 2, 24},
    {6, 0.75f, 2, 10},
    {1, 1.8f, 0, 18},
    {44, 1.1f, 2, 43},
    {68, 1.2f, 2, 1},
    {72, 1.5f, 2, 1},
    {78, 1.2f, 2, 1},
};
ActorData D_808004E0_chdinocoaster = {MARKER_2FE_DINO_COASTER, PROP_39B_DINO_COASTER, ASSET_706_MODEL_TDL_ENEMY_UNKNOWN, 1, D_808003C0_chdinocoaster, func_80800064_chdinocoaster, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 1.5f, 0, 0, {{17285, 801}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chdinocoaster, actor_new,
    {{-31694, 20509}}, func_808001C8_chdinocoaster, D_80124550};
subaddiedialog_UnkStruct0 D_80800528_chdinocoaster = {FLAG_0E7_DIALOG_TDL_T_REX_ROAR, 500, ASSET_17B8_DIALOG_T_REX_ROAR_LEARN, ASSET_17B9_DIALOG_T_REX_ROAR_REFRESHER, 0x20000, 0, 0, ZOOMBOX_SPRITE_58_DINO_COASTER, 0, 14, 0, 0, 19};
f32 D_80800544_chdinocoaster[7] = {1.2e+02f, 8e+01f, 1.6e+02f, 2e+01f, 0.0f, 0.0f, 0.0f};

ActorData* chdinocoaster_entrypoint_0(void)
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
			_sucoaster_update(arg0);
			break;
		default:
			if (!_subaddiedialog_entrypoint_7(arg0, arg0->position, &D_80800528_chdinocoaster))
			{
				_sucoaster_update(arg0);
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
			actor_enableCollision(arg0);
			if (split[0] == ASSET_17B8_DIALOG_T_REX_ROAR_LEARN)
			{
				func_8009032C(0x20);
			}
			break;
		case EVENT_38_GET_FREEZY_CONFIG:
			event_setPointer(D_80800468_chdinocoaster);
			return 0xA;
		case EVENT_52_DIALOG_CAMERA_FRAMING:
			ml_vec3f_assign_value(sp2C, 0.0f, func_8010CD28(arg0), 0.0f);
			_gcdialogcamera_entrypoint_3(D_80800544_chdinocoaster, arg0->scale);
			_gcdialogcamera_entrypoint_5(sp2C);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			arg0->unk64_20 = 0;
		default:
			return _sucoaster_eventHandler(arg0, arg1, arg2);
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
