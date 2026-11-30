#include "core1/n_audio/n_event.h"

void func_80026330(SeqPlayer* seqp, s32 tempo) {
    SeqEvent evt;

    evt.type = 7;
    evt.msg.tempo.status = 0xFF;
    evt.msg.tempo.type = 0x51;
    evt.msg.tempo.byte1 = (tempo & 0xFF0000) >> 16;
    evt.msg.tempo.byte2 = (tempo & 0xFF00) >> 8;
    evt.msg.tempo.byte3 = tempo & 0xFF;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
