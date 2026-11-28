#include "ba/spin.h"

s32 baspin_entrypoint_0(void) 
{
    return 0x8;
}

void baspin_entrypoint_1(PlayerState* self)
{
    if (self->spin->followCam == 1 && _bafpctrl_entrypoint_4(self) == 3) {
        _ncba1p_entrypoint_4(func_800A4CA8(self), 1);
    }
    func_8009BD88(self);
    func_8008E95C(self);
    func_800951B4(self);
    yaw_setIdeal(self, player_getModelYaw(self));
    yaw_applyIdeal(self);
    func_800931AC(self, 1);
}

void baspin_entrypoint_2(PlayerState* self, AssetId anim, f32 duration, s32 turns, s32 followCam)
{
    f32 yaw;
    f32 pos[3];
    f32 from[3];

    self->spin->followCam = followCam;
    self->spin->turns = turns;
    _bareact_entrypoint_1(self, func_80099A58(self));
    baanim_playForDuration_once(self, anim, duration);
    if (func_800A32EC(self) != 3) {
        func_8009D9D4(self);
    }
    player_getCoords(self, pos);
    func_800A32C4(self, from);
    func_800F1E6C(from, pos, &yaw);
    yaw_setIdeal(self, yaw);
    yaw_applyIdeal(self);
    baroll_setIdeal(self, 0.0f);
    bapitch_setIdeal(self, 0.0f);
    self->spin->startYaw = yaw_get(self);
    func_800931AC(self, 3);
    player_setModelYaw(self, self->spin->startYaw);
    baphysics_set_target_horizontal_velocity(self, _bareact_entrypoint_4(self));
    baphysics_set_target_yaw(self, yaw);
    baphysics_set_horizontal_velocity(self, yaw, baphysics_get_target_horizontal_velocity(self));
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    func_8008E944(self);
    func_8009514C(self);
    _batimer_set(self, 0xB, 1.5f);
    if (self->spin->followCam == 1 && _bafpctrl_entrypoint_4(self) == 3) {
        _ncba1p_entrypoint_4(func_800A4CA8(self), 0);
    }
}

s32 baspin_entrypoint_3(PlayerState* self)
{
    f32 pad;
    f32 total;
    f32 yaw;

    total = self->spin->startYaw + 360.0f * self->spin->turns + 180.0f;
    yaw = ml_sin_deg(ml_map_f(_batimer_get(self, 0xB), 0.0f, 1.5f, 1.0f, 0) * 90.0f) * total;
    player_setModelYaw(self, yaw);
    if (self->spin->followCam == 1 && _bafpctrl_entrypoint_4(self) == 3) {
        yaw_setIdeal(self, yaw);
        yaw_applyIdeal(self);
    }
    _batimer_decrement(self, 0xB);
    if (baanim_isAt(self, 0.5f)) {
        func_800951B4(self);
    }
    if (_batimer_get(self, 0xB) == 0.0f && baanim_isStopped(self)) {
        return 2;
    }
    return 1;
}
