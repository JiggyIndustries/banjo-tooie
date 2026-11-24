#include "ch/newmumbo.h"

#define MUMBO_DATA(arg0) ((MumboActorData*)(arg0->actorData))

void func_80800000_chnewmumbo(Actor*, s32, s32);
void func_8080009C_chnewmumbo(Actor*);
void func_80800264_chnewmumbo(Actor*, s32);
void func_8080073C_chnewmumbo(Actor*, s32);
void func_808014FC_chnewmumbo(Actor*, s32, s32);

typedef struct {
    u8 pad_0[0x74];
    u32 pad_1 : 28;
    u32 local_0 : 4;
} MumboRenderMode1081;
typedef struct {
    s32 local_0[3];
} MumboTableTop50;
typedef struct {
    u8 pad_0[0x78];
    u32 pad_1 : 18;
    u32 local_0 : 2;
    u32 local_1 : 3;
    u32 pad_2 : 9;
} MumboActionTop50;

void func_8080092C_chnewmumbo(Actor *actor);
void func_808007FC_chnewmumbo(Actor* arg0, s32 arg1);
void func_8080172C_chnewmumbo(Actor* arg0);
void func_80801760_chnewmumbo(Actor* arg0);
s32 func_808004E8_chnewmumbo(Actor* arg0, s32 arg1, s32 arg2);

u8 D_80801990_chnewmumbo[12] = {0x0, 0x13, 0x4, 0x41, 0x0, 0x16, 0x17, 0x70, 0x0, 0x0, 0x0, 0x0};
u8 D_8080199C_chnewmumbo[12] = {0x0, 0x13, 0x4, 0x42, 0x0, 0x16, 0x17, 0x70, 0x0, 0x0, 0x0, 0x0};
u8 D_808019A8_chnewmumbo[12] = {0x0, 0x13, 0x5, 0x4D, 0x0, 0x16, 0x46, 0x50, 0x0, 0x0, 0x0, 0x0};
u8 D_808019B4_chnewmumbo[12] = {0x0, 0x13, 0x4, 0x4, 0x0, 0x16, 0x5D, 0xC0, 0x0, 0x0, 0x0, 0x0};
u8 D_808019C0_chnewmumbo[8] = {0x0, 0x13, 0x4, 0x4, 0x0, 0x18, 0x0, 0x0};
u8 D_808019C8_chnewmumbo[12] = {0x0, 0x13, 0x5, 0x11, 0x0, 0x16, 0x46, 0x50, 0x0, 0x0, 0x0, 0x0};
u8 D_808019D4_chnewmumbo[16] = {0x0, 0x13, 0x6, 0x2B, 0x0,  0xD,  0x0, 0xF3,
                                0x1, 0xC,  0x0, 0x16, 0x46, 0x50, 0x0, 0x0};
u8 D_808019E4_chnewmumbo[16] = {0x0, 0x13, 0x5, 0xAF, 0x0,  0xD,  0x0, 0xF3,
                                0x1, 0xC,  0x0, 0x16, 0x46, 0x50, 0x0, 0x0};
f32 D_808019F4_chnewmumbo = 0.0f;
s32 D_808019F8_chnewmumbo[2] = {0xC1F00000, 0xC3898000};
f32 D_80801A00_chnewmumbo[3] = {0.0f, 67.0f, -4.4e+02f};
f32 D_80801A0C_chnewmumbo[3] = {0.0f, -68.0f, -1e+02f};
u32 D_80801A18_chnewmumbo[40] = {
    0x0,        0x0,       0x40400000, 0x1AF0001, 0x40400000, 0x1AF0001, 0x40DAA7F0, 0x3010001,
    0x40C0F5C3, 0xB50001,  0x40400000, 0x1AF0001, 0x40800000, 0x1B00002, 0x3FC00000, 0x1B10002,
    0x40751EB8, 0x1B20001, 0x40470A3D, 0xFD0002,  0x40DAA7F0, 0x3010001, 0x40DAA7F0, 0x3010001,
    0x40DAA7F0, 0x3010001, 0x3FB33333, 0x1B30002, 0x40400000, 0x1AF0001, 0x40400000, 0x1AF0001,
    0x40400000, 0x1AF0001, 0x407D70A4, 0xCE0002,  0x3FE66666, 0xCF0202,  0x40C0F5C3, 0xB50001};
