#include "ch/appearfx.h"

void func_80800554_chappearfx(Actor* this);

typedef struct {
    // shorts: 0 orbit speed, 1 rise speed, 2 sprite variant, 3 angle, 4 height, 5 spin speed
    s16 shorts[6];
    f32 rotation, scale;
} AppearParticle;

void func_80800014_chappearfx();
void func_808003A0_chappearfx(Actor* this, s32 gfx);
void func_8080031C_chappearfx(Actor* this);
void func_8080000C_chappearfx(s32 arg0);
s32 func_80800360_chappearfx(Actor* this, s32 msg, s32 arg2);

AppearFxModel D_80800970_chappearfx[4] = {{2531, 0.3f}, {2529, 0.3f}, {2532, 0.3f}, {2537, 0.3f}};
ActorData D_80800990_chappearfx = {160, 985, 0xFFFF, 1, NULL, func_80800014_chappearfx, func_80105834, func_808003A0_chappearfx,
    0, 0, 0.0f, 0, 0, {{2, 0}}, func_8080031C_chappearfx, NULL, 0, 0, func_8080000C_chappearfx,
    func_80107C2C, {{-32768, 1026}}, func_80800360_chappearfx, 0, 0};
s32 D_808009D8_chappearfx[6] = {0x130480, 0x18000D, 0xE60119, 0x2001B, 0, 0};

ActorData* chappearfx_entrypoint_0()
{
    return &D_80800990_chappearfx;
}
void func_8080000C_chappearfx(s32 arg0) 
{
}

void func_80800014_chappearfx(actor) Actor *actor;
{
    s16 *fx;
    AppearParticle *particle;
    AppearParticle *particles;
    s32 i;
    f32 dt;
    s32 finished;

    fx = actor_getAdditionalMem(actor, 0);
    if (!func_8001210C(1)) {
        func_80800554_chappearfx(actor);
    }
    switch ((s32) actor->unk70_10) {
        case 1:
            ((u8 *) fx)[0xD] = 1;
            func_800FCAE0(0x1C, -1, 0x1F4);
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 2);
                actor->unk58 = 1.2f;
            }
            break;
        case 2:
            finished = timer_reachedZero(&actor->unk58);
            ((u8 *) fx)[0xC] = (u32) ml_map_f(actor->unk58, 0.0f, 1.2f, 16.0f, 255.0f);
            if (finished) {
                ((u8 *) fx)[0xD] = 0;
                func_800FCAE0(0x1C, 0, 0x1F4);
                func_800FCA90(0x1C);
                actor_mark_delete(actor);
            } else {
                ((u8 *) fx)[0xD] = 1;
                func_800FCAE0(0x1C, -1, 0x1F4);
            }
    }
    if ((((u16 *) fx)[2] & 8) && _subaddielink_entrypoint_2((u8 *) fx + 0x14)) {
        ml_vec3f_copy(actor->position,
                      _subaddielink_entrypoint_4((u8 *) fx + 0x14)->position);
    }
    dt = time_getDelta();
    particles = (AppearParticle *) ((u8 *) fx + 0x1C);
    particle = particles;
    // Move particles; remove those above the max height by copying the last one over.
    for (i = 0; i < fx[0];) {
        particle->shorts[4] += dt * particle->shorts[1];
        particle->shorts[3] += dt * particle->shorts[0];
        particle->rotation += dt * particle->shorts[5];
        if (particle->shorts[4] >= fx[4]) {
            fx[0]--;
            if (fx[0] > 0) {
                rare_memcpy(particle, particles + fx[0], sizeof(AppearParticle));
            }
            continue;
        }
        particle++;
        i++;
    }
}

void func_8080031C_chappearfx(Actor* this) {
    AppearFxData* mem;

    mem = actor_getAdditionalMem(this, 0);
    if (mem->unkD) {
        mem->unkD = FALSE;
        func_800FCAE0(0x1C, 0, 500);
        func_800FCA90(0x1C);
    }
}

s32 func_80800360_chappearfx(Actor* this, s32 msg, s32 arg2) {
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        _subaddielink_entrypoint_3(((AppearFxData*)actor_getAdditionalMem(this, 0))->link);
        return TRUE;
    }
    return FALSE;
}

