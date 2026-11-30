#include "core1/n_audio/n_event.h"

void func_80025F20(SeqPlayer* seqp) {
    SeqEvent evt;

    evt.type = 15;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
