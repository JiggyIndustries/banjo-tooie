#include "su/baddiefx.h"

typedef struct {
    s32 ring_a : 15;
    s32 ring_b : 15;
    u32 counted : 2;
    s16 phase_a;
    s16 phase_b;
} FxState;

s32 D_808004E0_subaddiefx[8] = {0x161100, 0x220040, 0x4C0000, 21, 0, 0x2B0026, 0x26011A, 0};
u32 D_80800500_subaddiefx[4] = {0x1305C3, 0xD00F3, 0x10C0000, 0};

// Group: per-frame "dizzy ring" effect on a stunned actor, with a shared loop sound.
// Per-frame stun effect: two counter-rotating rings of 4 particles around the bone (or above the
// actor); keeps one shared loop sound at the user nearest the camera.
void subaddiefx_entrypoint_0(u8 *actor, s32 bone, FxState *state)
{
    f32 center[3];
    f32 radius;
    f32 pos[3];
    f32 offset[3];
    f32 value;
    f32 bob_b;
    f32 dt;
    f32 extra_radius;
    f32 bob_a;
    f32 angle;
    s32 emitter_a;
    s32 emitter_b;
    s32 i;
    f32 cam_pos[3];
    u8 *shared;
    angle = func_80103EAC(actor);
    radius = func_8010A40C(actor) * angle;
    if ((bone == -1) ||
        (_subaddieskeleton_entrypoint_2(*(s32 *) (actor + 0), bone, (s32 *) center) == 0)) {
        ml_vec3f_copy(center, actor + 4);
        value = func_80103EF4(actor);
        center[1] += 0.8f * value;
    }
    if (((Actor *) actor)->unk7C_12) {
        extra_radius = 0.0f;
        dt = time_getDelta();
        bob_a = state->phase_a * 0.00390625f;
        bob_b = state->phase_b * 0.00390625f;
        emitter_a = func_800B5BE4(0x15);
        emitter_b = func_800B5BE4(0x16);
        func_800BA3FC(emitter_a, 0x9E0);
        func_800BA3FC(emitter_b, 0x9E9);
        for (i = 0, angle = 0.0f; i != 4; i++) {
            ml_vec3f_getVecFromYaw(offset, state->ring_a + angle, radius + extra_radius);
            ml_vec3f_sum(pos, center, offset);
            value = func_80013970(bob_a + angle);
            pos[1] += 30.0f * value;
            func_800BABB8(emitter_a, pos, 0, 1.0f, &D_808004E0_subaddiefx);
            ml_vec3f_getVecFromYaw(offset, state->ring_b + angle, radius + extra_radius);
            extra_radius = 40.0f;
            ml_vec3f_sum(pos, center, offset);
            value = func_80013970(bob_b + angle);
            pos[1] += 30.0f * value;
            func_800BABB8(emitter_b, pos, 0, 1.0f, &D_808004E0_subaddiefx);
            angle += 90.0f;
        }
        state->ring_a = ml_normalizeAngle_f(state->ring_a + 390.0f * dt);
        state->ring_b = ml_normalizeAngle_f(state->ring_b - 430.0f * dt);
        bob_a += dt * 100.0f;
        bob_b += dt * 150.0f;
        state->phase_a = 256.0f * bob_a;
        state->phase_a = 256.0f * bob_b;
    }
    shared = func_80104118();
    if ((*(s16 *) (shared + 0xE) == 0) || (shared[0xD] == 0)) {
        ml_vec3f_copy(shared, center);
        shared[0xD] = 1;
    } else {
        func_800E3980(cam_pos);
        value = ml_vec3f_distance_sq(cam_pos, (s32 *) center);
        if (value < ml_vec3f_distance_sq(cam_pos, (s32 *) shared)) {
            ml_vec3f_copy(shared, center);
        }
    }
    shared[0xC] = _subaddieaudioloop_entrypoint_7(
        shared[0xC], shared, 1, &D_80800500_subaddiefx, *(s32 *) (actor + 0x70) & 1);
    if (state->counted == 0) {
        state->counted = 1;
        *(s16 *) (shared + 0xE) = (s16) (*(s16 *) (shared + 0xE) + 1);
    }
}

void subaddiefx_entrypoint_1(Actor* arg0, SuBaddieFx* fx)
{
    SuBaddieFxSound* sound;

    if (fx->active) {
        sound = func_80104118();
        fx->phaseA = 0;
        fx->phaseB = 0;
        fx->active = 0;
        sound->positionSet = FALSE;
        sound->users--;
        if (sound->users == 0) {
            sound->handle = _subaddieaudioloop_entrypoint_3(sound->handle);
        }
    }
}
