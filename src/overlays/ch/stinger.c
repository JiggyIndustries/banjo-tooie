#include "ch/stinger.h"

#define STINGER_DATA(a) ((StingerData*)(a)->actorData)

void func_80800420_chstinger(Actor* this);
void func_8080025C_chstinger(Actor *arg0);
s32 func_80800774_chstinger(Actor* this, s32 msg, s32 arg2);

s16 D_808007D0_chstinger[22] = {29, ASSET_9E4_SPRITE_RED_SPARKLE, 34, 76, 76, 5, 5, 39, 0, 0, 800, 800, 43, 76, 76, 14, 15, 40, 27, -800, -800, 0};
s16 D_808007FC_chstinger[36] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 44, -40, 50, -40, 40, 100, 40, 21, 20, 102, 32, -3856, -4016, 34, 128, 153, 332, 409,
    22, 4096, 24, 0, 3, 0, 0, 43, 230, 256, 33, 0, 0, 0, 282, 0
};
s16 D_80800844_chstinger[22] = {29, ASSET_9E4_SPRITE_RED_SPARKLE, 21, 25, 76, 22, 4096, 34, 204, 204, 7, 7, 39, 0, 800, 0, 800, 43, 38, 38, 0, 0};
ActorData D_80800870_chstinger = {MARKER_27F_STINGER, PROP_16F_STINGER, ASSET_837_MODEL_BEE_STINGER, 1, NULL, func_80800420_chstinger, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_8080025C_chstinger, func_80108ED0, 0x2C, 0,
    NULL, actor_new, {{-32768, 8192}}, func_80800774_chstinger, NULL};

void func_80800000_chstinger(Actor* this)
{
    Emitter *handle;
    f32 sp50[3];
    f32 sp44[3];

    if (this->unk7C_12)
    {
        handle = func_800B5BE4(0x1B);
        handle = func_800BABB8(handle, this->position, this->position, 1.0f, D_808007D0_chstinger);
        ml_vec3f_getVectorOfMagnitude(sp50, STINGER_DATA(this)->velocity, rand_fBounded(-200.0f, -400.0f));
        func_800BA930(handle, sp50[0], sp50[1], sp50[2], sp50[0], sp50[1], sp50[2]);
        func_800BA22C(handle, 3);
        ml_vec3f_getVectorOfMagnitude(sp50, STINGER_DATA(this)->velocity, -25.0f);
        ml_vec3f_sum(sp44, this->position, sp50);
        func_800BBCB8(sp44, NULL, 1.0f, 1, D_80800844_chstinger);
        ml_vec3f_add(sp44, sp50);
        handle = func_800B5BE4(8);
        func_800BABB8(handle, sp44, NULL, 1.0f, D_808007FC_chstinger);
    }
}

void func_8080015C_chstinger(Actor* this, s32 state)
{
    StingerMem* local;

    local = actor_getAdditionalMem(this, 0);
    if (state != this->unk70_10)
    {
        func_80101FDC(this, state);
        switch (this->unk70_10)
        {
            case 2:
                local->unk28 = TRUE;
                break;

            case 3:
                func_800CB840(4, (s32) this);
                func_80109BEC(this->position, 120.0f, 2, 0, 0, this->unk0);
                func_800CB870();
                func_80800000_chstinger(this);
                break;
        }
    }
}

void func_80800218_chstinger(Actor* this)
{
    f32 angles[2];

    func_800F1A88(STINGER_DATA(this)->velocity, angles);
    this->rotation[0] = -angles[0];
    this->rotation[1] = angles[1];
}

void func_8080025C_chstinger(Actor *arg0) {}

s32 func_80800264_chstinger(Actor* this, f32 target[3])
{
    StingerMem* local;
    f32* prev;
    s32 owner;
    s32 best;
    f32 hit[3];
    s32 i;
    f32 bestDist;
    f32 dist;
    s32 pad;
    f32 coords[3];

    local = actor_getAdditionalMem(this, 0);
    bestDist = 0.0f;
    prev = local->unk18;
    best = -1;
    owner = local->missile.unk0;
    for (i = 0; i < character_getMaxCharacters(); i++)
    {
        if (func_800F6438(i) && i != owner)
        {
            character_getCoords(i, coords);
            dist = ml_vec3f_distance_sq(coords, prev);
            if (best < 0 || dist < bestDist)
            {
                if (func_800F0734(prev, this->position, coords, 55.0f, 120.0f, hit, hit))
                {
                    best = i;
                    bestDist = dist;
                    ml_vec3f_copy(target, hit);
                }
            }
        }
    }
    return best;
}

