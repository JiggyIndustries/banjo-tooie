#ifndef __IN_DRV_AUDIO_H__
#define __IN_DRV_AUDIO_H__

#include "common.h"
#include "ba/activeplayer.h"
#include "core2/sfx/source.h"
#include "core2/flags_bitfield.h"
#include "core2/vec3farray.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/actorlist.h"
#include "core2/nc/camera_nodemanager.h"

typedef struct {
    /* 0x00 */ u16 id;
    /* 0x04 */ s16* sfx;
} InDrvAudioEntry;

void _indrv_audio_entrypoint_0(Unk80132ED0*, s32, s32);

#endif
