#include "core1/1E3DEF0.h"

extern AudioSynth* D_800411F4;

s32 func_80026AA4(SndVoice** pvoice, s16 priority);

typedef struct TTHandleB_s {
    u8 pad0[0x8];
    struct TTPlayerB_s *unk8;
    s32 unkC;
    u8 pad10[4];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
} TTHandleB;
typedef struct TTPlayerB_s {
    u8 pad0[0x8];
    TTHandleB *unk8;
    u8 padC[0x7C];
    s32 unk88;
} TTPlayerB;
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
} TTParamsB;
typedef struct {
    s32 unk0;
    s32 unk4;
    s16 type;
    u8 padA[2];
    s32 unkC;
    s32 unk10;
} TTQEvtH;
typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} TTAMgrH;

void func_800263C0(ALEventQueue* evtq, ALEventListItem* items, s32 itemCount) {
    s32 i;

    evtq->eventCount = 0;
    evtq->allocList.next = NULL;
    evtq->allocList.prev = NULL;
    evtq->freeList.next = NULL;
    evtq->freeList.prev = NULL;

    for (i = 0; i < itemCount; i++) {
        func_80020E40((ALLink*)&items[i], &evtq->freeList);
    }
}

s32 func_8002645C(ALEventQueue* evtq, SeqEvent* evt) {
    ALEventListItem* item;
    s32 delta;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem*)evtq->allocList.next;
    if (item) {
        func_80020E74((ALLink*)item);
        bcopy(&item->evt, evt, sizeof(*evt));
        func_80020E40((ALLink*)item, &evtq->freeList);
        delta = item->delta;
    } else {
        evt->type = -1;
        delta = 0;
    }
    osSetIntMask(mask);
    return delta;
}

void func_80026500(ALEventQueue* evtq, SeqEvent* evt, s32 delta, s32 arg3) {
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
    func_80020E74((ALLink*)item);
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
            func_80020E40((ALLink*)item, node);
            break;
        } else {
            nextItem = (ALEventListItem*)node->next;
            if (delta < nextItem->delta) {
                item->delta = delta;
                nextItem->delta -= delta;
                func_80020E40((ALLink*)item, node);
                break;
            }
            delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

void func_800266B0(ALEventQueue* evtq, s16 type) {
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
            func_80020E74(thisNode);
            func_80020E40(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

void func_80026780(ALPlayer* client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = D_800411F4->unk20;
    client->next = D_800411F4->unk0;
    D_800411F4->unk0 = client;
    osSetIntMask(mask);
}

void func_800267F0(ALPlayer* client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = D_800411F4->unk20;
    client->next = D_800411F4->unk0;
    D_800411F4->unk0 = client;
    osSetIntMask(mask);
}

void func_80026860(ALPlayer* client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = D_800411F4->unk20;
    client->next = D_800411F4->unk0;
    D_800411F4->unk0 = client;
    osSetIntMask(mask);
}

// alSynAllocVoice: assign a voice, stealing one by fading it out when none is free.
s32 func_800268D0(SndHandle* h, ALVoiceConfig* params)
{
    TTPlayerB *voice = 0;
    TTQEvtH *evt;
    s32 stolen;

    ((TTHandleB *)h)->unk16 = ((TTParamsB *)params)->unk0;
    ((TTHandleB *)h)->unk1A = ((TTParamsB *)params)->unk4;
    ((TTHandleB *)h)->unkC = 0;
    ((TTHandleB *)h)->unk18 = ((TTParamsB *)params)->unk2;
    ((TTHandleB *)h)->unk14 = 0;
    ((TTHandleB *)h)->unk8 = 0;

    stolen = func_80026AA4(&voice, ((TTParamsB *)params)->unk0);

    if (voice) {
        if (stolen) {
            voice->unk88 = 0x228;
            voice->unk8->unk8 = 0;
            voice->unk8 = ((TTHandleB *)h);
            ((TTHandleB *)h)->unk8 = voice;

            evt = func_80021794();
            if (evt) {
                evt->unk4 = ((TTAMgrH *) D_800411F4)->unk1C;
                evt->type = 0xB;
                evt->unkC = 0;
                evt->unk10 = 0x170;
                func_8002B684(((TTHandleB *)h)->unk8, 3, evt);
            } else {
            }

            evt = func_80021794();
            if (evt) {
                evt->unk4 = ((TTAMgrH *) D_800411F4)->unk1C + voice->unk88;
                evt->type = 0xF;
                evt->unk0 = 0;
                func_8002B684(((TTHandleB *)h)->unk8, 3, evt);
            } else {
            }
        } else {
            voice->unk88 = 0;
            voice->unk8 = ((TTHandleB *)h);
            ((TTHandleB *)h)->unk8 = voice;
        }
    }

    return voice != 0;
}

s32 func_80026AA4(SndVoice** pvoice, s16 priority) {
    ALLink* dl;
    SndVoice* pv;
    s32 stolen = 0;

    if ((dl = D_800411F4->unk14.next) != NULL) {
        *pvoice = (SndVoice*)dl;
        func_80020E74(dl);
        func_80020E40(dl, &D_800411F4->unkC);
    } else if ((dl = D_800411F4->unk4.next) != NULL) {
        *pvoice = (SndVoice*)dl;
        func_80020E74(dl);
        func_80020E40(dl, &D_800411F4->unkC);
    } else {
        for (dl = D_800411F4->unkC.next; dl != NULL; dl = dl->next) {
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
