#ifndef __CORE1_MUSICSTEP_H__
#define __CORE1_MUSICSTEP_H__

#include "common.h"
#include "core2/demo.h"
#include "core1/vimgr.h"
#include "core1/joy.h"
#include "core1/audio_instruments.h"
#include "core1/n_audio/n_cspgettempo.h"
#include "core1/n_audio/chanfade.h"
#include "core1/n_audio/n_cspsettempo.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "core2/mlscalar.h"
#include "threads.h"

void func_80017850(s32);
void func_80017864(void);
s32 func_800178C4(s32, s32, f32);
s32 func_80017D74(s32, s32, f32);
void func_80017EC0(s32);
#endif
