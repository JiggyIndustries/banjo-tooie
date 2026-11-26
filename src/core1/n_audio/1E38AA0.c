#include "core1/1E38AA0.h"

extern AudioSynth* D_800411F4;
u8 D_8007EA30;
u8 D_8007EA31;
u8 D_8007EA32;
// BUG: one byte per FX bus, though there is only bus 0: the writes for bus 1 land in the next one.
#ifdef AVOID_UB
u8 D_8007EA33[4];
#define D_8007EA34 (D_8007EA33 + 1)
#define D_8007EA35 (D_8007EA33 + 2)
#else
u8 D_8007EA33[1];
u8 D_8007EA34[1];
u8 D_8007EA35[1];
#endif

void func_80021820(void);
s32 func_800218C4(s32 micros);
s32 func_80021960(ALPlayer** client);

void func_80020F70(AudioSynthConfig* c) {
    s32 i;
    s32 j;
    SndVoice* pv;
    SndVoice* pvoices;
    ALHeap* hp = c->heap;
    SndEvent* params;
    SndEvent* paramPtr;

    D_800411F4->unk0 = NULL;
    D_800411F4->numPVoices = c->maxPVoices;
    D_800411F4->unk20 = 0;
    D_800411F4->time = 0;
    D_800411F4->unk40 = c->outputRate;
    D_800411F4->maxOutSamples = 184;
    D_800411F4->dma = (ALDMANew)c->dmaproc;
    D_800411F4->outputBuffer = 0;
    D_800411F4->unk4C = 1;

    if (c->maxFXbusses > 1) {
        D_800411F4->unk3C = 1;
    } else if (c->maxFXbusses <= 0) {
        D_800411F4->unk3C = 1;
    } else {
        D_800411F4->unk3C = c->maxFXbusses;
    }

    D_800411F4->unk34 = func_80020EE4(NULL, 0, hp, D_800411F4->unk3C, sizeof(AudioAuxBus));
    for (i = 0; i < D_800411F4->unk3C; i++) {
        D_800411F4->unk34[i].sourceCount = 0;
        D_800411F4->unk34[i].maxSources = c->maxPVoices;
        D_800411F4->unk34[i].sources = func_80020EE4(NULL, 0, hp, c->maxPVoices, sizeof(SndVoice*));
        if (c->fxType[i]) {
            D_800411F4->unk34[i].unk20 = func_80027220(i, c, hp);
        } else {
            D_800411F4->unk34[i].unk20 = NULL;
        }
        D_800411F4->unk34[i].unk44 = func_80020EE4(NULL, 0, hp, 1, 0x38);
        D_800411F4->unk34[i].unk44->unk2 = 0;
        D_800411F4->unk34[i].unk44->unk2C = func_80020EE4(NULL, 0, hp, 1, 8);
        D_800411F4->unk34[i].unk44->unk30 = func_80020EE4(NULL, 0, hp, 1, 8);
    }

    D_800411F4->unk30 = func_80020EE4(NULL, 0, hp, 1, 0x14);
    D_800411F4->unk30->handler = func_800272B0;

    D_800411F4->unk4.next = NULL;
    D_800411F4->unk4.prev = NULL;
    D_800411F4->unk14.next = NULL;
    D_800411F4->unk14.prev = NULL;
    D_800411F4->unkC.next = NULL;
    D_800411F4->unkC.prev = NULL;

    pvoices = func_80020EE4(NULL, 0, hp, c->maxPVoices, sizeof(SndVoice));
    for (i = 0; i < c->maxPVoices; i++) {
        pv = &pvoices[i];
        func_80020E40((ALLink*)pv, &D_800411F4->unk4);
        pv->vvoice = NULL;
        func_800293B4(pv, D_800411F4->dma, hp);
        for (j = 0; j < D_800411F4->unk3C; j++) {
            D_800411F4->unk34[j].sources[D_800411F4->unk34[j].sourceCount++] = pv;
        }
    }

    params = func_80020EE4(NULL, 0, hp, c->maxUpdates, sizeof(SndEvent));
    D_800411F4->paramList = NULL;
    for (i = 0; i < c->maxUpdates; i++) {
        paramPtr = &params[i];
        paramPtr->next = D_800411F4->paramList;
        D_800411F4->paramList = paramPtr;
    }

    D_800411F4->heap = hp;
}

