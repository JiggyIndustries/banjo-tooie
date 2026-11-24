#include "nc/ba/kaztorp.h"

void ncbakaztorp_entrypoint_0(s32 arg0) 
{
}
void ncbakaztorp_entrypoint_1(PlayerState* self)
{
    func_801120CC(self, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(self, 4.0f, 8.0f);
    func_801124D0(self, 1);
    func_80115858(self, 2);
    func_80115870(self, 0.0f);
}

void ncbakaztorp_entrypoint_2(PlayerState* self)
{
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp60[3];
    f32 angles[3];
    PlayerState* player;
    Vec3f rot;
    f32 pitch;
    f32 yawDelta;
    f32 thrust;
    f32 pad;
    f32 rate;

    func_80112524(self, target);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(diff, pos, target);
    angles[2] = ml_vec3f_magnitude(diff);
    func_800F1A88(diff, angles);
    func_80113978(self, 1, 1);
    angles[2] = func_80115358(self, angles[2]);
    player = character_getPlayerState(func_80110840(self));
    func_80110818(self, &rot);
    thrust = _bamovethrust_entrypoint_6(player);
    pitch = func_800F1DCC(180.0f, func_8009BFCC(player));
    yawDelta = ml_absNormalizeAngle_f(rot.pos.y - yaw_get(player) - 180.0f);
    if (90.0f < yawDelta) {
        yawDelta = 180.0f - yawDelta;
    } else if (yawDelta < -90.0f) {
        yawDelta = -180.0f - yawDelta;
    }
    pitch = ml_absNormalizeAngle_f(rot.pos.x - pitch);
    if (90.0f < pitch) {
        pitch = 180.0f - pitch;
    } else if (pitch < -90.0f) {
        pitch = -180.0f - pitch;
    }
    rate = thrust / 225.0f * 0.4f;
    angles[0] -= rate * pitch;
    angles[1] -= rate * yawDelta;
    angles[0] = func_80115750(self, angles[0]);
    angles[1] = func_80112C3C(self, angles[1]);
    func_800EEBF0(diff, angles, angles[2]);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111FD4(self, pos)) {
        func_801138F4(self);
    }
    func_80110A68(self, sp60, target);
    func_80110790(self, sp60);
}
