#ifndef __GC_BOUNDDLL_H__
#define __GC_BOUNDDLL_H__

#include "common.h"
#include "core2/1E8D2C0.h"

typedef struct {
    /* 0x00 */ u32 unflagged_count : 23;
    /* 0x02 */ u32 unk2_0 : 1;
    /* 0x03 */ u32 flagged_count : 8;
    /* 0x04 */ f32 cx;
    /* 0x08 */ f32 cy;
    /* 0x0C */ f32 cz;
    /* 0x10 */ f32 radius_sq;
    /* 0x14 */ s32 key;
    /* 0x18 */ Unk800B42FCEntry run;
} BoundGroup;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ BoundGroup *groups;
} BoundList;

typedef struct {
    /* 0x00 */ BoundList lists[3];
    /* 0x18 */ u8 unk18[200];
    /* 0xE0 */ Unk800B42FC *pool;
} Bound;

void _gcboundDll_entrypoint_0(Bound *);
void _gcboundDll_entrypoint_1(Bound *);
void _gcboundDll_entrypoint_2(Bound *);
void _gcboundDll_entrypoint_3(Bound *, s32, Prop *, s32, s32, s32, s32, s32);
void _gcboundDll_entrypoint_4(Bound *, s32, Prop *, s32, s32, s32);
void _gcboundDll_entrypoint_5(Bound *, s32, Prop *, s32, s32, s32, s32);
void _gcboundDll_entrypoint_6(Bound *);
void _gcboundDll_entrypoint_7(Bound *);
void _gcboundDll_entrypoint_8(Bound *);

#endif
