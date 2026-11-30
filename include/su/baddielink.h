#ifndef __SU_BADDIE_LINK_H__
#define __SU_BADDIE_LINK_H__

#include "common.h"
#include "core2/actorlist.h"
#include "su/baddiefind.h"

typedef struct {
    Unk80132ED0* marker;
    s32 id;
} BaddieLink;

void _subaddielink_entrypoint_0(BaddieLink *);
void _subaddielink_entrypoint_1(BaddieLink *, Unk80132ED0*);
s32 _subaddielink_entrypoint_2(BaddieLink *);
s32 _subaddielink_entrypoint_3(BaddieLink *);
Actor* _subaddielink_entrypoint_4(BaddieLink *);
void _subaddielink_entrypoint_5(BaddieLink *, BaddieLink *);

#endif