f32 D_80801AB8_chnewmumbo[4] = {305.0f, 235.0f, 235.0f, 135.0f};
f32 D_80801AC8_chnewmumbo[3] = {0.0f, 0.0f, -4e+02f};
MumboTableTop50 D_80801AD4_chnewmumbo = {0x0, -0x3D780000, -0x3D4C0000};
u8 D_80801AE0_chnewmumbo[16] = {0x3E, 0xF5, 0xA8, 0x58, 0x3F, 0x5,  0x1E, 0xB8,
                                0x3F, 0xF,  0x5C, 0x29, 0xBF, 0x80, 0x0,  0x0};
u8 D_80801AF0_chnewmumbo[12] = {0x3E, 0x8F, 0x9D, 0xB2, 0x3E, 0xEB,
                                0x85, 0x1F, 0xBF, 0x80, 0x0,  0x0};
f32 D_80801AFC_chnewmumbo[3] = {-65.0f, 5e+01f, -544.0f};
f32 D_80801B08_chnewmumbo[3] = {65.0f, 7e+01f, -4.1e+02f};
ActorData D_80801B14_chnewmumbo = {549, 400, 0x665, 1, D_80801A18_chnewmumbo, func_8080092C_chnewmumbo, func_80105834,
    func_808007FC_chnewmumbo, 0, 0, 0.0f, 0, 0, {{8200, 356}}, func_8080172C_chnewmumbo,
    NULL, 0x28, 0, func_80801760_chnewmumbo, func_80107C2C, {{-32768, 2}}, func_808004E8_chnewmumbo,
    0, 0};

void func_80800000_chnewmumbo(Actor* arg0, s32 arg1, s32 arg2)
{
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	switch (temp_v0->unk24)
	{
	case 0:
		_capod_entrypoint_2(arg0->unk0, 0xAU, 0);
	case 1:
		_capod_entrypoint_8(1);
		temp_v0->unk24 = 2;
		_gcdialogcamera_entrypoint_6(arg0->unk0);
		_gcdialogcamera_entrypoint_8();
	case 2:
		_capod_entrypoint_7(arg1, arg2);
		return;
	}
}

void func_8080009C_chnewmumbo(Actor* arg0) {
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk24 != 0) {
		_capod_entrypoint_3(0);
		temp_v0->unk24 = 0;
	}
}

void func_808000DC_chnewmumbo(Actor* arg0, u32 arg1, u32 arg2)
{
	arg0->unk74_30 = 1;
	_subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x10U);
}

GameFlag func_8080011C_chnewmumbo(void) {

	if (flag_getValue(0x9C5) == 0) {
		return 0;
	}
	switch (map_getCurrent())
	{
		case MAP_B7_MT_MUMBO:
			return FLAG_37F_PAID_GLOWBO_MUMBO_MT;
		case MAP_D9_GGM_MUMBO:
			return FLAG_380_PAID_GLOWBO_MUMBO_GGM;
		case MAP_176_WW_MUMBO:
			return FLAG_381_PAID_GLOWBO_MUMBO_WW;
		case MAP_EF_JRL_MUMBO:
			return FLAG_382_PAID_GLOWBO_MUMBO_JRL;
		case MAP_171_TDL_MUMBO:
			return FLAG_383_PAID_GLOWBO_MUMBO_TDL;
		case MAP_172_GI_MUMBO:
			return FLAG_387_PAID_GLOWBO_MUMBO_GI;
		case MAP_134_HP_MUMBO:
			return FLAG_384_PAID_GLOWBO_MUMBO_HFP;
		case MAP_13E_CCL_MUMBO:
		case MAP_13F_CCL_MINGY_JONGO:
			return FLAG_385_PAID_GLOWBO_MUMBO_CCL;
		case MAP_156_IOH_MUMBO:
			return FLAG_386_PAID_GLOWBO_MUMBO_IoH;
		default:
			return 0;
	}
}

void func_80800210_chnewmumbo(s32* arg0) {
	func_8008F8B0();
	func_8008F8D8(1);
	func_8008F938(1);
	func_8008F904(func_8010D5DC, *arg0);
	func_8008F990(D_80801A0C_chnewmumbo, 200.0f);
}

