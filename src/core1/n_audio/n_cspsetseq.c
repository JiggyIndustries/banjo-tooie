#include "core1/n_audio/n_event.h"

void func_80025E80(SeqPlayer* seqp, Seq *seq) {
    SeqEvent evt;

    evt.type = 13;
    evt.msg.seq = seq;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}

void func_80025ED0(SeqPlayer* seqp, s16 vol) {
    SeqEvent evt;

    evt.type = 10;
    evt.msg.vol = vol;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}

void func_80025F20(SeqPlayer* seqp) {
    SeqEvent evt;

    evt.type = 15;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
