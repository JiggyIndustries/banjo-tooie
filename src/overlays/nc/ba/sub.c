#include "nc/ba/sub.h"

void ncbasub_entrypoint_0(DynCam *arg0) 
{
}
void ncbasub_entrypoint_1(DynCam* self)
{
    func_801124D0(self, 1);
    func_80115858(self, 2);
    func_80115870(self, 0.0f);
}

void ncbasub_entrypoint_2(DynCam* self)
{
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp68[3];
    f32 angles[3];
    s32 chr;
    s32 nearSurface;
    PlayerState* player;
    Vec3f rot;
    f32 pitch;
    f32 yawDelta;
    f32 thrust;
    f32 pad;
    f32 rate;
    f32 height;

    chr = func_80110840(self);
    height = func_800F5E7C(chr);
    nearSurface = (height - character_getCoordVertical(chr)) < 200.0f;
    func_80112524(self, target);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(diff, pos, target);
    angles[2] = ml_vec3f_magnitude(diff);
    func_800F1A88(diff, angles);
    func_80113978(self, 1, 1);
    angles[2] = func_80115358(self, angles[2]);
    player = character_getPlayerState(func_80110840(self));
    func_80110818(self, rot.f);
    thrust = _bamovethrust_entrypoint_6(player);
    pitch = mlDiffDegF(180.0f, bapitch_get(player));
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
    rate = thrust / 90.0f * 0.3f;
    angles[0] -= rate * pitch;
    if (!nearSurface) {
        angles[1] -= rate * yawDelta;
    }
    angles[0] = func_80115750(self, angles[0]);
    angles[1] = func_80112C3C(self, angles[1]);
    func_800EEBF0(diff, angles, angles[2]);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111CC8(self, pos)) {
        if (func_801138A0(self) || func_80115580(self, target)) {
            func_801138F4(self);
        }
    }
    func_80110A68(self, sp68, target);
    func_80110790(self, sp68);
    func_80115858(self, nearSurface ? 1 : 2);
}
