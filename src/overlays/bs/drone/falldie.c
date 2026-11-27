#include "bs/drone/falldie.h"

void func_80800000_bsdronefalldie(PlayerState* self, s32 state) {
	if (state == 2) {
		_basudie_entrypoint_0(self);
	}
	self->unk190.state = state;
}

void bsdronefalldie_entrypoint_0(PlayerState* self) {
	func_800961AC(self, 1);
	func_80092880(self, 1);
}

void bsdronefalldie_entrypoint_1(PlayerState* self) {
	AnimCtrl* anctrl;
	f32 end;
	f32 start;
	f32 duration;
	s32 anim;

	_basudie_entrypoint_1(self);
	anctrl = baanim_getAnimCtrlPtr(self);
	_badata_entrypoint_6(self, &anim, &duration, &start, &end);
	if (start == end) {
		anctrl_reset(anctrl);
		anctrl_setIndex(anctrl, anim);
		anctrl_setDuration(anctrl, duration);
		anctrl_setStart(anctrl, start);
		anctrl_setSubrange(anctrl, start, end);
		anctrl_setPlaybackType(anctrl, 1);
		anctrl_start(anctrl);
	} else {
		anctrl_reset(anctrl);
		anctrl_setIndex(anctrl, anim);
		anctrl_setDuration(anctrl, duration);
		anctrl_setSubrange(anctrl, start, end);
		anctrl_setPlaybackType(anctrl, 4);
		anctrl_start(anctrl);
	}
	func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
	func_800961AC(self, 6);
	func_800A0180(self);
	func_800A4DFC(self, 5);
	func_80098B4C(self, 0);
	func_80092880(self, 0);
	self->unk190.state = 0;
	func_80800000_bsdronefalldie(self, 1);
}

void bsdronefalldie_entrypoint_2(PlayerState* self) {
	if (bs_getInterruptType(self) != 0x91) {
		func_80099AA8(self);
	}
}

void bsdronefalldie_entrypoint_3(PlayerState* self) {
	switch (self->unk190.state) {
	case 1:
		if (!comusic_isTrackQueued(_badata_entrypoint_16())) {
			func_80800000_bsdronefalldie(self, 2);
		}
		break;
	case 2:
		break;
	}
}