void func_80800264_chnewmumbo(Actor* arg0, s32 arg1) {
	NewMumboStruct* temp_v1;

	temp_v1 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if ((arg0->unk70_10) == 6)
	{
		arg0->unk74_0 = 1;
	}
	if (flag_getValue(FLAG3_9C6_UNK) != 0)
	{
		func_80102424(arg0, arg1);
		switch (arg0->unk70_10)
		{
		case 1:
			temp_v1->unk1 = 1;
			temp_v1->unk2 = 0;
			return;
		case 2:
		case 3:
		case 4:
			func_80800210_chnewmumbo((s32*)arg0);
			return;
		case 5:
			func_8080073C_chnewmumbo(arg0, activePlayer_includedInTransformMask(1));
			func_80800000_chnewmumbo(arg0, 2, 1);
			return;
		case 6:
			arg0->unk74_0 = 1;
			arg0->unk7A_9 = 3;
			arg0->unk7A_12 = 7;
			arg0->unk6C_0 = 0;
			arg0->unk70_22 = 1;
			return;
		case 7:
			arg0->unk74_0 = 1;
			if (func_800DA9E4(FLAG_07D_FTT_MUMBO, 1) == 0)
			{
				func_808000DC_chnewmumbo(arg0, 0x11D6U, 7U);
			}
			else
			{
				func_808000DC_chnewmumbo(arg0, 0x11E4U, 7U);
			}
			_suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1U), 60.0f, 0.0f);
			return;
		case 8:
			if (inventory_getValue(0x48) > 0)
			{
				func_808000DC_chnewmumbo(arg0, 0x11D7U, 0x46U);
				return;
			}
			func_808000DC_chnewmumbo(arg0, 0x11DAU, 7U);
			return;
		case 18:
			temp_v1->unk1 = 0;
			ml_vec3f_copy(arg0->position, &D_808019F4_chnewmumbo);
			return;
		case 19:
			temp_v1->unk2 = 1;
			temp_v1->unk1 = 0;
			return;
		case 14:
			func_8080009C_chnewmumbo(arg0);
			func_800904C8(0x8D);
			func_80090590(0x3C, arg0->position);
			temp_v1->unk0 = 1;
			if (func_800DA9E4(FLAG_429_FTT_MUMBO_USED, 1) == 0)
			{
				func_80800000_chnewmumbo(arg0, 5, 1);
				func_808000DC_chnewmumbo(arg0, 0x11E6U, 0xFU);
				return;
			}
			break;
		case 10:
		case 11:
			temp_v1->unk1 = 1;
			temp_v1->unk2 = 0;
			func_8080009C_chnewmumbo(arg0);
			break;
		}
	}
}

s32 func_808004E8_chnewmumbo(Actor* arg0, s32 arg1, s32 arg2)
{
	u32 temp2;
	u32 temp;
	NewMumboStruct* sp24;

	switch (arg1)
	{
		case 0x32:
			switch (arg0->unk70_10)
			{
			case 2:
				func_80800264_chnewmumbo(arg0, 5);
				break;
			case 3:
				if (flag_getValue(func_8080011C_chnewmumbo()) != 0)
				{
					func_8080073C_chnewmumbo(arg0, 1);
					func_80800000_chnewmumbo(arg0, 2, 1U);
					func_808000DC_chnewmumbo(arg0, 0x11DBU, 0x4EU);
				}
				else
				{
					func_80800000_chnewmumbo(arg0, 2, 1U);
					func_8080073C_chnewmumbo(arg0, 1);
					func_80800264_chnewmumbo(arg0, 7);
				}
				break;
			case 4:                                     /* switch 2 */
				func_80800000_chnewmumbo(arg0, 2, 1U);
				func_808000DC_chnewmumbo(arg0, 0x11DBU, 0x4EU);
				break;
			}
			break;
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			func_808014FC_chnewmumbo(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
			break;
		case 0x52:
			_gcdialogcamera_entrypoint_3(&D_80801AB8_chnewmumbo, arg0->scale);
			if ((s32)arg0->unk70_10 < 0xE)
			{
				_gcdialogcamera_entrypoint_4(&D_80801AC8_chnewmumbo);
			}
			break;
		case 0x57:
			temp2 = (arg2 & 0xFFFF);
			temp = (arg2 & 0xFFFF0000) >> 0x10;

			if (_gcdialogcamera_entrypoint_0(temp2, temp) != 0)
			{
				func_80800000_chnewmumbo(arg0, temp2, temp);
			}
			break;
		case EVENT_1F_ACTOR_ONSCREEN:
			sp24 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
			func_801015D0(arg0);
			if (sp24->unk1 != 0)
			{
				func_800DF744(5, 1);
			}
			else
			{
				func_800DF744(5, 0);
			}
			if (sp24->unk2 != 0)
			{
				func_800DF744(4, 1);
			}
			else
			{
				func_800DF744(4, 0);
			}
			break;
		default:
			return 0;
	}
	return 1;
}

void func_8080073C_chnewmumbo(Actor* arg0, s32 arg1)
{
	if (!(arg0->unk64_19))
	{
		if (arg1 != 0)
		{
			func_800F7B9C(_character_findCharOfTransform(TRANSFORM_1_BK), 0x8DU);
		}
		func_800F8300(character_getActiveIndex(), 2, arg0->position);
		arg0->unk64_19 = 1;
	}
}

void func_808007B0_chnewmumbo(Actor* arg0)
{
	if (arg0->unk64_19)
	{
		func_800F82D4(character_getActiveIndex(), 0);
		arg0->unk64_19 = 0;
	}
}

void func_808007FC_chnewmumbo(Actor* arg0, s32 arg1)
{
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk0 == 0)
	{
		func_80101808(arg0, func_801017D0);
		if ((temp_v0->unk1 != 0) && (arg0->unk7C_12)) {
			func_800DBEFC(arg0->unk0->unk4, 0xB, temp_v0->unk4);
		}
	}
}

