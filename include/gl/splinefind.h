#ifndef __GL_SPLINEFIND_H__
#define __GL_SPLINEFIND_H__

#include "common.h"
#include "core1/1E32FE0.h"
#include "core2/1EAF950.h"
#include "core2/1EC8070.h"
#include "gc/cubesearch.h"

typedef struct {
    /* 0x00 */ s32 in_use : 1;
    /* 0x00 */ s32 is_prop : 1;
    /* 0x02 */ s16 unk2[3];
    /* 0x08 */ Unk80132ED0 *handle;
} Unk8012C014Entry;

typedef struct GlSplines {
    /* 0x000 */ u8 counters[0x80];
    /* 0x080 */ u8 counter_init[0x80];
    /* 0x100 */ Unk80132ED0 *actors[0x21];
    /* 0x184 */ s16 path_list; // handle of the path handles
    /* 0x186 */ s16 node_list; // handle of the node handles
    /* 0x188 */ s32 path_count;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ f32 time;
    /* 0x194 */ f32 prev_time;
    /* 0x198 */ s32 script_asset;
    /* 0x19C */ s32 *script_offsets;
    /* 0x1A0 */ s32 script_count;
    /* 0x1A4 */ Unk8012C014Entry *slots;
    /* 0x1A8 */ u8 unk1A8;
} GlSplines;

typedef struct {
    /* 0x00 */ u8 pad0[0x2];
    /* 0x02 */ u8 count;
    /* 0x03 */ u8 pad3[0x11];
    /* 0x14 */ f32 points[1][3];
} GlSpline;

s32 _glsplinefind_entrypoint_0(s32, f32*);
s32 _glsplinefind_entrypoint_1(s32);
s32 glsplinefind_entrypoint_2(s32[3]);
s32 _glsplinefind_entrypoint_2(s32[3]);
s32 glsplinefind_entrypoint_3(f32[3]);
s32 _glsplinefind_entrypoint_3(f32*);
s32 _glsplinefind_entrypoint_4(s32[3], s32[3]);

#endif
