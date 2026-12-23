#include "core2/bs/player_spawn.h"
#include "bs/jig.h"

s16 D_80119220[24] = {
    29, ASSET_9E1_SPRITE_GREEN_SPARKLE, 21, 25, 153, 34, 102, 89, 25, 25, 39, 400, 400, 800, 800, 43, 128, 128, 0, 0, 0, 0,
    0, 0
};

s32 func_8009F300(void) 
{
    return 0x4;
}

f32 func_8009F308(PlayerState* self)
{
    f32 pos[3];
    f32 sp20[3];
    f32 yaw;

    player_getCoords(self, pos);
    view_getPosition_vec3f(func_800A4C48(self), sp20);
    func_800F1E6C(pos, sp20, &yaw);
    return yaw;
}

BanjoStateId func_8009F354(PlayerState* self)
{
    BanjoStateId state;

    if (baflag_isTrue(self, BA_FLAG_F)) {
        return BS_STATE_0_INVALID;
    }
    baflag_set(self, BA_FLAG_F);
    state = _badata_entrypoint_24(self);
    if (bs_getCurrentState(self) != state) {
        return state;
    }
    return BS_STATE_0_INVALID;
}

// Time until a vertical trajectory has fallen to target_height (60 Hz steps).
f32 func_8009F3BC(PlayerState *player, f32 height, f32 target_height, f32 velocity, f32 accel)
{
    f32 time = 0.0f;
    f32 vel = velocity;
    while (0.0f < vel || target_height < height) {
        time += 0.01666666754f;
        height += vel * 0.01666666754f;
        vel += accel * 0.01666666754f;
    }
    return time;
}

s32 func_8009F440(PlayerState* self, f32 arg1[3], f32 arg2[3], f32 arg3[3], f32 arg4[3], f32 arg5)
{
    f32 offset[3];
    f32 pos[3];
    f32 max[3];
    f32 min[3];
    f32 delta[3];
    f32 d1;
    f32 d2;
    f32 step;
    f32 dx;
    f32 dz;

    func_800A30B4(self, min, max);
    func_800F4200(self, pos);
    mlMtxIdent();
    mlMtxInverseTranslateRotatePYRScaleRevTranslate(arg1, arg2, 1.0f, NULL);
    mlMtx_apply_vec3f_restricted(offset, pos);
    ml_vec3f_add(min, offset);
    ml_vec3f_add(max, offset);
    if ((max[1] <= arg3[1]) || (arg4[1] <= min[1])) {
        return FALSE;
    }
    d2 = arg4[0] - min[0];
    d1 = arg3[0] - max[0];
    if ((0.0f <= d1) || (d2 <= 0.0f)) {
        return FALSE;
    }
    dx = (d2 < -d1) ? d2 : d1;
    d2 = arg4[2] - min[2];
    d1 = arg3[2] - max[2];
    if ((0.0f <= d1) || (d2 <= 0.0f)) {
        return FALSE;
    }
    dz = (d2 < -d1) ? d2 : d1;
    step = time_getDelta() * arg5;
    if (func_800F1660(dx, dz)) {
        ml_vec3f_assign_value(delta, 0.0f, 0.0f, ml_clamp_abs_f(dz, step));
    } else {
        ml_vec3f_assign_value(delta, ml_clamp_abs_f(dx, step), 0.0f, 0.0f);
    }
    ml_vec3f_add(offset, delta);
    mlMtxIdent();
    func_80019750(arg1, arg2, 1.0f, NULL);
    mlMtx_apply_vec3f_restricted(pos, offset);
    func_800F4648(self, pos);
    return TRUE;
}

s32 func_8009F678(PlayerState* self, f32 arg1[3], f32 arg2[3], f32 arg3)
{
    f32 pos[3];
    f32 max[3];
    f32 min[3];
    f32 delta[3];
    f32 d1;
    f32 d2;
    f32 step;
    f32 dx;
    f32 dz;

    func_800A30B4(self, min, max);
    func_800F4200(self, pos);
    ml_vec3f_add(min, pos);
    ml_vec3f_add(max, pos);
    if ((max[1] <= arg1[1]) || (arg2[1] <= min[1])) {
        return FALSE;
    }
    d2 = arg2[0] - min[0];
    d1 = arg1[0] - max[0];
    if ((0.0f <= d1) || (d2 <= 0.0f)) {
        return FALSE;
    }
    dx = (d2 < -d1) ? d2 : d1;
    d2 = arg2[2] - min[2];
    d1 = arg1[2] - max[2];
    if ((0.0f <= d1) || (d2 <= 0.0f)) {
        return FALSE;
    }
    dz = (d2 < -d1) ? d2 : d1;
    step = time_getDelta() * arg3;
    if (func_800F1660(dx, dz)) {
        ml_vec3f_assign_value(delta, 0.0f, 0.0f, ml_clamp_abs_f(dz, step));
    } else {
        ml_vec3f_assign_value(delta, ml_clamp_abs_f(dx, step), 0.0f, 0.0f);
    }
    ml_vec3f_add(pos, delta);
    func_800F4648(self, pos);
    return TRUE;
}

