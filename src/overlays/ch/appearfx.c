#include "ch/appearfx.h"

void func_80800554_chappearfx(Actor* this);

void func_80800014_chappearfx(Actor *actor);
void func_808003A0_chappearfx(Actor* this, GraphicsBuffers *gfx);
void func_8080031C_chappearfx(Actor* this);
void func_8080000C_chappearfx(Actor *arg0);
s32 func_80800360_chappearfx(Actor* this, s32 msg, s32 arg2);

AppearFxModel D_80800970_chappearfx[4] = {{ASSET_9E3_SPRITE_ORANGE_SPARKLE, 0.3f}, {ASSET_9E1_SPRITE_GREEN_SPARKLE, 0.3f}, {ASSET_9E4_SPRITE_RED_SPARKLE, 0.3f}, {ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 0.3f}};
ActorData D_80800990_chappearfx = {MARKER_0A0_APPEAR_FX, PROP_3D9_APPEAR_FX, 0xFFFF, 1, NULL, func_80800014_chappearfx, func_80105834, func_808003A0_chappearfx,
    0, 0, 0.0f, 0, 0, {{2, 0}}, func_8080031C_chappearfx, NULL, 0, 0, func_8080000C_chappearfx,
    actor_new, {{-32768, 1026}}, func_80800360_chappearfx, NULL};
s16 D_808009D8_chappearfx[12] = {19, SFX_480_PAD_APPEARS, 24, 13, 230, 281, 2, 27, 0, 0, 0, 0};

ActorData* chappearfx_entrypoint_0(void)
{
    return &D_80800990_chappearfx;
}
void func_8080000C_chappearfx(Actor *arg0) 
{
}

void func_80800014_chappearfx(Actor *actor)
{
    AppearFxData *fx;
    // unk0 orbit speed, unk2 rise speed, unk4 sprite variant, unk6 angle, unk8 height, unkA spin speed
    AppearFxParticle *particle;
    AppearFxParticle *particles;
    s32 i;
    f32 dt;
    s32 finished;

    fx = actor_getAdditionalMem(actor, 0);
    if (!globalTimer_getTimeMasked(1)) {
        func_80800554_chappearfx(actor);
    }
    switch ((s32) actor->unk70_10) {
        case 1:
            fx->unkD = 1;
            func_800FCAE0(0x1C, -1, 0x1F4);
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 2);
                actor->unk58 = 1.2f;
            }
            break;
        case 2:
            finished = timer_reachedZero(&actor->unk58);
            fx->alpha = (u32) ml_map_f(actor->unk58, 0.0f, 1.2f, 16.0f, 255.0f);
            if (finished) {
                fx->unkD = 0;
                func_800FCAE0(0x1C, 0, 0x1F4);
                func_800FCA90(0x1C);
                actor_mark_delete(actor);
            } else {
                fx->unkD = 1;
                func_800FCAE0(0x1C, -1, 0x1F4);
            }
    }
    if ((fx->flags & 8) && _subaddielink_entrypoint_2(&fx->link)) {
        ml_vec3f_copy(actor->position,
                      _subaddielink_entrypoint_4(&fx->link)->position);
    }
    dt = time_getDelta();
    particles = fx->particles;
    particle = particles;
    // Move particles; remove those above the max height by copying the last one over.
    for (i = 0; i < fx->count;) {
        particle->unk8 += dt * particle->unk2;
        particle->unk6 += dt * particle->unk0;
        particle->unkC += dt * particle->unkA;
        if (particle->unk8 >= fx->unk8) {
            fx->count--;
            if (fx->count > 0) {
                rare_memcpy(particle, &particles[fx->count], sizeof(AppearFxParticle));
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
        _subaddielink_entrypoint_3(&((AppearFxData*)actor_getAdditionalMem(this, 0))->link);
        return TRUE;
    }
    return FALSE;
}

void func_808003A0_chappearfx(Actor* this, GraphicsBuffers *gfx) {
    AppearFxData* mem;
    AppearFxParticle* p;
    ImageStruct *model;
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
    _chbaddiesetup_entrypoint_4(_chappearfx_entrypoint_3, (s32) actor->unk0, flags, type, *(s32*)&scale);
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
    actor = actorList_getFromMarker(marker);
    spawned = func_80108528(PROP_3D9_APPEAR_FX, actor->position, 0, &actor);
    height = (func_80103EAC(actor) + 20.0f) * scale;
    top = ml_max_f(50.0f, actor->unk8A * actor->scale);
    bottom = ml_min_f(0.0f, actor->unk88 * actor->scale);
    count = ml_map_f(top - bottom, 0.0f, 500.0f, 15.0f, 40.0f);
    mem = (AppearFxData*)actor_reallocAdditionalMem(spawned, 0, count * sizeof(AppearFxParticle) + 0x1C);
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
    _subaddielink_entrypoint_0(&mem->link);
    mem->type = type;
    func_80102FDC(spawned, D_80800970_chappearfx[type].scale);
    if (flags & 2) {
        _subaddieaudioquick_entrypoint_2(spawned, spawned->position, D_808009D8_chappearfx);
    }
    if (flags & 4) {
        func_800FC660(0x10);
    }
    if (flags & 8) {
        _subaddielink_entrypoint_1(&mem->link, actor->unk0);
    }
    if (flags & 0x20) {
        _subaddiefade_entrypoint_2(actor);
    }
}
