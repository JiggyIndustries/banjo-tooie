#include "core2/anim/bonetransformlist.h"

// func_800DFAD0
void boneTransformList_reset(BoneTransformList* this)
{
    BoneTransform* end_ptr;
    BoneTransform* i_ptr;

    i_ptr = this->ptr;
    end_ptr = i_ptr + this->count;
    for (; i_ptr < end_ptr; i_ptr++) {
        i_ptr->rotation[0] = i_ptr->rotation[1] = i_ptr->rotation[2] = 0.0f;
        i_ptr->rotation[3] = 1.0f;
        i_ptr->scale[0] = i_ptr->scale[1] = i_ptr->scale[2] = 1;
        i_ptr->translation[0] = i_ptr->translation[1] = i_ptr->translation[2] = 0.0f;
    }
}

// func_800DFB40
void boneTransformList_getBoneRotation(BoneTransformList* this, s32 bone_id, f32 arg2[4])
{
    func_800D9600(arg2, this->ptr[bone_id].rotation);
}

// Copies rotation, scale and translation of a bone to the three outputs.
void func_800DFB7C(BoneTransformList* this, s32 bone_id, f32 arg2[4], f32 scale[3], f32 arg4[3])
{
    volatile s32 unk_0; // Matching: unused volatile local, needed for the match.
    BoneTransform* bone;
    void* base_or_out; // Matching: reused for the pose base and the translation output.
    base_or_out = this->ptr;
    bone = (BoneTransform*)base_or_out + bone_id;
    func_800D9600(arg2, bone->rotation);
    base_or_out = arg4;
    ml_vec3f_copy(scale, bone->scale);
    ml_vec3f_copy(base_or_out, bone->translation);
}

// func_800DFBE0
void boneTransformList_getBoneScale(BoneTransformList* this, s32 bone_id, f32 scale[3])
{
    ml_vec3f_copy(scale, this->ptr[bone_id].scale);
}

// func_800DFC20
void boneTransformList_getBoneTranslation(BoneTransformList* this, s32 bone_id, f32 arg2[3])
{
    ml_vec3f_copy(arg2, this->ptr[bone_id].translation);
}

// func_800DFC60
void boneTransformList_free(void* arg0) 
{
    heap_free(arg0);
}

// func_800DFC80
BoneTransformList* boneTransformList_new(void)
{
    BoneTransformList* list;

    list = heap_alloc(sizeof(BoneTransformList) + 0x6D * sizeof(BoneTransform));
    list->ptr = (BoneTransform*)(list + 1);
    list->count = 0x6D;
    boneTransformList_reset(list);
    return list;
}

void func_800DFCC0(s16 arg0)
{
    handle_free(arg0);
}

BoneTransformList* func_800DFCE8(s16 arg0)
{
    return handle_getPointer(arg0);
}

s16 func_800DFD10(void)
{
    s16 handle;
    BoneTransformList* list;

    handle = handle_alloc(1, sizeof(BoneTransformList) + 0x6D * sizeof(BoneTransform));
    list = handle_getPointer(handle);
    list->ptr = (BoneTransform*)(list + 1);
    list->count = 0x6D;
    boneTransformList_reset(list);
    return handle;
}

// func_800DFD64
void boneTransformList_interpolate(BoneTransformList* this, BoneTransformList* start_xform_list, BoneTransformList* end_xform_list, f32 arg3)
{
    BoneTransform* end_ptr;
    BoneTransform* i_xform;
    BoneTransform* start_xform;
    BoneTransform* end_xform;

    i_xform = this->ptr;
    start_xform = start_xform_list->ptr;
    end_xform = end_xform_list->ptr;
    end_ptr = i_xform + this->count;
    for (; i_xform < end_ptr; i_xform++, start_xform++, end_xform++) {
        if (func_800D97E8(start_xform->rotation, end_xform->rotation)) {
            func_800D9600(i_xform->rotation, start_xform->rotation);
        } else {
            func_800D9AD4(i_xform->rotation, start_xform->rotation, end_xform->rotation, arg3);
        }
        i_xform->scale[0] = start_xform->scale[0] + ((end_xform->scale[0] - start_xform->scale[0]) * arg3);
        i_xform->scale[1] = start_xform->scale[1] + ((end_xform->scale[1] - start_xform->scale[1]) * arg3);
        i_xform->scale[2] = start_xform->scale[2] + ((end_xform->scale[2] - start_xform->scale[2]) * arg3);
        i_xform->translation[0] = start_xform->translation[0] + ((end_xform->translation[0] - start_xform->translation[0]) * arg3);
        i_xform->translation[1] = start_xform->translation[1] + ((end_xform->translation[1] - start_xform->translation[1]) * arg3);
        i_xform->translation[2] = start_xform->translation[2] + ((end_xform->translation[2] - start_xform->translation[2]) * arg3);
    }
}

void func_800DFEA8(BoneTransformList* this, BoneTransformList* dst)
{
    BoneTransform* i_ptr;
    BoneTransform* end_ptr;
    BoneTransform* dst_ptr;

    i_ptr = this->ptr;
    dst_ptr = dst->ptr;
    end_ptr = i_ptr + this->count;
    for (; i_ptr < end_ptr; i_ptr++, dst_ptr++) {
        func_800D9600(dst_ptr->rotation, i_ptr->rotation);
        ml_vec3f_copy(dst_ptr->scale, i_ptr->scale);
        ml_vec3f_copy(dst_ptr->translation, i_ptr->translation);
    }
}

// func_800DFF2C
void boneTransformList_setBoneRotation(BoneTransformList* this, s32 bone_id, f32 arg2[4])
{
    func_800D9600(this->ptr[bone_id].rotation, arg2);
}

// func_800DFF64
void boneTransformList_setBoneScale(BoneTransformList* this, s32 bone_id, f32 scale[3])
{
    ml_vec3f_copy(this->ptr[bone_id].scale, scale);
}

// Sets the translation of a bone.
// func_800DFFA0
void boneTransformList_setBoneTranslation(BoneTransformList* pose, s32 index, f32* translation)
{
    unsigned int bone_index;
    bone_index = index;
    ml_vec3f_copy(pose->ptr[bone_index].translation, translation);
}

void func_800DFFDC(BoneTransformList* this, s32 bone_id, f32 arg2[3])
{
    f32 sp18[4];

    func_800D93A0(sp18, arg2);
    boneTransformList_setBoneRotation(this, bone_id, sp18);
}

// func_800E0018
BoneTransformList* boneTransformList_defrag(BoneTransformList* this)
{
    BoneTransformList* list;

    list = defrag(this);
    list->ptr = (BoneTransform*)(list + 1);
    return list;
}

void func_800E0040(BoneTransformList* this)
{
    this->ptr = (BoneTransform*)(this + 1);
}
