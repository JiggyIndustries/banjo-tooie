#include "core2/climb.h"

s32 D_80117EB0[4] = {PROP_161_CLIMB_EXIT, -1, 0, 0};

s32 func_80098530(void) 
{
    return 0x34;
}

void func_80098538(PlayerState* self) {
    ml_vec3f_clear(&self->unkE0->unk0);
    ml_vec3f_clear(&self->unkE0->unkC);
    self->unkE0->unk2C = 0;
    self->unkE0->unk28 = 0.0f;
    self->unkE0->unk2F = 0;
}

void player_getPoleBottom(PlayerState* self, f32* arg1) {
    ml_vec3f_copy(arg1, &self->unkE0->unk0);
}

// func_800985B8
f32 player_getPoleBottomHeight(PlayerState* self) {
    return self->unkE0->unk4;
}

s32 func_800985C4(PlayerState* self, f32 arg1[3]) {
    Prop* prop;

    player_getCoords(self, arg1);
    prop = _gccubesearch_entrypoint_6(D_80117EB0, arg1);
    if (prop == NULL) {
        return FALSE;
    }
    _gspropctrl_entrypoint_11(prop, arg1);
    return TRUE;
}

f32 player_getLadderAngle(PlayerState* self) {
    return self->unkE0->unk30;
}

s32 player_getClimbType(PlayerState* self) {
    return self->unkE0->unk2E;
}

// func_80098628
f32 player_getPoleThickness(PlayerState* self) {
    return self->unkE0->unk18;
}

s32 func_80098634(PlayerState* self) {
    return self->unkE0->unk2F;
}

s32 func_80098640(PlayerState* self) {
    return self->unkE0->unk2D;
}

// func_8009864C
f32 player_getPoleTopHeight(PlayerState* self) {
    return self->unkE0->unk10;
}

void func_80098658(PlayerState* self, f32* arg1, f32* arg2, f32 arg3, s32 arg4, s32 arg5) {
    if (self->unkE0->unk28 > 0.0f && self->unkE0->unk1C[0] == arg1[0] && self->unkE0->unk1C[1] == arg1[1] && self->unkE0->unk1C[2] == arg1[2]) {
        return;
    }
    ml_vec3f_copy(&self->unkE0->unk0, arg1);
    ml_vec3f_copy(&self->unkE0->unkC, arg2);
    self->unkE0->unk18 = arg3;
    self->unkE0->unk2D = arg4;
    self->unkE0->unk2F = arg5;
    self->unkE0->unk2C = 1;
}

void player_startPoleClimb(PlayerState* self, f32* arg1, f32* arg2, f32 arg3, s32 arg4, s32 arg5) {
    func_80098658(self, arg1, arg2, arg3, arg4, arg5);
    self->unkE0->unk2E = 1;
}

void player_startLadderClimb(PlayerState* self, f32* arg1, f32* arg2, f32 arg3, s32 arg4, s32 arg5, f32 arg6) {
    func_80098658(self, arg1, arg2, arg3, arg4, arg5);
    self->unkE0->unk2E = 2;
    self->unkE0->unk30 = arg6;
}

void func_800987CC(PlayerState* self) {
    self->unkE0->unk28 = ml_max_f(self->unkE0->unk28 - time_getDelta(), 0.0f);
    if (self->unkE0->unk2C) {
        if (ability_getValue(ABILITY_05_BK_CLIMB_TREES)) {
            bs_checkInterrupt(self, 0xC);
        }
    }
    self->unkE0->unk2C = 0;
}

// func_80098840
void player_exitPoleClimb(PlayerState* self) {
    self->unkE0->unk2C = 0;
    ml_vec3f_copy(self->unkE0->unk1C, &self->unkE0->unk0);
    self->unkE0->unk28 = 0.6f;
}
