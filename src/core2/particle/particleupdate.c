#include "core2/particle/particleupdate.h"
#include "id/water.h"

Emitter** D_80127F10;
f32 D_80127F14;
s16 D_80127F18;
s16 D_80127F1A;
u8 D_80127F1C;
u8 D_80127F1D;


void func_800B4790(Emitter *emitter);

s32 func_800B46B0(Emitter* emitter, Particle* particle, f32 start[3], f32 end[3])
{
    f32 normal[3];

    if (emitter->unkAC == -0x8000 && emitter->unkAE == 0x7FFF) {
#ifdef NON_MATCHING
        return mapModel_intersectLine(start, end, normal, (emitter->flags & 0x100) ? 0x420021 : 0x400000) != NULL;
#else
        return (intptr_t) mapModel_intersectLine(start, end, normal, (emitter->flags & 0x100) ? 0x420021 : 0x400000);
#endif
    }
    if (emitter->unkAE != 0x7FFF && emitter->unkAE < end[1]) {
        end[1] = emitter->unkAE;
        return TRUE;
    }
    if (emitter->unkAC != -0x8000 && end[1] < emitter->unkAC) {
        end[1] = emitter->unkAC;
        return TRUE;
    }
    return FALSE;
}

// Updates one emitter's particles (age, fade, size, animation, motion, floor bounce)
// and spawns new particles.
void func_800B4790(Emitter *emitter)
{
    Particle *particle;
    f32 dt = time_getDelta();
    f32 t;
    s32 i;
    f32 pos[3];
    f32 probe[3];
    s32 hit;
    if (D_80127F1C != 0) {
        for (particle = emitter->unk8C; particle < emitter->unk90;) {
            particle->unk1C += dt;
            if (((f32) particle->unk36 * 0.00390625f) <= particle->unk1C) {
                rare_memcpy(particle, --emitter->unk90, sizeof(Particle));
                if (emitter->unk7 == 1) {
                    emitter->unk94--;
                }
            } else {
                f32 intensity;
                t = particle->unk1C / ((f32) particle->unk36 * 0.00390625f);
                if (t < emitter->unk18) {
                    particle->unkC = t / emitter->unk18;
                } else if (t <= emitter->unk1C) {
                    particle->unkC = 1.0f;
                } else {
                    particle->unkC =
                        1.0f - ((t - emitter->unk1C) / (1.0f - emitter->unk1C));
                }
                particle->unk30 =
                    particle->unk32 +
                    (s32) (((t * (f32) particle->unk34) * 0.00390625f) * 256.0f);
                if (emitter->unkA == 7) {
                    switch (emitter->unk52) {
                        case 0:
                            break;
                        case 1:
                            particle->unk2C += (s32) ((f32) particle->unk2E * dt);
                            if ((particle->unk2C >> 8) >= emitter->unkB) {
                                particle->unk2C = 0;
                            }
                            break;

                        case 2:
                            particle->unk2C += (s32) ((f32) particle->unk2E * dt);
                            if ((particle->unk2C >> 8) >= emitter->unkB) {
                                particle->unk2C = (emitter->unkB << 8) - 0x100;
                            }
                    }
                }
                // Add in floating point before narrowing back to the packed s16.
                // Casting the delta first would change both rounding and codegen.
                for (i = 0; i < 3; i++) {
                    particle->unk6[i] += (f32) particle->unk26[i] * dt;
                    particle->unk10[i] += (f32) particle->unk20[i] * dt;
                    particle->unk26[i] += (f32) particle->unk0[i] * dt;
                }

                if (emitter->flags & 0x2000) {
                    for (i = 0; i < 3; i++) {
                        particle->unk26[i] =
                            (s32) ((f32) particle->unk26[i] * emitter->unkD0);
                    }
                }
                if (emitter->flags & 0x4000) {
                    for (i = 0; i < 3; i++) {
                        particle->unk10[i] *= emitter->unkD0;
                    }
                }
                if (emitter->unk88 != NULL) {
                    particle->unk6[1] =
                        _idwater_entrypoint_1(emitter->unk88) + emitter->unk98;
                }
                ml_vec3s_to_vec3f(pos, particle->unk6);
                if ((emitter->flags & 0x1000) && (particle->active == 0)) {
                    rare_memcpy(particle, --emitter->unk90, sizeof(Particle));
                    if (emitter->unk7 == 1) {
                        emitter->unk94--;
                    }
                } else {
                    particle->active = 0;
                    if (particle->unk38 > 0) {
                        ml_vec3f_assign_value(probe, (f32) particle->unk6[0],
                                      (f32) particle->unk6[1] + 50.0f, (f32) particle->unk6[2]);
                        hit = func_800B46B0(emitter, particle, probe, pos);
                        ml_vec3f_to_vec3s(particle->unk6, pos);
                        if (hit != 0) {
                            if (emitter->unkAA != 0) {
                                intensity = mlAbsF((f32) particle->unk26[1]) * 0.1f;
                                if (intensity > 1) {
                                    intensity = 1;
                                }
                                // Shared cooldown suppresses simultaneous bounce sounds.
                                if (D_80127F14 == 0.0f) {
                                    gcsfx_playWithPitch(
                                        emitter->unkAA,
                                        rand_fBounded(emitter->unkB4, emitter->unkB8),
                                        (s32) ((f32) emitter->unkBC * intensity));
                                    D_80127F14 = 0.25f;
                                }
                            }
                            particle->unk6[1] += 2;
                            pos[1] += 2.0f;
                            particle->unk26[1] =
                                (s32) (mlAbsF((f32) particle->unk26[1]) * emitter->unkB0);
                            if (emitter->flags & 0x80) {
                                particle->unk26[0] =
                                    (s32) ((f32) particle->unk26[0] * emitter->unkB0);
                                particle->unk26[2] =
                                    (s32) ((f32) particle->unk26[2] * emitter->unkB0);
                            }
                            if (!(emitter->flags & 2)) {
                                particle->unk32 =
                                    (s32) ((f32) particle->unk32 * emitter->unkB0);
                                particle->unk34 =
                                    (s32) ((f32) particle->unk34 * emitter->unkB0);
                            }
                            particle->unk20[0] =
                                (s32) ((f32) particle->unk20[0] * emitter->unkB0);
                            particle->unk20[1] =
                                (s32) ((f32) particle->unk20[1] * emitter->unkB0);
                            particle->unk20[2] =
                                (s32) ((f32) particle->unk20[2] * emitter->unkB0);
                            if (!(particle->unk38 = particle->unk38 - 1)) {
                                if (emitter->unkC0 != 0) {
                                    emitter->unkC0(emitter, pos);
                                }
                                rare_memcpy(particle, --emitter->unk90,
                                            sizeof(Particle));
                                if (emitter->unk7 == 1) {
                                    emitter->unk94--;
                                }
                                continue;
                            }
                        }
                    }
                    particle++;
                }
            }
        }

        if (emitter->unk24 > 0.0f) {
            emitter->unk24 -= dt;
            if (emitter->unk24 <= 0.0f) {
                emitter->unk7 = 2;
            }
        }
        switch (emitter->unk7) {
            case 0:
                emitter->unk20 -= dt;
                if (emitter->unk20 <= 0.0f) {
                    emitter->unk20 = rand_fBounded(emitter->unk54, emitter->unk58);
                    if (emitter->unk90 < emitter->unk94) {
                        func_800B9B50(emitter, emitter->unk90++);
                    }
                }
                break;

            case 1:
                emitter->unk20 -= dt;
                if (emitter->unk20 <= 0.0f) {
                    emitter->unk20 = rand_fBounded(emitter->unk54, emitter->unk58);
                    if ((emitter->unk94 - emitter->unk90) > 0) {
                        func_800B9B50(emitter, emitter->unk90++);
                        return;
                    }
                    emitter->unk7 = 2;
                }
        }
    }
}