void func_80800878_chnewmumbo(Actor* arg0)
{
    func_80800264_chnewmumbo(arg0,0xE);
}

void func_80800898_chnewmumbo(Actor* arg0)
{
	s32 index;
	for (index = 0; index < 3; index++)
	{
		if (D_80801A00_chnewmumbo[index] != arg0->position[index])
		{
			arg0->position[index] += ((D_80801A00_chnewmumbo[index] - arg0->position[index]) * 0.25f);
		}
	}
	if (arg0->rotation[1] != 0.0f)
	{
		arg0->rotation[1] = (f32)(arg0->rotation[1] * 0.25f);
	}
	if (arg0->rotation[0] != 0.0f)
	{
		arg0->rotation[0] = (f32)(arg0->rotation[0] * 0.25f);
	}
}

// Per-frame update; switches on the NPC state (unk70_10).
void func_8080092C_chnewmumbo(Actor *actor)
{
    extern MumboTableTop50 D_80801AD4_chnewmumbo;
    extern u8 D_80801990_chnewmumbo[];
    extern u8 D_8080199C_chnewmumbo[];
    extern u8 D_808019A8_chnewmumbo[];
    extern u8 D_808019B4_chnewmumbo[];
    extern u8 D_808019C0_chnewmumbo[];
    extern u8 D_808019C8_chnewmumbo[];
    extern u8 D_808019D4_chnewmumbo[];
    extern u8 D_808019E4_chnewmumbo[];
    extern u8 D_80801AE0_chnewmumbo[];
    extern u8 D_80801AF0_chnewmumbo[];
    extern f32 D_80801AFC_chnewmumbo[];
    extern f32 D_80801B08_chnewmumbo[];

    // Matching: unused local copy of the table is needed for the match.
    MumboTableTop50 table =D_80801AD4_chnewmumbo;
    f32 player_pos[3];
    u8 *data;

    data = (u8 *) actor_getAdditionalMem(actor, 0);

    if (func_800C0638()) {
        *(f32 *) ((u8 *) actor + 0x24) = 1.5f;
    } else if (0.0f < *(f32 *) ((u8 *) actor + 0x24)) {
        *(f32 *) ((u8 *) actor + 0x24) -= time_getDelta();
    }

    if (!flag_getValue(func_8080011C_chnewmumbo()) && *(f32 *) ((u8 *) actor + 0x24) <= 0.0f) {
        inventory_showValue(0x48);
    }

    if (func_8010D278() == 0xD) {
        s32 player;
        f32 pos[3];
        func_8010D254(pos);

        player = _character_findCharOfTransform(1);

        if (func_800F6D24(player)) {
            func_800F8804(player, pos);
        }
    }

    if (*(u8 *) (data + 0) == 0) {
        func_8008FB10(actor->position, actor->scale * 150.0f, actor->scale * -75.0f,
                      actor->scale * 100.0f);
    }

    func_8010D254(player_pos);

    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);

    switch (actor->unk70_10) {
        case 19:
            switch (activePlayer_getTransformationBit()) {
                case 1:
                    if (!actor->unk74_30 &&
                        _subaddiedialog_entrypoint_6(actor->position, (s32) actor->rotation[1],
                                                     750, 90, 6)) {
                        func_80800264_chnewmumbo(actor, 4);
                    }
                    break;
                case 0x200:
                case 0x400:
                    if (!actor->unk74_30 &&
                        _subaddiedialog_entrypoint_6(actor->position, (s32) actor->rotation[1],
                                                     750, 90, 6)) {
                        func_80800000_chnewmumbo(actor, 2, 1);
                        func_808000DC_chnewmumbo(actor, 0x11EB, 0xF);
                    }
            }
            break;
        case 1:
            ((MumboRenderMode1081 *) actor)->local_0 = 2;

            if (func_80101E14(actor, 0.3f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80801990_chnewmumbo);
            } else if (func_80101E14(actor, 0.7f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_8080199C_chnewmumbo);
            }

            switch (activePlayer_getTransformationBit()) {
                case 1:
                case 0x200:
                case 0x400:
                    break;
                default:
                    return;
            }

            if (_subaddiedialog_entrypoint_3(actor->position, (s32) actor->rotation[1], 0x1F4,
                                             0x5A, 6)) {
                func_80800264_chnewmumbo(actor, 2);
            }
            break;

        case 2:
            if (func_80101E14(actor, 0.3f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80801990_chnewmumbo);
            } else if (func_80101E14(actor, 0.7f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_8080199C_chnewmumbo);
            }
            break;

        case 5:
            if (func_80101E14(actor, 0.999f)) {
                func_80800264_chnewmumbo(actor, 6);
            }
            break;

        case 6:
            if (func_80101E14(actor, 0.2f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808019A8_chnewmumbo);
            }

            if (actor->unk6C_0 < 100) {
                actor->unk6C_0++;
                if (actor->unk6C_0 < 20) {
                    ((MumboActionTop50 *) actor)->local_1 = 3;
                } else if (actor->unk6C_0 < 40) {
                    ((MumboActionTop50 *) actor)->local_1 = 2;
                } else if (actor->unk6C_0 < 60) {
                    ((MumboActionTop50 *) actor)->local_1 = 1;
                } else {
                    ((MumboActionTop50 *) actor)->local_1 = 0;
                    ((MumboActionTop50 *) actor)->local_0 = 1;
                }
            } else if (rand_percentChance(0.3f) && (s32) ((MumboActionTop50 *) actor)->local_1 < 3) {
                ((MumboActionTop50 *) actor)->local_0 = 1;
            } else if (rand_percentChance(0.05f) && (s32) ((MumboActionTop50 *) actor)->local_1 > 0) {
                ((MumboActionTop50 *) actor)->local_0 = 2;
            }

            if (func_80101E14(actor, 0.999f)) {
                switch (activePlayer_getTransformationBit()) {
                    case 1:
                        func_80800264_chnewmumbo(actor, 7);
                        return;
                    case 0x200:
                    case 0x400:
                        func_808007B0_chnewmumbo(actor);
                        func_808000DC_chnewmumbo(actor, 0x11EB, 0xF);
                        func_80800264_chnewmumbo(actor, 0xB);
                        return;
                    default:
                        func_80800264_chnewmumbo(actor, 0xB);
                }
            }
            break;

        case 7:
            if (func_80101E14(actor, 0.999f)) {
                func_80800264_chnewmumbo(actor, 8);
            }
            break;

        case 8:
            if (!flag_getValue(func_8080011C_chnewmumbo())) {
                switch (*(u8 *) (data + 3)) {
                    case 0:
                        break;
                    case 1:
                        func_808007B0_chnewmumbo(actor);
                        func_80090658(1);
                        *(u8 *) (data + 3) = 2;
                        break;

                    case 2:
                        if (actor->unk7C_12 &&
                            func_800902E4(actor->position, 750.0f, 0x29F, &actor) &&
                            func_8008FE14() == 0x29F && func_80090818()) {
                            actor->unk3C = func_8008FDEC();
                            func_80090768(data + 4);
                            data[3] = 3;
                        }
                        break;

                    case 3: {
                        Actor *target = func_80106790(actor->unk3C);
                        ml_vec3f_copy(target->actorData, (f32 *) (data + 4));
                        target->unk74_30 = 1;
                        target->unk64_19 = 1;
                        *(u8 *) (data + 3) = 4;

                        func_8080073C_chnewmumbo(actor, 1);
                        func_80090658(0);
                        return;
                    }
                    case 4:
                        func_80800264_chnewmumbo(actor, 0xD);
                        *(u8 *) (data + 3) = 0;
                }
            }
            break;

        case 13:
            if (func_80101E14(actor, 0.7f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808019C0_chnewmumbo);
                // jujubag effect
                _chjujubagfx_entrypoint_2();
            }

            if (func_80101E14(actor, 0.999f)) {
                func_800FC6B0(0x10);
                func_80800264_chnewmumbo(actor, 0x11);
                func_80800000_chnewmumbo(actor, 2, 1);
                // Set the world's "Mumbo paid" flag and take one Glowbo (item 0x48).
                flag_setValueTrue(func_8080011C_chnewmumbo());
                inventory_addValue(0x48, -1);
            }
            break;

        case 17:
            if (func_80101E14(actor, 0.05f)) {
                flag_setValueTrue(0x9F3);
                return;
            }

            if (func_80101DDC(actor)) {
                func_80800264_chnewmumbo(actor, 0x12);
                return;
            }

            if (func_80101E14(actor, 0.87f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808019B4_chnewmumbo);
                return;
            }

            if (func_80101E14(actor, 0.76f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808019C8_chnewmumbo);
                return;
            }

            if (func_80101E4C(actor, D_80801AE0_chnewmumbo)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808019D4_chnewmumbo);
            }
            break;

        case 18:
            if (func_80101E14(actor, 0.79f)) {
                *(u8 *) (data + 2) = 1;
            } else if (func_80101E14(actor, 0.999f)) {
                func_80800878_chnewmumbo(actor);
            } else if (func_80101E4C(actor, D_80801AF0_chnewmumbo)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808019E4_chnewmumbo);
            }
            break;

        case 14:
            if (!func_8010C9FC(actor->position, 0x1C2, 0x1F4, 0x96)) {
                func_80800264_chnewmumbo(actor, 0xF);
            }
            break;

        case 15: {
            s32 player;
            f32 pos[3];
            if (!func_800EFED0(D_80801AFC_chnewmumbo, D_80801B08_chnewmumbo, player_pos)) {
                return;
            }

            if (!func_80090248()) {
                return;
            }

            func_8010D254(pos);

            player = _character_findCharOfTransform(1);
            func_800F7B9C(player, 0x3D);

            *(u8 *) (data + 0) = 0;

            func_80800264_chnewmumbo(actor, 0x10);

            ml_vec3f_copy(actor->position, pos);

            func_808007B0_chnewmumbo(actor);
            return;
        }
        case 16:
            actor->rotation[1] = ml_absNormalizeAngle_f(func_80090010());

            actor->rotation[0] = func_8008FEF0();

            func_80800264_chnewmumbo(actor, 9);
            return;

        case 9:
            func_80800898_chnewmumbo(actor);

            if (func_80101E14(actor, 0.21f)) {
                *(u8 *) (data + 2) = 0;
            }

            if (func_80101E14(actor, 0.83f)) {
                *(u8 *) (data + 1) = 1;
            }

            if (func_80101DDC(actor)) {
                func_80800264_chnewmumbo(actor, 0xA);

                _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 0.0f, 0.0f);
            }
            break;

        case 10: {
            f32 pos[3];
            func_8010D254(pos);
            func_80800898_chnewmumbo(actor);
            func_80800264_chnewmumbo(actor, 0xB);
            return;
        }
        case 11:
            switch (activePlayer_getTransformationBit()) {
                case 1:
                    if (!actor->unk74_30 &&
                        _subaddiedialog_entrypoint_6(actor->position, (s32) actor->rotation[1],
                                                     750, 90, 6)) {
                        func_80800264_chnewmumbo(actor, 3);
                    }
                    break;
                case 0x200:
                case 0x400:
                    if (!actor->unk74_30 &&
                        _subaddiedialog_entrypoint_6(actor->position, (s32) actor->rotation[1],
                                                     750, 90, 6)) {
                        func_80800000_chnewmumbo(actor, 2, 1);
                        func_808000DC_chnewmumbo(actor, 0x11EB, 0xF);
                    }
            }
    }
}

