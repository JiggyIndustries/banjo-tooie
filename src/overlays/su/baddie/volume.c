#include "su/baddievolume.h"

s32 subaddievolume_entrypoint_0(Actor* actor, f32 out[][3], s32 perPart, s32 max, s32* cursor)
{
    MtxF mtx;
    s32 i;
    s32 count;
    AnimMtxList *model;
    VolumeSet* set;
    VolumeBox* boxes;
    VolumeCylinder* cylinders;
    VolumeSphere* spheres;
    s32 part;
    s32 total;
    f32 center[3];
    s32 k;
    s32 axis;
    f32 position[3];
    f32 rotation[3];
    VolumeCylinder* cylinder;
    s32 j;
    f32 radius;
    f32 cylPosition[3];
    f32 cylRotation[3];
    VolumeSphere* sphere;
    f32 sphPosition[3];
    VolumeBox* box;

    if (actor == NULL) {
        return 0;
    }
    if (!actor->unk7C_12) {
        return -1;
    }
    set = func_80103D98(actor->unk0);
    model = func_801040A8(actor);
    if (!model || set == NULL) {
        count = ml_min_i(perPart * 3, max);
        radius = func_80103F38(actor, center);
        for (i = 0; i < count; i++) {
            func_800EEC30(out[i], rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, 359.0f), radius);
            ml_vec3f_add(out[i], center);
        }
        return count;
    }
    boxes = set->boxes;
    cylinders = (VolumeCylinder*)&boxes[set->boxCount];
    spheres = (VolumeSphere*)&cylinders[set->cylinderCount];
    total = set->boxCount + set->cylinderCount + set->sphereCount;
    if (cursor != NULL) {
        part = *cursor;
    } else {
        part = 0;
    }
    if (part >= total) {
        part = 0;
    }
    mlMtxIdent();
    func_80019750(actor->position, func_801027F4(actor), actor->scale, NULL);
    mlMtxGet(&mtx);
    for (i = 0; i < max;) {
        if (cursor != NULL) {
            *cursor = part + 1;
        }
        if (part < set->boxCount) {
            box = &boxes[set->boxCount - part - 1];
            for (j = 0; j < perPart; j++) {
                ml_vec3s_to_vec3f(position, box->position);
                rotation[0] = box->rotation[0] * 2.0f;
                rotation[1] = box->rotation[1] * 2.0f;
                rotation[2] = box->rotation[2] * 2.0f;
                func_80019AA0(&mtx, animMtxList_get(model, box->bone));
                func_80019994(position, rotation);
                for (k = 0; k < 3; k++) {
                    out[i][k] = rand_fBounded(box->min[k], box->max[k]);
                }
                axis = rand_iBounded(0, 3);
                if (rand_percentChance(0.5f)) {
                    out[i][axis] = box->min[axis];
                } else {
                    out[i][axis] = box->max[axis];
                }
                mlMtx_apply_vec3f(out[i], out[i]);
                i++;
                if (i >= max) {
                    return i;
                }
                mlMtxPop();
            }
        } else if (part < set->boxCount + set->cylinderCount) {
            cylinder = &cylinders[set->boxCount + set->cylinderCount - part - 1];
            for (j = 0; j < perPart; j++) {
                ml_vec3s_to_vec3f(cylPosition, cylinder->position);
                cylRotation[0] = cylinder->rotation[0] * 2.0f;
                cylRotation[1] = cylinder->rotation[1] * 2.0f;
                cylRotation[2] = cylinder->rotation[2] * 2.0f;
                cylRotation[0] += 90.0f;
                func_80019AA0(&mtx, animMtxList_get(model, cylinder->bone));
                func_800198D4(cylPosition, cylRotation);
                ml_vec3f_getVecFromYaw(out[i], rand_fBounded(0.0f, 359.0f), cylinder->radius);
                out[i][1] = rand_fBounded(cylinder->height * -0.5f, cylinder->height * 0.5f);
                mlMtx_apply_vec3f(out[i], out[i]);
                i++;
                if (i >= max) {
                    return i;
                }
                mlMtxPop();
            }
        } else {
            sphere = &spheres[total - part - 1];
            for (j = 0; j < perPart; j++) {
                ml_vec3s_to_vec3f(sphPosition, sphere->position);
                func_80019AA0(&mtx, animMtxList_get(model, sphere->bone));
                mlMtxTranslate(sphPosition[0], sphPosition[1], sphPosition[2]);
                func_800EEC30(out[i], rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, 359.0f), sphere->radius);
                mlMtx_apply_vec3f(out[i], out[i]);
                i++;
                if (i >= max) {
                    return i;
                }
                mlMtxPop();
            }
        }
        part++;
        if (part >= total) {
            part = 0;
        }
    }
    return i;
}
