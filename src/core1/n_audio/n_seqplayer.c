#include "core1/n_audio/n_seqplayer.h"

extern AudioSynth* n_syn;

void func_8002A150(SeqPlayer* seqp, s32 chan);

#define M127(v) ((v) >= 0x80 ? 0x7F : (v))

void func_80029670(SeqPlayer* seqp, SndHandle* voice) {
    SeqVoiceState* prev = NULL;
    SeqVoiceState* vs;

    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
        if (&vs->voice == voice) {
            if (prev) {
                prev->next = vs->next;
            } else {
                seqp->vAllocHead = vs->next;
            }
            if (seqp->vAllocTail == vs) {
                seqp->vAllocTail = prev;
            }
            func_800E90A4(vs->sound, 1);
            vs->next = seqp->vFreeList;
            seqp->vFreeList = vs;
            seqp->unk89--;
            return;
        }
        prev = vs;
    }
}

void func_8002976C(SeqPlayer* seqp, SndHandle* voice, s32 deltaTime) {
    SeqEvent evt;
    SeqVoiceState* vs = voice->clientPrivate;

    if (vs->envPhase == AL_PHASE_ATTACK) {
        ALLink* thisNode;
        ALLink* nextNode;
        ALEventListItem* thisItem;
        ALEventListItem* nextItem;

        thisNode = seqp->evtq.allocList.next;
        while (thisNode != NULL) {
            nextNode = thisNode->next;
            thisItem = (ALEventListItem*)thisNode;
            nextItem = (ALEventListItem*)nextNode;
            if (thisItem->evt.type == AL_SEQP_ENV_EVT) {
                if ((SndHandle*)thisItem->evt.msg.vol.voice == voice) {
                    if (nextItem) {
                        nextItem->delta += thisItem->delta;
                    }
                    n_alUnlink(thisNode);
                    n_alLink(thisNode, &seqp->evtq.freeList);
                }
            }
            thisNode = nextNode;
        }
    }

    vs->velocity = 0;
    vs->envPhase = AL_PHASE_RELEASE;
    vs->envGain = 0;
    vs->envEndTime = seqp->curTime + deltaTime;

    func_8002C5A0(voice, 0);
    n_alSynSetVol(voice, 0, deltaTime);
    evt.type = AL_NOTE_END_EVT;
    evt.msg.note.voice = voice;
    deltaTime += 0x7D00;
    n_alEvtqPostEvent(&seqp->evtq, &evt, deltaTime, 0);
}

u8 func_800298E4(SeqPlayer* seqp, SndHandle* voice, s32 killTime) {
    ALLink* thisNode;
    ALLink* nextNode;
    ALEventListItem* thisItem;
    s32 itemTime = 0;
    u8 needsNoteKill = TRUE;

    thisNode = seqp->evtq.allocList.next;
    while (thisNode != NULL) {
        nextNode = thisNode->next;
        thisItem = (ALEventListItem*)thisNode;
        itemTime += thisItem->delta;
        if (thisItem->evt.type == AL_NOTE_END_EVT) {
            if ((SndHandle*)thisItem->evt.msg.note.voice == voice) {
                if (itemTime > killTime) {
                    if ((ALEventListItem*)nextNode) {
                        ((ALEventListItem*)nextNode)->delta += thisItem->delta;
                    }
                    n_alUnlink(thisNode);
                    n_alLink(thisNode, &seqp->evtq.freeList);
                } else {
                    needsNoteKill = FALSE;
                }
                break;
            }
        }
        thisNode = nextNode;
    }
    return needsNoteKill;
}

SeqVoiceState* func_80029A04(SeqPlayer* seqp, u8 key, u8 vel, u8 channel, SndSoundRecord* sound) {
    SeqVoiceState* vs = seqp->vFreeList;

    if (seqp->unk89 > seqp->unk88) {
        return NULL;
    }
    if (vs) {
        seqp->vFreeList = vs->next;
        vs->next = NULL;
        if (!seqp->vAllocHead) {
            seqp->vAllocHead = vs;
        } else {
            seqp->vAllocTail->next = vs;
        }
        seqp->vAllocTail = vs;
        vs->channel = channel;
        vs->key = key;
        vs->velocity = vel;
        vs->voice.clientPrivate = vs;
        vs->envEndTime = 0;
        seqp->unk89++;
        func_800E9070(sound, 1);
    }
    return vs;
}