void func_808014FC_chnewmumbo(Actor* arg0, s32 arg1, s32 arg2)
{
	u32 temp_t1;
	u32 temp_t2;
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	arg0->unk74_30 = 0;
	switch (arg1)
	{
	case 0x11D7:
		if (arg2 > 0)
		{
			func_808000DC_chnewmumbo(arg0, 0x11D8U, 7U);
			return;
		}
		func_808000DC_chnewmumbo(arg0, 0x11D9U, 7U);
		return;
	case 0x11D9:                                    /* switch 1 */
		ml_vec3f_copy((f32*)arg0->actorData, arg0->position);
		func_808007B0_chnewmumbo(arg0);
		func_80800264_chnewmumbo(arg0, 0xA);
		return;
	case 0x11DA:                                    /* switch 1 */
		ml_vec3f_copy((f32*)arg0->actorData, arg0->position);
		func_808007B0_chnewmumbo(arg0);
		func_80800264_chnewmumbo(arg0, 0xA);
		return;
	case 0x11D8:                                    /* switch 1 */
		temp_v0->unk3 = 1;
		return;
	case 0x11EB:                                    /* switch 1 */
		func_8080009C_chnewmumbo(arg0);
		return;
	case 0x11DB:
		switch (arg0->unk70_10)
		{
		case 4:
			if (arg2 > 0)
			{
				func_80800878_chnewmumbo(arg0);
				return;
			}
			func_808000DC_chnewmumbo(arg0, 0x11EAU, 0xFU);
			return;
		case 3:

			if (arg2 > 0)
			{
				func_80800000_chnewmumbo(arg0, 2, 1);
				func_80800264_chnewmumbo(arg0, 0x11);
				return;
			}
			break;
		default:
			return;
		}
		func_808000DC_chnewmumbo(arg0, 0x11EAU, 0xFU);
		return;
	case 0x11EA:
		switch (arg0->unk70_10)
		{
		case 3:
			func_80800264_chnewmumbo(arg0, 0xB);
			func_808007B0_chnewmumbo(arg0);
			return;
		case 4:
			func_8080009C_chnewmumbo(arg0);
			func_808007B0_chnewmumbo(arg0);
			func_80800264_chnewmumbo(arg0, 0x13);
			return;
		}
		break;
	case 0x11E6:
		func_8080009C_chnewmumbo(arg0);
		break;
	}
}

