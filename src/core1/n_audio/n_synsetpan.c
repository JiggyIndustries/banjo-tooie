#include "core1/n_audio/n_synthesizer.h"
#include "core1/n_audio/n_env.h"

extern AudioSynth* n_syn;

// func_80026DE0
void n_alSynSetPan(SndHandle* snd, u8 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->type = 12;
        evt->value.i = value;
        evt->next = 0;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}

// func_80026E90
void n_alSynSetPitch(SndHandle* snd, f32 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->type = 7;
        evt->value.f = value;
        evt->next = 0;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}

// func_80026F40
void n_alSynSetFXMix(SndHandle* snd, u8 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->type = 16;
        evt->value.i = value;
        evt->next = 0;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}

// func_80026FF0
void n_alSynStopVoice(SndHandle* snd) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->type = 15;
        evt->next = 0;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}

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
