#include "nc/ba/swim.h"

s32 ncbaswim_entrypoint_0() 
{
    return 0x4;
}

void ncbaswim_entrypoint_1(s32 arg0) 
{
}
void ncbaswim_entrypoint_2(PlayerState* self)
{
    func_801124D0(self, 1);
    func_80115858(self, 2);
    func_80115870(self, 0.0f);
}

void ncbaswim_entrypoint_3(PlayerState* self)
{
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp68[3];
    f32 dist;
    f32 waypointDist;
    f32 angles[3];
    PlayerState* player;
    Vec3f rot;
    f32 pitch;
    f32 yawDelta;
    f32 speed;
    f32 pad;
    f32 rate;

    func_80112524(self, target);
    func_801107F0(self, pos);
    if (self->waypoint->unk0) {
        waypointDist = _ncbawaypoint_entrypoint_3(self, target, pos);
    } else {
        waypointDist = 0.0f;
    }
    ml_getdiff_vec3f(diff, pos, target);
    angles[2] = ml_vec3f_magnitude(diff) + waypointDist;
    func_800F1A88(diff, angles);
    angles[0] += func_80113978(self, 1, 1);
    dist = func_80115358(self, angles[2]);
    player = character_getPlayerState(func_80110840(self));
    func_80110818(self, &rot);
    speed = _baswim_entrypoint_14(player);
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
    rate = speed / 900.0f * 0.2f;
    angles[0] -= rate * pitch;
    angles[1] -= rate * yawDelta;
    angles[0] = func_80115750(self, angles[0]);
    angles[1] = func_80112C3C(self, angles[1]);
    dist -= waypointDist;
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111CC8(self, pos)) {
        if (func_801138A0(self)) {
            if (func_801138F4(self)) {
                func_80110F44(self);
            }
        } else if (func_80115580(self, target)) {
            if (func_801155E8(self) < angles[2]) {
                func_801138F4(self);
            }
        }
    }
    func_80112524(self, target);
    func_80110A68(self, sp68, target);
    func_80110790(self, sp68);
}
