#include "su/baddiesect.h"

s32 subaddiesect_entrypoint_0(Actor* arg0, s32 sect, u32 flags)
{
    if (!_gcmapsects_entrypoint_5(sect)) {
        if ((flags & 1) && arg0->unk70_3) {
            actor_freeModel(arg0);
        }
        if (flags & 2) {
            actor_disableCollision(arg0);
        }
        if (flags & 4) {
            func_8010A624(arg0);
        }
        if (flags & 8) {
            arg0->unk64_16 = 0;
        }
        return FALSE;
    }
    if (flags & 2) {
        actor_enableCollision(arg0);
    }
    if (flags & 4) {
        func_8010A63C(arg0);
    }
    if (flags & 8) {
        if ((flags & 0x10) && !arg0->unk64_16) {
            _subaddiefade_entrypoint_2(arg0);
        }
        arg0->unk64_16 = 1;
    }
    return TRUE;
}

s32 subaddiesect_entrypoint_1(Actor* arg0)
{
    return _gcmapsects_entrypoint_4(arg0->position);
}

s32 subaddiesect_entrypoint_2(Actor* arg0, s32 sect, s32 snap)
{
    f32 top[3];
    f32 bottom[3];
    f32 normal[3];
    CollisionTri *hit;
    f32 rot[3];

    ml_vec3f_copy(top, arg0->position);
    ml_vec3f_copy(bottom, arg0->position);
    top[1] += 100.0f;
    bottom[1] -= 100.0f;
    hit = _gcmapsects_entrypoint_25(func_800BF704(), sect, top, bottom, normal, arg0->unk14);
    if (hit) {
        if (snap) {
            arg0->position[1] = bottom[1];
            if (func_800F1B78(rot, normal, arg0->rotation[1], 1.0f)) {
                arg0->rotation[0] = rot[0];
                arg0->rotation[2] = rot[2];
            }
        }
        func_801045AC(arg0, normal, bottom, hit->flags);
        return TRUE;
    }
    return FALSE;
}
