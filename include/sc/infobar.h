#ifndef __SC_INFOBAR_H__
#define __SC_INFOBAR_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "core2/1EC2350.h"
#include "fx/dialog.h"

typedef struct {
    /* 0x00 */ s16 asset;
    /* 0x02 */ s8 x;
    /* 0x03 */ s8 y;
    /* 0x04 */ s16 scale;
    /* 0x06 */ u16 flip : 1;
    /* 0x06 */ s32 unk6 : 15;
    /* 0x08 */ void* unk8;
} InfobarIcon;

typedef struct {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 nextState;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 icon;
    /* 0x06 */ s16 nextIcon;
    /* 0x08 */ s16 width;
    /* 0x0A */ u8 unkA;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 progress;
    /* 0x18 */ f32 speed;
    /* 0x1C */ s32 type;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s16 nextUnk20;
    /* 0x2E */ s16 nextUnk24;
    /* 0x30 */ s16 nextType;
    /* 0x32 */ u8 unk32;
} Infobar;

typedef struct {
    /* 0x00 */ void (*draw)(GraphicsBuffers*, Infobar*, s32, s32);
    /* 0x04 */ s32 (*getWidth)(Infobar*);
    /* 0x08 */ f32 scale;
} InfobarType;

void scinfobar_entrypoint_3(Infobar* infobar, s32 type);
void scinfobar_entrypoint_8(Infobar* infobar, s32 arg1);
void scinfobar_entrypoint_9(Infobar* infobar, s32 arg1);
void scinfobar_entrypoint_10(Infobar* infobar, s32 width);

Infobar* _scinfobar_entrypoint_0(s32, s32, s32);
void _scinfobar_entrypoint_1(Infobar*);
void _scinfobar_entrypoint_2(Infobar*);
void _scinfobar_entrypoint_3(Infobar*, s32);
void _scinfobar_entrypoint_4(Infobar*, s32);
void _scinfobar_entrypoint_5(Infobar*, s32);
void _scinfobar_entrypoint_6(Infobar*, s32);
s32 _scinfobar_entrypoint_7(Infobar*, s32);
void _scinfobar_entrypoint_8(Infobar*, s32);
void _scinfobar_entrypoint_9(Infobar*, s32);
s32 _scinfobar_entrypoint_11(Infobar*);
s32 _scinfobar_entrypoint_14(Infobar*);
u8 _scinfobar_entrypoint_15(Infobar*);
s16 _scinfobar_entrypoint_16(Infobar*);
u8 _scinfobar_entrypoint_17(Infobar*);
f32 _scinfobar_entrypoint_18(Infobar*);
s32 _scinfobar_entrypoint_19(Infobar*);
s32 _scinfobar_entrypoint_20(Infobar*);
s32 _scinfobar_entrypoint_21(Infobar*);
s32 _scinfobar_entrypoint_22(Infobar*);
s32 _scinfobar_entrypoint_23(Infobar*);
void _scinfobar_entrypoint_24(GraphicsBuffers*, Infobar*, s32, s32);


#endif
