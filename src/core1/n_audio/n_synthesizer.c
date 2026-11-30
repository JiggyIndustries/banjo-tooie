#include "core1/n_audio/n_synthesizer.h"

extern AudioSynth* n_syn;
// D_8007EA30
u8 gSoundModeSurround;
// D_8007EA31
u8 gSoundModeMono;
// D_8007EA32
u8 gSoundModeHeadphones;
// BUG: one byte per FX bus, though there is only bus 0: the writes for bus 1 land in the next one.
#ifdef AVOID_UB
u8 gFxBusStereo[4];
#define gFxBusInverted (gFxBusStereo + 1)
#define gFxBusMode (gFxBusStereo + 2)
#else
// D_8007EA33
u8 gFxBusStereo[1];
// D_8007EA34
u8 gFxBusInverted[1];
// D_8007EA35
u8 gFxBusMode[1];
#endif

void _n_collectPVoices(void);
s32 _n_timeToSamplesNoRound(s32 micros);
s32 __n_nextSampleTime(ALPlayer** client);

// func_80020F70
void n_alSynNew(AudioSynthConfig* c) {
    s32 i;
    s32 j;
    SndVoice* pv;
    SndVoice* pvoices;
    ALHeap* hp = c->heap;
    SndEvent* params;
    SndEvent* paramPtr;

    n_syn->head = NULL;
    n_syn->numPVoices = c->maxPVoices;
    n_syn->curSamples = 0;
    n_syn->time = 0;
    n_syn->outputRate = c->outputRate;
    n_syn->maxOutSamples = 184;
    n_syn->dma = (ALDMANew)c->dmaproc;
    n_syn->outputBuffer = 0;
    n_syn->unk4C = 1;

    if (c->maxFXbusses > 1) {
        n_syn->maxAuxBusses = 1;
    } else if (c->maxFXbusses <= 0) {
        n_syn->maxAuxBusses = 1;
    } else {
        n_syn->maxAuxBusses = c->maxFXbusses;
    }

    n_syn->auxBus = n_alHeapDBAlloc(NULL, 0, hp, n_syn->maxAuxBusses, sizeof(AudioAuxBus));
    for (i = 0; i < n_syn->maxAuxBusses; i++) {
        n_syn->auxBus[i].sourceCount = 0;
        n_syn->auxBus[i].maxSources = c->maxPVoices;
        n_syn->auxBus[i].sources = n_alHeapDBAlloc(NULL, 0, hp, c->maxPVoices, sizeof(SndVoice*));
        if (c->fxType[i]) {
            n_syn->auxBus[i].fx = func_80027220(i, c, hp);
        } else {
            n_syn->auxBus[i].fx = NULL;
        }
        n_syn->auxBus[i].filter = n_alHeapDBAlloc(NULL, 0, hp, 1, 0x38);
        n_syn->auxBus[i].filter->unk2 = 0;
        n_syn->auxBus[i].filter->stateL = n_alHeapDBAlloc(NULL, 0, hp, 1, 8);
        n_syn->auxBus[i].filter->stateR = n_alHeapDBAlloc(NULL, 0, hp, 1, 8);
    }

    n_syn->unk30 = n_alHeapDBAlloc(NULL, 0, hp, 1, 0x14);
    n_syn->unk30->handler = n_alFxPull;

    n_syn->unk4.next = NULL;
    n_syn->unk4.prev = NULL;
    n_syn->unk14.next = NULL;
    n_syn->unk14.prev = NULL;
    n_syn->unkC.next = NULL;
    n_syn->unkC.prev = NULL;

    pvoices = n_alHeapDBAlloc(NULL, 0, hp, c->maxPVoices, sizeof(SndVoice));
    for (i = 0; i < c->maxPVoices; i++) {
        pv = &pvoices[i];
        n_alLink((ALLink*)pv, &n_syn->unk4);
        pv->vvoice = NULL;
        func_800293B4(pv, n_syn->dma, hp);
        for (j = 0; j < n_syn->maxAuxBusses; j++) {
            n_syn->auxBus[j].sources[n_syn->auxBus[j].sourceCount++] = pv;
        }
    }

    params = n_alHeapDBAlloc(NULL, 0, hp, c->maxUpdates, sizeof(SndEvent));
    n_syn->paramList = NULL;
    for (i = 0; i < c->maxUpdates; i++) {
        paramPtr = &params[i];
        paramPtr->next = n_syn->paramList;
        n_syn->paramList = paramPtr;
    }

    n_syn->heap = hp;
}

