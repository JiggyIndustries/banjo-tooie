#include "ch/gold/fish.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} GoldFishData;

#define GOLDFISH_DATA(a) ((GoldFishData *) (a)->actorData)

extern f32 mapModel_getWaterSurfaceY(f32 *);
s32 func_80800BA8_chgoldfish(Actor *actor, f32 *pos);
f32 func_80800AB4_chgoldfish(Actor *actor, f32 *start, f32 *end, f32 *out_pos, f32 duration,
                             f32 height);
void func_80800964_chgoldfish(f32 *pos);
void func_80800924_chgoldfish(Actor *actor);

void func_808005F0_chgoldfish(Actor *actor, s32 state);
void func_80800000_chgoldfish(Actor *actor);
void chgoldfish_update(Actor *actor);
s32 chgoldfish_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

ActorAnimation D_80800CC0_chgoldfish[12] = {
    {0.0f, 0, 0},
    {2.0f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
    {2.0f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
    {0.5f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
    {0.5f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {2.0f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
    {2.0f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
    {2.0f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
    {2.0f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
    {2.0f, ASSET_1B7_ANIM_ROYSTEN_SWIM, 73},
};
subaddiedialog_UnkStruct0 D_80800D20_chgoldfish = {FLAG_33F_DIALOG_SM_ROYSTEN, 400, ASSET_15BE_DIALOG_ROYSTEN_FIRST_MEET, ASSET_15C1_DIALOG_ROYSTEN_REPEAT, 513, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_67_ROYSTEN, 0, 14, 2, 60, 0};
f32 D_80800D3C_chgoldfish[4] = {5e+01f, 5e+01f, 5e+01f, 0.0f};
s16 D_80800D4C_chgoldfish[36] = {
    29, ASSET_9DE_SPRITE_WHITE_SPARKLE, 21, 25, 28, 10, -12, 0, -12, 12, 2, 12, 27, -400, -800, 34, 51, 64, 12, 12, 44, -20,
    50, -20, 20, 250, 20, 39, 400, 400, 800, 800, 43, 102, 128, 0
};
ActorData D_80800D94_chgoldfish = {MARKER_10C_GOLDFISH, PROP_3EF_GOLDFISH, ASSET_6FA_MODEL_ROYSTEN, 1, D_80800CC0_chgoldfish, chgoldfish_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{32, 257}}, NULL, func_80108ED0, 0, 0, func_80800000_chgoldfish,
    actor_new, {{-32768, 1024}}, chgoldfish_eventHandler, NULL};

void func_80800000_chgoldfish(Actor *actor)
{
    if (flag_getValue(FLAG_1BF_ROYSTEN_RESCUED) != 0) {
        actorMarker_mark_delete(actor->unk0);
        return;
    }

    if (flag_getValue(FLAG_1DA_DIALOG_SM_ROYSTEN_BOULDER_BROKEN) != 0) {
        func_808005F0_chgoldfish(actor, 6);
    } else if (flag_getValue(FLAG_51E_SM_ROYSTEN_BILL_DRILL_BOULDER_BROKEN) != 0) {
        func_808005F0_chgoldfish(actor, 3);
    }
    GOLDFISH_DATA(actor)->unkC = actor->scale;
    actor->rotation[2] = 90.0f;
    func_80800BA8_chgoldfish(actor, actor->position);
}

// Roysten state machine; state 5 is being carried, 7 is thrown into water, 9 is the reward dialog.
// func_8080009C_chgoldfish
void chgoldfish_update(Actor *actor)
{
    f32 blend[1];
    f32 progress;
    f32 prev_y;

    switch (actor->unk70_10) {
        case 2:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            func_8010C964(actor);
            break;
    }
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_51E_SM_ROYSTEN_BILL_DRILL_BOULDER_BROKEN)) {
                func_808005F0_chgoldfish(actor, 2);
                return;
            }

            _subaddiedialog_entrypoint_7(actor, actor->position, &D_80800D20_chgoldfish);
            return;

        case 2:
            if (!flag_getValue(FLAG_1DA_DIALOG_SM_ROYSTEN_BOULDER_BROKEN)) {
                flag_setValueTrue(FLAG_1DA_DIALOG_SM_ROYSTEN_BOULDER_BROKEN);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_15BF_DIALOG_ROYSTEN_BOULDER_BROKEN, 0xE, actor->position, ZOOMBOX_SPRITE_67_ROYSTEN);
            }

            return;

        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk54 = rand_fBounded(0.0f, 360.0f);
                actor->unk50 = actor->rotation[2] == 90.0f ? 270.0f : 90.0f;
                ml_vec3f_copy(GOLDFISH_DATA(actor)->unk10, actor->position);
                func_800CD08C(actor->unk70_25 - 1, GOLDFISH_DATA(actor)->unk0);
                if (func_80800BA8_chgoldfish(actor, GOLDFISH_DATA(actor)->unk0)) {
                    func_808005F0_chgoldfish(actor, 4);
                }
            }

            break;

        case 4:
            if (func_80800AB4_chgoldfish(actor, GOLDFISH_DATA(actor)->unk10, GOLDFISH_DATA(actor)->unk0,
                                         actor->position, 0.5f, 50.0f) == 1.0f) {
                func_808005F0_chgoldfish(actor, 3);
            }

            return;
        case 5:
            func_8008FE94(1, GOLDFISH_DATA(actor)->unk0);
            blend[0] =
                func_80800AB4_chgoldfish(actor, GOLDFISH_DATA(actor)->unk10, GOLDFISH_DATA(actor)->unk0,
                                         actor->position, 1.0f, 150.0f);

            if (1.0f - blend[0] == 0.0f) {
                func_80090708(0);
                func_808005F0_chgoldfish(actor, 6);
            }

            actor->scale = GOLDFISH_DATA(actor)->unkC * (1.0f - blend[0] * 0.5f);
            func_80800924_chgoldfish(actor);
            return;
        case 6:
            activePlayer_getCoords(actor->position);
            actor->position[1] += 200.0f;

            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk58 = 40.0f;
                _subaddiedialog_entrypoint_11(actor->unk0, rand_iBounded(ASSET_15C2_DIALOG_ROYSTEN_CARRIED_1, ASSET_15C4_DIALOG_ROYSTEN_CARRIED_3 + 1), 0xE,
                                              actor->position, ZOOMBOX_SPRITE_67_ROYSTEN);
            }

            if (func_800F71D4(character_getActiveIndex())) {
                func_808005F0_chgoldfish(actor, 7);
            }

            break;
        case 7:
            prev_y = actor->position[1];
            progress = func_80800AB4_chgoldfish(actor, GOLDFISH_DATA(actor)->unk10, GOLDFISH_DATA(actor)->unk0,
                                               actor->position, 1.0f, 200.0f);
            actor->rotation[0] = ml_sin_deg(ml_mapNormal_f(progress, 270.0f, 540.0f)) * 70.0f;

            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_808005F0_chgoldfish(actor, 8);
            }

            if (actor->position[1] <= GOLDFISH_DATA(actor)->unk1C) {
                if (GOLDFISH_DATA(actor)->unk1C < prev_y) {
                    func_80800964_chgoldfish(actor->position);
                }
            }

            actor->scale = GOLDFISH_DATA(actor)->unkC * progress;
            break;

        case 8:
            if (func_8010CE70(actor, 6, -1)) {
                func_808005F0_chgoldfish(actor, 9);
            }

        case 10:
            break;
    }
}

