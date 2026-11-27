#include "su/flamefx.h"

void func_80800428_suflamefx(FlameFx* fx, FlameFxParticle* particle, f32 pos[3]);

void suflamefx_entrypoint_0(Actor* actor, s32 index, s32 count, s16 assetId)
{
    FlameFx* fx;

    actor_reallocAdditionalMem(actor, index, count * sizeof(FlameFxParticle) + sizeof(FlameFx));
    fx = actor_getAdditionalMem(actor, index);
    fx->assetId = assetId;
    fx->count = count;
}

void suflamefx_entrypoint_1(Actor* actor, s32 index)
{
    actor_reallocAdditionalMem(actor, index, 0);
}

void suflamefx_entrypoint_2(FlameFx* fx, f32 pos[3])
{
    FlameFxParticle* particle;
    s32 i;
    f32 dt;

    dt = time_getDelta();
    particle = fx->particles;
    for (i = 0; i < fx->count; i++, particle++) {
        if (particle->scale > 0.05f) {
            particle->vel[1] += particle->unk24 * dt;
            particle->vel[0] *= fx->unk10;
            particle->vel[2] *= fx->unk10;
            particle->scale += fx->unk14;
        } else if (fx->unk1C == 1) {
            particle->scale = 0.0f;
        } else {
            func_80800428_suflamefx(fx, particle, pos);
        }
        if (fx->unk1A == 0xFF) {
            if (particle->frame >= fx->lastFrame) {
                particle->frame = 0;
            } else {
                particle->frame++;
            }
        }
        ml_vec3f_sum(particle->drawPos, particle->pos, particle->vel);
    }
}

void suflamefx_entrypoint_3(FlameFx* fx, GraphicsBuffers* gfx)
{
    f32 scale[3];
    FlameFxParticle* particle;
    ImageStruct* sprite;
    s32 i;

    particle = fx->particles;
    if (func_800E3E8C(fx->particles[0].drawPos, 250.0f)) {
        sprite = asset_load(fx->assetId);
        func_800E2588(1);
        func_800E2594(gfx, sprite);
        for (i = 0; i < fx->count; i++, particle++) {
            if (particle->scale > 0.05f) {
                ml_vec3f_assign_value(scale, particle->scale, particle->scale, particle->scale);
                func_800E2720(gfx, particle->frame, 0, particle->drawPos, scale, 0xFF);
            }
        }
        func_800E2A14(gfx);
    }
}

void suflamefx_entrypoint_4(FlameFx* fx)
{
    fx->unk1C = 1;
}

void suflamefx_entrypoint_5(FlameFx* fx, f32 arg1, f32 arg2)
{
    fx->unkC = arg1;
    fx->unkE = arg2;
}

void suflamefx_entrypoint_6(FlameFx* fx, f32 arg1)
{
    fx->unk14 = arg1;
}

void suflamefx_entrypoint_7(FlameFx* fx, f32 pos[3], f32 arg2, f32 arg3, f32 arg4, u8 arg5, f32 arg6)
{
    FlameFxParticle* particle;
    s32 i;

    fx->unk8 = arg2;
    fx->unk4 = arg3;
    fx->unk0 = arg4;
    fx->unk1A = arg5;
    fx->unk10 = arg6;
    fx->unkC = 100;
    fx->unkE = 200;
    fx->unk14 = -0.03f;
    fx->unk1C = 0;
    if (fx->unk1A == 0xFF) {
        fx->lastFrame = func_800AF5A0(asset_load(fx->assetId)) - 1;
    } else {
        fx->lastFrame = 0xFF;
    }
    particle = fx->particles;
    for (i = 0; i < fx->count; i++, particle++) {
        func_80800428_suflamefx(fx, particle, pos);
        particle->scale = rand_fBounded(0.0f, fx->unk4);
    }
}

void func_80800428_suflamefx(FlameFx* fx, FlameFxParticle* particle, f32 pos[3])
{
    f32 sp2C[3];
    f32 angle;

    particle->vel[1] = rand_fBounded(0.0f, 20.0f);
    particle->unk24 = rand_fBounded(fx->unkC, fx->unkE);
    particle->scale = rand_fBounded(fx->unk8, fx->unk4);
    if (fx->unk1A == 0xFF) {
        particle->frame = rand_iBounded(0, fx->lastFrame);
    } else {
        particle->frame = fx->unk1A;
    }
    ml_vec3f_copy(particle->pos, pos);
    viewport_getPosition_vec3f(sp2C);
    angle = func_800F1DF4(particle->pos, sp2C);
    func_800EFCD8(particle->vel, angle + rand_fBounded(-90.0f, 90.0f), fx->unk0);
}
