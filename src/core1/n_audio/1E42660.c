#include "core1/1E38AA0.h"
#include "core1/1E42810.h"

extern AudioSynth* n_syn;

typedef struct {
    /* 0x0 */ u8 pad0[0x4];
    /* 0x4 */ u32 channelCount;
} SeqTrackInfo;

typedef struct {
    /* 0x000 */ SeqTrackInfo* info;
    /* 0x004 */ u32 activeMask;
    /* 0x008 */ u8 pad8[0x10 - 0x8];
    /* 0x010 */ u32 elapsed;
    /* 0x014 */ s32 pending;
    /* 0x018 */ u8 pad18[0x158 - 0x18];
    /* 0x158 */ u32 delta[1];
} SeqTracks;

// func_8002AB30
void n_alSynSetDistortion(SndHandle* snd, u8 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->type = 17;
        evt->value.i = value;
        evt->next = 0;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}

s32 func_8002ABE0(SeqTracks* seq, u32* outDelta) {
    u32 i;
    u32 minDelta = -1;
    u32 elapsed = seq->elapsed;

    if (seq->activeMask == 0) {
        return 0;
    }
    for (i = 0; i < seq->info->channelCount; i++) {
        if ((seq->activeMask >> i) & 1) {
            if (seq->pending) {
                seq->delta[i] -= elapsed;
            }
            if (seq->delta[i] < minDelta) {
                minDelta = seq->delta[i];
            }
        }
    }
    seq->pending = 0;
    *outDelta = minDelta;
    return 1;
}
