#include "core1/n_audio/n_event.h"

void func_80025F70(SeqPlayer* seqp, u8 chan, u8 value) {
    SeqEvent evt;

    evt.type = 2;
    evt.msg.ctl.ticks = 0;
    evt.msg.ctl.status = 0xB0;
    evt.msg.ctl.chan = chan;
    evt.msg.ctl.ctrl = 0x5B;
    evt.msg.ctl.value = value;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
