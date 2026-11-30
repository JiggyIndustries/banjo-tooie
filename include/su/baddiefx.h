#ifndef __SU_BADDIE_FX_H__
#define __SU_BADDIE_FX_H__

#include "common.h"
#include "core1/trig.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/time.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/actormodel.h"
#include "core2/baddiemem.h"
#include "core2/actorcollision.h"
#include "su/baddieaudioloop.h"
#include "su/baddieskeleton.h"

typedef struct su_baddie_fx_sound_s {
    /* 0x0 */ f32 position[3]; // nearest source to the player
    /* 0xC */ u8 handle;
    /* 0xD */ u8 positionSet;
    /* 0xE */ s16 users;
} SuBaddieFxSound;

typedef struct {
    /* 0x0 */ s32 yawA : 15;
    /* 0x0 */ s32 yawB : 15;
    /* 0x0 */ u32 active : 2;
    /* 0x4 */ s16 phaseA;     // 8.8 fixed point
    /* 0x6 */ s16 phaseB;
} SuBaddieFx;

void _subaddiefx_entrypoint_0(Actor*, s32, SuBaddieFx*);
void _subaddiefx_entrypoint_1(Actor*, SuBaddieFx*);

#endif
