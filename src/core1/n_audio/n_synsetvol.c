#include "core1/n_audio/n_synsetvol.h"

extern AudioSynth* n_syn;

// func_80026BE0
void n_alSynSetVol(SndHandle* snd, s16 value, s32 arg2) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->type = 11;
        evt->value.i = value;
        evt->unk10w = _n_timeToSamples(arg2);
        evt->next = 0;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}
