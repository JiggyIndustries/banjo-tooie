#ifndef __GC_DIALOG_DLL_H__
#define __GC_DIALOG_DLL_H__

#include "common.h"
#include "core2/1EC8070.h"

typedef void (*DialogCallback)(Unk80132ED0 *, s32, s32);
typedef s32 (*DialogValueCallback)(Unk80132ED0 *, s32, s32);

typedef struct {
    /* 0x0 */ s16 command;
    /* 0x2 */ s16 pad2;
    /* 0x4 */ char *text;
} DialogLine;

typedef struct {
    /* 0x0 */ u8 available : 2;
    /* 0x0 */ u8 busy : 2;
    /* 0x0 */ u8 unk0_0 : 4;
} DialogBoxFlags;

typedef struct {
    /* 0x00 */ s16 text_id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ f32 position[3];
    /* 0x10 */ Unk80132ED0 *caller;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ s32 caller_id;
    /* 0x1C */ DialogCallback end_callback;
    /* 0x20 */ DialogCallback event_callback;
    /* 0x24 */ DialogValueCallback value_callback;
    /* 0x28 */ s32 player;
} DialogQueueEntry;

typedef struct {
    /* 0x000 */ char output[0x100];
    /* 0x100 */ u8 *asset;
    /* 0x104 */ DialogLine *lines[2];
    /* 0x10C */ char *text[2];
    /* 0x114 */ u8 count[2];
    /* 0x116 */ u8 index[2];
    /* 0x118 */ s16 command[2];
    /* 0x11C */ DialogBoxFlags box_flags[2];
    /* 0x11E */ u8 pad11E[2];
    /* 0x120 */ struct ZoomBox *box[2];
    /* 0x128 */ s16 zoomboxYPosition[2];
    /* 0x12C */ struct ZoomBox *unk12C;
    /* 0x130 */ char unk130[0x28];
    /* 0x158 */ s8 unk158;
    /* 0x159 */ u8 unk159;
    /* 0x15A */ u16 flags;
    /* 0x15C */ u32 state : 8;
    /* 0x15D */ u32 total : 8;
    /* 0x15E */ u16 selected : 1;
    /* 0x15E */ u16 opening : 1;
    /* 0x15E */ u16 queueZoomboxYPositionModify : 1;
    /* 0x15E */ u16 zoomboxYPositionIndexDecremented : 1;
    /* 0x15E */ u16 unk15E_3 : 1;
    /* 0x15E */ u16 unk15E_2 : 1;
    /* 0x15E */ u16 value_count : 2;
    /* 0x15F */ u8 opened : 2;
    /* 0x15F */ u8 kept : 2;
    /* 0x15F */ u8 closed : 2;
    /* 0x15F */ u8 pending : 2;
    /* 0x160 */ s8 confirmed;
    /* 0x161 */ u8 queue_count : 4;
    /* 0x161 */ u8 queue_first : 4;
    /* 0x162 */ s16 text_id;
    /* 0x164 */ s16 last_text_id;
    /* 0x166 */ s8 yPositionModifierIndex;
    /* 0x167 */ u8 unk167;
    /* 0x168 */ Unk80132ED0 *caller;
    /* 0x16C */ s32 caller_id;
    /* 0x170 */ DialogCallback end_callback;
    /* 0x174 */ DialogCallback event_callback;
    /* 0x178 */ DialogValueCallback value_callback;
    /* 0x17C */ s32 player;
    /* 0x180 */ u8 unk180;
    /* 0x181 */ u8 pad181[3];
    /* 0x184 */ DialogQueueEntry queue[4];
} DialogExec;

void _gcdialogDll_entrypoint_0(DialogExec*);

#endif
