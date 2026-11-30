#include "core1/n_audio/n_synthesizer.h"
#include "core1/n_audio/n_env.h"

extern AudioSynth* n_syn;

// func_80027090
void n_alSynFreeVoice(SndHandle* snd) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        if (snd->voice->delay != 0) {
            evt = __n_allocParam();
            if (evt == NULL) {
                return;
            }
            evt->time = n_syn->time + snd->voice->delay;
            evt->type = 0;
            evt->value.p = snd->voice;
            n_alEnvmixerParam(snd->voice, 3, evt);
        } else {
            _n_freePVoice(snd->voice);
        }
        snd->voice = NULL;
    }
}
