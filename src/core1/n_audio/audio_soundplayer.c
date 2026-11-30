#include "core1/n_audio/audio_soundplayer.h"

typedef struct {
    /* 0x00 */ s16 type;
    /* 0x04 */ SndState* state;
    /* 0x08 */ s32 value;
    /* 0x0C */ u8 padC[0x4];
} SndpEvent;

ALSndPlayer D_8007E9C0;
u8 D_8007EA14[0x4];
u8 D_8007EA18[0xC];
// D_8007EA24
s16* sSndGroupVolume;

SndState* D_800411D0 = NULL;
SndState* D_800411D4 = NULL;
SndState* D_800411D8 = NULL;
// D_800411DC
ALSndPlayer* sSndPlayer = &D_8007E9C0;
s16 D_800411E0 = 0;
static u32 D_800411E0_rest[3] = {0x0, 0x0, 0x0};
// D_800411F0
AudioSynth* n_alGlobals = NULL;
// D_800411F4
AudioSynth* n_syn = NULL;

s32 __n_sndpVoiceHandler(void* node);
void __n_sndpHandleEvent(SndpEvent* evt);
void func_800200B8(SndState* state);
void func_80020128(SndState* state);
void func_800201A4(ALEventQueue* evtq, SndState* state, u16 mask);
u16 func_80020298(u16* arg0, u16* arg1);
SndState* func_8002039C(SndSoundRecord* sound);
void func_800205D0(SndState* state);

// func_8001EB10
void n_alSndpNew(unkStructD_8012C800* c) {
    u32 i;
    void* ptr;
    SndpEvent evt;
    SndState* states;

    sSndPlayer->maxSounds = c->unk8;
    sSndPlayer->target = 0;
    sSndPlayer->frameTime = 16000;
    ptr = n_alHeapDBAlloc(NULL, 0, c->unkC, 1, c->unk0 * sizeof(SndState));
    sSndPlayer->sndState = ptr;
    ptr = n_alHeapDBAlloc(NULL, 0, c->unkC, 1, c->unk4 * sizeof(ALEventListItem));
    n_alEvtqNew(&sSndPlayer->evtq, ptr, c->unk4);
    D_800411D8 = sSndPlayer->sndState;
    for (i = 1; i < c->unk0; i++) {
        states = sSndPlayer->sndState;
        n_alLink((ALLink*)(states + i), (ALLink*)(states + i - 1));
    }
    sSndGroupVolume = n_alHeapDBAlloc(NULL, 0, c->unkC, 2, c->unk10);
    for (i = 0; i < c->unk10; i++) {
        sSndGroupVolume[i] = 0x7FFF;
    }
    sSndPlayer->node.next = NULL;
    sSndPlayer->node.handler = __n_sndpVoiceHandler;
    sSndPlayer->node.clientData = sSndPlayer;
    n_alSynAddSndPlayer(&sSndPlayer->node);
    evt.type = 0x20;
    n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt, sSndPlayer->frameTime, 1);
    sSndPlayer->nextDelta = n_alEvtqNextEvent(&sSndPlayer->evtq, (SeqEvent*)&sSndPlayer->nextEvent);
}

// func_8001ED68
s32 __n_sndpVoiceHandler(void* node) {
    ALSndPlayer* sndp = node;
    SndpEvent evt;

    do {
        switch (sndp->nextEvent.type) {
            case 0x20:
                evt.type = 0x20;
                n_alEvtqPostEvent(&sndp->evtq, (SeqEvent*)&evt, sndp->frameTime, 1);
                break;
            default:
                __n_sndpHandleEvent((SndpEvent*)&sndp->nextEvent);
                break;
        }
        sndp->nextDelta = n_alEvtqNextEvent(&sndp->evtq, (SeqEvent*)&sndp->nextEvent);
    } while (sndp->nextDelta == 0);
    sndp->curTime += sndp->nextDelta;
    return sndp->nextDelta;
}

