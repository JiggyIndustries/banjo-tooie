#include "core1/n_audio/n_event.h"

void func_80024E90(SeqPlayer* seqp) {
    SeqEvent evt;

    evt.type = 0x11;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