s32 func_8009F860(PlayerState* self, f32 arg1[3], f32 arg2, f32 arg3, f32 arg4, f32 arg5)
{
    f32 radius;
    f32 dist;
    s32 pad;
    f32 len;
    f32 sp54;
    f32 sp50;
    f32 height;
    f32 pos[3];
    f32 diff[3];

    func_800A3148(self, &sp54, &sp50, &height);
    func_800F4200(self, pos);
    height *= 0.5f;
    if ((pos[1] + sp50 + height) < (arg1[1] + arg3)) {
        return FALSE;
    }
    if ((arg1[1] + arg2) < (pos[1] + sp50 - height)) {
        return FALSE;
    }
    ml_vec3f_assign_value(diff, pos[0] - arg1[0], 0.0f, pos[2] - arg1[2]);
    dist = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
    radius = arg4 + sp54;
    if (radius * radius < dist) {
        return FALSE;
    }
    dist = sqrtf(dist);
    len = ml_min_f(time_getDelta() * arg5, radius - dist);
    if (dist == 0.0f) {
        ml_vec3f_assign_value(diff, rand_f(), 0.0f, rand_f());
    }
    ml_vec3f_set_length(diff, len);
    ml_vec3f_add(pos, diff);
    func_800F4648(self, pos);
    return TRUE;
}

s32 func_8009FA20(PlayerState* self, f32 arg1[3], f32 arg2, f32 arg3, f32 arg4)
{
    f32 radius;
    f32 dist;
    s32 pad;
    f32 len;
    f32 sp5C;
    f32 sp58;
    f32 pos[3];
    f32 diff[3];
    f32 center[3];

    ml_vec3f_assign_value(center, arg1[0], arg1[1] + arg2, arg1[2]);
    func_800A3200(self, &sp5C, &sp58);
    func_800F4200(self, pos);
    ml_vec3f_assign_value(diff, pos[0] - center[0], (pos[1] + sp58) - center[1], pos[2] - center[2]);
    dist = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
    radius = arg3 + sp5C;
    if (radius * radius < dist) {
        return FALSE;
    }
    dist = sqrtf(dist);
    len = ml_min_f(time_getDelta() * arg4, radius - dist);
    if (dist == 0.0f) {
        ml_vec3f_assign_value(diff, rand_f(), rand_f(), rand_f());
    }
    ml_vec3f_set_length(diff, len);
    ml_vec3f_add(pos, diff);
    func_800F4648(self, pos);
    return TRUE;
}

Emitter *func_8009FBB0(PlayerState* self, f32 arg1[3], f32 arg2)
{
    return _fxairbub_entrypoint_1(arg1, arg2, player_getWaterHeight(self), 1.0f);
}

void func_8009FBE8(PlayerState* self, f32 arg1[3])
{
    f32 pos[3];
    f32 sp20[3];

    player_getCoords(self, pos);
    view_getPosition_vec3f(func_800A4C48(self), sp20);
    ml_getdiff_vec3f(arg1, sp20, pos);
}

void func_8009FC34(PlayerState* self, s32 arg1)
{
    f32 pos[3];

    player_getCoords(self, pos);
    pos[1] = player_getWaterHeight(self);
    _fxripple_entrypoint_1(arg1, pos, func_800966E0(self));
}

void func_8009FC80(PlayerState* self)
{
    f32 pos[3];

    player_getCoords(self, pos);
    pos[0] += rand_fBounded(-30.0f, 30.0f);
    pos[1] += rand_fBounded(95.0f, 105.0f);
    pos[2] += rand_fBounded(-30.0f, 30.0f);
    func_800BBCB8(pos, NULL, 1.0f, 1, D_80119220);
}

void func_8009FD24(PlayerState* self, s32 arg1)
{
    f32 pos[3];
    f32 yaw;
    Emitter *handle;

    if (func_80096544(self)) {
        if (arg1) {
            func_80092C24(self, pos);
        } else {
            func_80092C00(self, pos);
        }
        pos[1] = player_getWaterHeight(self);
        yaw = yaw_get(self);
        handle = _fxsplash_entrypoint_2(pos, 8.0f);
        func_800BA994(handle, -140, yaw - 35.0f, 200, -120, yaw + 35.0f, 250);
        func_800BA22C(handle, 3);
        func_800BA994(handle, -100, yaw - 35.0f, 300, -90, yaw + 35.0f, 400);
        func_800BA22C(handle, 2);
    }
}