void func_800B5028(void)
{
    D_80127F10 = heap_alloc(0);
    D_80127F18 = 0;
}

void func_800B5054(void)
{
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BA2C4(D_80127F10[i]);
    }
    heap_free(D_80127F10);
    D_80127F10 = NULL;
    D_80127F18 = 0;
    D_80127F1D = FALSE;
}

void func_800B50F0(void)
{
    s32 i;
    Emitter* emitter;
    Emitter* cur;

    if (D_80127F14 < time_getDelta()) {
        D_80127F14 = 0.0f;
    } else {
        D_80127F14 -= time_getDelta();
    }
    if (D_80127F10 != NULL) {
        for (i = 0; i < D_80127F18; i++) {
            emitter = D_80127F10[i];
            func_800B4790(emitter);
            if (emitter->unk9 && emitter->unk7 == 2 && emitter->unk90 == emitter->unk8C) {
                emitter->unk8 = TRUE;
            } else {
                emitter->unk8 = FALSE;
            }
        }
        for (i = 0; i < D_80127F18;) {
            cur = D_80127F10[i];
            if (cur->unk8) {
                func_800B5450(cur);
            } else {
                i++;
            }
        }
    }
}

void func_800B525C(GraphicsBuffers* gfx)
{
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BC358(D_80127F10[i], gfx, 4);
    }
}

