#include "ch/climbbase.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ s32 unkC;
} ClimbBaseData;

#define CLIMBBASE_DATA(a) ((ClimbBaseData*)(a)->actorData)

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ f32 scale;
} ClimbBaseScale;

void func_80800200_chclimbbase(Actor* arg0);
void func_80800128_chclimbbase(Actor* arg0);

ClimbBaseScale D_808003B0_chclimbbase[4] = {{1, 1.01f}, {2, 1.02f}, {3, 1.03f}, {4, 0.0f}};
ActorData D_808003D0_chclimbbase = {MARKER_035_CLIMB_BASE, PROP_1F9_CLIMB_BASE_POLE, 0, 1, NULL, func_80800200_chclimbbase, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_80800128_chclimbbase, actor_new,
    {{-32768, 9730}}, NULL, NULL};
ActorData D_80800418_chclimbbase = {MARKER_035_CLIMB_BASE, PROP_16E_CLIMB_BASE_LADDER, 0, 1, NULL, func_80800200_chclimbbase, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_80800128_chclimbbase, actor_new,
    {{-32768, 9730}}, NULL, NULL};

s32 func_80800000_chclimbbase(Actor* arg0, f32 arg1[3])
{
    f32 posA[3];
    f32 posB[3];
    f32 distA;
    f32 distB;
    s32 foundA;
    s32 foundB;

    foundA = _gccubesearch_entrypoint_13(posA, PROP_1FA_CLIMB_TOP, arg0->position);
    foundB = _gccubesearch_entrypoint_13(posB, PROP_1FB_CLIMB_TOP_TO_EXIT, arg0->position);
    if (!foundA && !foundB) {
        return FALSE;
    }
    if (foundA && foundB) {
        distA = ml_vec3f_horizontal_distance_zero_likely(arg0->position, posA);
        distB = ml_vec3f_horizontal_distance_zero_likely(arg0->position, posB);
        if (distB < distA) {
            foundA = FALSE;
        }
    }
    if (foundA) {
        ml_vec3f_copy(arg1, posA);
        arg0->unk6C_0 = 1;
    } else {
        ml_vec3f_copy(arg1, posB);
        arg0->unk6C_0 = 2;
    }
    return TRUE;
}

s32 func_808000FC_chclimbbase(void)
{
    if (_gclevel_entrypoint_4(0x80)) {
        return 2;
    }
    return 1;
}

void func_80800128_chclimbbase(Actor* arg0)
{
    ClimbBaseScale* entry;

    func_80800000_chclimbbase(arg0, CLIMBBASE_DATA(arg0)->target);
    entry = D_808003B0_chclimbbase;
    if (arg0->scale == 1.0f) {
        CLIMBBASE_DATA(arg0)->unkC = func_808000FC_chclimbbase();
    } else {
        while ((entry->unk0 != 4) && (entry->scale != arg0->scale)) {
            entry++;
        }
        CLIMBBASE_DATA(arg0)->unkC = entry->unk0;
    }
    arg0->unk7C = (s32)ml_vec3f_distance(arg0->position, CLIMBBASE_DATA(arg0)->target) + 500;
}

void func_80800200_chclimbbase(Actor* arg0)
{
    f32 diff[3];
    f32 range;
    f32 playerPos[3];

    range = (s32)(arg0->unk74_7 + 0x19);
    func_8010D254(playerPos);
    ml_getdiff_vec3f(diff, arg0->position, playerPos);
    if (diff[0] * diff[0] + diff[2] * diff[2] < range * range) {
        if (arg0->position[1] < playerPos[1] && playerPos[1] <= CLIMBBASE_DATA(arg0)->target[1]) {
            switch (arg0->unk6C_9) {
                case PROP_1F9_CLIMB_BASE_POLE:
                    func_800F7F50(character_getActiveIndex(), arg0->position, CLIMBBASE_DATA(arg0)->target, arg0->unk74_7, arg0->unk6C_0, CLIMBBASE_DATA(arg0)->unkC);
                    break;

                case PROP_16E_CLIMB_BASE_LADDER:
                    func_800F7F00(character_getActiveIndex(), arg0->position, CLIMBBASE_DATA(arg0)->target, arg0->unk74_7, arg0->unk6C_0, CLIMBBASE_DATA(arg0)->unkC, arg0->rotation[1]);
                    break;
            }
        }
    }
}

ActorData* chclimbbase_entrypoint_0(void)
{
    return &D_808003D0_chclimbbase;
}
ActorData* chclimbbase_entrypoint_1(void)
{
    return &D_80800418_chclimbbase;
}
