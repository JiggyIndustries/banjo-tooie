#ifndef __CORE2_ACTOREVENT_H__
#define __CORE2_ACTOREVENT_H__

#include "common.h"
#include "overlays.h"
#include "props.h"
#include "core2/actor_array.h"
#include "core2/actorlist.h"
#include "actorevents.h"

void event_setVec3(f32*);
void event_getVec3(f32*);
f32 event_getFloat(void);
//Store a pointer in reserved memory
void event_setPointer(void*);
//Retrieve a pointer from reserved memory
void* event_getPointer(void);

//Send an event to the actor's event handler
s32 event_sendToActor(Actor*, ActorEventId, s32);

//Send an event to Actor that has Unk80132ED0*
s32 event_sendToActorByMarker(Unk80132ED0*, ActorEventId, s32);

//Send an event to items of type
s32 event_sendToActorsOfType(PropId propId, ActorEventId eventId, s32);
s32 event_sendToAllActors(s32, s32);
s32 event_sendToActorsInRadius(f32*, f32, s32, s32);
s32 event_sendToPropActorsNear(f32*, s32, s32);
#endif // __CORE2_ACTOREVENT_H__
