#ifndef __CORE1_N_AUDIO_N_CSQ_H__
#define __CORE1_N_AUDIO_N_CSQ_H__

#include "common.h"
#include "core1/seqevent.h"

void n_alCSeqNew(Seq*, u8*);
void n_alCSeqNextEvent(Seq*, SeqEvent*, s32);
s32 n_alCSeqGetTicks(Seq*);

#endif