// Handles one sound event (play, stop, pan, volume, pitch, fx mix) and follows chained sounds.
// func_8001EE34
void __n_sndpHandleEvent(SndpEvent* evt) {
    ALVoiceConfig config;
    SndSoundRecord* def;
    ALKeyMap* def_sub;
    u8 pan;
    SndpEvent new_evt;
    SndpEvent chain_evt;
    s32 ticks;
    s32 fxmix;
    s32 vol;
    s32 pan_raw;
    s32 voices_full;
    s32 stop_bits;
    s32 is_last;
    s32 voice_ok;
    SndState* snd;
    SndState* next;
    u16 n_free;
    u16 n_playing;
    SndState* victim;
    SndpEvent steal_evt;

    is_last = 1;
    voice_ok = 0;
    snd = NULL;
    next = NULL;
    do {
        if (next != NULL) {
            chain_evt.state = snd;
            chain_evt.type = (u16)evt->type;
            chain_evt.value = evt->value;
            evt = &chain_evt;
        }
        snd = evt->state;
        def = snd->sound;
        if (def == NULL) {
            func_80020298(&n_free, &n_playing);
            return;
        }
        def_sub = &def->keyMap;
        next = snd->next;
        switch ((u16)evt->type) {
            // play
            case 0x1:
                if ((snd->unk45 != 5) && (snd->unk45 != 4)) {
                    return;
                }
                config.fxBus = snd->fxBus;
                config.priority = snd->unk40;
                config.unityPitch = 0;
                voices_full = D_800411E0 >= sSndPlayer->maxSounds;
                if ((voices_full == 0) || (snd->unk44 & 0x10)) {
                    voice_ok = n_alSynAllocVoice(&snd->voice, &config);
                }
                if (voice_ok == 0) {
                    if ((snd->unk44 & 0x12) || (snd->unk34 > 0)) {
                        snd->unk45 = 4;
                        snd->unk34 = snd->unk34 - 1;
                        n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)evt, 0x8235, 0);
                    } else if (voices_full != 0) {
                        victim = D_800411D4;
                        do {
                            if (!(victim->unk44 & 0x12) && (victim->unk44 & 4) && (victim->unk45 != 3)) {
                                voices_full = 0;
                                steal_evt.type = 0x80;
                                steal_evt.state = victim;
                                victim->unk45 = 3;
                                n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&steal_evt, 0x3E8, 0);
                                n_alSynSetVol(&victim->voice, 0, 0x3E8);
                            }
                            victim = victim->prev;
                        } while ((voices_full != 0) && (victim != NULL));
                        if (voices_full == 0) {
                            snd->unk34 = 2;
                            n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)evt, 0x3E9, 0);
                        } else {
                            func_800200B8(snd);
                        }
                    } else {
                        func_800200B8(snd);
                    }
                    return;
                }
                snd->unk44 = snd->unk44 | 4;
                snd->envVolume = def->unkC;
                snd->fxBus = config.fxBus;
                ticks = ((f32) def->unk0 / snd->unk2C) / snd->unk28;
                snd->unk3C = sSndPlayer->curTime + ticks;
                if ((((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) <= 0) {
                    vol = 0;
                } else {
                    vol = (((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) - 1;
                }
                pan_raw = (snd->pan + def->samplePan) - 0x40;
                pan = (u8) ((((pan_raw > 0) ? pan_raw : 0) < 0x7F) ? ((pan_raw > 0) ? pan_raw : 0) : 0x7F);
                fxmix = (snd->fxMix & 0x7F) + ((def_sub->keyMax & 0xF) * 8);
                fxmix = (127 < ((0 > fxmix) ? 0 : fxmix)) ? 127 : ((0 > fxmix) ? 0 : fxmix);
                fxmix |= snd->fxMix & 0x80;
                n_alSynStartVoiceParams(&snd->voice, &def->wavetable, snd->unk2C * snd->unk28, vol, pan, fxmix, 0, 0.0f, 0,
                              ticks);
                snd->unk45 = 1;
                D_800411E0 += 1;
                if (!(snd->unk44 & 2)) {
                    if (ticks == 0) {
                        snd->envVolume = def->unkD;
                        if ((((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) <= 0) {
                            vol = 0;
                        } else {
                            vol = (((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) - 1;
                        }
                        ticks = ((f32) def->unk4 / snd->unk28) / snd->unk2C;
                        snd->unk3C = sSndPlayer->curTime + ticks;
                        n_alSynSetVol(&snd->voice, vol, ticks);
                        new_evt.type = 2;
                        new_evt.state = snd;
                        n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&new_evt, ticks, 0);
                        if (snd->unk44 & 0x20) {
                            func_80020128(snd);
                        }
                    } else {
                        new_evt.type = 0x40;
                        new_evt.state = snd;
                        ticks = ((f32) def->unk0 / snd->unk2C) / snd->unk28;
                        n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&new_evt, ticks, 0);
                    }
                }
                break;

            // stop / release
            case 0x2:

            case 0x400:

            case 0x1000:
                if (((u16)evt->type != 0x1000) || (snd->unk44 & 2)) {
                    switch (snd->unk45) {
                        case 1:
                            func_800201A4(&sSndPlayer->evtq, snd, 0x40);
                            ticks = ((f32) def->unk8 / snd->unk28) / snd->unk2C;
                            n_alSynSetVol(&snd->voice, 0, ticks);
                            if (ticks != 0) {
                                new_evt.type = 0x80;
                                new_evt.state = snd;
                                n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&new_evt, ticks, 0);
                                snd->unk45 = 2;
                            } else {
                                func_800200B8(snd);
                            }
                            break;

                        case 4:

                        case 5:
                            func_800200B8(snd);
                            break;

                        default:
                            break;
                    }

                    if ((u16)evt->type == 2) {
                        evt->type = 0x1000;
                    }
                }
                break;

            // pan
            case 0x4:
                snd->pan = evt->value;
                if (snd->unk45 == 1) {
                    pan_raw = (snd->pan + def->samplePan) - 0x40;
                    pan = (u8) ((((pan_raw > 0) ? pan_raw : 0) < 0x7F) ? ((pan_raw > 0) ? pan_raw : 0) : 0x7F);
                    n_alSynSetPan(&snd->voice, pan);
                }
                break;

            // pitch
            case 0x10:
                snd->unk2C = *(f32*)&evt->value;
                if (snd->unk45 == 1) {
                    n_alSynSetPitch(&snd->voice, snd->unk2C * snd->unk28);
                    if (snd->unk44 & 0x20) {
                        func_80020128(snd);
                    }
                }
                break;

            // fx mix
            case 0x100:
                snd->fxMix = evt->value;
                if (snd->unk45 == 1) {
                    fxmix = (snd->fxMix & 0x7F) + ((def_sub->keyMax & 0xF) * 8);
                    fxmix = (127 < ((0 > fxmix) ? 0 : fxmix)) ? 127 : ((0 > fxmix) ? 0 : fxmix);
                    fxmix |= snd->fxMix & 0x80;
                    n_alSynSetFXMix(&snd->voice, fxmix);
                }
                break;

            case 0x2000:
                snd->fxBus = evt->value;
                if (snd->fxBus >= n_syn->maxAuxBusses) {
                    snd->fxBus = 0;
                }
                if (snd->unk45 == 1) {
                    snd->voice.unk18 = snd->fxBus;
                }
                break;

            // volume
            case 0x8:
                snd->volume = evt->value;
                if (snd->unk45 == 1) {
                    if ((((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) <= 0) {
                        vol = 0;
                    } else {
                        vol = (((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) - 1;
                    }
                    n_alSynSetVol(&snd->voice, vol,
                                  (0x3E8 > (snd->unk3C - sSndPlayer->curTime)) ? 0x3E8 : (snd->unk3C - sSndPlayer->curTime));
                }
                break;

            // group volume update
            case 0x800:
                if (snd->unk45 == 1) {
                    ticks = ((f32) def->unk8 / snd->unk28) / snd->unk2C;
                    if ((((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) <= 0) {
                        vol = 0;
                    } else {
                        vol = (((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) - 1;
                    }
                    n_alSynSetVol(&snd->voice, vol, ticks);
                }
                break;

            case 0x40:
                if (!(snd->unk44 & 2)) {
                    snd->envVolume = def->unkD;
                    if ((((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) <= 0) {
                        vol = 0;
                    } else {
                        vol = (((((snd->envVolume * snd->volume) * def->sampleVolume) / 16129) * sSndGroupVolume[def_sub->keyMin & 0x1F]) / 32767) - 1;
                    }
                    ticks = ((f32) def->unk4 / snd->unk28) / snd->unk2C;
                    snd->unk3C = sSndPlayer->curTime + ticks;
                    n_alSynSetVol(&snd->voice, vol, ticks);
                    new_evt.type = 2;
                    new_evt.state = snd;
                    n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&new_evt, ticks, 0);
                    if (snd->unk44 & 0x20) {
                        func_80020128(snd);
                    }
                }
                break;

            // free the sound
            case 0x80:
                func_800200B8(snd);
                break;

            // start next sound of the chain
            case 0x200:
                if (snd->unk44 & 0x10) {
                    n_alSndpPlaySound(evt->value, snd->volume, snd->pan, snd->unk2C, snd->fxMix, snd->fxBus, snd->unk30);
                }
                break;
            default:
                break;
        }

        stop_bits = (u16)evt->type & 0x2D1;
        if (((snd = next) != NULL) && (stop_bits == 0)) {
            is_last = snd->unk44 & 1;
        }
    } while (((is_last == 0) && (snd != NULL)) && (stop_bits == 0));
}

void func_800200B8(SndState* state) {
    if (state->unk44 & 4) {
        n_alSynStopVoice(&state->voice);
        n_alSynFreeVoice(&state->voice);
    }
    func_800205D0(state);
    func_800201A4(&sSndPlayer->evtq, state, 0xFFFF);
}

void func_80020128(SndState* state) {
    SndpEvent evt;
    f32 ratio;

    ratio = n_alCents2Ratio(state->sound->keyMap.detune) * state->unk2C;
    evt.type = 0x10;
    evt.state = state;
    evt.value = *(s32*)&ratio;
    n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt, 33333, 0);
}

void func_800201A4(ALEventQueue* evtq, SndState* state, u16 mask) {
    ALLink* thisNode;
    ALLink* nextNode;
    ALEventListItem* thisItem;
    ALEventListItem* nextItem;
    SndpEvent* evt;
    OSIntMask intMask;

    intMask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != NULL) {
        nextNode = thisNode->next;
        thisItem = (ALEventListItem*)thisNode;
        nextItem = (ALEventListItem*)nextNode;
        evt = (SndpEvent*)&thisItem->evt;
        if (evt->state == state && ((u16)evt->type & mask)) {
            if (nextItem) {
                nextItem->delta += thisItem->delta;
            }
            n_alUnlink(thisNode);
            n_alLink(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(intMask);
}

u16 func_80020298(u16* arg0, u16* arg1) {
    OSIntMask mask;
    u16 headCount;
    u16 freeCount;
    u16 tailCount;
    SndState* head;
    SndState* freeHead;
    SndState* tail;

    mask = osSetIntMask(OS_IM_NONE);
    head = D_800411D0;
    freeHead = D_800411D8;
    tail = D_800411D4;
    for (headCount = 0; head != NULL; headCount++, head = head->next) {
    }
    for (freeCount = 0; freeHead != NULL; freeCount++, freeHead = freeHead->next) {
    }
    for (tailCount = 0; tail != NULL; tailCount++, tail = tail->prev) {
    }
    *arg0 = freeCount;
    *arg1 = headCount;
    osSetIntMask(mask);
    return tailCount;
}

SndState* func_8002039C(SndSoundRecord* sound) {
    SndState* state;
    ALKeyMap* keyMap;
    s32 flag;
    OSIntMask mask;

    keyMap = &sound->keyMap;
    mask = osSetIntMask(OS_IM_NONE);
    state = D_800411D8;
    if (state != NULL) {
        D_800411D8 = state->next;
        n_alUnlink((ALLink*)state);
        if (D_800411D0 != NULL) {
            state->next = D_800411D0;
            state->prev = NULL;
            D_800411D0->prev = state;
            D_800411D0 = state;
        } else {
            state->next = state->prev = NULL;
            D_800411D0 = state;
            D_800411D4 = state;
        }
        osSetIntMask(mask);
        func_800E9070(sound, 0);
        flag = (sound->unk4 + 1) == 0;
        state->sound = sound;
        state->unk40 = flag + 0x40;
        state->unk45 = 5;
        state->unk2C = 1.0f;
        state->unk34 = 2;
        state->unk44 = keyMap->keyMax & 0xF0;
        state->unk30 = NULL;
        if (state->unk44 & 0x20) {
            state->unk28 = n_alCents2Ratio(keyMap->keyBase * 100 - 6000);
        } else {
            state->unk28 = n_alCents2Ratio(keyMap->keyBase * 100 + keyMap->detune - 6000);
        }
        if (flag) {
            state->unk44 |= 2;
        }
        state->fxMix = 0;
        state->pan = 0x40;
        state->volume = 0x7FFF;
    } else {
        osSetIntMask(mask);
    }
    return state;
}

void func_800205D0(SndState* state) {
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    if (D_800411D0 == state) {
        D_800411D0 = state->next;
    }
    if (D_800411D4 == state) {
        D_800411D4 = state->prev;
    }
    n_alUnlink((ALLink*)state);
    if (D_800411D8 != NULL) {
        state->next = D_800411D8;
        state->prev = NULL;
        D_800411D8->prev = state;
        D_800411D8 = state;
    } else {
        state->next = state->prev = NULL;
        D_800411D8 = state;
    }
    if (state->unk44 & 4) {
        D_800411E0--;
    }
    state->unk45 = 0;
    if (state->unk30 != NULL) {
        if (*state->unk30 == state) {
            *state->unk30 = NULL;
        }
        state->unk30 = NULL;
    }
    func_800E90A4(state->sound, 0);
    osSetIntMask(mask);
}

void func_80020738(SndState* state, u8 arg1) {
    if (state != NULL) {
        state->unk40 = (s16)arg1;
    }
}

u8 func_80020760(SndState* state) {
    if (state != NULL) {
        return state->unk45;
    } else {
        return 0;
    }
}

// func_80020790
SndState* n_alSndpPlaySound(s16 id, u16 arg1, u8 arg2, f32 arg3, u8 arg4, u8 arg5, SndState** handle) {
    SndState* state;
    SndState* last;
    ALKeyMap* keyMap;
    SndSoundRecord* sound;
    s16 savedId;
    s32 savedDelay;
    s32 duration;
    s32 delay;
    s32 temp;
    SndpEvent evt;
    SndpEvent evt2;

    last = NULL;
    savedId = 0;
    delay = 0;
    if (id != 0) {
        do {
            sound = func_800E9320(0, id - 1);
            state = func_8002039C(sound);
            if (state != NULL) {
                sSndPlayer->target = (s32)state;
                evt.type = 1;
                evt.state = state;
                temp = arg2 + state->pan - 0x40;
                if (temp > 0x7F) {
                    temp = 0x7F;
                } else if (temp < 0) {
                    temp = 0;
                }
                state->pan = temp;
                state->volume = (u32)(arg1 * state->volume) >> 15;
                state->unk2C *= arg3;
                state->fxMix = arg4;
                state->fxBus = arg5;
                duration = sound->keyMap.velocityMax * 33333;
                if (state->unk44 & 0x10) {
                    state->unk44 &= ~0x10;
                    n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt, delay + 1, 0);
                    savedDelay = duration + 1;
                    savedId = id;
                } else {
                    n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt, duration + 1, 0);
                }
                last = state;
            }
            delay += duration;
            keyMap = &sound->keyMap;
            id = keyMap->velocityMin + ((keyMap->keyMin & 0xC0) * 4);
        } while (id != 0 && state != NULL);
        if (last != NULL) {
            last->unk44 |= 1;
            last->unk30 = handle;
            if (savedId != 0) {
                last->unk44 |= 0x10;
                evt2.type = 0x200;
                evt2.state = last;
                evt2.value = savedId;
                n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt2, savedDelay, 0);
            }
        }
    }
    if (handle != NULL) {
        *handle = last;
    }
    return last;
}

void func_80020A60(SndState* state) {
    SndpEvent evt;

    evt.type = 0x400;
    evt.state = state;
    if (state != NULL) {
        evt.state->unk44 &= ~0x10;
        n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt, 0, 0);
    }
}

void func_80020AD0(u8 mask) {
    OSIntMask intMask;
    SndpEvent evt;
    SndState* state;

    intMask = osSetIntMask(OS_IM_NONE);
    state = D_800411D0;
    while (state != NULL) {
        evt.type = 0x400;
        evt.state = state;
        if ((state->unk44 & mask) == mask) {
            evt.state->unk44 &= ~0x10;
            n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt, 0, 0);
        }
        state = state->next;
    }
    osSetIntMask(intMask);
}

void func_80020B90(void) {
    func_80020AD0(1);
}

void func_80020BB8(void) {
    func_80020AD0(0x11);
}

void func_80020BE0(void) {
    func_80020AD0(3);
}

// func_80020C08
void n_alSndpPostEvent(SndState* state, s16 type, s32 value) {
    SndpEvent evt;

    evt.type = type;
    evt.state = state;
    evt.value = value;
    if (state != NULL) {
        n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt, 0, 0);
    }
}

// func_80020C74
u16 n_alSndpGetGroupVolume(u8 arg0) {
    return sSndGroupVolume[arg0];
}

// func_80020CA0
void n_alSndpSetGroupVolume(u8 arg0, u16 arg1) {
    OSIntMask mask;
    SndState* state;
    s32 i;
    SndpEvent evt;

    mask = osSetIntMask(OS_IM_NONE);
    state = D_800411D0;
    sSndGroupVolume[arg0] = arg1;
    for (i = 0; state != NULL;) {
        if ((state->sound->keyMap.keyMin & 0x1F) == arg0) {
            evt.type = 0x800;
            evt.state = state;
            n_alEvtqPostEvent(&sSndPlayer->evtq, (SeqEvent*)&evt, 0, 0);
        }
        i++, state = state->next;
    }
    osSetIntMask(mask);
}

// func_80020D80
void n_alInit(AudioSynth *g, ALSynConfig* c) {
    if (n_alGlobals == NULL) {
        n_alGlobals = g;
        if (n_syn == NULL) {
            n_syn = n_alGlobals;
            n_alSynNew((AudioSynthConfig*)c);
        }
    }
}

// func_80020DEC
void n_alClose(void* g) {
    if (n_alGlobals != NULL) {
        func_80027200();
        n_alGlobals = NULL;
        n_syn = NULL;
    }
}
