#ifndef __BA_ATTACH_H__
#define __BA_ATTACH_H__

#include "ba/playerstate.h"

typedef struct ba_attach_s {
    ActorMarker *unk0;
    void (*unk4)(ActorMarker *, s32, u32, s32);
} BaAttach;

s32 baattach_entrypoint_0(void);
s32 baattach_entrypoint_1(PlayerState *self);
s32 _baattach_entrypoint_1(PlayerState *self);
s32 _baattach_entrypoint_2(PlayerState *, ActorMarker *, void (*)(ActorMarker *, s32, u32, s32));
s32 baattach_entrypoint_2(PlayerState *self, ActorMarker *arg1, void (*arg2)(ActorMarker *, s32, u32, s32));
void baattach_entrypoint_3(PlayerState *self);
void _baattach_entrypoint_3(PlayerState*);
void baattach_entrypoint_4(PlayerState *self);
void _baattach_entrypoint_4(PlayerState*);
void _baattach_entrypoint_5(PlayerState *, ActorMarker *);
void baattach_entrypoint_5(PlayerState *self, ActorMarker *arg1);
void baattach_entrypoint_6(PlayerState *self, s32 arg1, s32 arg2, s32 arg3);
void _baattach_entrypoint_6(PlayerState *self, s32 arg1, s32 arg2, s32 arg3);

#endif // __BA_ATTACH_H__