s32 func_808003B0_chstinger(Actor* this)
{
    f32 target[3];
    s32 player;

    if (func_800EA068(0x4000))
    {
        player = func_80800264_chstinger(this, target);
        if (player >= 0)
        {
            func_800F7A7C(player, ((StingerMem*)actor_getAdditionalMem(this, 0))->missile.unk0, 1, 3, target);
            return TRUE;
        }
    }
    return FALSE;
}

void func_80800420_chstinger(Actor* this)
{
    f32 timer;
    f32 dt;
    Unk80132ED0* other;
    s32 hits;
    StingerMem* local;
    s32 hit;

    local = actor_getAdditionalMem(this, 0);
    timer = local->unk14;
    dt = time_getDelta();
    switch (this->unk70_10)
    {
        case 2:
            if (local->unk28)
            {
                local->unk28 = FALSE;
                hits = 0;
            }
            else
            {
                _sumissilehome_entrypoint_6(this, &local->missile);
                hits = func_8010B990(this, 0x100004);
            }
            if (hits == 0x20)
            {
                func_8010AA78(this->position);
            }
            func_80800218_chstinger(this);
            this->rotation[2] = ml_normalizeAngle_f(this->rotation[2] + dt * 1200.0f);
            func_80103014(this);
            actor_enableCollision(this);
            func_800CB840(4, (s32) this);
            other = func_800CD820(this->unk0, local->unk18, this->position, 80.0f);
            func_800CB870();
            actor_disableCollision(this);
            hit = other != NULL;
            if (hits == 0x20 || hit || 5000.0f < local->unk24)
            {
                func_8080015C_chstinger(this, 3);
            }
            if (func_808003B0_chstinger(this))
            {
                func_8080015C_chstinger(this, 3);
            }
            break;

        case 3:
            actor_mark_delete(this);
            break;
    }
    local->unk14 = timer + dt;
    local->unk24 += ml_vec3f_distance(this->position, local->unk18);
    ml_vec3f_copy(local->unk18, this->position);
}

Unk80132ED0* chstinger_entrypoint_0(f32 position[3], f32 arg1[3], f32 velocity[3], f32 arg3, s32 arg4)
{
    Actor* actor;
    f32 offset[3];
    f32 sp34[3];
    StingerMem* local;
    f32 diff[3];

    ml_vec3f_getVectorOfMagnitude(offset, velocity, 30.0f);
    ml_vec3f_add(position, offset);
    if (func_800C6A7C(arg1, position, sp34, 0x20020))
    {
        ml_getdiff_vec3f(diff, arg1, position);
        ml_vec3f_set_length(diff, 1.0f);
        ml_vec3f_add(position, diff);
    }
    actor = actor_spawnWithYaw_f32(PROP_16F_STINGER, position, 0);
    local = actor_getAdditionalMem(actor, 0);
    STINGER_DATA(actor)->unk1C = 0.0f;
    ml_vec3f_copy(STINGER_DATA(actor)->velocity, velocity);
    func_80800218_chstinger(actor);
    local->unk24 = 0.0f;
    ml_vec3f_copy(local->unk18, position);
    local->unk14 = 0.0f;
    actor_disableCollision(actor);
    _sumissilehome_entrypoint_0(actor, &local->missile);
    _sumissilehome_entrypoint_3(actor, &local->missile, arg4);
    if (func_800EA068(0x20))
    {
        _sumissilehome_entrypoint_4(actor, &local->missile, 1);
    }
    else
    {
        _sumissilehome_entrypoint_1(actor, &local->missile, -1);
    }
    _sumissilehome_entrypoint_5(actor, &local->missile, 4500.0f, 1200.0f);
    func_8080015C_chstinger(actor, 2);
    return actor->unk0;
}

s32 func_80800774_chstinger(Actor* this, s32 msg, s32 arg2)
{
    switch (msg)
    {
        case EVENT_95_ACTOR_SPAWNED:
            func_80109EEC(this, 0x10);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chstinger_entrypoint_1(void)
{
    return &D_80800870_chstinger;
}
