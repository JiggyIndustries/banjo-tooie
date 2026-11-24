#include "su/baddielink.h"

typedef struct {
    Unk80132ED0* marker;
    s32 id;
} BaddieLink;

void subaddielink_entrypoint_0(BaddieLink* link)
{
    link->id = 0;
    link->marker = NULL;
}

void subaddielink_entrypoint_1(BaddieLink* link, Unk80132ED0* marker)
{
    if (marker != NULL) {
        link->id = marker->unk12_1;
        link->marker = marker;
    } else {
        subaddielink_entrypoint_0(link);
    }
}

s32 subaddielink_entrypoint_2(BaddieLink* link)
{
    if (link->marker != NULL) {
        if (link->id == link->marker->unk12_1 && !func_80106790(link->marker)->unk64_17) {
            return TRUE;
        }
        link->marker = NULL;
        link->id = 0;
    }
    return FALSE;
}

s32 subaddielink_entrypoint_3(BaddieLink* link)
{
    Actor* actor;

    link->marker = NULL;
    if (link->id != 0) {
        actor = _subaddiefind_entrypoint_8(link->id);
        if (actor != NULL) {
            link->marker = actor->unk0;
        }
    }
    return link->marker != NULL;
}

Actor* subaddielink_entrypoint_4(BaddieLink* link)
{
    if (!subaddielink_entrypoint_2(link)) {
        return NULL;
    }
    return func_80106790(link->marker);
}

void subaddielink_entrypoint_5(BaddieLink* src, BaddieLink* dst)
{
    dst->marker = src->marker;
    dst->id = src->id;
}
