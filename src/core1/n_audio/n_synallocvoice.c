#include "core1/n_audio/n_synallocvoice.h"

extern AudioSynth* n_syn;

s32 _n_allocatePVoice(SndVoice** pvoice, s16 priority);

// alSynAllocVoice: assign a voice, stealing one by fading it out when none is free.
// func_800268D0
s32 n_alSynAllocVoice(SndHandle* h, ALVoiceConfig* params)
{
    SndVoice *voice = NULL;
    SndEvent *evt;
    s32 stolen;

    h->unk16 = params->priority;
    h->unk1A = params->unityPitch;
    h->unkC = NULL;
    h->unk18 = params->fxBus;
    h->unk14 = 0;
    h->voice = NULL;

    stolen = _n_allocatePVoice(&voice, params->priority);

    if (voice) {
        if (stolen) {
            voice->delay = 0x228;
            voice->vvoice->voice = NULL;
            voice->vvoice = h;
            h->voice = voice;

            evt = __n_allocParam();
            if (evt) {
                evt->time = n_syn->time;
                evt->type = 0xB;
                evt->value.i = 0;
                evt->unk10w = 0x170;
                n_alEnvmixerParam(h->voice, 3, evt);
            } else {
            }

            evt = __n_allocParam();
            if (evt) {
                evt->time = n_syn->time + voice->delay;
                evt->type = 0xF;
                evt->next = NULL;
                n_alEnvmixerParam(h->voice, 3, evt);
            } else {
            }
        } else {
            voice->delay = 0;
            voice->vvoice = h;
            h->voice = voice;
        }
    }

    return voice != 0;
}

// func_80026AA4
s32 _n_allocatePVoice(SndVoice** pvoice, s16 priority) {
    ALLink* dl;
    SndVoice* pv;
    s32 stolen = 0;

    if ((dl = n_syn->unk14.next) != NULL) {
        *pvoice = (SndVoice*)dl;
        n_alUnlink(dl);
        n_alLink(dl, &n_syn->unkC);
    } else if ((dl = n_syn->unk4.next) != NULL) {
        *pvoice = (SndVoice*)dl;
        n_alUnlink(dl);
        n_alLink(dl, &n_syn->unkC);
    } else {
        for (dl = n_syn->unkC.next; dl != NULL; dl = dl->next) {
            pv = (SndVoice*)dl;
            if (pv->vvoice->unk16 <= priority && pv->delay == 0) {
                *pvoice = pv;
                priority = pv->vvoice->unk16;
                stolen = 1;
            }
        }
    }
    return stolen;
}