// func_80021574
Acmd *n_alAudioFrame(Acmd *cmdList, s32* cmdLen, s16* outBuf, s32 outLen) {
    ALPlayer* client;
    Acmd* cmdlEnd = cmdList;
    Acmd* cmdPtr;
    s32 nOut;
    s16* lOutBuf = outBuf;

    if (n_syn->head == NULL) {
        *cmdLen = 0;
        return cmdList;
    }

    for (n_syn->time = __n_nextSampleTime(&client);
         n_syn->time - n_syn->curSamples < outLen;
         n_syn->time = __n_nextSampleTime(&client)) {
        n_syn->time &= ~0xF;
        client->samplesLeft += _n_timeToSamplesNoRound(client->handler(client));
    }
    n_syn->time &= ~0xF;

    while (outLen > 0) {
        nOut = MIN(n_syn->maxOutSamples, outLen);
        cmdPtr = cmdlEnd;
        n_syn->outputBuffer = lOutBuf;
        cmdlEnd = n_alSavePull(n_syn->curSamples, cmdPtr);
        outLen -= nOut;
        lOutBuf += nOut << 1;
        n_syn->curSamples += nOut;
    }
    *cmdLen = cmdlEnd - cmdList;

    _n_collectPVoices();
    return cmdlEnd;
}

// func_80021794
SndEvent* __n_allocParam(void) {
    SndEvent* update = NULL;

    if (n_syn->paramList) {
        update = n_syn->paramList;
        n_syn->paramList = n_syn->paramList->next;
        update->next = NULL;
    }
    return update;
}

// func_800217F4
void __n_freeParam(SndEvent* param) {
    param->next = n_syn->paramList;
    n_syn->paramList = param;
}

// func_80021820
void _n_collectPVoices(void) {
    ALLink* dl;

    while ((dl = n_syn->unk14.next) != NULL) {
        n_alUnlink(dl);
        n_alLink(dl, &n_syn->unk4);
    }
}

// func_80021884
void _n_freePVoice(SndVoice* pvoice) {
    n_alUnlink((ALLink*)pvoice);
    n_alLink((ALLink*)pvoice, &n_syn->unk14);
}

// func_800218C4
s32 _n_timeToSamplesNoRound(s32 micros) {
    f32 tmp = ((f32)micros) * n_syn->outputRate / 1e+06f + 0.5f;

    return (s32)tmp;
}

// Microseconds to samples, truncated to a multiple of 16.
// func_80021928
s32 _n_timeToSamples(s32 usec)
{
    return _n_timeToSamplesNoRound(usec) & ~0xF;
}

// func_80021960
s32 __n_nextSampleTime(ALPlayer** client) {
    ALMicroTime delta = 0x7FFFFFFF;
    ALPlayer* cl;

    *client = NULL;
    for (cl = n_syn->head; cl != NULL; cl = cl->next) {
        if ((cl->samplesLeft - n_syn->curSamples) < delta) {
            *client = cl;
            delta = cl->samplesLeft - n_syn->curSamples;
        }
    }
    return (*client)->samplesLeft;
}

// 1 mono, 2 stereo, 3 headphones, 4 surround.
// func_80021A00
void n_alSetSpeakerMode(u8 arg0) {
    s32 i;

    gSoundModeSurround = 0;
    gSoundModeMono = 0;
    gSoundModeHeadphones = 0;
    switch (arg0) {
        case 1:
            gSoundModeMono = 1;
            break;
        case 3:
            gSoundModeHeadphones = 1;
            break;
        case 4:
            gSoundModeSurround = 1;
            break;
    }
    for (i = 0; i < 1; i++) {
        n_alSetFxBusMode(i, 0);
    }
}

// func_80021AD0
void n_alSetFxBusMode(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        arg1 = gFxBusMode[arg0];
    }
    gFxBusStereo[arg0] = 0;
    gFxBusInverted[arg0] = 0;
    switch (arg1) {
        case 2:
            if (gSoundModeSurround) {
                gFxBusInverted[arg0] = 1;
            }
            break;
        case 3:
            if (gSoundModeSurround) {
                gFxBusStereo[arg0] = 1;
            }
            break;
        case 4:
            if (!gSoundModeMono) {
                gFxBusStereo[arg0] = 1;
            }
            break;
        case 5:
            if (!gSoundModeMono) {
                gFxBusStereo[arg0] = 1;
                gFxBusInverted[arg0] = 1;
            }
            break;
    }
    gFxBusMode[arg0] = arg1;
}
