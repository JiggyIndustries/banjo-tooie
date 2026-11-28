#include "su/baddieskeleton.h"

s32 subaddieskeleton_entrypoint_0(Actor* arg0, s32 bone, f32 out[3])
{
    f32 offset[3];
    AnimMtxList *model;

    model = func_801040A8(arg0);
    if (func_800AE0D0(model)) {
        if (func_800AE630(model, modelbin_getSkeleton(actor_getModel(arg0->unk0)), bone, offset)) {
            ml_vec3f_apply_scale(offset, arg0->scale);
            func_800EF5A0(offset, arg0->rotation, offset[0], offset[1], offset[2]);
            ml_vec3f_sum(out, offset, arg0->position);
            return TRUE;
        }
    } else if (_dbskeleton_entrypoint_2(modelbin_getSkeleton(actor_getModel(arg0->unk0)), bone, offset)) {
        ml_vec3f_apply_scale(offset, arg0->scale);
        func_800EF5A0(offset, arg0->rotation, offset[0], offset[1], offset[2]);
        ml_vec3f_sum(out, offset, arg0->position);
        return TRUE;
    }
    return FALSE;
}

void subaddieskeleton_entrypoint_1(Actor* arg0, s32 bone, f32 out[3])
{
    func_800DBEFC(arg0->unk0->unk4, bone, out);
}

s32 subaddieskeleton_entrypoint_2(Unk80132ED0* marker, s32 bone, f32 out[3])
{
    Actor* actor;
    UNKfunc_800DBEB0_ARG0 *bones;

    actor = actorList_getFromMarker(marker);
    if (actor->unk7C_12) {
        bones = subaddieskeleton_entrypoint_4(actor);
        if (bones) {
            func_800DBEFC(bones, bone, out);
            return TRUE;
        }
    }
    return FALSE;
}

s32 subaddieskeleton_entrypoint_3(Unk80132ED0* marker, s32 bone, f32 out[3])
{
    Actor* actor;
    UNKfunc_800DBEB0_ARG0 *bones;

    actor = actorList_getFromMarker(marker);
    if (actor->unk7C_12) {
        bones = subaddieskeleton_entrypoint_4(actor);
        if (bones) {
            func_800DBEFC(bones, bone, out);
            return TRUE;
        }
    }
    ml_vec3f_copy(out, actor->position);
    return FALSE;
}

UNKfunc_800DBEB0_ARG0 *subaddieskeleton_entrypoint_4(Actor* arg0)
{
    UNKfunc_800DBEB0_ARG0 *bones;

    if (arg0->unk0->unk4) {
        return arg0->unk0->unk4;
    }
    if (func_80102F74(arg0, 2)) {
        bones = func_80104130();
    } else {
        bones = NULL;
    }
    return bones;
}
