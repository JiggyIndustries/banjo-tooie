#ifndef __CORE2_ANIM_ANIMTEXTURECACHE_H__
#define __CORE2_ANIM_ANIMTEXTURECACHE_H__

#include "common.h"

typedef struct {
	s16 frame_size;
	s16 frame_cnt;
	f32 frame_rate;
} BKAnimTexture;

typedef struct {
	BKAnimTexture anim_texture_info[7];
	f32 current_frame[7];
} AnimTextureList;

s32 AnimTextureListCache_tryGetTextureOffset(u8, s32, s32*);
u8 AnimTextureListCache_newList(void);
void AnimTextureListCache_free(void);
void AnimTextureListCache_init(void);
void AnimTextureListCache_defrag(void);
void AnimTextureListCache_freeList(u8);
void AnimTextureListCache_setAnimTextureList(u8, AnimTextureList*);
void AnimTextureListCache_update(void);
s32 func_800DBE28(u8, s32);
void func_800DBE60(u8, s32, s32);

#endif
