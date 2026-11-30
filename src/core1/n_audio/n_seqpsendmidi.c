#include "core1/n_audio/n_seqpsendmidi.h"

// func_8002ACE0
void n_alSeqpSendMidi(void* seqp, s32 ticks, u8 status, u8 byte1, u8 byte2, u8 byte3) {
    SeqEvent evt;
    s32 deltaTime;

    evt.type = 2;
    evt.msg.ctl.ticks = 0;
    evt.msg.ctl.status = status;
    evt.msg.ctl.chan = byte1;
    evt.msg.ctl.ctrl = byte2;
    evt.msg.ctl.value = byte3;
    evt.msg.ctl.duration = 0;
    deltaTime = ticks;
    n_alEvtqPostEvent(&((SeqPlayer*)seqp)->evtq, &evt, deltaTime, 0);
}