void func_808003A0_chappearfx(Actor* this, s32 gfx) {
    AppearFxData* mem;
    AppearFxParticle* p;
    void* model;
    s32 i;
    f32 position[3];
    f32 scale3[3];

    mem = actor_getAdditionalMem(this, 0);
    p = mem->particles;
    this->unk7C_12 = TRUE;
    if (mem->count != 0) {
        model = asset_load(D_80800970_chappearfx[mem->type].asset);
        func_800E2588((mem->flags & 0x10) ? FALSE : TRUE);
        func_800E2594(gfx, model);
        func_800E24D8(1);
        for (i = 0; i < mem->count; i++, p++) {
            f32 scale;

            scale = this->scale * p->unk10;
            ml_vec3f_copy(position, this->position);
            ml_translateAngleDist(position, p->unk6, mem->unk6);
            position[1] += p->unk8;
            ml_vec3f_assign_value(scale3, scale, scale, scale);
            func_800E2530(p->unkC);
            func_800E2720(gfx, 0, p->unk4, position, scale3, mem->alpha);
        }
        func_800E2A14(gfx);
    }
}

void func_80800554_chappearfx(Actor* this) {
    AppearFxData* mem;
    AppearFxParticle* p;
    f32 range;

    mem = actor_getAdditionalMem(this, 0);
    if (mem->count < mem->max) {
        p = &mem->particles[mem->count];
        p->unk6 = rand_fBounded(0.0f, 359.0f);
        p->unk0 = rand_iBounded(250, 350);
        range = ml_map_f(mem->unk8 - mem->unkA, 0.0f, 500.0f, 30.0f, 350.0f);
        p->unk2 = rand_fBounded(0.8f, 1.2f) * range;
        p->unk8 = mem->unkA;
        p->unk4 = rand_percentChance(0.5f);
        p->unk10 = rand_fBounded(0.8f, 1.4f);
        p->unkC = rand_fBounded(0.0f, 360.0f);
        p->unkA = rand_iBounded(-200, 200);
        mem->count++;
    }
}

void chappearfx_entrypoint_1(Actor* actor, u32 flags, u32 type, f32 scale) {
    _chbaddiesetup_entrypoint_4(_chappearfx_entrypoint_3, actor->unk0, flags, type, *(s32*)&scale);
}

void chappearfx_entrypoint_2(Actor* actor, s32 flags, s32 type, f32 scale) {
    chappearfx_entrypoint_3(actor->unk0, flags, type, *(s32*)&scale);
}

void chappearfx_entrypoint_3(Unk80132ED0* marker, s32 flags, s32 type, s32 arg3) {
    Actor* actor;
    Actor* spawned;
    s32 height;
    s32 top;
    s32 bottom;
    s32 count;
    f32 scale;
    AppearFxData* mem;

    scale = *(f32*)&arg3;
    actor = func_80106790(marker);
    spawned = func_80108528(0x3D9, actor->position, 0, &actor);
    height = (func_80103EAC(actor) + 20.0f) * scale;
    top = ml_max_f(50.0f, actor->unk8A * actor->scale);
    bottom = ml_min_f(0.0f, actor->unk88 * actor->scale);
    count = ml_map_f(top - bottom, 0.0f, 500.0f, 15.0f, 40.0f);
    mem = (AppearFxData*)func_80100074(spawned, 0, count * sizeof(AppearFxParticle) + 0x1C);
    spawned->unk58 = 3.0f;
    mem->max = count;
    mem->count = 0;
    mem->unk12 = height + 400;
    mem->unk6 = height;
    mem->unk10 = height;
    mem->unk8 = top;
    mem->unkA = bottom;
    mem->alpha = 0xFF;
    mem->flags = flags;
    _subaddielink_entrypoint_0(mem->link);
    mem->type = type;
    func_80102FDC(spawned, D_80800970_chappearfx[type].scale);
    if (flags & 2) {
        _subaddieaudioquick_entrypoint_2(spawned, spawned->position, D_808009D8_chappearfx);
    }
    if (flags & 4) {
        func_800FC660(0x10);
    }
    if (flags & 8) {
        _subaddielink_entrypoint_1(mem->link, actor->unk0);
    }
    if (flags & 0x20) {
        _subaddiefade_entrypoint_2(actor);
    }
}