void func_800B52EC(GraphicsBuffers* gfx)
{
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BC358(D_80127F10[i], gfx, 0);
    }
}

void func_800B537C(GraphicsBuffers* gfx)
{
    func_800B525C(gfx);
    func_800B52EC(gfx);
}

Emitter *func_800B53A4(s32 arg0)
{
    D_80127F10 = heap_realloc(D_80127F10, ++D_80127F18 * sizeof(Emitter *));
    D_80127F10[D_80127F18 - 1] = func_800BA2E8(arg0);
    D_80127F10[D_80127F18 - 1]->unk9 = TRUE;
    return D_80127F10[D_80127F18 - 1];
}

void func_800B5450(Emitter *arg0)
{
    s32 i = 0;

    while (arg0 != D_80127F10[i] && i < D_80127F18) {
        i++;
    }
    if (i == D_80127F18) {
        return;
    }
    func_800BA2C4(arg0);
    D_80127F10[i] = D_80127F10[D_80127F18 - 1];
    D_80127F18--;
    D_80127F10 = heap_realloc(D_80127F10, D_80127F18 * sizeof(Emitter *));
}

void func_800B5534(Emitter *arg0)
{
    arg0->unk9 = FALSE;
}

void func_800B553C(Emitter *arg0)
{
    arg0->unk9 = TRUE;
}

Emitter *func_800B5548(Emitter *arg0)
{
    s32 i;
    Emitter *old;

    if (arg0) {
        old = arg0;
        i = 0;
        while (D_80127F10[i] != arg0 && i < D_80127F18) {
            i++;
        }
        arg0 = defrag(arg0);
        arg0->unk8C = (Particle*)((u8 *) arg0 + ((u8 *) arg0->unk8C - (u8 *) old));
        arg0->unk90 = (Particle*)((u8 *) arg0 + ((u8 *) arg0->unk90 - (u8 *) old));
        arg0->unk94 = (Particle*)((u8 *) arg0 + ((u8 *) arg0->unk94 - (u8 *) old));
        if (i < D_80127F18) {
            D_80127F10[i] = arg0;
        }
    }
    return arg0;
}

void func_800B562C(void)
{
    D_80127F10 = defrag(D_80127F10);
}

void func_800B5654(s32 arg0, s32 arg1)
{
    if (arg1 == 2) {
        D_80127F1C = TRUE;
    } else {
        D_80127F1C = FALSE;
    }
}

void func_800B5680(s32 arg0)
{
    D_80127F1D = TRUE;
    D_80127F1A = arg0;
}

s32 func_800B5698(s16* arg0)
{
    if (D_80127F1D) {
        *arg0 = D_80127F1A;
        return TRUE;
    }
    return FALSE;
}