Acmd *func_80021574(Acmd *cmdList, s32* cmdLen, s16* outBuf, s32 outLen) {
    ALPlayer* client;
    Acmd* cmdlEnd = cmdList;
    Acmd* cmdPtr;
    s32 nOut;
    s16* lOutBuf = outBuf;

    if (D_800411F4->unk0 == NULL) {
        *cmdLen = 0;
        return cmdList;
    }

    for (D_800411F4->time = func_80021960(&client);
         D_800411F4->time - D_800411F4->unk20 < outLen;
         D_800411F4->time = func_80021960(&client)) {
        D_800411F4->time &= ~0xF;
        client->samplesLeft += func_800218C4(client->handler(client));
    }
    D_800411F4->time &= ~0xF;

    while (outLen > 0) {
        nOut = MIN(D_800411F4->maxOutSamples, outLen);
        cmdPtr = cmdlEnd;
        D_800411F4->outputBuffer = lOutBuf;
        cmdlEnd = func_800295D0(D_800411F4->unk20, cmdPtr);
        outLen -= nOut;
        lOutBuf += nOut << 1;
        D_800411F4->unk20 += nOut;
    }
    *cmdLen = cmdlEnd - cmdList;

    func_80021820();
    return cmdlEnd;
}

SndEvent* func_80021794(void) {
    SndEvent* update = NULL;

    if (D_800411F4->paramList) {
        update = D_800411F4->paramList;
        D_800411F4->paramList = D_800411F4->paramList->next;
        update->next = NULL;
    }
    return update;
}

void func_800217F4(SndEvent* param) {
    param->next = D_800411F4->paramList;
    D_800411F4->paramList = param;
}

void func_80021820(void) {
    ALLink* dl;

    while ((dl = D_800411F4->unk14.next) != NULL) {
        func_80020E74(dl);
        func_80020E40(dl, &D_800411F4->unk4);
    }
}

void func_80021884(SndVoice* pvoice) {
    func_80020E74((ALLink*)pvoice);
    func_80020E40((ALLink*)pvoice, &D_800411F4->unk14);
}

s32 func_800218C4(s32 micros) {
    f32 tmp = ((f32)micros) * D_800411F4->unk40 / 1e+06f + 0.5f;

    return (s32)tmp;
}

// Microseconds to samples, truncated to a multiple of 16.
s32 func_80021928(s32 usec)
{
    return func_800218C4(usec) & ~0xF;
}

s32 func_80021960(ALPlayer** client) {
    ALMicroTime delta = 0x7FFFFFFF;
    ALPlayer* cl;

    *client = NULL;
    for (cl = D_800411F4->unk0; cl != NULL; cl = cl->next) {
        if ((cl->samplesLeft - D_800411F4->unk20) < delta) {
            *client = cl;
            delta = cl->samplesLeft - D_800411F4->unk20;
        }
    }
    return (*client)->samplesLeft;
}

void func_80021A00(u8 arg0) {
    s32 i;

    D_8007EA30 = 0;
    D_8007EA31 = 0;
    D_8007EA32 = 0;
    switch (arg0) {
        case 1:
            D_8007EA31 = 1;
            break;
        case 3:
            D_8007EA32 = 1;
            break;
        case 4:
            D_8007EA30 = 1;
            break;
    }
    for (i = 0; i < 1; i++) {
        func_80021AD0(i, 0);
    }
}

void func_80021AD0(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        arg1 = D_8007EA35[arg0];
    }
    D_8007EA33[arg0] = 0;
    D_8007EA34[arg0] = 0;
    switch (arg1) {
        case 2:
            if (D_8007EA30) {
                D_8007EA34[arg0] = 1;
            }
            break;
        case 3:
            if (D_8007EA30) {
                D_8007EA33[arg0] = 1;
            }
            break;
        case 4:
            if (!D_8007EA31) {
                D_8007EA33[arg0] = 1;
            }
            break;
        case 5:
            if (!D_8007EA31) {
                D_8007EA33[arg0] = 1;
                D_8007EA34[arg0] = 1;
            }
            break;
    }
    D_8007EA35[arg0] = arg1;
}