void func_8009FE58(PlayerState* arg0)
{
    func_800A2E18(arg0);
}

void func_8009FE78(PlayerState* self)
{
    *self->unk12C = 0;
}

BanjoStateId bs_getTypeOfJump(PlayerState* self)
{
    if (bakey_held(self, BUTTON_Z) && player_canFlapFlip(self)) {
        return BS_STATE_12_FLAP_FLIP;
    }
    if (baflag_isTrue(self, BA_FLAG_2_ON_SPRING_PAD)) {
        return BS_STATE_5_JUMP;
    }
    if (player_canFly(self)) {
        return BS_STATE_23_FLIGHT_LAUNCH;
    }
    return BS_STATE_5_JUMP;
}

void func_8009FF00(PlayerState* self)
{
    void (*func)(PlayerState*, f32);

    func = _badata_entrypoint_28(self);
    if (func != NULL) {
        func(self, baphysics_get_horizontal_velocity(self));
    }
}

void func_8009FF44(PlayerState* self, s32 anim, f32 arg2, f32 arg3, f32 arg4, f32 arg5)
{
    AnimCtrl* anctrl;

    anctrl = baanim_getAnimCtrlPtr(self);
    if (anctrl_getIndex(anctrl) != anim) {
        anctrl_setIndex(anctrl, anim);
        anctrl_start(anctrl);
    }
    func_8008CA4C(self, BAANIM_UPDATE_2_SCALE_HORZ);
    baanim_setDurationRange(self, 0.2345f, 3.9876f);
    func_8008C9F0(self, arg2, arg3, arg4, arg5);
}

void func_8009FFD8(PlayerState* self, BaAnimUpdateType anim_update_type, YawType yaw_state, s32 arg2, BaPhysicsType arg3)
{
    func_8008CA4C(self, anim_update_type);
    yaw_setUpdateType(self, yaw_state);
    func_8009D2D8(self, arg2);
    baphysics_set_type(self, arg3);
}

void func_800A0024(PlayerState* self)
{
    f32 sp1C[3];

    if (bs_getControlState(self) && func_8009CC18(self, sp1C)) {
        func_800A0064(self, sp1C);
    }
}

void func_800A0064(PlayerState* self, f32 arg1[3])
{
    f32 pos[3];
    f32 rotation[3];

    player_getCoords(self, pos);
    func_800F18FC(pos, arg1, rotation);
    bapitch_setIdeal(self, -rotation[0]);
    yaw_setIdeal(self, rotation[1]);
    baroll_setIdeal(self, 0.0f);
}

void func_800A00CC(PlayerState* self, f32 arg1[3])
{
    f32 pos[3];
    f32 rotation[3];

    player_getCoords(self, pos);
    func_800F18FC(pos, arg1, rotation);
    yaw_setIdeal(self, rotation[1]);
}

void func_800A0110(PlayerState* self, AnimCtrl* anctrl)
{
    f32 duration;
    AssetId anim;

    _badata_entrypoint_3(self, &anim, &duration);
    anctrl_setIndex(anctrl, anim);
    anctrl_setDuration(anctrl, duration);
}

void func_800A0150(s32 arg0)
{
    func_800FC240(0, 4000);
    func_800FC660(arg0);
}

void func_800A0180(PlayerState* self)
{
    s32 sp1C;

    sp1C = _badata_entrypoint_16();
    if (game_isReplayMinigame()) {
        if (!comusic_isTrackQueued(sp1C)) {
            func_800A0150(sp1C);
        }
    } else if (!baflag_isTrue(self, 0x41)) {
        baflag_set(self, 0x41);
        func_800A0150(sp1C);
        func_800FE4E4();
    }
}

BanjoStateId func_800A01F8(PlayerState* self, BanjoStateId next_state)
{
    if (baflag_isTrue(self, BA_FLAG_F)) {
        return next_state;
    }
    if (bakey_pressed(self, BUTTON_A)) {
        next_state = bs_getTypeOfJump(self);
    }
    if (bakey_pressed(self, BUTTON_B)) {
        next_state = bs_getTypeOfGroundedAttack(self, next_state);
    }
    if (bakey_held(self, BUTTON_Z) && bainput_should_beak_barge(self)) {
        next_state = 0x13;
    }
    if (bainput_should_enter_first_person(self)) {
        next_state = _badrone_entrypoint_24(self);
    }
    if (player_isSliding(self)) {
        next_state = _badrone_entrypoint_25(self);
    }
    return next_state;
}

