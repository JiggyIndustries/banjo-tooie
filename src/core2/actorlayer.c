#include "core2/actorlayer.h"

void func_8010A730(Actor *arg0, GraphicsBuffers *arg1) {
}

void func_8010A73C(Actor* arg0, GraphicsBuffers *arg1) {
    actor_getModel(arg0->unk0);
}

void func_8010A764(Actor* arg0, GraphicsBuffers* arg1) {
    actor_getActorData(arg0)->unk14_func(arg0, arg1);
}

// func_8010A79C
void actor_drawIfVisible(Actor* arg0, GraphicsBuffers* arg1) {
    if (arg0->unk7C_15 && !arg0->unk64_17 && arg0->unk64_16) {
        actor_getActorData(arg0)->unk14_func(arg0, arg1);
    }
}

void func_8010A800(Actor* arg0, s32 arg1) {
    arg0->unk0->unk28_1 = 1 << arg1;
}

void func_8010A828(Actor* arg0, u32 arg1) {
    arg0->unk0->unk28_1 = arg1;
}

u32 func_8010A848(Actor* arg0) {
    return arg0->unk0->unk28_1;
}

void func_8010A85C(Actor* arg0, s32 arg1) {
    arg0->unk74_0 = arg1;
}

void func_8010A874(GraphicsBuffers *arg0) {
    Actor* actor;
    s32 index;
    Unk80132ED0* marker;
    s32 mask;
    s16 position[3];
    s32 i;
    s32 bit;

    func_800EB800();
    viewport_getPosition_vec3s(position);
    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index)) {
        marker = actor->unk0;
        if (marker->unk14 != 0 && actor->unk64_16 && (!actor->unk78 || _subaddiezone_entrypoint_1(actor))) {
            mask = marker->unk28_1;
            for (bit = 1, i = 0; i < 7; i++, bit <<= 1) {
                if (mask & bit) {
                    func_800EB3D0(marker->unk0, i, position);
                }
            }
        }
    }
}