s32 chgoldfish_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	s16 split0 = ((s16*)&arg2)[0];
	s16 split2 = ((s16*)&arg2)[1];

	switch (arg1)
	{
		//Dialog End
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			switch (split0)
			{
			case ASSET_15BF_DIALOG_ROYSTEN_BOULDER_BROKEN:
				func_808005F0_chgoldfish(arg0, 3);
				break;
			case ASSET_15C0_DIALOG_ROYSTEN_COMPLETE:
				ability_setValueWithEvent(ABILITY_30_FAST_SWIMMING, !flag_getValue(FLAG2_648_ANTI_TAMPER_ROYSTEN_1));
				func_808005F0_chgoldfish(arg0, 0xA);
				break;
			default:
				break;
			}
			return 1;
		case EVENT_2F_ACTOR_DIALOG_EVENT:

			switch (split0)
			{
			case ASSET_15C0_DIALOG_ROYSTEN_COMPLETE:
				if (split2 == 1 && flag_getValue(FLAG2_649_ANTI_TAMPER_ROYSTEN_2))
				{
					hudtimer_increaseAirMaxCount();
				}
				break;
			}
			return 1;
		case EVENT_52_DIALOG_CAMERA_FRAMING:
			_gcdialogcamera_entrypoint_3(D_80800D3C_chgoldfish, arg0->scale);
			return 1;
		case EVENT_3E_ACTOR_TOUCHED:
			if (((arg0->unk70_10 == 3) || (arg0->unk70_10 == 4)) && (character_includedInTransformMask(character_getActiveIndex(), 1) != 0))
			{
				func_808005F0_chgoldfish(arg0, 5);
			}
			return 1;
		default:
			break;
	}
	return 0 * split0;
}

