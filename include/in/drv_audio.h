#ifndef __IN_DRV_AUDIO_H__
#define __IN_DRV_AUDIO_H__

#include "common.h"
#include "core2/1E691A0.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/1EB57A0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE92B0.h"

typedef struct {
    /* 0x00 */ u16 id;
    /* 0x04 */ s16* sfx;
} InDrvAudioEntry;

void _indrv_audio_entrypoint_0(Unk80132ED0*, s32, s32);

#endif
