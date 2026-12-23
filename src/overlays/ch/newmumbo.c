#include "ch/newmumbo.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} NewmumboData;

#define NEWMUMBO_DATA(a) ((NewmumboData *) (a)->actorData)

#define MUMBO_DATA(arg0) ((MumboActorData*)(arg0->actorData))

void func_80800000_chnewmumbo(Actor*, s32, s32);
void func_8080009C_chnewmumbo(Actor*);
void func_80800264_chnewmumbo(Actor*, s32);
void func_8080073C_chnewmumbo(Actor*, s32);
void func_808014FC_chnewmumbo(Actor*, s32, s32);

void func_8080092C_chnewmumbo(Actor *actor);
void func_808007FC_chnewmumbo(Actor* arg0, GraphicsBuffers *arg1);
void func_8080172C_chnewmumbo(Actor* arg0);
void func_80801760_chnewmumbo(Actor* arg0);
s32 func_808004E8_chnewmumbo(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80801990_chnewmumbo[6] = {19, SFX_441_BANJO_RAAOWW, 22, 6000, 0, 0};
s16 D_8080199C_chnewmumbo[6] = {19, SFX_442_BANJO_PHEWWW, 22, 6000, 0, 0};
s16 D_808019A8_chnewmumbo[6] = {19, SFX_54D_MUMBO_WAKE, 22, 18000, 0, 0};
s16 D_808019B4_chnewmumbo[6] = {19, SFX_404_BANJO_LANDING_04, 22, 24000, 0, 0};
s16 D_808019C0_chnewmumbo[4] = {19, SFX_404_BANJO_LANDING_04, 24, 0};
s16 D_808019C8_chnewmumbo[6] = {19, SFX_511_MUMBO_JUMP, 22, 18000, 0, 0};
s16 D_808019D4_chnewmumbo[8] = {19, SFX_62B_UNKNOWN, 13, 243, 268, 22, 18000, 0};
s16 D_808019E4_chnewmumbo[8] = {19, SFX_5AF_UNKNOWN, 13, 243, 268, 22, 18000, 0};
f32 D_808019F4_chnewmumbo[3] = {0.0f, -30.0f, -275.0f};
f32 D_80801A00_chnewmumbo[3] = {0.0f, 67.0f, -4.4e+02f};
f32 D_80801A0C_chnewmumbo[3] = {0.0f, -68.0f, -1e+02f};
ActorAnimation D_80801A18_chnewmumbo[20] = {
    {0.0f, 0, 0},
    {3.0f, ASSET_1AF_ANIM_MUMBO_SLEEP, 1},
    {3.0f, ASSET_1AF_ANIM_MUMBO_SLEEP, 1},
    {6.833f, ASSET_301_ANIM_MUMBO_IDLE_2, 1},
    {6.03f, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 1},
    {3.0f, ASSET_1AF_ANIM_MUMBO_SLEEP, 1},
    {4.0f, ASSET_1B0_ANIM_MUMBO_WAKE, 2},
    {1.5f, ASSET_1B1_ANIM_MUMBO_TALK_ENTER, 2},
    {3.83f, ASSET_1B2_ANIM_MUMBO_TALK, 1},
    {3.11f, ASSET_FD_ANIM_MUMBO_RETURN, 2},
    {6.833f, ASSET_301_ANIM_MUMBO_IDLE_2, 1},
    {6.833f, ASSET_301_ANIM_MUMBO_IDLE_2, 1},
    {6.833f, ASSET_301_ANIM_MUMBO_IDLE_2, 1},
    {1.4f, ASSET_1B3_ANIM_MUMBO_TAKE_GLOWBO, 2},
    {3.0f, ASSET_1AF_ANIM_MUMBO_SLEEP, 1},
    {3.0f, ASSET_1AF_ANIM_MUMBO_SLEEP, 1},
    {3.0f, ASSET_1AF_ANIM_MUMBO_SLEEP, 1},
    {3.96f, ASSET_CE_ANIM_MUMBO_JUMP, 2},
    {1.8f, ASSET_CF_ANIM_MUMBO_UNKNOWN, 514},
    {6.03f, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 1},
};
f32 D_80801AB8_chnewmumbo[4] = {305.0f, 235.0f, 235.0f, 135.0f};
f32 D_80801AC8_chnewmumbo[3] = {0.0f, 0.0f, -4e+02f};
extern f32 D_80801AE0_chnewmumbo[4];
extern f32 D_80801AF0_chnewmumbo[3];
extern f32 D_80801AFC_chnewmumbo[3];
extern f32 D_80801B08_chnewmumbo[3];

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
	_subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, ZOOMBOX_SPRITE_10_MUMBO);
}

