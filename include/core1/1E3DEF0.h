#ifndef __CORE1_1E3DEF0_H__
#define __CORE1_1E3DEF0_H__

#include "core1/seqevent.h"
#include "core1/1E38970.h"
#include "core1/1E38AA0.h"
#include "core1/1E42810.h"

void n_alEvtqNew(ALEventQueue*, ALEventListItem*, s32);
s32 n_alEvtqNextEvent(ALEventQueue*, SeqEvent*);
void n_alEvtqPostEvent(ALEventQueue*, SeqEvent*, s32, s32);
void n_alEvtqFlushType(ALEventQueue*, s16);
void n_alSynAddSndPlayer(ALPlayer*);
void n_alSynAddSeqPlayer(ALPlayer*);
s32 n_alSynAllocVoice(SndHandle*, ALVoiceConfig*);

#endif
