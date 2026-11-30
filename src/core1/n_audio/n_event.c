#include "core1/n_audio/n_event.h"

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