GameFlag func_8080011C_chnewmumbo(void) {

	if (flag_getValue(FLAG3_9C5_ANTI_TAMPER_MUMBO_1) == 0) {
		return 0;
	}
	switch (map_getCurrent())
	{
		case MAP_B7_MT_MUMBO:
			return FLAG_37F_PAID_MUMBO_MT_COST;
		case MAP_D9_GGM_MUMBO:
			return FLAG_380_PAID_MUMBO_GGM_COST;
		case MAP_176_WW_MUMBO:
			return FLAG_381_PAID_MUMBO_WW_COST;
		case MAP_EF_JRL_MUMBO:
			return FLAG_382_PAID_MUMBO_JRL_COST;
		case MAP_171_TDL_MUMBO:
			return FLAG_383_PAID_MUMBO_TDL_COST;
		case MAP_172_GI_MUMBO:
			return FLAG_387_PAID_MUMBO_GI_COST;
		case MAP_134_HFP_MUMBO:
			return FLAG_384_PAID_MUMBO_HFP_COST;
		case MAP_13E_CCL_MUMBO:
		case MAP_13F_CCL_MINGY_JONGO:
			return FLAG_385_PAID_MUMBO_CCL_COST;
		case MAP_156_IOH_MUMBO:
			return FLAG_386_PAID_MUMBO_IOH_COST;
		default:
			return 0;
	}
}

void func_80800210_chnewmumbo(Actor* arg0) {
	func_8008F8B0();
	func_8008F8D8(1);
	func_8008F938(1);
	func_8008F904(actor_sendGotoDone, arg0->unk0);
	func_8008F990(D_80801A0C_chnewmumbo, 200.0f);
}

