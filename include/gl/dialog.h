#ifndef __GL_DIALOG_H__
#define __GL_DIALOG_H__

#include "common.h"
#include "core2/1EAF950.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ u8* text;
    /* 0x24 */ s32 assetId;
} GlDialogState;

s32 _gldialog_entrypoint_0();
int _gldialog_entrypoint_1();
void _gldialog_entrypoint_2(void);
void _gldialog_entrypoint_3(void);

#endif
