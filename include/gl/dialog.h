#ifndef __GL_DIALOG_H__
#define __GL_DIALOG_H__

#include "common.h"
#include "core2/asset.h"

typedef struct {
    /* 0x0 */ u8* text;
    /* 0x4 */ s32 assetId;
} GlDialogState;

s32 _gldialog_entrypoint_0(void);
int _gldialog_entrypoint_1(char *);
void _gldialog_entrypoint_2(void);
void _gldialog_entrypoint_3(void);

#endif