void func_80800264_chnewmumbo(Actor* arg0, s32 arg1) {
	NewMumboStruct* temp_v1;

	temp_v1 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if ((arg0->unk70_10) == 6)
	{
		arg0->unk74_0 = 1;
	}
	if (flag_getValue(FLAG3_9C6_ANTI_TAMPER_MUMBO_2) != 0)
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
			func_80800210_chnewmumbo(arg0);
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
			if (flag_getAndSetValue(FLAG_07D_DIALOG_MUMBO, 1) == 0)
			{
				func_808000DC_chnewmumbo(arg0, ASSET_11D6_DIALOG_MUMBO_MEET, 7U);
			}
			else
			{
				func_808000DC_chnewmumbo(arg0, ASSET_11E4_DIALOG_MUMBO_RETURN, 7U);
			}
			_suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1U), 60.0f, 0.0f);
			return;
		case 8:
			if (inventory_getValue(ITEM_48_GLOWBO) > 0)
			{
				func_808000DC_chnewmumbo(arg0, ASSET_11D7_DIALOG_MUMBO_HAS_GLOWBO, 0x46U);
				return;
			}
			func_808000DC_chnewmumbo(arg0, ASSET_11DA_DIALOG_MUMBO_NO_GLOWBO, 7U);
			return;
		case 18:
			temp_v1->unk1 = 0;
			ml_vec3f_copy(arg0->position, D_808019F4_chnewmumbo);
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
			if (flag_getAndSetValue(FLAG_429_DIALOG_MUMBO_USED, 1) == 0)
			{
				func_80800000_chnewmumbo(arg0, 5, 1);
				func_808000DC_chnewmumbo(arg0, ASSET_11E6_DIALOG_MUMBO_USED, 0xFU);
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
		case EVENT_32_PLAYER_GOTO_DONE:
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
					func_808000DC_chnewmumbo(arg0, ASSET_11DB_DIALOG_MUMBO_HELP_AGAIN, 0x4EU);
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
				func_808000DC_chnewmumbo(arg0, ASSET_11DB_DIALOG_MUMBO_HELP_AGAIN, 0x4EU);
				break;
			}
			break;
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			func_808014FC_chnewmumbo(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
			break;
		case EVENT_52_DIALOG_CAMERA_FRAMING:
			_gcdialogcamera_entrypoint_3(D_80801AB8_chnewmumbo, arg0->scale);
			if ((s32)arg0->unk70_10 < 0xE)
			{
				_gcdialogcamera_entrypoint_4(D_80801AC8_chnewmumbo);
			}
			break;
		case EVENT_57_DIALOG_CAMERA_REQUEST:
			temp2 = (arg2 & 0xFFFF);
			temp = (arg2 & 0xFFFF0000) >> 0x10;

			if (_gcdialogcamera_entrypoint_0(temp2, temp) != 0)
			{
				func_80800000_chnewmumbo(arg0, temp2, temp);
			}
			break;
		case EVENT_1F_ACTOR_PRE_DRAW:
			sp24 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
			actor_predrawMethod(arg0);
			if (sp24->unk1 != 0)
			{
				modelRender_setAppendageVisibility(5, 1);
			}
			else
			{
				modelRender_setAppendageVisibility(5, 0);
			}
			if (sp24->unk2 != 0)
			{
				modelRender_setAppendageVisibility(4, 1);
			}
			else
			{
				modelRender_setAppendageVisibility(4, 0);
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

void func_808007FC_chnewmumbo(Actor* arg0, GraphicsBuffers *arg1)
{
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk0 == 0)
	{
		actor_drawWithPreDraw(arg0, actor_sendPreDrawEvent);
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
		arg0->rotation[1] = arg0->rotation[1] * 0.25f;
	}
	if (arg0->rotation[0] != 0.0f)
	{
		arg0->rotation[0] = arg0->rotation[0] * 0.25f;
	}
}

// Per-frame update; switches on the NPC state (unk70_10).
void func_8080092C_chnewmumbo(Actor *actor)
{
    extern s16 D_80801990_chnewmumbo[6];
    extern s16 D_8080199C_chnewmumbo[6];
    extern s16 D_808019A8_chnewmumbo[6];
    extern s16 D_808019B4_chnewmumbo[6];
    extern s16 D_808019C0_chnewmumbo[4];
    extern s16 D_808019C8_chnewmumbo[6];
    extern s16 D_808019D4_chnewmumbo[8];
    extern s16 D_808019E4_chnewmumbo[8];
    extern f32 D_80801AE0_chnewmumbo[4];
    extern f32 D_80801AF0_chnewmumbo[3];
    extern f32 D_80801AFC_chnewmumbo[];
    extern f32 D_80801B08_chnewmumbo[];

    // Matching: unused local copy of the table is needed for the match.
    f32 table[3] = {0.0f, -68.0f, -90.0f};
    f32 player_pos[3];
    NewMumboStruct *data;

    data = actor_getAdditionalMem(actor, 0);

    if (gcdialog_hasCurrentTextId()) {
        NEWMUMBO_DATA(actor)->unkC = 1.5f;
    } else if (0.0f < NEWMUMBO_DATA(actor)->unkC) {
        NEWMUMBO_DATA(actor)->unkC -= time_getDelta();
    }

    if (!flag_getValue(func_8080011C_chnewmumbo()) && NEWMUMBO_DATA(actor)->unkC <= 0.0f) {
        inventory_showValue(ITEM_48_GLOWBO);
    }

    if (func_8010D278() == 0xD) {
        s32 player;
        f32 pos[3];
        func_8010D254(pos);

        player = _character_findCharOfTransform(TRANSFORM_1_BK);

        if (func_800F6D24(player)) {
            func_800F8804(player, pos);
        }
    }

    if (data->unk0 == 0) {
        func_8008FB10(actor->position, actor->scale * 150.0f, actor->scale * -75.0f,
                      actor->scale * 100.0f);
    }

    func_8010D254(player_pos);

    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);

    switch (actor->unk70_10) {
        // After the first meeting, a talk reaches 750 in any direction. From the skull's lower floor too?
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
                        func_808000DC_chnewmumbo(actor, ASSET_11EB_DIALOG_MUMBO_REFUSE_SPLIT_UP, 0xF);
                    }
            }
            break;
        case 1:
            actor->unk74_0 = 2;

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
                    actor->unk7A_9 = 3;
                } else if (actor->unk6C_0 < 40) {
                    actor->unk7A_9 = 2;
                } else if (actor->unk6C_0 < 60) {
                    actor->unk7A_9 = 1;
                } else {
                    actor->unk7A_9 = 0;
                    actor->unk7A_12 = 1;
                }
            } else if (rand_percentChance(0.3f) && (s32) actor->unk7A_9 < 3) {
                actor->unk7A_12 = 1;
            } else if (rand_percentChance(0.05f) && (s32) actor->unk7A_9 > 0) {
                actor->unk7A_12 = 2;
            }

            if (func_80101E14(actor, 0.999f)) {
                switch (activePlayer_getTransformationBit()) {
                    case 1:
                        func_80800264_chnewmumbo(actor, 7);
                        return;
                    case 0x200:
                    case 0x400:
                        func_808007B0_chnewmumbo(actor);
                        func_808000DC_chnewmumbo(actor, ASSET_11EB_DIALOG_MUMBO_REFUSE_SPLIT_UP, 0xF);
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
                switch (data->unk3) {
                    case 0:
                        break;
                    case 1:
                        func_808007B0_chnewmumbo(actor);
                        func_80090658(1);
                        data->unk3 = 2;
                        break;

                    case 2:
                        if (actor->unk7C_12 &&
                            func_800902E4(actor->position, 750.0f, PROP_29F_GLOWBO_HELD, &actor) &&
                            activePlayer_getHeldProp() == PROP_29F_GLOWBO_HELD && func_80090818()) {
                            actor->unk3C = activePlayer_getHeldMarker();
                            func_80090768(data->unk4);
                            data->unk3 = 3;
                        }
                        break;

                    case 3: {
                        Actor *target = actorList_getFromMarker(actor->unk3C);
                        ml_vec3f_copy(NEWMUMBO_DATA(target)->unk0, data->unk4);
                        target->unk74_30 = 1;
                        target->unk64_19 = 1;
                        data->unk3 = 4;

                        func_8080073C_chnewmumbo(actor, 1);
                        func_80090658(0);
                        return;
                    }
                    case 4:
                        func_80800264_chnewmumbo(actor, 0xD);
                        data->unk3 = 0;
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
                comusic_playTrack(0x10);
                func_80800264_chnewmumbo(actor, 0x11);
                func_80800000_chnewmumbo(actor, 2, 1);
                // Set the world's "Mumbo paid" flag and take one Glowbo (item 0x48).
                flag_setValueTrue(func_8080011C_chnewmumbo());
                inventory_addValue(ITEM_48_GLOWBO, -1);
            }
            break;

        case 17:
            if (func_80101E14(actor, 0.05f)) {
                flag_setValueTrue(FLAG3_9F3_MUMBO_CAST_ENDING);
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
                data->unk2 = 1;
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
            if (!ml_vec3f_inside_box_vec3f(D_80801AFC_chnewmumbo, D_80801B08_chnewmumbo, player_pos)) {
                return;
            }

            if (!activePlayer_isStable()) {
                return;
            }

            func_8010D254(pos);

            player = _character_findCharOfTransform(TRANSFORM_1_BK);
            func_800F7B9C(player, 0x3D);

            data->unk0 = 0;

            func_80800264_chnewmumbo(actor, 0x10);

            ml_vec3f_copy(actor->position, pos);

            func_808007B0_chnewmumbo(actor);
            return;
        }
        case 16:
            actor->rotation[1] = ml_absNormalizeAngle_f(activePlayer_getYaw());

            actor->rotation[0] = func_8008FEF0();

            func_80800264_chnewmumbo(actor, 9);
            return;

        case 9:
            func_80800898_chnewmumbo(actor);

            if (func_80101E14(actor, 0.21f)) {
                data->unk2 = 0;
            }

            if (func_80101E14(actor, 0.83f)) {
                data->unk1 = 1;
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
                        func_808000DC_chnewmumbo(actor, ASSET_11EB_DIALOG_MUMBO_REFUSE_SPLIT_UP, 0xF);
                    }
            }
    }
}

