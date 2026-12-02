#include "su/baddiefx.h"

s16 D_808004E0_subaddiefx[16] = {22, 4352, 34, 64, 76, 0, 0, 21, 0, 0, 43, 38, 38, 282, 0, 0};
s16 D_80800500_subaddiefx[8] = {19, SFX_5C3_BADDY_DIZZY_LOOP, 13, 243, 268, 0, 0, 0};

// Group: per-frame "dizzy ring" effect on a stunned actor, with a shared loop sound.
// Per-frame stun effect: two counter-rotating rings of 4 particles around the bone (or above the
// actor); keeps one shared loop sound at the user nearest the camera.
void subaddiefx_entrypoint_0(Actor *actor, s32 bone, SuBaddieFx *state)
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
    Emitter *emitter_a;
    Emitter *emitter_b;
    s32 i;
    f32 cam_pos[3];
    struct su_baddie_fx_sound_s *shared;
    angle = func_80103EAC(actor);
    radius = func_8010A40C(actor) * angle;
    if ((bone == -1) ||
        (_subaddieskeleton_entrypoint_2(actor->unk0, bone, center) == 0)) {
        ml_vec3f_copy(center, actor->position);
        value = func_80103EF4(actor);
        center[1] += 0.8f * value;
    }
    if ((actor)->unk7C_12) {
        extra_radius = 0.0f;
        dt = time_getDelta();
        bob_a = state->phaseA * 0.00390625f;
        bob_b = state->phaseB * 0.00390625f;
        emitter_a = func_800B5BE4(0x15);
        emitter_b = func_800B5BE4(0x16);
        func_800BA3FC(emitter_a, ASSET_9E0_SPRITE_BLUE_SPARKLE);
        func_800BA3FC(emitter_b, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE);
        for (i = 0, angle = 0.0f; i != 4; i++) {
            ml_vec3f_getVecFromYaw(offset, state->yawA + angle, radius + extra_radius);
            ml_vec3f_sum(pos, center, offset);
            value = ml_sin_deg(bob_a + angle);
            pos[1] += 30.0f * value;
            func_800BABB8(emitter_a, pos, NULL, 1.0f, D_808004E0_subaddiefx);
            ml_vec3f_getVecFromYaw(offset, state->yawB + angle, radius + extra_radius);
            extra_radius = 40.0f;
            ml_vec3f_sum(pos, center, offset);
            value = ml_sin_deg(bob_b + angle);
            pos[1] += 30.0f * value;
            func_800BABB8(emitter_b, pos, NULL, 1.0f, D_808004E0_subaddiefx);
            angle += 90.0f;
        }
        state->yawA = ml_normalizeAngle_f(state->yawA + 390.0f * dt);
        state->yawB = ml_normalizeAngle_f(state->yawB - 430.0f * dt);
        bob_a += dt * 100.0f;
        bob_b += dt * 150.0f;
        state->phaseA = 256.0f * bob_a;
        state->phaseA = 256.0f * bob_b;
    }
    shared = func_80104118();
    if ((shared->users == 0) || (shared->positionSet == 0)) {
        ml_vec3f_copy(shared->position, center);
        shared->positionSet = 1;
    } else {
        viewport_getPosition_vec3f(cam_pos);
        value = ml_vec3f_distance_sq(cam_pos, center);
        if (value < ml_vec3f_distance_sq(cam_pos, shared->position)) {
            ml_vec3f_copy(shared->position, center);
        }
    }
    shared->handle = _subaddieaudioloop_entrypoint_7(
        shared->handle, shared->position, 1, D_80800500_subaddiefx, actor->unk70_0);
    if (state->active == 0) {
        state->active = 1;
        shared->users = (s16) (shared->users + 1);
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
