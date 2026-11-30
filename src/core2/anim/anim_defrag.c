#include "core2/anim/anim_defrag.h"

// func_800ADCD0
void animMtxList_setBoneless(AnimMtxList** this_ptr, DbSkeleton* skeleton) {
    AnimMtxList* this;
    MtxF* start_ptr;
    MtxF* end_ptr;
    MtxF* i_ptr;

    this = *this_ptr;
    if (this->capacity < skeleton->count) {
        this = heap_realloc(this, skeleton->count * sizeof(MtxF) + sizeof(AnimMtxList));
        this->capacity = skeleton->count;
        *this_ptr = this;
    }
    this->count = skeleton->count;
    start_ptr = this->data;
    end_ptr = &start_ptr[this->count];
    mlMtxIdent();
    for (i_ptr = start_ptr; i_ptr < end_ptr; i_ptr++) {
        mlMtxGet(i_ptr);
    }
}

void func_800ADD80(s16 id, DbSkeleton* skeleton) {
    AnimMtxList* this;
    MtxF* start_ptr;
    MtxF* end_ptr;
    MtxF* i_ptr;

    this = func_800AE080(id);
    if (this->capacity < skeleton->count) {
        this = handle_realloc(id, skeleton->count * sizeof(MtxF) + sizeof(AnimMtxList));
        this->capacity = skeleton->count;
    }
    this->count = skeleton->count;
    start_ptr = this->data;
    end_ptr = &start_ptr[this->count];
    mlMtxIdent();
    for (i_ptr = start_ptr; i_ptr < end_ptr; i_ptr++) {
        mlMtxGet(i_ptr);
    }
}

// func_800ADE2C
MtxF* animMtxList_get(AnimMtxList* this, s32 index) {
    if (index == -1) {
        return &this->unk10;
    }
    return &this->data[index];
}

MtxF* func_800ADE50(AnimMtxList* this, DbSkeleton* skeleton, s32 id) {
    MtxF* i_ptr;
    MtxF* end_ptr;
    DbSkeletonBone* bone;

    bone = skeleton->bones;
    if (skeleton->count != this->count) {
        return NULL;
    }
    i_ptr = this->data;
    end_ptr = &i_ptr[this->count];
    for (; i_ptr < end_ptr; i_ptr++, bone++) {
        if (id == bone->id) {
            return i_ptr;
        }
    }
    return NULL;
}

void func_800ADEC4(AnimMtxList* this, DbSkeleton* skeleton, s32 id, MtxF* src) {
    MtxF* i_ptr;
    MtxF* end_ptr;
    DbSkeletonBone* bone;

    bone = skeleton->bones;
    if (skeleton->count == this->count) {
        i_ptr = this->data;
        end_ptr = &i_ptr[this->count];
        for (; i_ptr < end_ptr; i_ptr++, bone++) {
            if (id == bone->id) {
                func_800F293C(i_ptr, src);
            }
        }
    }
}

// func_800ADF5C
void animMtxList_free(AnimMtxList* this) {
    if (this->unk8 != NULL) {
        func_800E0A50(this->unk8);
    }
    heap_free(this);
}

// func_800ADF98
AnimMtxList* animMtxList_new(void) {
    AnimMtxList* this = heap_alloc(sizeof(AnimMtxList));

    this->count = 0;
    this->capacity = 0;
    this->unk8 = NULL;
    this->unkC = 0;
    mlMtxIdent();
    mlMtxGet(&this->unk10);
    return this;
}

void func_800ADFE0(s16 id) {
    AnimMtxList* this = func_800AE080(id);

    if (this->unkC != 0) {
        func_800E0A70(this->unkC);
    }
    handle_free(id);
}

s32 func_800AE020(void) {
    s16 id;
    AnimMtxList* this;

    id = handle_alloc(0, sizeof(AnimMtxList));
    this = func_800AE080(id);
    this->count = 0;
    this->capacity = 0;
    this->unk8 = NULL;
    this->unkC = 0;
    mlMtxIdent();
    mlMtxGet(&this->unk10);
    return id;
}

// Returns the list behind a handle, NULL for handle 0.
AnimMtxList* func_800AE080(s16 id) {
    if (id == 0) {
        return NULL;
    }
    return handle_getPointer(id);
}

// func_800AE0B8
s32 animMtxList_getLength(AnimMtxList* this) {
    if (this != NULL) {
        return this->count;
    }
    return 1;
}

// Returns the matrix count, 0 for NULL.
s32 func_800AE0D0(AnimMtxList* this) {
    if (this != NULL) {
        return this->count;
    }
    return 0;
}

// Returns the matrix count of a handle's list, 1 for handle 0.
s32 func_800AE0E8(s16 id) {
    if (id != 0) {
        return func_800AE080(id)->count;
    }
    return 1;
}

s32 func_800AE124(s16 id) {
    if (id != 0) {
        return func_800AE080(id)->count;
    }
    return 0;
}

// func_800AE160
void animMtxList_setBoned(AnimMtxList** this_ptr, DbSkeleton* skeleton, BoneTransformList* bones) {
    AnimMtxList* this;

    this = *this_ptr;
    if (this->capacity < skeleton->count) {
        this = heap_realloc(this, skeleton->count * sizeof(MtxF) + sizeof(AnimMtxList));
        this->capacity = skeleton->count;
        *this_ptr = this;
    }
    this->count = skeleton->count;
    func_800AE820(bones, skeleton, this->data, this->unk8);
}

