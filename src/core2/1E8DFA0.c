#include "core2/1E8DFA0.h"

extern unkStruct800BA198** D_80127F10;
extern f32 D_80127F14;
extern s16 D_80127F18;
extern s16 D_80127F1A;
extern u8 D_80127F1C;
extern u8 D_80127F1D;

// Particle, 0x3C bytes. Size, lifetime and frame use 8.8 fixed point.
typedef struct {
    s16 accel[3];        // 0x00
    s16 pos[3];          // 0x06
    f32 fade;            // 0x0C
    f32 rot[3];          // 0x10
    f32 age;             // 0x1C, seconds
    s16 ang_vel[3];      // 0x20
    s16 vel[3];          // 0x26
    s16 frame;           // 0x2C, animation frame
    s16 frame_rate;      // 0x2E
    s16 size;            // 0x30, current scale
    s16 size_start;      // 0x32
    s16 size_delta;      // 0x34, final size minus initial size
    s16 lifetime;        // 0x36
    u8 bounces;          // 0x38, remaining bounces
    u8 visible_latch : 1; // 0x39, consumed and reset by the update
    u8 unk_39 : 7;
    u8 pad_3A[2];
} Struct800B4790Particle;
typedef struct Struct800B4790Emitter {
    u16 flags;           // 0x2000 velocity damping, 0x4000 rotation damping
    u8 pad_2[5];
    u8 spawn_mode;       // 0 continuous, 1 finite batch, 2 stopped
    u8 unk_8[2];
    u8 asset_type;       // 7 selects sprite animation
    u8 frame_count;      // sprite frames
    u8 pad_C[0xC];
    f32 fade_in_end;     // normalized
    f32 fade_out_start;  // normalized
    f32 spawn_timer;     // time until next spawn
    f32 duration;        // remaining emission time, if positive
    u8 pad_28[0x2A];
    u8 anim_mode;        // 0 unchanged, 1 loop, 2 hold final frame
    u8 unk_53;
    f32 interval_min;    // spawn interval
    f32 interval_max;
    u8 pad_5C[0x2C];
    s32 water_source;    // optional water-height source
    Struct800B4790Particle *live_start; // live range start
    Struct800B4790Particle *live_end;   // live range end (exclusive)
    Struct800B4790Particle *spawn_limit; // shrinks in batch mode
    s16 water_offset;    // offset from water height
    u8 pad_9A[0x10];
    s16 bounce_sound;    // sound id, zero disables it
    u8 pad_AC[4];
    f32 restitution;     // bounce attenuation
    f32 pitch_min;       // bounce sound pitch range
    f32 pitch_max;
    s32 volume;          // bounce sound base volume
    void (*last_bounce_cb)(struct Struct800B4790Emitter *, f32 *);
    u8 pad_C4[0xC];
    f32 damping;         // per-update damping multiplier
} Struct800B4790Emitter;
extern s32 _idwater_entrypoint_1(s32);

void func_800B4790(Struct800B4790Emitter *emitter);