f32 D_80801AE0_chnewmumbo[4] = {0.4798f, 0.52f, 0.56f, -1.0f};
f32 D_80801AF0_chnewmumbo[3] = {0.2805f, 0.46f, -1.0f};
f32 D_80801AFC_chnewmumbo[3] = {-65.0f, 5e+01f, -544.0f};
f32 D_80801B08_chnewmumbo[3] = {65.0f, 7e+01f, -4.1e+02f};
ActorData D_80801B14_chnewmumbo = {MARKER_225_NEW_MUMBO, PROP_190_NEW_MUMBO, ASSET_665_MODEL_MUMBO, 1, D_80801A18_chnewmumbo, func_8080092C_chnewmumbo, func_80105834,
    func_808007FC_chnewmumbo, 0, 0, 0.0f, 0, 0, {{8200, 356}}, func_8080172C_chnewmumbo,
    NULL, 0x28, 0, func_80801760_chnewmumbo, actor_new, {{-32768, 2}}, func_808004E8_chnewmumbo,
    NULL};

void func_808014FC_chnewmumbo(Actor* arg0, s32 arg1, s32 arg2)
{
	NewMumboStruct* temp_v0;

	temp_v0 = (NewMumboStruct*)actor_getAdditionalMem(arg0, 0U);
	arg0->unk74_30 = 0;
	switch (arg1)
	{
	case ASSET_11D7_DIALOG_MUMBO_HAS_GLOWBO:
		if (arg2 > 0)
		{
			func_808000DC_chnewmumbo(arg0, ASSET_11D8_DIALOG_MUMBO_GLOWBO_ACCEPTED, 7U);
			return;
		}
		func_808000DC_chnewmumbo(arg0, ASSET_11D9_DIALOG_MUMBO_GLOWBO_DECLINED, 7U);
		return;
	case ASSET_11D9_DIALOG_MUMBO_GLOWBO_DECLINED:                                    /* switch 1 */
		ml_vec3f_copy(NEWMUMBO_DATA(arg0)->unk0, arg0->position);
		func_808007B0_chnewmumbo(arg0);
		func_80800264_chnewmumbo(arg0, 0xA);
		return;
	case ASSET_11DA_DIALOG_MUMBO_NO_GLOWBO:                                    /* switch 1 */
		ml_vec3f_copy(NEWMUMBO_DATA(arg0)->unk0, arg0->position);
		func_808007B0_chnewmumbo(arg0);
		func_80800264_chnewmumbo(arg0, 0xA);
		return;
	case ASSET_11D8_DIALOG_MUMBO_GLOWBO_ACCEPTED:                                    /* switch 1 */
		temp_v0->unk3 = 1;
		return;
	case ASSET_11EB_DIALOG_MUMBO_REFUSE_SPLIT_UP:                                    /* switch 1 */
		func_8080009C_chnewmumbo(arg0);
		return;
	case ASSET_11DB_DIALOG_MUMBO_HELP_AGAIN:
		switch (arg0->unk70_10)
		{
		case 4:
			if (arg2 > 0)
			{
				func_80800878_chnewmumbo(arg0);
				return;
			}
			func_808000DC_chnewmumbo(arg0, ASSET_11EA_DIALOG_MUMBO_HELP_AGAIN_DECLINED, 0xFU);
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
		func_808000DC_chnewmumbo(arg0, ASSET_11EA_DIALOG_MUMBO_HELP_AGAIN_DECLINED, 0xFU);
		return;
	case ASSET_11EA_DIALOG_MUMBO_HELP_AGAIN_DECLINED:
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
	case ASSET_11E6_DIALOG_MUMBO_USED:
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
	ml_vec3f_copy(arg0->position, D_80801A00_chnewmumbo);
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
			ml_vec3f_copy(arg0->position, D_808019F4_chnewmumbo);
			func_80800264_chnewmumbo(arg0, 0x13);
		}
		else if (flag_getValue(FLAG_07D_DIALOG_MUMBO) != 0)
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
