#include "su/chase.h"

typedef struct {
    s32 frame;
    Unk80132ED0* marker;
} ChaseTarget;

typedef struct {
    Unk80132ED0* marker;
    s32 unk4;
    u32 unk8_1 : 31;
    u32 unk8_0 : 1;
} ChaseProp;

void func_808000A8_suchase(ChaseTarget* target, f32 position[3]);

ChaseTarget D_808001D0_suchase = {-1, NULL};

Unk80132ED0* suchase_entrypoint_0(void)
{
    s32 frame;
    f32 position[3];

    frame = globalTimer_getTime();
    if (frame != D_808001D0_suchase.frame) {
        func_8010D254(position);
        D_808001D0_suchase.marker = NULL;
        D_808001D0_suchase.frame = frame;
        func_808000A8_suchase(&D_808001D0_suchase, position);
    }
    return D_808001D0_suchase.marker;
}

int suchase_entrypoint_1(Actor* arg0)
{
    Unk80132ED0* marker;

    marker = suchase_entrypoint_0();
    return marker == NULL || marker == arg0->unk0;
}

void func_808000A8_suchase(ChaseTarget* target, f32 position[3])
{
    f32 best;
    Cube **cube;
    ChaseProp* prop;
    ChaseProp* end;
    Unk80132ED0* marker;
    Actor* actor;
    f32 dist;

    best = 1e10f;
    for (cube = func_800BE444(position); *cube != NULL; cube++) {
        prop = func_800E9E88(*cube);
        end = func_800E9EB4(*cube);
        for (; prop < end; prop++) {
            if (prop->unk8_0) {
                marker = prop->marker;
                if (marker->unk18_16) {
                    actor = actorList_getFromMarker(marker);
                    if (!actor->unk64_29 && actor->unk64_30) {
                        dist = ml_vec3f_distance_sq(actor->position, position);
                        if (dist < best) {
                            target->marker = marker;
                            best = dist;
                        }
                    }
                }
            }
        }
    }
}
