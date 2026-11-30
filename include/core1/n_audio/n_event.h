#ifndef __CORE1_N_AUDIO_N_EVENT_H__
#define __CORE1_N_AUDIO_N_EVENT_H__

#include "core1/seqevent.h"
#include "core1/n_audio/n_link.h"
#include "core1/n_audio/n_synthesizer.h"
#include "core1/n_audio/n_env.h"

void n_alEvtqNew(ALEventQueue*, ALEventListItem*, s32);
s32 n_alEvtqNextEvent(ALEventQueue*, SeqEvent*);
void n_alEvtqPostEvent(ALEventQueue*, SeqEvent*, s32, s32);
void n_alEvtqFlushType(ALEventQueue*, s16);
void n_alSynAddSndPlayer(ALPlayer*);
void n_alSynAddSeqPlayer(ALPlayer*);
s32 n_alSynAllocVoice(SndHandle*, ALVoiceConfig*);

#endif
