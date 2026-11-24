#include "core1/1E42810.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ s32 unk30;  /* channel mask */
    /* 0x34 */ u8 pad34[2];
    /* 0x36 */ u8 channelCount;
    /* 0x37 */ u8 pad37[0x60 - 0x37];
    /* 0x60 */ SeqChannelState* channels;
} SeqPlayerChannels;

void func_80026100(SeqPlayerChannels* seqp) {
    s32 i;

    seqp->unk30 = -1;
    for (i = 0; i < seqp->channelCount; i++) {
        seqp->channels[i].unkA = 0xFF;
        seqp->channels[i].unk9 = 0xFF;
    }
}

void func_80026188(SeqPlayerChannels* seqp, s32 chan) {
    func_8002ACE0(seqp, 0, 0xB0, chan, 0xFC, 0);
}

void func_800261D0(SeqPlayerChannels* seqp, s32 chan) {
    seqp->unk30 |= (1 << chan);
    func_8002ACE0(seqp, 0, 0xB0, chan, 0xFC, 0xFF);
}

void func_80026238(SeqPlayerChannels* seqp, s32 chan, u8 value, s32 arg3) {
    func_8002ACE0(seqp, 0, 0xB0, chan, 0xFF, value);
}

void func_8002628C(SeqPlayerChannels* seqp, s32 chan, u8 value) {
    func_8002ACE0(seqp, 0, 0xB0, chan, 0x41, value);
}

void func_800262DC(SeqPlayerChannels* seqp, s32 chan, u8 value) {
    func_8002ACE0(seqp, 0, 0xB0, chan, 0xFC, value);
}
