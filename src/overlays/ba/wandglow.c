#include "ba/wandglow.h"
#include "ch/wandglow.h"

s32 bawandglow_entrypoint_0(void) {
    return sizeof(BaWandGlow);
}

void bawandglow_entrypoint_1(Unk80132ED0 *arg0, s32 arg1) {
    PlayerState *self = character_getPlayerStateBounded(arg1);
    if (self != NULL) {
        self->wandglow->unkC = NULL;
    }
}


void bawandglow_entrypoint_2(s32 arg0) {
    PlayerState *self = character_getPlayerState(arg0);
    if (self->wandglow->unk10) {
        self->wandglow->unkC = _chwandglow_entrypoint_0(arg0, _bawandglow_entrypoint_1);
    }
}

void bawandglow_entrypoint_3(PlayerState *self, f32 arg1) {
    Unk80132ED0 *obj = self->wandglow->unkC;

    if (obj != NULL) {
        func_8008F880(obj, self->wandglow->unk0);
    }
    func_8008EEC4(self, self->wandglow->unk0, arg1, MARKER_27D_PLAYER_WAND_GLOW);
}

void bawandglow_entrypoint_4(PlayerState *self) {
    self->wandglow->unk10 = 1;
    _chbaddiesetup_entrypoint_1(_bawandglow_entrypoint_2, self->unk184);
}

void bawandglow_entrypoint_5(PlayerState *self) {
    if(self->wandglow->unkC != NULL) {
        _chwandglow_entrypoint_1(self->wandglow->unkC);
    }
    self->wandglow->unk10 = 0;
    self->wandglow->unkC = NULL;
}

void bawandglow_entrypoint_6(PlayerState *self) {
    self->wandglow->unk10 = 0;
    self->wandglow->unkC = NULL;
    ml_vec3f_clear(self->wandglow->unk0);
}

void bawandglow_entrypoint_7(PlayerState *self) {
    if (self->wandglow->unkC != NULL) {
        _chwandglow_entrypoint_2(self->wandglow->unkC);
    }
}
