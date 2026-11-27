#include <ultra64.h>
#include "memory.h"
#include "freelist.h"
#include "core2/1EB2840.h"

// D_8012C7E0
FreeList* sAnimTextureListCache;

typedef struct {
    s16 frame_size;
    s16 frame_cnt;
    f32 frame_rate;
} BKAnimTexture;

typedef struct {
    BKAnimTexture anim_texture_info[7];
    f32 current_frame[7];
} AnimTextureList;

// Returns list index.
AnimTextureList* func_800DB9D0(u8 index) {
    return (AnimTextureList*)freelist_at(sAnimTextureListCache, index);
}

// func_800DB9FC
s32 AnimTextureListCache_tryGetTextureOffset(u8 arg0, s32 arg1, s32* arg2) {
    AnimTextureList* temp_v0;

    temp_v0 = func_800DB9D0(arg0);
    if (temp_v0->anim_texture_info[arg1].frame_size != 0) {
        *arg2 = (s32)temp_v0->current_frame[arg1] * temp_v0->anim_texture_info[arg1].frame_size;
        return 1;
    }
    return 0;
}

// func_800DBA84
u8 AnimTextureListCache_newList(void) {
    AnimTextureList* var_v0;
    s32 ret;
    s32 i;
    if (sAnimTextureListCache == NULL) {
        sAnimTextureListCache = freelist_new(sizeof(AnimTextureList), 2);
    }
    var_v0 = freelist_next(&sAnimTextureListCache, &ret);

    for (i = 0; i < ARRLEN(var_v0->anim_texture_info); i++) {
        var_v0->anim_texture_info[i].frame_size = 0;
        var_v0->current_frame[i] = 0.0f;
    }

    return ret;
}

// func_800DBB24
void AnimTextureListCache_free(void) {
    if (sAnimTextureListCache != NULL) {
        freelist_free(sAnimTextureListCache);
        sAnimTextureListCache = NULL;
    }
}

// func_800DBB5C
void AnimTextureListCache_init(void) {
}

// func_800DBB64
void AnimTextureListCache_defrag(void) {
    if (sAnimTextureListCache != NULL) {
        sAnimTextureListCache = freelist_defrag(sAnimTextureListCache);
    }
}

// func_800DBB9C
void AnimTextureListCache_freeList(u8 arg0) {
    s32 used_count;
    if (sAnimTextureListCache != NULL) {
        freelist_erase(sAnimTextureListCache, arg0);
        used_count = freelist_used_count(sAnimTextureListCache);
        if (used_count == 0) {
            freelist_free(sAnimTextureListCache);
            sAnimTextureListCache = NULL;
        }
    }
}

// func_800DBBF8
void AnimTextureListCache_setAnimTextureList(u8 arg0, AnimTextureList* arg1) {
    AnimTextureList* var_v0 = func_800DB9D0(arg0);
    s32 i;
    rare_memcpy(var_v0, arg1, sizeof(var_v0->anim_texture_info));
    for (i = 0; i < ARRLEN(var_v0->anim_texture_info); i++) {
        var_v0->current_frame[i] = 0.0f;
    }
}

// func_800DBC68
void AnimTextureListCache_update(void) {
    s32 var_a1;
    s32 var_s1;
    f32 temp_f20;
    AnimTextureList* temp_v0;

    if (sAnimTextureListCache != NULL) {
        temp_f20 = time_getDelta();
        for (var_s1 = 1; var_s1 < freelist_capacity(sAnimTextureListCache); var_s1++) {
            if (freelist_is_element_alive(sAnimTextureListCache, var_s1) != 0) {
                temp_v0 = freelist_at(sAnimTextureListCache, var_s1);
                for (var_a1 = 0; var_a1 < ARRLEN(temp_v0->anim_texture_info); var_a1++) {
                    if (temp_v0->anim_texture_info[var_a1].frame_size) {
                        temp_v0->current_frame[var_a1] += temp_v0->anim_texture_info[var_a1].frame_rate * temp_f20;
                        if ((s32)temp_v0->current_frame[var_a1] >= temp_v0->anim_texture_info[var_a1].frame_cnt) {
                            temp_v0->current_frame[var_a1] -= temp_v0->anim_texture_info[var_a1].frame_cnt;
                        }
                    }
                }
            }
        }
    }
}

s32 func_800DBE28(u8 arg0, s32 arg1) {
    AnimTextureList* var_v0 = func_800DB9D0(arg0);
    return var_v0->anim_texture_info[arg1].frame_cnt;
}

void func_800DBE60(u8 arg0, s32 arg1, s32 arg2) {
    AnimTextureList* var_v0 = func_800DB9D0(arg0);
    var_v0->current_frame[arg1] = arg2;
}
