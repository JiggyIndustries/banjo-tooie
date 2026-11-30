#include "core1/n_audio/n_synthesizer.h"
#include "core1/n_audio/n_env.h"

extern AudioSynth* n_syn;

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

s32 func_8002ABE0(Seq *seq, u32* outDelta) {
    u32 i;
    u32 minDelta = -1;
    u32 elapsed = seq->lastDeltaTicks;

    if (seq->validTracks == 0) {
        return 0;
    }
    for (i = 0; i < seq->base->trackCount; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) {
                seq->evtDeltaTicks[i] -= elapsed;
            }
            if (seq->evtDeltaTicks[i] < minDelta) {
                minDelta = seq->evtDeltaTicks[i];
            }
        }
    }
    seq->deltaFlag = 0;
    *outDelta = minDelta;
    return 1;
}
