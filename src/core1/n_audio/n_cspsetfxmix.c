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

void func_80025FE0(SeqPlayer* seqp, f32 a, f32 b) {
    SeqEvent evt;

    evt.type = 0x18;
    evt.msg.pair.a = a;
    evt.msg.pair.b = b;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}

void func_8002603C(SeqPlayer* seqp, u8 chan, u8 value) {
    SeqEvent evt;

    evt.type = 2;
    evt.msg.ctl.ticks = 0;
    evt.msg.ctl.status = 0xB0;
    evt.msg.ctl.chan = chan;
    evt.msg.ctl.ctrl = 0x5C;
    evt.msg.ctl.value = value;
    n_alEvtqPostEvent(&seqp->evtq, &evt, 0, 0);
}