s32 func_800B46B0(unkStruct800BA198* emitter, unkStruct800BA198Entry* particle, f32 start[3], f32 end[3])
{
    f32 normal[3];

    if (emitter->unkAC == -0x8000 && emitter->unkAE == 0x7FFF) {
        return func_800BEF00(start, end, normal, (emitter->unk0 & 0x100) ? 0x420021 : 0x400000);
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
void func_800B4790(Struct800B4790Emitter *emitter)
{
    Struct800B4790Particle *particle;
    f32 dt = time_getDelta();
    f32 t;
    s32 i;
    f32 pos[3];
    f32 probe[3];
    s32 hit;
    if (D_80127F1C != 0) {
        for (particle = emitter->live_start; particle < emitter->live_end;) {
            particle->age += dt;
            if (((f32) particle->lifetime * 0.00390625f) <= particle->age) {
                rare_memcpy(particle, --emitter->live_end, sizeof(Struct800B4790Particle));
                if (emitter->spawn_mode == 1) {
                    emitter->spawn_limit--;
                }
            } else {
                f32 intensity;
                t = particle->age / ((f32) particle->lifetime * 0.00390625f);
                if (t < emitter->fade_in_end) {
                    particle->fade = t / emitter->fade_in_end;
                } else if (t <= emitter->fade_out_start) {
                    particle->fade = 1.0f;
                } else {
                    particle->fade =
                        1.0f - ((t - emitter->fade_out_start) / (1.0f - emitter->fade_out_start));
                }
                particle->size =
                    particle->size_start +
                    (s32) (((t * (f32) particle->size_delta) * 0.00390625f) * 256.0f);
                if (emitter->asset_type == 7) {
                    switch (emitter->anim_mode) {
                        case 0:
                            break;
                        case 1:
                            particle->frame += (s32) ((f32) particle->frame_rate * dt);
                            if ((particle->frame >> 8) >= emitter->frame_count) {
                                particle->frame = 0;
                            }
                            break;

                        case 2:
                            particle->frame += (s32) ((f32) particle->frame_rate * dt);
                            if ((particle->frame >> 8) >= emitter->frame_count) {
                                particle->frame = (emitter->frame_count << 8) - 0x100;
                            }
                    }
                }
                // Add in floating point before narrowing back to the packed s16.
                // Casting the delta first would change both rounding and codegen.
                for (i = 0; i < 3; i++) {
                    particle->pos[i] += (f32) particle->vel[i] * dt;
                    particle->rot[i] += (f32) particle->ang_vel[i] * dt;
                    particle->vel[i] += (f32) particle->accel[i] * dt;
                }

                if (emitter->flags & 0x2000) {
                    for (i = 0; i < 3; i++) {
                        particle->vel[i] =
                            (s32) ((f32) particle->vel[i] * emitter->damping);
                    }
                }
                if (emitter->flags & 0x4000) {
                    for (i = 0; i < 3; i++) {
                        particle->rot[i] *= emitter->damping;
                    }
                }
                if (emitter->water_source != 0) {
                    particle->pos[1] =
                        _idwater_entrypoint_1(emitter->water_source) + emitter->water_offset;
                }
                ml_vec3s_to_vec3f(pos, particle->pos);
                if ((emitter->flags & 0x1000) && (particle->visible_latch == 0)) {
                    rare_memcpy(particle, --emitter->live_end, sizeof(Struct800B4790Particle));
                    if (emitter->spawn_mode == 1) {
                        emitter->spawn_limit--;
                    }
                } else {
                    particle->visible_latch = 0;
                    if (particle->bounces > 0) {
                        ml_vec3f_assign_value(probe, (f32) particle->pos[0],
                                      (f32) particle->pos[1] + 50.0f, (f32) particle->pos[2]);
                        hit = func_800B46B0(emitter, particle, probe, pos);
                        ml_vec3f_to_vec3s(particle->pos, pos);
                        if (hit != 0) {
                            if (emitter->bounce_sound != 0) {
                                intensity = mlAbsF((f32) particle->vel[1]) * 0.1f;
                                if (intensity > 1) {
                                    intensity = 1;
                                }
                                // Shared cooldown suppresses simultaneous bounce sounds.
                                if (D_80127F14 == 0.0f) {
                                    func_800C3FC0(
                                        emitter->bounce_sound,
                                        rand_fBounded(emitter->pitch_min, emitter->pitch_max),
                                        (s32) ((f32) emitter->volume * intensity));
                                    D_80127F14 = 0.25f;
                                }
                            }
                            particle->pos[1] += 2;
                            pos[1] += 2.0f;
                            particle->vel[1] =
                                (s32) (mlAbsF((f32) particle->vel[1]) * emitter->restitution);
                            if (emitter->flags & 0x80) {
                                particle->vel[0] =
                                    (s32) ((f32) particle->vel[0] * emitter->restitution);
                                particle->vel[2] =
                                    (s32) ((f32) particle->vel[2] * emitter->restitution);
                            }
                            if (!(emitter->flags & 2)) {
                                particle->size_start =
                                    (s32) ((f32) particle->size_start * emitter->restitution);
                                particle->size_delta =
                                    (s32) ((f32) particle->size_delta * emitter->restitution);
                            }
                            particle->ang_vel[0] =
                                (s32) ((f32) particle->ang_vel[0] * emitter->restitution);
                            particle->ang_vel[1] =
                                (s32) ((f32) particle->ang_vel[1] * emitter->restitution);
                            particle->ang_vel[2] =
                                (s32) ((f32) particle->ang_vel[2] * emitter->restitution);
                            if (!(particle->bounces = particle->bounces - 1)) {
                                if (emitter->last_bounce_cb != 0) {
                                    emitter->last_bounce_cb(emitter, pos);
                                }
                                rare_memcpy(particle, --emitter->live_end,
                                            sizeof(Struct800B4790Particle));
                                if (emitter->spawn_mode == 1) {
                                    emitter->spawn_limit--;
                                }
                                continue;
                            }
                        }
                    }
                    particle++;
                }
            }
        }

        if (emitter->duration > 0.0f) {
            emitter->duration -= dt;
            if (emitter->duration <= 0.0f) {
                emitter->spawn_mode = 2;
            }
        }
        switch (emitter->spawn_mode) {
            case 0:
                emitter->spawn_timer -= dt;
                if (emitter->spawn_timer <= 0.0f) {
                    emitter->spawn_timer = rand_fBounded(emitter->interval_min, emitter->interval_max);
                    {
                        if (emitter->live_end < emitter->spawn_limit) {
                            func_800B9B50(emitter, emitter->live_end++);
                        }
                    }
                }
                break;

            case 1:
                emitter->spawn_timer -= dt;
                if (emitter->spawn_timer <= 0.0f) {
                    emitter->spawn_timer = rand_fBounded(emitter->interval_min, emitter->interval_max);
                    {
                        if ((emitter->spawn_limit - emitter->live_end) > 0) {
                            func_800B9B50(emitter, emitter->live_end++);
                            return;
                        }
                        emitter->spawn_mode = 2;
                    }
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
    unkStruct800BA198* emitter;
    unkStruct800BA198* cur;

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
                func_800B5450((u32)cur);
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

s32 func_800B53A4(s32 arg0)
{
    D_80127F10 = heap_realloc(D_80127F10, ++D_80127F18 * 4);
    D_80127F10[D_80127F18 - 1] = func_800BA2E8(arg0);
    D_80127F10[D_80127F18 - 1]->unk9 = TRUE;
    return (s32)D_80127F10[D_80127F18 - 1];
}

void func_800B5450(u32 arg0)
{
    s32 i = 0;

    while (arg0 != (u32)D_80127F10[i] && i < D_80127F18) {
        i++;
    }
    if (i == D_80127F18) {
        return;
    }
    func_800BA2C4((unkStruct800BA198*)arg0);
    D_80127F10[i] = D_80127F10[D_80127F18 - 1];
    D_80127F18--;
    D_80127F10 = heap_realloc(D_80127F10, D_80127F18 * 4);
}

void func_800B5534(s32 arg0)
{
    ((unkStruct800BA198*)arg0)->unk9 = FALSE;
}

void func_800B553C(s32 arg0)
{
    ((unkStruct800BA198*)arg0)->unk9 = TRUE;
}

s32 func_800B5548(s32 arg0)
{
    s32 i;
    s32 old;

    if (arg0) {
        old = arg0;
        i = 0;
        while ((s32)D_80127F10[i] != arg0 && i < D_80127F18) {
            i++;
        }
        arg0 = (s32)defrag((void*)arg0);
        ((unkStruct800BA198*)arg0)->unk8C = arg0 + (u32)(((unkStruct800BA198*)arg0)->unk8C - old);
        ((unkStruct800BA198*)arg0)->unk90 = arg0 + (u32)(((unkStruct800BA198*)arg0)->unk90 - old);
        ((unkStruct800BA198*)arg0)->unk94 = arg0 + (u32)(((unkStruct800BA198*)arg0)->unk94 - old);
        if (i < D_80127F18) {
            D_80127F10[i] = (unkStruct800BA198*)arg0;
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
