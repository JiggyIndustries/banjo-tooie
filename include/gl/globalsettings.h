#ifndef __GL_GLOBALSETTINGS_H__
#define __GL_GLOBALSETTINGS_H__

#include "common.h"
#include "core1/audio_manager.h"
#include "core1/vimgr.h"
#include "core1/heap.h"
#include "core2/flags_bitfield.h"
#include "gl/gamestore.h"
#include "gl/globaldata.h"

void glglobalsettings_entrypoint_0(void);
void glglobalsettings_entrypoint_1(void);
void _glglobalsettings_entrypoint_1(void);
s32 _glglobalsettings_entrypoint_2(void);
s32 glglobalsettings_entrypoint_2(void);
s32 _settings_isWideScreenEnabled(void);
void _glglobalsettings_entrypoint_4(s32);
s32 settings_isWideScreenEnabled(void);
void glglobalsettings_entrypoint_4(s32 enabled);
void _glglobalsettings_entrypoint_5(s32* x, s32* y);
void glglobalsettings_entrypoint_5(s32* x, s32* y);
void _glglobalsettings_entrypoint_6(s32 x, s32 y);
s32 _glglobalsettings_entrypoint_7(void);
void _glglobalsettings_entrypoint_8(s32);
void glglobalsettings_entrypoint_6(s32 x, s32 y);
s32 glglobalsettings_entrypoint_7(void);
void glglobalsettings_entrypoint_8(s32 mode);

#endif
