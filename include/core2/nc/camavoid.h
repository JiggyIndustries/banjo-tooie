#ifndef __CORE2_NC_CAMAVOID_H__
#define __CORE2_NC_CAMAVOID_H__

#include "common.h"
#include "nc/dyncam.h"

// Camera component 10, for wall avoidance (size 0x80, see func_80112E90).
typedef struct DynCamAvoid {
    /* 0x00 */ f32 last_pos[3];
    /* 0x0C */ s16 blocked_count;
    /* 0x0E */ s16 blocked_frames;
    /* 0x10 */ s32 search_mode;
    /* 0x14 */ u8 disabled;
    /* 0x15 */ u8 pad15[0x3];
    /* 0x18 */ s32 unk18[4];
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u8 probe_id[4];
    /* 0x38 */ s8 probe_result[4];
    /* 0x3C */ s32 streak[4];
    /* 0x4C */ f32 unk4C[4][3];
    /* 0x7C */ s32 direction;
} DynCamAvoid;

void func_8011347C(DynCam *);
void func_8011396C(DynCam *, s32);

#endif