void func_808005F0_chgoldfish(Actor *actor, s32 state)
{
    Vec3f ray_start;
    f32 hit_normal[3];
    s32 attempt;
    CollisionTri *hit;

    switch (state) {
        case 3:
            actor->unk58 = 1.0f;
            func_80102424(actor, 3);
            return;
        case 4:
            actor->unk58 = 0.5f;
            func_80102424(actor, 4);
            return;
        case 5:
            comusic_playTrack(0xE);
            func_8008FE94(1, GOLDFISH_DATA(actor)->unk0);
            ml_vec3f_copy(GOLDFISH_DATA(actor)->unk10, actor->position);
            actor->unk58 = 1.0f;
            actor->unk54 = activePlayer_getYaw();
            actor->unk50 = 0;
            func_80090708(1);
            func_80102424(actor, 5);
            return;
        case 6:
            actor->unk64_16 = 0;
            actor->unk58 = 40.0f;
            func_80102424(actor, 6);
            return;
        case 7:
            actor->unk58 = 1.0f;
            func_8008FE94(1, GOLDFISH_DATA(actor)->unk10);
            actor->unk54 = activePlayer_getYaw();
            for (attempt = 0; attempt != 4; attempt++) {
                func_800EFCD8(GOLDFISH_DATA(actor)->unk0, actor->unk54, 300.0f);
                ml_vec3f_add(GOLDFISH_DATA(actor)->unk0, GOLDFISH_DATA(actor)->unk10);
                ml_vec3f_copy(ray_start.f, GOLDFISH_DATA(actor)->unk0);
                ray_start.pos.y = GOLDFISH_DATA(actor)->unk10[1] + 500.0f;
                actor->rotation[2] = 0.0f;
                actor->unk50 = 0.0f;
                GOLDFISH_DATA(actor)->unk0[1] = GOLDFISH_DATA(actor)->unk10[1] - 500.0f;
                hit = mapModel_intersectLine(ray_start.f, GOLDFISH_DATA(actor)->unk0, hit_normal, 0);

                if (hit) {
                    if (func_800C84B0(hit->flags) == 4) {
                        GOLDFISH_DATA(actor)->unk1C =GOLDFISH_DATA(actor)->unk0[1];
                        ml_vec3f_copy(ray_start.f, GOLDFISH_DATA(actor)->unk0);
                        GOLDFISH_DATA(actor)->unk0[1] -= 3.0f * func_80103EF4(actor);
                        if (mapModel_intersectLine(ray_start.f, GOLDFISH_DATA(actor)->unk0, hit_normal, 0) ==
                            NULL) {
                            actor->unk64_16 = 1;
                            func_80102424(actor, 7);
                            return;
                        }
                    }
                    actor->unk54 += 90.0f;
                }
            }
            return;
        case 8:
            comusic_playTrack(0xE);
            actor->unk54 = func_8010CD28(actor);
            func_800F8300(character_getActiveIndex(), 1, actor->position);
            func_80102424(actor, 8);
            return;
        case 9:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_15C0_DIALOG_ROYSTEN_COMPLETE, 0x4E, actor->position, ZOOMBOX_SPRITE_67_ROYSTEN);
            func_80102424(actor, 9);
            return;
        case 10:
            func_800F82D4(character_getActiveIndex(), 0);
            _subaddiefade_entrypoint_3(actor);
            func_80102424(actor, 10);
            return;
        default:
            func_80102424(actor, state);
    }
}

void func_80800924_chgoldfish(Actor *actor)
{
    func_800BBCB8(actor->position, 0, actor->scale, 1, D_80800D4C_chgoldfish);
}

// Splash, ripple and bubble effects when he lands in water.
void func_80800964_chgoldfish(f32 *pos)
{
    f32 splash_pos[3];
    f32 water_y;
    Emitter *fx;
    water_y = mapModel_getWaterSurfaceY(pos);
    splash_pos[0] = pos[0];
    splash_pos[1] = water_y;
    splash_pos[2] = pos[2];
    sfx_playFadeShorthand(0x7FFB5800 + SFX_409_SMALL_WATER_SPLASH, pos, 0x4B000FA);
    fx = _fxsplash_entrypoint_2(splash_pos, 35.0f);
    _fxripple_entrypoint_0(3, splash_pos);
    func_800BA930(fx, -350, 300, -350, 350, 500, 350);
    func_800BA22C(fx, 10);
    func_800BA930(fx, -150, 500, -150, 150, 800, 150);
    func_800BA22C(fx, 10);
    _fxsplash25d_entrypoint_0(splash_pos);
    splash_pos[1] -= 30.0f;
    fx = _fxairbub_entrypoint_1(splash_pos, 20.0f, water_y, 1.0f);
    func_800BA930(fx, -60, -250, -60, 60, -150, 60);
    func_800BA22C(fx, 8);
}

f32 func_80800AB4_chgoldfish(Actor *actor, f32 *start, f32 *end, f32 *out_pos, f32 duration,
                             f32 height)
{
    f32 t;

    timer_reachedZero_dupe(&actor->unk58);
    t = ml_map_f(actor->unk58, duration, 0.0f, 0.0f, 1.0f);
    ml_vec3f_interpolate(out_pos, start, end, t);
    out_pos[1] += ml_sin_deg(t * 180.0f) * height;
    actor->rotation[1] = func_800F1FF0(actor->rotation[1], actor->unk54, 0.5f, 0.1f, 10.0f);
    actor->rotation[2] = func_800F1FF0(actor->rotation[2], actor->unk50, 0.5f, 0.1f, 10.0f);
    return t;
}

s32 func_80800BA8_chgoldfish(Actor *actor, f32 *pos)
{
    f32 ray_start[3];
    f32 hit_normal[3];
    ml_vec3f_assign_value(ray_start, pos[0], pos[1] + 300.0f, pos[2]);
    pos[1] -= 300.0f;
    if (mapModel_intersectLine(ray_start, pos, hit_normal, 0)) {
        pos[1] += 20.0f;
        return 1;
    }
    return 0;
}

ActorData* chgoldfish_entrypoint_0(void)
{
    return &D_80800D94_chgoldfish;
}
