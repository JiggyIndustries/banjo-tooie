#include "core1/n_audio/n_event.h"

void func_80025E80(SeqPlayer* seqp, Seq *seq) {
    SeqEvent evt;

    evt.type = 13;
    evt.msg.seq = seq;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
