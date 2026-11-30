#include "core2/anim/animationfile.h"

void func_800E0050(AnimationFileBin* this, f32 progress, s32 bone_id, f32 out[3][3]) {
    s32 i;
    s32 found;
    s32 index;
    f32 frame;
    AnimationFileElement* element;

    frame = func_800E0414(this, progress);
    out[0][0] = out[0][1] = out[0][2] = 0.0f;
    out[1][0] = out[1][1] = out[1][2] = 1.0f;
    out[2][0] = out[2][1] = out[2][2] = 0.0f;
    found = FALSE;
    element = (AnimationFileElement *) this->elements;
    for (i = 0; i < this->element_count; i++) {
        index = element->unk0_3;
        if (element->bone_id != bone_id) {
            if (found) {
                return;
            }
        } else {
            found = TRUE;
            if (index >= 9) {
                index -= 9;
            }
            out[0][index] = func_800E04C0(element, frame, 0);
        }
        element = (AnimationFileElement*)(element->data + element->data_count);
    }
}

// func_800E0170
void animationfilebin_getBoneTransformList(AnimationFileBin* this, f32 progress, s32 arg2, struct BoneTransformList *arg3) {
    s32 bone_id;
    s32 i;
    s32 index;
    s32 offset;
    f32 frame;
    AnimationFileElement* element;
    s32 pad;
    f32 sp68[3][3];
    s32 pad2[2];

    frame = func_800E0414(this, progress);
    if (arg2) {
        offset = this->unk2 - this->unk0;
    } else {
        offset = 0;
    }
    element = (AnimationFileElement *) this->elements;
    bone_id = 0;
    for (i = 0; i < this->element_count; i++) {
        if (element->bone_id != bone_id) {
            if (bone_id != 0) {
                func_800E084C(arg3, sp68, bone_id);
            }
            bone_id = element->bone_id;
            sp68[0][0] = sp68[0][1] = sp68[0][2] = 0.0f;
            sp68[1][0] = sp68[1][1] = sp68[1][2] = 1.0f;
            sp68[2][0] = sp68[2][1] = sp68[2][2] = 0.0f;
        }
        index = element->unk0_3;
        if (index >= 9) {
            index -= 9;
        }
        sp68[0][index] = func_800E04C0(element, frame, offset);
        element = (AnimationFileElement*)(element->data + element->data_count);
    }
    func_800E084C(arg3, sp68, bone_id);
}

void func_800E02F8(AnimationFileBin* this, f32 progress, s32 arg2, s32 min_bone, s32 max_bone, f32* out) {
    s32 i;
    s32 count;
    s32 offset;
    f32 frame;
    AnimationFileElement* element;

    frame = func_800E0414(this, progress);
    count = 0;
    if (arg2) {
        offset = this->unk2 - this->unk0;
    } else {
        offset = 0;
    }
    element = (AnimationFileElement *) this->elements;
    for (i = 0; i < this->element_count; i++) {
        if (element->bone_id >= min_bone && element->bone_id <= max_bone && element->unk0_3 == 7) {
            out[count] = func_800E04C0(element, frame, offset);
            count++;
        }
        element = (AnimationFileElement*)(element->data + element->data_count);
    }
}

f32 func_800E0414(AnimationFileBin* this, f32 arg1) {
    return this->unk0 + arg1 * (this->unk2 - this->unk0);
}

s32 func_800E0440(AnimationFileBin* this) {
    return this->unk2;
}

s32 func_800E0448(AnimationFileBin* this) {
    return this->unk0;
}

s32 func_800E0450(AnimationFileBin* this) {
    return this->unk2 - this->unk0 + 1;
}

// func_800E0464
s32 animationfilebin_getElementCount(AnimationFileBin* this) {
    return this->element_count;
}

f32 func_800E046C(AnimationFileBin* this, s32 arg1) {
    if (arg1 == this->unk2) {
        return 0.999999f;
    }
    return (f32)(arg1 - this->unk0) / (f32)(this->unk2 - this->unk0);
}

void func_800E04AC(s16 arg0) {
}
