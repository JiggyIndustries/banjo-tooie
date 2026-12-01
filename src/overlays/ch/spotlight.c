#include "ch/spotlight.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
} SpotlightData;

#define SPOTLIGHT_DATA(a) ((SpotlightData *) (a)->actorData)

typedef struct {
    /* 0x00 */ s32 light;
    /* 0x04 */ f32 target[3];
    /* 0x10 */ f32 center[3];
    /* 0x1C */ f32 yaw;
    /* 0x20 */ f32 intensity;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ f32 angle1;
    /* 0x2C */ f32 speed1;
    /* 0x30 */ f32 angle2;
    /* 0x34 */ f32 speed2;
    /* 0x38 */ f32 distance;
} SpotlightMem;

void func_8080047C_chspotlight(Actor* arg0);
void func_808007F4_chspotlight(Actor* arg0, f32 arg1);
s32 func_808008A4_chspotlight(Actor* arg0);
Actor* func_808008EC_chspotlight(Actor* arg0);

void func_80800210_chspotlight(Actor* arg0);
void func_80800518_chspotlight(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chspotlight(Actor* arg0);
s32 func_80800934_chspotlight(Actor* arg0, s32 msg, s32 arg2);

f32 D_80800990_chspotlight[2] = {8e+02f, 1.6e+03f};
s32 D_80800998_chspotlight[3] = {0, 0, 0};
s32 D_808009A4_chspotlight[3] = {192, 192, 192};
ActorData D_808009B0_chspotlight = {MARKER_2AF_SPOTLIGHT, PROP_34D_SPOTLIGHT, ASSET_755_MODEL_WW_SPOTLIGHT, 1, NULL, func_80800210_chspotlight, func_80105834, func_80800518_chspotlight,
    0, 0, 0.0f, 0, 0, {{2, 5120}}, NULL, NULL, 0x3C, 0, func_8080000C_chspotlight,
    actor_new, {{-32768, 1026}}, func_80800934_chspotlight, NULL};

ActorData* chspotlight_entrypoint_0(void)
{
    return &D_808009B0_chspotlight;
}
void func_8080000C_chspotlight(Actor* arg0) {
    SpotlightMem* mem;
    Actor* other;
    f32 tmp;
    f32 speed;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(mem->center, arg0->position);
    if (flag_getValue(FLAG_09C_WW_MR_PATCH_DEFEATED) || !func_808008EC_chspotlight(arg0)) {
        func_80101FDC(arg0, 5);
    } else if (func_808008A4_chspotlight(arg0)) {
        other = actorList_getFromMarker(arg0->unk3C);
        ml_vec3f_copy(mem->center, other->position);
        tmp = func_80102D78(arg0, other->position);
        arg0->unk54 = tmp;
        arg0->rotation[1] = tmp;
    }
    if ((s32)arg0->unk74_7 < 0x34) {
        mem->light = light_createNew();
        mem->yaw = arg0->rotation[1];
        mem->intensity = 0.0f;
        mem->unk24 = 0;
        func_800C8D4C(mem->light, D_80800990_chspotlight);
        light_setColors(mem->light, D_80800998_chspotlight);
        light_setPosition(mem->light, mem->center);
        func_800C8FE0(mem->light, 0);
    } else {
        mem->light = 0;
    }
    mem->angle1 = rand_fBounded(0.0f, 360.0f);
    speed = rand_fBounded(20.0f, 60.0f);
    if (rand_percentChance(0.5f)) {
        tmp = 1.0f;
    } else {
        tmp = -1.0f;
    }
    mem->speed1 = tmp * speed;
    mem->angle2 = rand_fBounded(0.0f, 360.0f);
    speed = rand_fBounded(20.0f, 60.0f);
    if (rand_percentChance(0.5f)) {
        tmp = 1.0f;
    } else {
        tmp = -1.0f;
    }
    mem->speed2 = tmp * speed;
    mem->distance = 525.0f;
}

void func_80800210_chspotlight(Actor* arg0) {
    SpotlightMem* mem;
    s32 pad;
    f32 intensity;

    mem = actor_getAdditionalMem(arg0, 0);
    _sudeflect_entrypoint_1(arg0->position, arg0->scale * 200.0f, 0.0f, arg0->scale * 125.0f, 10);
    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue((arg0->unk74_7 == 0x33) ? WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_2_FIRST_SPOTLIGHT_ON : WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_4_ALL_SPOTLIGHTS_ON)) {
            func_80101FDC(arg0, 2);
            mem->unk24 = 1;
            if (mem->light != 0) {
                func_800C8FE0(mem->light, 1);
            }
        }
        break;
    case 2:
        intensity = mem->intensity;
        intensity += 0.06f;
        if (1.0f < intensity) {
            mem->intensity = 1.0f;
            intensity = 1.0f;
            func_80101FDC(arg0, 3);
        } else {
            mem->intensity = intensity;
            if (intensity < 0.9f && rand_percentChance(0.6f)) {
                intensity *= rand_fBounded(0.25f, 0.5f);
                mem->unk24 = 0;
            } else {
                mem->unk24 = 1;
            }
        }
        func_808007F4_chspotlight(arg0, intensity);
        break;
    case 3:
        func_808007F4_chspotlight(arg0, 1.0f);
        break;
    case 4:
        func_80102B2C(arg0, time_getDelta() * 60.0f);
        func_80102B6C(arg0, time_getDelta() * 60.0f);
        if (func_80102CCC(arg0) && func_80102CA4(arg0)) {
            arg0->rotation[1] = mem->yaw;
            arg0->rotation[0] = 0.0f;
            func_80101FDC(arg0, 5);
        }
        break;
    }
}

