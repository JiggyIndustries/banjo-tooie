#include "core1/n_audio/n_env.h"

// func_80026100
void chanFade_reset(SeqPlayer *seqp) {
    s32 i;

    seqp->unk30 = -1;
    for (i = 0; i < seqp->channelCount; i++) {
        seqp->channels[i].fadeTarget = 0xFF;
        seqp->channels[i].fadeLevel = 0xFF;
    }
}

// func_80026188
void chanFade_silence(SeqPlayer *seqp, s32 chan) {
    n_alSeqpSendMidi(seqp, 0, 0xB0, chan, 0xFC, 0);
}

// func_800261D0
void chanFade_restore(SeqPlayer *seqp, s32 chan) {
    seqp->unk30 |= (1 << chan);
    n_alSeqpSendMidi(seqp, 0, 0xB0, chan, 0xFC, 0xFF);
}

// func_80026238
void chanFade_fadeTo(SeqPlayer *seqp, s32 chan, u8 value, s32 arg3) {
    n_alSeqpSendMidi(seqp, 0, 0xB0, chan, 0xFF, value);
}

// func_8002628C
void chanFade_setSurround(SeqPlayer *seqp, s32 chan, u8 value) {
    n_alSeqpSendMidi(seqp, 0, 0xB0, chan, 0x41, value);
}

// func_800262DC
void chanFade_setLevel(SeqPlayer *seqp, s32 chan, u8 value) {
    n_alSeqpSendMidi(seqp, 0, 0xB0, chan, 0xFC, value);
}