SeqVoiceState* func_80029B18(SeqPlayer* seqp, u8 key, u8 channel) {
    SeqVoiceState* vs;

    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
        if ((vs->key == key) && (vs->channel == channel) &&
            (vs->phase != AL_PHASE_RELEASE) && (vs->phase != AL_PHASE_SUSTREL)) {
            return vs;
        }
    }
    return NULL;
}

SndSoundRecord* func_80029BA0(SeqPlayer* seqp, u8 key, u8 vel, u8 chan) {
    s32 program = seqp->channels[chan].program;
    s32 l = 1;
    s32 r = func_800E9054(program);
    s32 i;
    ALKeyMap* keymap;
    SndSoundRecord* sound;

    while (r >= l) {
        i = (l + r) / 2;
        sound = func_800E9300(program, i - 1);
        keymap = &sound->keyMap;
        if ((key >= keymap->keyMin) && (key <= keymap->keyMax) &&
            (vel >= keymap->velocityMin) && (vel <= keymap->velocityMax)) {
            seqp->channels[chan].unk34 = i - 1;
            return sound;
        } else if ((key < keymap->keyMin) ||
                   ((vel < keymap->velocityMin) && (key <= keymap->keyMax))) {
            r = i - 1;
        } else {
            l = i + 1;
        }
    }
    return NULL;
}

// func_80029D54
s16 __n_vsVol(SeqVoiceState* vs, SeqPlayer* seqp) {
    u32 t1, t2;

    t1 = (vs->tremelo * vs->velocity * vs->envGain) >> 6;
    t2 = (vs->sound->sampleVolume * seqp->vol * seqp->channels[vs->channel].vol) >> 14;
    if (seqp->channels[vs->channel].fadeLevel != 0xFF) {
        t2 = (seqp->channels[vs->channel].fadeLevel * t2 + 1) >> 8;
    }
    t1 *= t2;
    t1 >>= 15;
    return (s16)t1;
}

// Voice fx mix: channel fx mix adjusted and clamped to 0..0x7F; bit 7 is kept.
// func_80029E64
u8 __n_vsMix(SeqVoiceState* voice, SeqPlayer* seq)
{
    s32 hi;
    s32 x;

    hi = seq->channels[voice->channel].fxmix & 0x80;
    x = (s32) ((f32) ((seq->channels[voice->channel].fxmix & 0x7F) + (s32) (seq->unk7C * 127.0f)) * seq->unk80);

    return ((M127(x) < 0) ? 0 : M127(x)) | hi;
}

// func_80029F5C
s32 __n_vsDelta(SeqVoiceState* vs, s32 t) {
    s32 delta = vs->envEndTime - t;

    if (delta >= 0) {
        return delta;
    } else {
        return AL_GAIN_CHANGE_TIME;
    }
}

// func_80029FA0
u8 __n_vsPan(SeqVoiceState* vs, SeqPlayer* seqp) {
    s32 tmp;

    tmp = seqp->channels[vs->channel].pan + vs->sound->samplePan - AL_PAN_CENTER;
    tmp = MAX(tmp, AL_PAN_LEFT);
    tmp = MIN(tmp, AL_PAN_RIGHT);
    return tmp;
}

void func_8002A024(SeqPlayer* seqp, void* arg1) {
    s32 i;
    s32 program;

    for (program = 0; func_800E9054(program) == 0; program++) {
    }
    for (i = 0; i < seqp->channelCount; i++) {
        func_8002A150(seqp, i);
        func_8002A318(seqp, program, i);
    }
}

void func_8002A0CC(SeqPlayer* seqp) {
    s32 i;

    for (i = 0; i < seqp->channelCount; i++) {
        seqp->channels[i].program = 0;
        func_8002A150(seqp, i);
    }
}

void func_8002A150(SeqPlayer* seqp, s32 chan) {
    seqp->channels[chan].fxId = AL_FX_NONE;
    seqp->channels[chan].fxmix = AL_DEFAULT_FXMIX;
    seqp->channels[chan].pan = AL_PAN_CENTER;
    seqp->channels[chan].vol = AL_VOL_FULL;
    seqp->channels[chan].priority = AL_DEFAULT_PRIORITY;
    seqp->channels[chan].sustain = 0;
    seqp->channels[chan].bendRange = 200;
    seqp->channels[chan].pitchBend = 1.0f;
    seqp->channels[chan].unk10 = 0;
    seqp->channels[chan].fadeLevel = 0xFF;
    seqp->channels[chan].fadeTarget = 0xFF;
    seqp->channels[chan].fadeRate = 0;
    seqp->channels[chan].unk7 = 0;
    seqp->channels[chan].distortion = 0;
    seqp->channels[chan].filterCutoff = 0;
    seqp->channels[chan].filterQ = 0;
    seqp->channels[chan].unk32 = 0;
}

