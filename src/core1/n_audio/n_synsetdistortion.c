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