void func_800AE1E8(s16 id, DbSkeleton* skeleton, BoneTransformList* bones) {
    AnimMtxList* this;
    Unkfunc_800E0960_1* model;

    this = func_800AE080(id);
    if (this->capacity < skeleton->count) {
        this = handle_realloc(id, skeleton->count * sizeof(MtxF) + sizeof(AnimMtxList));
        this->capacity = skeleton->count;
    }
    this->count = skeleton->count;
    model = (this->unkC != 0) ? func_800E0A28(this->unkC) : NULL;
    func_800AE820(bones, skeleton, this->data, model);
}

void func_800AE290(s16 id, DbSkeleton* skeleton, BoneTransformList* bones) {
    AnimMtxList* this;
    MtxF* start_ptr;
    f32 mtx[3][3];
    f32 rotation[4];
    f32 scale[3];
    f32 sp5C[3];
    MtxF* end_ptr;
    MtxF* i_ptr;
    DbSkeletonBone* bone;

    this = func_800AE080(id);
    if (this->capacity < skeleton->count) {
        this = handle_realloc(id, skeleton->count * sizeof(MtxF) + sizeof(AnimMtxList));
        this->capacity = skeleton->count;
    }
    this->count = skeleton->count;
    start_ptr = this->data;
    end_ptr = &start_ptr[this->count];
    bone = skeleton->bones;
    for (i_ptr = start_ptr; i_ptr < end_ptr; i_ptr++, bone++) {
        func_800DFB7C(bones, bone->id, rotation, scale, sp5C);
        if (bone->parent == -1) {
            mlMtxIdent();
        } else if (bone->parent + 1 != i_ptr - start_ptr) {
            mlMtxSet(&start_ptr[bone->parent]);
        }
        if (!func_800D9C4C(rotation)) {
            func_800D9CE8(rotation, mtx);
            func_80019BB8(mtx);
        }
        mlMtxGet(i_ptr);
    }
}

void func_800AE40C(s16 id, DbSkeleton* skeleton, BoneTransformList* bones) {
    AnimMtxList* this;
    MtxF* start_ptr;
    f32 mtx[3][3];
    f32 rotation[4];
    f32 scale[3];
    f32 sp5C[3];
    MtxF* end_ptr;
    MtxF* i_ptr;
    DbSkeletonBone* bone;

    this = func_800AE080(id);
    if (this->capacity < skeleton->count) {
        this = handle_realloc(id, skeleton->count * sizeof(MtxF) + sizeof(AnimMtxList));
        this->capacity = skeleton->count;
    }
    this->count = skeleton->count;
    start_ptr = this->data;
    end_ptr = &start_ptr[this->count];
    bone = skeleton->bones;
    for (i_ptr = start_ptr; i_ptr < end_ptr; i_ptr++, bone++) {
        func_800DFB7C(bones, bone->id, rotation, scale, sp5C);
        if (bone->parent == -1) {
            mlMtxIdent();
        } else if (bone->parent + 1 != i_ptr - start_ptr) {
            mlMtxSet(&start_ptr[bone->parent]);
        }
        if (!func_800D9C4C(rotation)) {
            func_800D9CE8(rotation, mtx);
            func_80019BB8(mtx);
        }
        mlMtxScale_xyz(scale[0], scale[1], scale[2]);
        mlMtxGet(i_ptr);
    }
}

void func_800AE598(AnimMtxList* this, Mtx** mtx) {
    func_80116684(&this->unk10, *mtx, this->count + 1);
    *mtx += this->count + 1;
}

// func_800AE5F0
AnimMtxList* animMtxList_defrag(AnimMtxList* this) {
    if (this->unk8 != NULL) {
        this->unk8 = func_800E0A98(this->unk8);
    }
    return defrag(this);
}

s32 func_800AE630(AnimMtxList* this, DbSkeleton* skeleton, s32 id, f32 arg3[3]) {
    MtxF* i_ptr;
    MtxF* end_ptr;
    DbSkeletonBone* bone;

    bone = skeleton->bones;
    if (skeleton->count != this->count) {
        return FALSE;
    }
    i_ptr = this->data;
    end_ptr = &i_ptr[this->count];
    for (; i_ptr < end_ptr; i_ptr++, bone++) {
        if (id == bone->id) {
            func_800F23D0(i_ptr, arg3, bone->position);
            return TRUE;
        }
    }
    return FALSE;
}

Unkfunc_800E0960_1* func_800AE6BC(AnimMtxList* this) {
    if (this->unkC != 0) {
        return func_800E0A28(this->unkC);
    }
    return this->unk8;
}

void func_800AE6FC(AnimMtxList* this, s16 arg1) {
    this->unkC = arg1;
}

s32 func_800AE708(AnimMtxList* src, DbSkeleton* src_skeleton, AnimMtxList** this_ptr, DbSkeleton* skeleton) {
    DbSkeletonBone* bone;
    DbSkeletonBone* end;
    MtxF* i_ptr;
    MtxF* mtx;

    if (animMtxList_getLength(src) == 0) {
        return FALSE;
    }
    if (src_skeleton->count < skeleton->count) {
        return FALSE;
    }
    if (src_skeleton->translationScale != skeleton->translationScale) {
        return FALSE;
    }
    animMtxList_setBoneless(this_ptr, skeleton);
    bone = skeleton->bones;
    end = &bone[skeleton->count];
    i_ptr = (*this_ptr)->data;
    for (; bone < end; bone++, i_ptr++) {
        mtx = func_800ADE50(src, src_skeleton, bone->id);
        if (mtx == NULL) {
            return FALSE;
        }
        func_800F293C(i_ptr, mtx);
    }
    return TRUE;
}
