#include "ch/floorbubbles.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ f32 unk4;
} FloorbubblesData;

#define FLOORBUBBLES_DATA(a) ((FloorbubblesData *) (a)->actorData)

void func_80800000_chfloorbubbles(Actor* arg0);
void func_80800244_chfloorbubbles(Actor *arg0);
void func_8080010C_chfloorbubbles(Actor* arg0);

s16 D_80800270_chfloorbubbles[46] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 22, 4100, 44, 0, 50, 0, 0, 70, 0, 27, 150, 200, 7, 1, 21, 0, 204, 43, 384, 640, 10,
    -12, -100, -12, 12, 0, 12, 32, -1, -257, 34, 30, 38, 20, 25, 47, 64, 64, 0, 0, 25, 0, 51, 0
};
ActorData D_808002CC_chfloorbubbles = {MARKER_20F_FLOOR_BUBBLES, PROP_2AF_FLOOR_BUBBLES, ASSET_674_MODEL_ENEMY_TORCH, 1, NULL, func_80800000_chfloorbubbles, func_80105834, func_8010A730,
    0x9C4, 0, 0.0f, 0, 0, {{0, 0}}, func_80800244_chfloorbubbles, NULL, 0x78, 0,
    func_8080010C_chfloorbubbles, actor_new, {{-32768, 1538}}, NULL, NULL};

/* additional mem 0 holds 10 bubble spawn points on the floor; actorData[1] is the floor height */
void func_80800000_chfloorbubbles(Actor* arg0)
{
    f32 (*points)[3];
    s32 count;
    Emitter *emitter;

    points = actor_getAdditionalMem(arg0, 0);
    if (rand_f() < 0.1f) {
        count = rand_iBounded(0, 5);
        emitter = func_800B53A4(count);
        func_800BABB8(emitter, points[arg0->unk6C_0], NULL, 1.0f, D_80800270_chfloorbubbles);
        func_800BA568(emitter, FLOORBUBBLES_DATA(arg0)->unk4);
        func_800BA22C(emitter, count);
        if (rand_f() < 0.75f) {
            arg0->unk6C_0 = rand_iBounded(0, 10);
        }
    }
}

void func_8080010C_chfloorbubbles(Actor* arg0)
{
    f32 (*points)[3];
    s32 i;
    f32 yaw;

    points = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 10; i++) {
        yaw = rand_fBounded(0.0f, 359.0f);
        ml_vec3f_getVecFromYaw(points[i], yaw, rand_fBounded(0.0f, (s32)(arg0->unk74_7 * 10)));
        ml_vec3f_add(points[i], arg0->position);
        _subaddie3d_entrypoint_0(points[i], 100.0f, -100.0f, &points[i][1]);
    }
    _subaddie3d_entrypoint_1(arg0->position, 500.0f, 0.0f, &FLOORBUBBLES_DATA(arg0)->unk4);
}

void func_80800244_chfloorbubbles(Actor *arg0) 
{
}
ActorData* chfloorbubbles_entrypoint_0(void)
{
    return &D_808002CC_chfloorbubbles;
}
