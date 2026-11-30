#ifndef __CORE1_N_AUDIO_N_SYNSETFXPARAM_H__
#define __CORE1_N_AUDIO_N_SYNSETFXPARAM_H__

#include "common.h"
#include "core1/seqevent.h"
#include "core1/n_audio/n_link.h"
#include "core1/n_audio/n_synthesizer.h"
#include "core1/n_audio/n_event.h"
#include "core1/n_audio/n_synsetvol.h"
#include "core1/n_audio/n_reverb.h"
#include "core1/n_audio/n_env.h"
#include "core1/n_audio/n_synsetpriority.h"
#include "core2/1EC2350.h"

void n_alSynSetFXParam(ReverbFx *, s16, s32 *);
void n_alSynSetFilterParam(PoleFilter*, s16, s32 *);

#endif
