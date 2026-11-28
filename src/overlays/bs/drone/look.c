#include "bs/drone/look.h"

void bsdronelook_entrypoint_0(PlayerState* self) {
	if (_bafpctrl_entrypoint_4(self) == 2) {
		_bafpctrl_entrypoint_13(self, 1);
	}
	if (_bafpctrl_entrypoint_6(self)) {
		func_800A4EC8(self);
		_bafpctrl_entrypoint_17(self);
	}
}

void bsdronelook_entrypoint_1(PlayerState* self) {
	f32 duration;
	enum asset_e anim;

	_badata_entrypoint_3(self, &anim, &duration);
	baanim_playForDuration_loopSmooth(self, anim, duration);
	func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
	baphysics_set_target_horizontal_velocity(self, 0.0f);
	func_8009BA9C(self, NULL);
	if (_bafpctrl_entrypoint_4(self) != 3) {
		func_800A4E94(self);
		switch (player_getTransformation(self)) {
		case TRANSFORM_2_SNOWBALL:
		case TRANSFORM_8_STONY:
		case TRANSFORM_A_BANJO:
		case TRANSFORM_D_MUMBO:
		case TRANSFORM_E_GOLDEN_GOLIATH:
		case TRANSFORM_F_DETONATOR:
		case TRANSFORM_10_VAN:
		case TRANSFORM_11_CLOCKWORK:
		case TRANSFORM_12_T_REX_SMALL:
		case TRANSFORM_13_T_REX_LARGE:
			_bafpctrl_entrypoint_11(self, 4, 1);
		default:
			_bafpctrl_entrypoint_16(self, 3);
			break;
		}
	}
}

f32 bsdronelook_entrypoint_2(f32 pitch) {
	if (180.0f < pitch) {
		return ml_max_f(292.0f, pitch);
	}
	if (pitch < -65.0f) {
		return ml_max_f(-65.0f, pitch);
	}
	return ml_min_f(70.0f, pitch);
}

void bsdronelook_entrypoint_3(PlayerState* self) {
	BanjoStateId next = BS_STATE_0_INVALID;

	if (_bafpctrl_entrypoint_4(self) != 3 && !func_800A3404(self)) {
		next = _badata_entrypoint_34(self);
	}
	bs_setState(self, next);
}

void bsdronelook_entrypoint_4(PlayerState* self) {
	func_80099B94(self);
}
