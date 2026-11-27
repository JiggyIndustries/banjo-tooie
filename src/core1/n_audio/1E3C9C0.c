#include "core1/1E3DEF0.h"

void func_80024E90(SeqPlayer* seqp) {
    SeqEvent evt;

    evt.type = 0x11;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