void chnewmumbo_entrypoint_0(Actor* arg0, f32 arg1[3])
{
	ml_vec3f_copy(arg1, ((NewMumboStruct*)actor_getAdditionalMem(arg0, 0U))->unk4);
}

void func_8080172C_chnewmumbo(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}

void func_80801760_chnewmumbo(Actor* arg0)
{
	NewMumboStruct* sp2C;

	sp2C = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	ml_vec3f_copy(arg0->position, &D_80801A00_chnewmumbo);
	arg0->scale = 0.5f;
	_suexpression_entrypoint_7(arg0, 1U, 0x10U);
	if (func_8010D278() == 0xD)
	{
		sp2C->unk0 = 1;
		func_80800264_chnewmumbo(arg0, 0xF);
	}
	else
	{
		sp2C->unk0 = 0;
		if ((flag_getValue(func_8080011C_chnewmumbo()) != 0) || (_glcutDll_entrypoint_20() != 0))
		{
			ml_vec3f_copy(arg0->position, &D_808019F4_chnewmumbo);
			func_80800264_chnewmumbo(arg0, 0x13);
		}
		else if (flag_getValue(FLAG_07D_FTT_MUMBO) != 0)
		{
			func_80800264_chnewmumbo(arg0, 0xA);
		}
		else
		{
			func_80800264_chnewmumbo(arg0, 1);
		}
	}
	arg0->rotation[0] = 0.0f;
}

ActorData* chnewmumbo_entrypoint_1(void) {
	return &D_80801B14_chnewmumbo;
}
