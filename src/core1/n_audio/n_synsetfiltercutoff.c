#include "core1/n_audio/n_synsetfiltercutoff.h"

extern AudioSynth* n_syn;

// func_8002A7E0
void n_alSynSetFilterCutoff(SndHandle* snd, f32 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->type = 19;
        evt->value.f = value;
        evt->next = 0;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}