void func_8080047C_chspotlight(Actor* arg0) {
    SpotlightMem* mem;
    BoneTransformList *camera;
    f32 rotation[3];
    f32 quat[4];

    mem = actor_getAdditionalMem(arg0, 0);
    camera = func_801040D0();
    actor_predrawMethod(arg0);
    modelRender_setBoneTransformList(camera);
    ml_vec3f_assign_value(rotation, arg0->rotation[0] + 90.0f, 0.0f, 0.0f);
    func_800D93A0(quat, rotation);
    boneTransformList_setBoneRotation(camera, 1, quat);
    modelRender_setAppendageVisibility(1, mem->unk24);
}

void func_80800518_chspotlight(Actor* arg0, GraphicsBuffers* arg1) {
    f32 rotation[3];

    func_80102780(arg0, rotation);
    rotation[0] = 0.0f;
    modelRender_setPreDrawCallback((void (*)(void *)) actor_sendPreDrawEvent, arg0);
    func_800DE448(arg0->position, rotation, arg0->scale, NULL, func_8010347C(arg0->unk0));
}

void func_80800580_chspotlight(Actor* arg0) {
    SpotlightMem* mem;
    Actor* other;
    f32 dt;

    mem = actor_getAdditionalMem(arg0, 0);
    other = actorList_getFromMarker(arg0->unk3C);
    dt = time_getDelta();
    mem->angle1 += mem->speed1 * dt;
    mem->angle2 += mem->speed2 * dt;
    mem->distance = SPOTLIGHT_DATA(other)->unk10 * 1500.0f;
}

void func_80800600_chspotlight(Actor* arg0, f32 arg1) {
    SpotlightMem* mem;
    s32 color[3];

    mem = actor_getAdditionalMem(arg0, 0);
    func_800EEC30(mem->center, -arg0->rotation[0], arg0->rotation[1], ml_vec3f_distance(arg0->position, mem->target));
    ml_vec3f_add(mem->center, arg0->position);
    if (mem->light != 0) {
        func_800F3214(color, D_80800998_chspotlight, D_808009A4_chspotlight, arg1);
        light_setColors(mem->light, color);
        light_setPosition(mem->light, mem->center);
    }
}

void func_808006B8_chspotlight(Actor* arg0) {
    SpotlightMem* mem;
    f32 range[2];
    Actor* other;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->light != 0) {
        other = actorList_getFromMarker(arg0->unk3C);
        range[0] = D_80800990_chspotlight[0] * ((f32*)other->actorData)[4];
        range[1] = D_80800990_chspotlight[1] * ((f32*)other->actorData)[4];
        func_800C8D4C(mem->light, range);
    }
}

void func_80800730_chspotlight(Actor* arg0) {
    f32 angles[2];
    SpotlightMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!flag_getValue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_0_ALL_PATCHES_BURST)) {
        if (event_sendToActorByMarker(arg0->unk3C, EVENT_06_GET_POSITION, 4)) {
            event_getVec3(mem->target);
        }
        if (flag_getValue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_4_ALL_SPOTLIGHTS_ON)) {
            ml_translateAngleDist_3D(mem->target, mem->angle1, mem->angle2, mem->distance);
        }
        func_800F18FC(arg0->position, mem->target, angles);
        arg0->unk50 = -angles[0];
        arg0->unk54 = angles[1];
        func_80102B2C(arg0, 2.0f);
        func_80102B6C(arg0, 2.0f);
    }
}

void func_808007F4_chspotlight(Actor* arg0, f32 arg1) {
    SpotlightMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!func_808008A4_chspotlight(arg0)) {
        func_80101FDC(arg0, 4);
        arg0->unk50 = 0.0f;
        arg0->unk54 = mem->yaw;
        mem->unk24 = 0;
        mem->intensity = 0.0f;
        if (mem->light != 0) {
            func_800C8FE0(mem->light, 0);
        }
    } else {
        func_80800580_chspotlight(arg0);
        func_80800730_chspotlight(arg0);
        func_80800600_chspotlight(arg0, arg1);
        func_808006B8_chspotlight(arg0);
    }
}

s32 func_808008A4_chspotlight(Actor* arg0) {
    if (arg0->unk3C == NULL) {
        return FALSE;
    }
    if (flag_getValue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_3_MR_PATCH_DEFEATED)) {
        return FALSE;
    }
    return TRUE;
}

Actor* func_808008EC_chspotlight(Actor* arg0) {
    Actor* found;

    found = _subaddiefind_entrypoint_0(arg0->position, PROP_13C_MR_PATCH, -1, 0);
    if (found != NULL) {
        arg0->unk3C = found->unk0;
    }
    return found;
}

s32 func_80800934_chspotlight(Actor* arg0, s32 msg, s32 arg2) {
    if (msg == EVENT_1F_ACTOR_PRE_DRAW) {
        func_8080047C_chspotlight(arg0);
        return TRUE;
    }
    return FALSE;
}
