#include "bs/drone/waitbabykaz.h"

void bsdronewaitbabykaz_entrypoint_0(PlayerState *arg0) {}

void bsdronewaitbabykaz_entrypoint_1(PlayerState* self) {
	f32 duration;
	enum asset_e anim;

	_badata_entrypoint_3(self, &anim, &duration);
	baanim_playForDuration_loopSmooth(self, anim, duration);
	func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
}

void bsdronewaitbabykaz_entrypoint_2(PlayerState* self) {
	s32 chr;

	switch (bs_getInterruptType(self))
	{
	case 0x15:
	case 0x1C:
	case 0x1D:
	case 0x1E:
		return;
	case 0x20:
	case 0x21:
	case 0x24:
	case 0x2D:
	case 0x2E:
	case 0x2F:
	case 0x4E:
	case 0x51:
	case 0x52:
	case 0x59:
	case 0x5A:
	case 0x5B:
	case 0x5C:
		func_80099B94(self);
		chr = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
		if (chr != -1) {
			func_800F7B9C(chr, 0x87);
		}
		bs_setInterruptResponse(self, 2);
		return;
	case 0x6B:
		func_80099B94(self);
		return;
	default:
		func_80099B94(self);
		return;
	}
}

void bsdronewaitbabykaz_entrypoint_3(PlayerState* self) {
	BanjoStateId next = BS_STATE_0_INVALID;

	if (_character_findCharOfTransform(TRANSFORM_11_CLOCKWORK) == -1) {
		next = _badata_entrypoint_34(self);
	}
	bs_setState(self, next);
}