BanjoStateId func_800A02DC(PlayerState* self, BanjoStateId next_state)
{
    TransformationId transformation;

    transformation = player_getTransformation(self);
    if (!player_isStable(self)) {
        return next_state;
    }
    if (baflag_isTrue(self, BA_FLAG_19)) {
        next_state = _badrone_entrypoint_28(self);
    }
    if (baflag_isTrue(self, BA_FLAG_1A)) {
        next_state = BS_STATE_34_JIG_NOTEDOOR;
    }
    if (baflag_isTrue(self, BA_FLAG_E_TOUCHING_WADING_BOOTS)) {
        next_state = (transformation == TRANSFORM_B_KAZOOIE) ? 0x47 : 0x25;
    }
    if ((baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS) || baflag_isTrue(self, 0x37) || baflag_isTrue(self, 0x38))
        && (transformation != TRANSFORM_B_KAZOOIE) && !bs_currentStateHasFlag(self, 0x40)) {
        next_state = BS_STATE_14_TTROT_ENTER;
    }
    if (baflag_isTrue(self, BA_FLAG_6)) {
        next_state = 0x53;
    }
    // Never true: the flight states clear it through func_800A046C right after setting it.
    if (baflag_isTrue(self, BA_FLAG_7_TOUCHING_JIGGY)) {
        next_state = BS_STATE_44_JIG_JIGGY;
    }
    if (baflag_isTrue(self, BA_FLAG_14_LOSE_BOGGY_RACE)) {
        next_state = 0x53;
    }
    baflag_clear(self, BA_FLAG_F);
    return next_state;
}

void func_800A042C(PlayerState* self)
{
    bapitch_setIdeal(self, 0.0f);
    bapitch_applyIdeal(self);
    baroll_setIdeal(self, 0.0f);
    baroll_applyIdeal(self);
}

// Ends a jiggy touch without the jig.
void func_800A046C(PlayerState* self)
{
    if (baflag_isFalse(self, BA_FLAG_7_TOUCHING_JIGGY)) {
        return;
    }
    if (baflag_isTrue(self, BA_FLAG_F) && baflag_isFalse(self, BA_FLAG_6) && baflag_isFalse(self, BA_FLAG_14_LOSE_BOGGY_RACE)) {
        baflag_clear(self, BA_FLAG_F);
    }
    baflag_clear(self, BA_FLAG_7_TOUCHING_JIGGY);
    _bsjig_entrypoint_4(self);
    func_800FC660(5);
}

BanjoStateId func_800A04F4(PlayerState* self, BanjoStateId arg1)
{
    if (player_isSplitUp(self)) {
        if (player_canPackWhack(self) != 0) {
            return BS_STATE_E4_PACK_WHACK;
        }
        return arg1;
    }
    if (player_canRoll(self) != 0) {
        return 0x31;
    }
    return arg1;
}

BanjoStateId bs_getTypeOfGroundedAttack(PlayerState* arg0, BanjoStateId arg1)
{
	if (player_isSplitUp(arg0))
	{
		if (player_canPackWhack(arg0) != 0)
		{
			return BS_STATE_E4_PACK_WHACK;
		}

		return arg1;
	}
	//We Can Peck
	if (player_canPeck(arg0) != 0)
	{
		//Is Dragon Kazooie
		if (bs_getDragonKazooieState())
		{
			return BS_STATE_18A_FLAMETHROWER;
		}
		return BS_STATE_6_PECK;
	}
	return arg1;
}

void func_800A05DC(PlayerState* self)
{
    s16 map;
    s16 exit;
    s16 sp2A;
    s16 sp28;
    f32 sp1C[3];
    s32 sp18;

    map = 0;
    exit = 0;
    func_800F9110(1);
    if (demo_isActive()) {
        func_800A9CDC();
        return;
    }
    if (player_isSplitUp(self)) {
        func_800F8F3C();
        sp18 = func_800F8DA8(10) ? 10 : 11;
        map = bs_getSoloSpawnPos(sp18, sp1C);
        if (map != map_getCurrent()) {
            exit = func_800F8A80(sp18);
        } else {
            exit = map_getCurrentExit();
        }
    }
    if (map != 0) {
        func_8009EB24(map, exit);
    }
    // BUG: with no return point on the stack, sp2A and sp28 are never written.
#ifdef AVOID_UB
    if (!func_8009EC08(&sp2A, &sp28)) {
        sp2A = map_getCurrent();
        sp28 = map_getCurrentExit();
    }
#else
    func_8009EC08(&sp2A, &sp28);
#endif
    if (map != 0) {
        func_8009EBD0();
    }
    func_800A794C(sp2A, sp28, 1);
}
