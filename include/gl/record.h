#ifndef __GL_RECORD_H__
#define __GL_RECORD_H__

#include "common.h"
#include "core2/assetcache.h"
#include "gc/sectionDll.h"

typedef struct {
    /* 0x00 */ u8 stick_x;
    /* 0x01 */ u8 stick_y;
    /* 0x02 */ u16 button;
    /* 0x04 */ u8 unk4;
} GlRecordInput;

typedef struct {
    /* 0x00 */ u32 size;
    /* 0x04 */ GlRecordInput inputs[1];
} GlRecordFile;

typedef struct {
    /* 0x00 */ GlRecordInput* inputs;
    /* 0x04 */ GlRecordFile* file;
    /* 0x08 */ s32 index;
    /* 0x0C */ s32 count;
    /* 0x10 */ GlRecordInput end;
} GlRecord;

s32 _glrecord_entrypoint_0(OSContPad*, s32*);
s32 glrecord_entrypoint_0(OSContPad*, s32*);
void glrecord_entrypoint_1(GlRecordInput*, u32, s32);
s32 glrecord_entrypoint_2(void);
void _glrecord_entrypoint_3(s32, s32);
void glrecord_entrypoint_3(s32, s32);
void _glrecord_entrypoint_4(void);
void glrecord_entrypoint_4(void);

#endif
