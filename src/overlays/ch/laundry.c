#include "ch/laundry.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} LaundryData;

#define LAUNDRY_DATA(a) ((LaundryData *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 playerId;
    /* 0x01 */ u8 done;
    /* 0x04 */ f32 timer;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 frame;
} LaundryMem;

void func_808003A0_chlaundry(Actor* arg0);

void func_80800218_chlaundry(Actor* arg0);
s32 func_80800288_chlaundry(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_80800400_chlaundry = {MARKER_274_LAUNDRY, PROP_162_LAUNDRY, ASSET_9D1_SPRITE_UNDERWEAR, 1, NULL, func_80800218_chlaundry, func_80105834, _subaddiedraw25d_entrypoint_2,
    0, 0, 1.0f, 0, 0, {{0, 4}}, NULL, NULL, 0x1C, 0, NULL, actor_new, {{-32768,
    2}}, func_80800288_chlaundry, NULL};
s16 D_80800448_chlaundry[32] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 32, -3896, -14256, 44, -20, 30, -20, 20, 50, 20, 34, 51, 64, 332, 384, 38, 0, 0, -50,
    0, 0, 50, 21, 25, 30, 43, 179, 179, 0, 0
};
s16 D_80800488_chlaundry[2] = {282, 0};
s16 D_8080048C_chlaundry[18] = {19, SFX_41F_ORANGE_SPLAT, 22, 15000, 13, 243, 281, 1, 1000, 5000, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chlaundry_entrypoint_0(void)
{
    return &D_80800400_chlaundry;
}

f32 func_8080000C_chlaundry(Actor* arg0)
{
    LaundryMem* mem = actor_getAdditionalMem(arg0, 0);
    f32 val = func_800C5190(func_800A940C(mem->playerId));

    if (2.0f < val) {
        val = 2.0f;
    }
    return val;
}

void func_80800058_chlaundry(Actor* arg0, f32 arg1)
{
    f32 frame;
    Unk80132ED0* other;
    s32 hit;
    s32 move;
    LaundryMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->timer < 2.5f) {
        func_800BABB8(func_800B5BE4(0x19), arg0->position, NULL, 1.0f, D_80800488_chlaundry);
    }
    frame = mem->frame + time_getDelta() * 24.0f;
    mem->frame = ml_remainder_f(frame, func_800AF5A0(func_800EC3E8(arg0->unk0)));
    arg0->unk0->unk0->unkA_11 = (s32)mem->frame;
    arg0->unk0->unk20s = 0;
    actor_enableCollision(arg0);
    other = func_800CD820(arg0->unk0, mem->unkC, arg0->position, 40.0f);
    hit = (other != NULL);
    if (other) {
        _glhittableDll_entrypoint_1(arg0->unk0, other);
    }
    actor_disableCollision(arg0);
    ml_vec3f_copy(mem->unkC, arg0->position);
    move = func_8010B990(arg0, 0x100004);
    if (move == 0x20) {
        func_8010AA78(arg0->position);
    }
    if (hit || move == 0x20 || func_8080000C_chlaundry(arg0) * 4.0f < mem->timer) {
        mem->done = TRUE;
    }
}

void func_80800218_chlaundry(Actor* arg0)
{
    f32 timer;
    f32 delta;
    LaundryMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    timer = mem->timer;
    delta = time_getDelta();
    func_80800058_chlaundry(arg0, delta);
    mem->timer = timer + delta;
    if (mem->done) {
        func_808003A0_chlaundry(arg0);
        actor_mark_delete(arg0);
    }
}

s32 func_80800288_chlaundry(Actor *arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

Actor* chlaundry_entrypoint_1(f32* arg0, f32* arg1, f32* arg2, s32 playerId)
{
    Actor* actor;
    f32 sp40[3];
    s32 sp34[3];
    LaundryMem* mem;

    func_800FAB50(arg0, arg1, sp40, 0x24200A1, 15.0f);
    ml_vec3f_to_vec3i(sp34, arg1);
    actor = actor_spawnWithYaw_s32(PROP_162_LAUNDRY, sp34, 0);
    mem = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(mem->unkC, actor->position);
    mem->playerId = playerId;
    mem->done = FALSE;
    mem->timer = 0.0f;
    actor->scale = 0.5f;
    LAUNDRY_DATA(actor)->unk1C = -800.0f;
    mem->unk8 = -22000.0f;
    ml_vec3f_copy(LAUNDRY_DATA(actor)->unk10, arg2);
    mem->frame = 0.0f;
    func_800BABB8(func_800B5BE4(0x19), actor->position, NULL, 1.0f, D_80800448_chlaundry);
    return actor;
}

void func_808003A0_chlaundry(Actor* arg0)
{
    func_8010D930(0, -1, arg0->position, D_8080048C_chlaundry);
    _fxsparkle_entrypoint_1(arg0->position, 0xD);
}
