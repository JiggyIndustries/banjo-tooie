#include "core2/actorevent.h"

// D_80135A70
f32 sEventVec3[3];
// D_80135A7C
f32 sEventFloat;
// D_80135A80
void* sEventPointer;

// Matching: the cube's entries (Unk80132ED0_2) read as words; bit 0 of the word at 0x8 is unkA_0, the actor flag.
typedef struct {
    Unk80132ED0 *prop;
    s32 unk_4;
    u32 flags;
} Entry1013;


// func_80101010
void event_setVec3(f32* arg0)
{
    ml_vec3f_copy(sEventVec3, arg0);
}

// func_80101038
void event_getVec3(f32* arg0)
{
    ml_vec3f_copy(arg0, sEventVec3);
}

// func_8010105C
void event_setFloat(f32 arg0) {
    sEventFloat = arg0;
}

// func_80101068
f32 event_getFloat(void) {
    return sEventFloat;
}

// func_80101074
void event_setPointer(void* arg0) {
    sEventPointer = arg0;
}

// func_80101080
void* event_getPointer(void)
{
    return sEventPointer;
}

// Calls the actor type's message handler (ActorInfo+0x40) with (msg, arg).
// Returns -1 when the actor does not accept messages.
s32 event_sendToActor(Actor* actor, ActorEventId msg, s32 arg)
{
    ActorData *info;
    s32 result;
    s32 unk_0;
    s32 ovl;

    if (actor->unk74_28) {
        ovl = func_80081D34(actor->pointerToSyscallEntry);
        if (ovl != 0) {
            unk_0 = func_80081D80(ovl);
        } else {
            unk_0 = 0;
        }
        info = actor_getActorData(actor);
        result = info->eventHandler(actor, msg, arg);
        if (ovl != 0 && unk_0 == 0 && result <= 0) {
            func_800819B4((Syscall *) actor->pointerToSyscallEntry);
        }
        return result;
    }
    return -1;
}

// func_8010114C
s32 event_sendToActorByMarker(Unk80132ED0* prop, ActorEventId msg, s32 arg)
{
    return event_sendToActor(actorList_getFromMarker(prop), msg, arg);
}

s32 event_sendToActorsOfType(PropId propId, ActorEventId eventId, s32 arg2)
{
    Actor* actorToCheck;
    s32 LastIndex;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    actorToCheck = actorList_getLast(&LastIndex);
    //Loop through the actors to find matching propIds to send events to
    while (actorToCheck != NULL)
    {
        if (!(actorToCheck->unk64_17) && (propId == actorToCheck->unk6C_9))
        {
            //Send the event to the actor's event handler
            temp_v0 = event_sendToActor(actorToCheck, eventId, arg2);
            if ((temp_v0 > 0) && (var_s0 == 0))
            {
                var_s0 = temp_v0;
            }
        }
        //Get the next Actor in the list
        actorToCheck = actorList_getNext(&LastIndex);
    }
    return var_s0;
}

// func_80101238
s32 event_sendToAllActors(s32 eventId, s32 arg2)
{
    Actor* actor;
    s32 index;
    s32 ret;
    s32 result;

    result = 0;
    actor = actorList_getLast(&index);
    while (actor != NULL)
    {
        if (!(actor->unk64_17))
        {
            ret = event_sendToActor(actor, eventId, arg2);
            if ((ret > 0) && (result == 0))
            {
                result = ret;
            }
        }
        actor = actorList_getNext(&index);
    }
    return result;
}

// func_801012D0
s32 event_sendToActorsInRadius(f32* position, f32 radius, s32 eventId, s32 arg2)
{
    Actor* actor;
    s32 index;
    s32 ret;
    s32 result;

    result = 0;
    radius *= radius;
    actor = actorList_getLast(&index);
    while (actor != NULL)
    {
        if (!(actor->unk64_17) && (ml_vec3f_distance_sq(actor->position, position) < radius))
        {
            ret = event_sendToActor(actor, eventId, arg2);
            if ((ret > 0) && (result == 0))
            {
                result = ret;
            }
        }
        actor = actorList_getNext(&index);
    }
    return result;
}

// Sends msg to prop-attached actors in the cubes around pos.
// func_801013A8
s32 event_sendToPropActorsNear(f32 *pos, s32 msg, s32 arg)
{
    Entry1013 *entry;
    Entry1013 *entry_end;
    s32 result;
    s32 reply;
    Cube **cubes;
    Cube *cube;
    Actor *actor;
    f32 dist_sq;
    Entry1013 *cube_end;
    Unk80132ED0 *prop;
    cubes = func_800BE3F8(*(f32 **) &pos);
    result = 0;
    // BUG: the second loop tests the reply without setting it, so it sees the first loop's last one.
#ifdef AVOID_UB
    reply = 0;
#endif
    for (; *cubes; cubes++) {
        entry = func_800E9E88(*cubes);
        entry_end = func_800E9EB4(*cubes);
        for (; entry < entry_end; entry++) {
            if ((entry->flags & 1) &&
                (prop = entry->prop, prop->unk18_16)) {
                reply = event_sendToActorByMarker(prop, msg, arg);
                if (reply > 0 && !result)
                    result = reply;
            }
        }
    }
    cube = func_800BDC44();
    entry = func_800E9E88(cube);
    cube_end = func_800E9EB4(cube);
    for (; entry < cube_end; entry++) {
        if ((entry->flags & 1) &&
            (prop = entry->prop, prop->unk18_16)) {
            actor = actorList_getFromMarker(prop);
            dist_sq = ml_vec3f_distance_sq(actor->position, pos);
            if (dist_sq < (1.5f * func_800BDC5C()) * (func_800BDC5C() * 1.5f)) {
                event_sendToActor(actor, msg, arg);
                if (reply > 0 && !result)
                    result = reply;
            }
        }
    }
    return result;
}
