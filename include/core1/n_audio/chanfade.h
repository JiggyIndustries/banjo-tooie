#ifndef __CORE1_N_AUDIO_CHANFADE_H__
#define __CORE1_N_AUDIO_CHANFADE_H__

#include "common.h"

struct SeqPlayer;

void chanFade_reset(struct SeqPlayer *);
void chanFade_fadeTo(struct SeqPlayer *, s32, u8, s32);
void chanFade_setLevel(struct SeqPlayer *, s32, u8);

#endif
