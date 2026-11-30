#include "core1/n_audio/n_synstartvoiceparam.h"

extern AudioSynth* n_syn;

// func_80026CB0
void n_alSynStartVoiceParams(SndHandle* snd, SndWaveTable *arg1, f32 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, f32 arg7, u8 arg8, s32 arg9) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->next = 0;
        evt->type = 13;
        evt->unkA = snd->unk1A;
        evt->unk12 = arg4;
        evt->unk10 = arg3;
        evt->unk13 = arg5;
        evt->value.f = arg2;
        evt->unk14 = arg8;
        evt->unk15 = arg6;
        evt->unk18 = arg7;
        evt->unk1C = _n_timeToSamples(arg9);
        evt->unk20 = arg1;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}
