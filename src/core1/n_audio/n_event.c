#include "core1/n_audio/n_event.h"

extern AudioSynth* n_syn;

s32 _n_allocatePVoice(SndVoice** pvoice, s16 priority);

// func_800263C0
void n_alEvtqNew(ALEventQueue* evtq, ALEventListItem* items, s32 itemCount) {
    s32 i;

    evtq->eventCount = 0;
    evtq->allocList.next = NULL;
    evtq->allocList.prev = NULL;
    evtq->freeList.next = NULL;
    evtq->freeList.prev = NULL;

    for (i = 0; i < itemCount; i++) {
        n_alLink((ALLink*)&items[i], &evtq->freeList);
    }
}

// func_8002645C
s32 n_alEvtqNextEvent(ALEventQueue* evtq, SeqEvent* evt) {
    ALEventListItem* item;
    s32 delta;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem*)evtq->allocList.next;
    if (item) {
        n_alUnlink((ALLink*)item);
        bcopy(&item->evt, evt, sizeof(*evt));
        n_alLink((ALLink*)item, &evtq->freeList);
        delta = item->delta;
    } else {
        evt->type = -1;
        delta = 0;
    }
    osSetIntMask(mask);
    return delta;
}

// func_80026500
void n_alEvtqPostEvent(ALEventQueue* evtq, SeqEvent* evt, s32 delta, s32 arg3) {
    ALEventListItem* item;
    ALEventListItem* nextItem;
    ALLink* node;
    s32 postAtEnd = 0;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem*)evtq->freeList.next;
    if (!item) {
        osSetIntMask(mask);
        return;
    }
    if (!item->node.next && !arg3) {
        osSetIntMask(mask);
        return;
    }
    n_alUnlink((ALLink*)item);
    bcopy(evt, &item->evt, sizeof(*evt));
    if (delta == AL_EVTQ_END) {
        postAtEnd = -1;
    }
    for (node = &evtq->allocList; node != NULL; node = node->next) {
        if (!node->next) {
            if (postAtEnd) {
                item->delta = 0;
            } else {
                item->delta = delta;
            }
            n_alLink((ALLink*)item, node);
            break;
        } else {
            nextItem = (ALEventListItem*)node->next;
            if (delta < nextItem->delta) {
                item->delta = delta;
                nextItem->delta -= delta;
                n_alLink((ALLink*)item, node);
                break;
            }
            delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

// func_800266B0
void n_alEvtqFlushType(ALEventQueue* evtq, s16 type) {
    ALLink* thisNode;
    ALLink* nextNode;
    ALEventListItem* thisItem;
    ALEventListItem* nextItem;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != NULL) {
        nextNode = thisNode->next;
        thisItem = (ALEventListItem*)thisNode;
        nextItem = (ALEventListItem*)nextNode;
        if (thisItem->evt.type == type) {
            if (nextItem) {
                nextItem->delta += thisItem->delta;
            }
            n_alUnlink(thisNode);
            n_alLink(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

// func_80026780
void n_alSynAddPlayer(ALPlayer* client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = n_syn->curSamples;
    client->next = n_syn->head;
    n_syn->head = client;
    osSetIntMask(mask);
}

// func_800267F0
void n_alSynAddSndPlayer(ALPlayer* client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = n_syn->curSamples;
    client->next = n_syn->head;
    n_syn->head = client;
    osSetIntMask(mask);
}

// func_80026860
void n_alSynAddSeqPlayer(ALPlayer* client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = n_syn->curSamples;
    client->next = n_syn->head;
    n_syn->head = client;
    osSetIntMask(mask);
}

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
