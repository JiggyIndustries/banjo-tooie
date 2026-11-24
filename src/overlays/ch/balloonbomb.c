#include "ch/balloonbomb.h"

#define BALLOONBOMB_DATA(arg0) ((BalloonBombActorData*)(arg0->actorData))

void func_80800230_chballoonbomb(Actor* arg0, f32 arg1, s32 arg2);
void func_80800294_chballoonbomb(Actor* arg0);
void func_80800440_chballoonbomb(Actor* arg0);

void func_80800118_chballoonbomb(Actor* arg0);
void func_8080000C_chballoonbomb(Actor* arg0);
s32 func_808001F8_chballoonbomb(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808004B0_chballoonbomb = {399, 317, 0x93E, 1, NULL, func_80800118_chballoonbomb, func_80105834, func_80101870,
    0, 0x752F, 0.8f, 0, 0, {{0, 1030}}, NULL, func_80108ED0, 4, 0, func_8080000C_chballoonbomb,
    func_80107C2C, {{0, 0}}, func_808001F8_chballoonbomb, 0, 0};
s32 D_808004F8_chballoonbomb[5] = {0x130413, 0xA00E6, 0x180001, 0x1F404E20, 0};
s32 D_8080050C_chballoonbomb[13] = {0x113001D, 0x9E20016, 0x10000015, 179, 0x2B0133, 0x1990022, 0x4C0059, 0x260033,
    0xE000A, 0x14002D, 0x4B005DC, 0x1BFF9C, 0xFF380000};
s32 D_80800540_chballoonbomb[15] = {0x1130016, 0x10000015, 204, 0x2B0133, 0x1990022, 0x1000100, 0x660099, 0xE000A, 0x14002D,
    0x4B005DC, 0x1BFF9C, 0xFF380027, 0xC800C8, 0x1900190, 0};
s32 D_8080057C_chballoonbomb[9] = {0x1D09DD, 0x2B0200, 0x2800022, 0x3000380, 0x8000A00, 0x150000, 0x260019, 7, 0};

ActorData* chballoonbomb_entrypoint_0()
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
    if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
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
    if (msg == 0x40) {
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
    func_800C4AF0(arg0->position, D_808004F8_chballoonbomb);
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
    s32 particle;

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
    func_80800394_chballoonbomb(arg0, 0x93F, 2);
    func_80800394_chballoonbomb(arg0, 0x940, 3);
    func_80800394_chballoonbomb(arg0, 0x941, 4);
    func_80800400_chballoonbomb(arg0);
    func_80800354_chballoonbomb(arg0);
}
