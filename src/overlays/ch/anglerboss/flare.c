#include "ch/anglerboss/flare.h"

typedef struct {
    /* 0x18 */ f32 yaw;
    /* 0x1C */ f32 pad4[3];
    /* 0x28 */ f32 velocity[3];
} AnglerBossFlareData;

#define FLARE_DATA(a) ((AnglerBossFlareData*)((a)->actorData))

void func_80800190_changlerbossflare(Actor* arg0);
void func_8080021C_changlerbossflare(Actor* arg0);
void func_808003A4_changlerbossflare(Actor* arg0);

void func_80800068_changlerbossflare(Actor* arg0);
void func_8080000C_changlerbossflare(Actor* arg0);
s32 func_80800154_changlerbossflare(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800480_changlerbossflare = {680, 1119, 0x7FB, 1, NULL, func_80800068_changlerbossflare, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{2, 4100}}, NULL, func_80108ED0, 0, 0, func_8080000C_changlerbossflare,
    func_80107C2C, {{0, 0}}, func_80800154_changlerbossflare, 0, 0};
s32 D_808004C8_changlerbossflare[5] = {0x1305E0, 0x1B0018, 0x2000D, 0x1400159, 0};
u32 D_808004DC_changlerbossflare[6] = {0x13052E, 0x1B0018, 0x103E8, 0x1F40000E, 0xC000D9, 0x1800000};
u32 D_808004F4_changlerbossflare[3] = {0xFF, 0xFF, 0x60};
s32 D_80800500_changlerbossflare[15] = {0x1D09EA, 0x160200, 0x150000, 0x99002B, 0xC00100, 0x2200CC, 0x1000040, 0x59002D,
    0x6400C8, 0xE0028, 0x3C001B, 0xFF6AFF9C, 0x27FF38, 0xFF3800C8, 0xC80000};
s32 D_8080053C_changlerbossflare[5] = {0x130413, 0x1B0018, 0x2000D, 0x1260140, 0};
s32 D_80800550_changlerbossflare[12] = {0x160004, 0x220099, 0xCC0026, 0x330015, 0x190099, 0x2B0099, 0xCC0027, 0x140014,
    0x3C003C, 0x11A0000, 0, 0};

ActorData* changlerbossflare_entrypoint_0()
{
    return &D_80800480_changlerbossflare;
}
void func_8080000C_changlerbossflare(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004C8_changlerbossflare);
    func_8010A3E8(arg0, 0.3f);
    arg0->unk54s = func_800C8A98();
    arg0->unk70_0 = TRUE;
}

void func_80800068_changlerbossflare(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808004DC_changlerbossflare);
    FLARE_DATA(arg0)->yaw += time_getDelta() * 300.0f;
    if (arg0->unk70_10 == 1) {
        func_800C8E54(arg0->unk54s, arg0->scale * 400.0f, arg0->scale * 1000.0f);
        func_800C8E84(arg0->unk54s, D_808004F4_changlerbossflare);
        func_800C8CB8(arg0->unk54s, arg0->position);
        func_8080021C_changlerbossflare(arg0);
        func_808003A4_changlerbossflare(arg0);
        if (func_8010B990(arg0, 0x400007) & 0x20) {
            func_80800190_changlerbossflare(arg0);
        }
    }
}

s32 func_80800154_changlerbossflare(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            func_80800190_changlerbossflare(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800190_changlerbossflare(Actor* arg0)
{
    if (arg0->unk54s != 0) {
        arg0->unk54s = _chlightfader_entrypoint_1(arg0->unk54s, 1.4f, 2);
    }
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 0xC, D_80800500_changlerbossflare);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080053C_changlerbossflare);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void func_8080021C_changlerbossflare(Actor* arg0)
{
    f32 angles[3];
    f32 pos[3];
    f32 offset[3];
    s32 i;
    f32 yaw;
    f32 dist;
    s32 sp6C;

    func_800F1A88(FLARE_DATA(arg0)->velocity, angles);
    angles[0] += 90;
    angles[2] = 0.0f;
    if (func_8001210C(1) == 0) {
        dist = func_80103EAC(arg0) * 0.35f;
        sp6C = func_800B53A4(4);
        func_800BA3FC(sp6C, 0x9E2);
        for (i = 0, yaw = 0.0f; i < 4; i++, yaw += 90.0f) {
            ml_vec3f_getVecFromYaw(offset, FLARE_DATA(arg0)->yaw + yaw, dist);
            func_800EF5A0(offset, angles, offset[0], offset[1], offset[2]);
            ml_vec3f_sum(pos, arg0->position, offset);
            func_800BABB8(sp6C, pos, NULL, 1.0f, D_80800550_changlerbossflare);
        }
    }
}

void func_808003A4_changlerbossflare(Actor* arg0)
{
    f32 playerPos[3];
    f32 angles[2];

    if (arg0->unk64_20) {
        if (func_800F6438(arg0->unk6C_0)) {
            character_getCoords(arg0->unk6C_0, playerPos);
            if (ml_vec3f_distance_sq(arg0->position, playerPos) < 1440000.0f) {
                arg0->unk64_20 = FALSE;
            } else {
                func_800F18FC(arg0->position, playerPos, angles);
                func_800EEBF0(FLARE_DATA(arg0)->velocity, angles, ml_vec3f_magnitude(FLARE_DATA(arg0)->velocity));
            }
        }
    }
}