void func_8002A318(SeqPlayer* seqp, s32 program, s32 chan) {
    InstrumentEntry* inst;
    SndSoundRecord* sound;

    inst = func_800E93AC(program);
    seqp->channels[chan].program = program;
    seqp->channels[chan].pan = inst->pan;
    seqp->channels[chan].vol = inst->volume;
    seqp->channels[chan].priority = inst->priority;
    seqp->channels[chan].bendRange = inst->bendRange;
    if (func_800E9054(program) == 0) {
        return;
    }
    sound = func_800E9300(program, 0);
    seqp->channels[chan].unk18 = sound->unk0;
    seqp->channels[chan].unk1C = sound->unk4;
    seqp->channels[chan].unk20 = sound->unk8;
    seqp->channels[chan].unk25 = sound->unkC;
    seqp->channels[chan].unk26 = sound->unkD;
    seqp->channels[chan].unk27 = 0;
    seqp->channels[chan].unk28 = inst->unk4;
    seqp->channels[chan].unk29 = inst->unk5;
    seqp->channels[chan].unk2A = inst->unk6;
    seqp->channels[chan].unk2B = inst->unk7;
    seqp->channels[chan].unk2C = inst->unk8;
    seqp->channels[chan].unk2D = inst->unk9;
    seqp->channels[chan].unk2E = inst->unkA;
    seqp->channels[chan].unk2F = inst->unkB;
    seqp->channels[chan].unk24 = 0;
    seqp->channels[chan].unk31 = 0;
}

void func_8002A6A4(SeqPlayer* seqp, SeqVoiceState* vs) {
    ALEventListItem* thisNode;
    ALEventListItem* nextNode;
    s16 evtType;

    thisNode = (ALEventListItem*)seqp->evtq.allocList.next;
    while (thisNode) {
        nextNode = (ALEventListItem*)thisNode->node.next;
        evtType = thisNode->evt.type;
        if (evtType == AL_TREM_OSC_EVT || evtType == AL_VIB_OSC_EVT) {
            if ((SeqVoiceState*)thisNode->evt.msg.osc.vs == vs) {
                (*seqp->stopOsc)(thisNode->evt.msg.osc.oscState);
                n_alUnlink((ALLink*)thisNode);
                if (nextNode) {
                    nextNode->delta += thisNode->delta;
                }
                n_alLink((ALLink*)thisNode, &seqp->evtq.freeList);
                if (evtType == AL_TREM_OSC_EVT) {
                    vs->flags = vs->flags & 0xFE;
                } else {
                    vs->flags = vs->flags & 0xFD;
                }
                if (!vs->flags) {
                    return;
                }
            }
        }
        thisNode = nextNode;
    }
}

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

// func_8002A890
void n_alSynSetFilterQ(SndHandle* snd, u8 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = __n_allocParam();
        if (evt == NULL) {
            return;
        }
        evt->time = n_syn->time + snd->voice->delay;
        evt->type = 18;
        evt->value.i = value;
        evt->next = 0;
        n_alEnvmixerParam(snd->voice, 3, evt);
    }
}

// func_8002A940
ReverbFx *n_alSynGetFXRef(s16 bus) {
    AudioSynthBus* m = n_syn->unk30;

    if (m->handler == n_alFxPull) {
        return n_syn->auxBus[bus].fx;
    } else {
        return NULL;
    }
}

// func_8002A9B8
PoleFilter* n_alSynGetFilterRef(s16 bus) {
    AudioSynthBus* m = n_syn->unk30;

    if (m->handler == n_alFxPull) {
        return n_syn->auxBus[bus].filter;
    } else {
        return NULL;
    }
}

// func_8002AA30
void n_alSynSetFXParam(ReverbFx *fx, s16 paramID, s32 *param) {
    ReverbFx *f = fx;

    n_alFxParamHdl(f, paramID, param);
}

// func_8002AA74
void n_alSynSetFilterParam(PoleFilter* filter, s16 paramID, s32 *param) {
    if (paramID == 8) {
        filter->unk2 = *param * 0.1f;
    } else if (paramID == 9) {
        filter->unk0 = *param;
    }
    _init_resonantLpfilter(filter, n_syn->outputRate);
}
