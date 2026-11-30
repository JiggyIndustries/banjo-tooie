#include "core1/n_audio/n_event.h"

void func_80025ED0(SeqPlayer* seqp, s16 vol) {
    SeqEvent evt;

    evt.type = 10;
    evt.msg.vol = vol;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
