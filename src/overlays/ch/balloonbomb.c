#include "ch/balloonbomb.h"

#define BALLOONBOMB_DATA(arg0) ((BalloonBombActorData*)(arg0->actorData))

void func_80800230_chballoonbomb(Actor* arg0, f32 arg1, s32 arg2);
void func_80800294_chballoonbomb(Actor* arg0);
void func_80800440_chballoonbomb(Actor* arg0);

void func_80800118_chballoonbomb(Actor* arg0);
void func_8080000C_chballoonbomb(Actor* arg0);
s32 func_808001F8_chballoonbomb(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808004B0_chballoonbomb = {MARKER_18F_BALLOON_BOMB, PROP_13D_BALLOON_BOMB, ASSET_93E_MODEL_BALLOON_BOMB, 1, NULL, func_80800118_chballoonbomb, func_80105834, actor_draw,
    0, 0x752F, 0.8f, 0, 0, {{0, 1030}}, NULL, func_80108ED0, 4, 0, func_8080000C_chballoonbomb,
    actor_new, {{0, 0}}, func_808001F8_chballoonbomb, NULL};
s16 D_808004F8_chballoonbomb[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 24, 1, 8000, 20000, 0, 0};
s16 D_8080050C_chballoonbomb[26] = {
    275, 29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 22, 4096, 21, 0, 179, 43, 307, 409, 34, 76, 89, 38, 51, 14, 10, 20, 45, 1200,
    1500, 27, -100, -200, 0
};
s16 D_80800540_chballoonbomb[30] = {
    275, 22, 4096, 21, 0, 204, 43, 307, 409, 34, 256, 256, 102, 153, 14, 10, 20, 45, 1200, 1500, 27,
    -100, -200, 39, 200, 200, 400, 400, 0, 0
};
s16 D_8080057C_chballoonbomb[18] = {29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 640, 34, 768, 896, 2048, 2560, 21, 0, 38, 25, 0, 7, 0, 0};

ActorData* chballoonbomb_entrypoint_0(void)
{
    return &D_808004B0_chballoonbomb;
}

void func_8080000C_chballoonbomb(Actor* arg0)
{
    s32 i;
    f32 target[3];
    f32* spin;
    s32 pad;
    f32 sign;

    spin = actor_getAdditionalMem(arg0, 0);
    func_8010D09C(character_getActiveIndex(), target, arg0->unk58);
    for (i = 0; i < 3; i++) {
        BALLOONBOMB_DATA(arg0)->velocity[i] = (target[i] - arg0->position[i]) / arg0->unk58;
    }
    BALLOONBOMB_DATA(arg0)->velocity[1] += 250.0f * arg0->unk58;
    if (rand_percentChance(0.5f)) {
        sign = 1.0f;
    } else {
        sign = -1.0f;
    }
    *spin = rand_fBounded(300.0f, 400.0f) * sign;
}

void func_80800118_chballoonbomb(Actor* arg0)
{
    f32* spin;
    f32 dt;

    spin = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    if (arg0->unk64_17) {
        return;
    }
    if (flag_getValue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_0_ALL_PATCHES_BURST)) {
        func_80800294_chballoonbomb(arg0);
        return;
    }
    if (!flag_getValue(FLAG2_641_CUTSCENE_STORAGE_ACTIVE) && !func_8008FF18()) {
        arg0->rotation[1] = ml_normalizeAngle_f(*spin * dt + arg0->rotation[1]);
        func_80800230_chballoonbomb(arg0, dt, 1);
        arg0->scale = func_800F15F8(arg0->scale, 1.4f, dt * 1.5f);
    }
}

s32 func_808001F8_chballoonbomb(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_40_ACTOR_KILLED) {
        func_80800294_chballoonbomb(arg0);
        return TRUE;
    }
    return FALSE;
}

void func_80800230_chballoonbomb(Actor* arg0, f32 arg1, s32 arg2)
{
    BALLOONBOMB_DATA(arg0)->velocity[1] -= 500.0f * time_getDelta();
    if (func_8010B990(arg0, 0x500007) & 0x20) {
        func_80800294_chballoonbomb(arg0);
    }
}

void func_80800294_chballoonbomb(Actor* arg0)
{
    if (arg0->unk64_20) {
        return;
    }
    func_80800440_chballoonbomb(arg0);
    func_800BBCB8(arg0->position, NULL, 1.0f, 1, _fxgenlist_entrypoint_2());
    sfx_playCommandList(arg0->position, D_808004F8_chballoonbomb);
    if (arg0->unk6C_0 >= 4) {
        func_800E1610(0, 30.0f, 0.9f, arg0->position);
        func_80018820(0, 2.0f, 0.15f);
    }
    arg0->unk64_20 = TRUE;
    actor_mark_delete(arg0);
}

void func_80800354_chballoonbomb(Actor* arg0)
{
    func_800BBCB8(arg0->position, arg0->position, arg0->scale, 8, D_8080050C_chballoonbomb);
}

void func_80800394_chballoonbomb(Actor* arg0, s32 arg1, s32 arg2)
{
    Emitter *particle;

    particle = func_800B53A4(arg2);
    func_800BA670(particle, arg1);
    func_800BABB8(particle, arg0->position, arg0->position, arg0->scale, D_80800540_chballoonbomb);
    func_800BA22C(particle, arg2);
}

void func_80800400_chballoonbomb(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_8080057C_chballoonbomb);
}

void func_80800440_chballoonbomb(Actor* arg0)
{
    func_80800394_chballoonbomb(arg0, ASSET_93F_MODEL_BALLOON_BOMB_PIECE_1, 2);
    func_80800394_chballoonbomb(arg0, ASSET_940_MODEL_BALLOON_BOMB_PIECE_2, 3);
    func_80800394_chballoonbomb(arg0, ASSET_941_MODEL_BALLOON_BOMB_PIECE_3, 4);
    func_80800400_chballoonbomb(arg0);
    func_80800354_chballoonbomb(arg0);
}
