#include "ch/anglerboss/bubble.h"

#define BUBBLE_DATA(a) ((AnglerBossBubbleData*)(a)->actorData)

void func_80800334_changlerbossbubble(Actor* this);
void func_80800450_changlerbossbubble(Actor* this);

void changlerbossbubble_update(Actor* this);
void func_80800480_changlerbossbubble(Actor* this, GraphicsBuffers *arg1);
void func_8080000C_changlerbossbubble(Actor* this);
s32 changlerbossbubble_eventHandler(Actor* this, s32 msg, s32 arg2);

ActorData D_808005D0_changlerbossbubble = {MARKER_2A9_LORD_WOO_FAK_FAK_BUBBLE, PROP_460_LORD_WOO_FAK_FAK_BUBBLE, ASSET_9CB_SPRITE_REFRACTIVE_BUBBLE, 1, NULL, changlerbossbubble_update, func_80105834, func_80800480_changlerbossbubble,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_8080000C_changlerbossbubble,
    actor_new, {{0, 0}}, changlerbossbubble_eventHandler, NULL};
s16 D_80800618_changlerbossbubble[40] = {
    29, ASSET_9CB_SPRITE_REFRACTIVE_BUBBLE, 22, 4608, 1, 0, 35, 0, 0, 50, 0, 27, 150, 200, 7, 1, 21, 0, 204, 14, 50, 60, 45, 100,
    200, 43, 384, 640, 31, 20720, -256, 47, 64, 64, 0, 0, 25, 0, 51, 0
};
s16 D_80800668_changlerbossbubble[12] = {19, SFX_4B1_TWINKLY_POP, 13, 243, 268, 24, 0, 0, 0, 0, 0, 0};

ActorData* changlerbossbubble_entrypoint_0(void)
{
    return &D_808005D0_changlerbossbubble;
}

void func_8080000C_changlerbossbubble(Actor* this) {
    f32 position[3];

    func_800EC75C(this->unk0, position);
    ml_vec3s_clear(&this->unk0->unk1E);
    BUBBLE_DATA(this)->period = 0.75f;
}

// func_80800054_changlerbossbubble
void changlerbossbubble_update(Actor* this) {
    s32 buttons[6];
    s32 controller;

    this->unk58 += time_getDelta();
    ml_vec3s_clear(&this->unk0->unk1E);
    switch (this->unk70_10) {
        case 1:
            if (func_8010B990(this, 0x400007) & 0x20) {
                func_80800334_changlerbossbubble(this);
            }
            break;

        case 2:
            controller = character_getControllerIndex(this->unk6C_0);
            func_80800450_changlerbossbubble(this);
            controller_copyFaceButtons(controller, buttons);
            if (buttons[0] == 1 || buttons[1] == 1) {
                if (++BUBBLE_DATA(this)->presses >= 10) {
                    func_800F7B9C(this->unk6C_0, 0x70);
                    return;
                }
                func_800F7B9C(this->unk6C_0, 0x7B);
            }
            if (timer_reachedZero(&BUBBLE_DATA(this)->timer) && this->unk3C != NULL) {
                event_sendToActorByMarker(this->unk3C, EVENT_0A_TRIGGER, 0);
            }
            break;
    }
}

s32 func_80800194_changlerbossbubble(s32 chr) {
    if (!character_includedInTransformMask(chr, 0xA01)) {
        return FALSE;
    }
    if (!func_800F6D24(chr)) {
        return TRUE;
    }
    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
        return TRUE;
    }
    return FALSE;
}

// func_80800200_changlerbossbubble
s32 changlerbossbubble_eventHandler(Actor* this, s32 msg, s32 arg2) {
    Unk80132ED0* other;

    switch (msg) {
        case EVENT_2C_REMOVE:
            func_80800334_changlerbossbubble(this);
            break;

        case EVENT_3E_ACTOR_TOUCHED:
            other = *(Unk80132ED0**)&arg2;
            if (other->unk24_22 == 0 && func_80800194_changlerbossbubble(other->unk18_5) && func_800F7BC8(other->unk18_5, 0x6F, this->unk0) == 2) {
                actor_disableCollision(this);
                func_80101FDC(this, 2);
                BUBBLE_DATA(this)->timer = 3.0f;
                this->unk6C_0 = other->unk18_5;
                func_80102FDC(this, func_800F5BF0(this->unk6C_0, this->position) * 0.015f);
                return TRUE;
            }
            func_80800334_changlerbossbubble(this);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800334_changlerbossbubble(Actor* this) {
    s32 count;
    Emitter* particle;
    f32 scale;

    _subaddieaudioquick_entrypoint_2(this, this->position, D_80800668_changlerbossbubble);
    count = rand_iBounded(3, 4);
    particle = func_800B53A4(count);
    scale = this->scale;
    func_800BABB8(particle, this->position, this->position, 1.0f, D_80800618_changlerbossbubble);
    func_800BA568(particle, this->position[1] + 1000.0f);
    func_800BA7C4(particle, 0.25f * scale, 0.6f * scale);
    func_800BA7FC(particle, 0.1f * scale, 0.2f * scale);
    func_800BA22C(particle, count);
    actorMarker_mark_delete(this->unk0);
}

void func_80800450_changlerbossbubble(Actor* this) {
    func_800F5BF0(this->unk6C_0, this->position);
}

void func_80800480_changlerbossbubble(Actor* this, GraphicsBuffers *arg1) {
    f32 offset[3];
    f32 position[3];
    f32 scale[2];

    ml_vec3f_copy(position, this->position);
    viewport_getPosition_vec3f(offset);
    func_800F18FC(position, offset, scale);
    func_800EEBF0(offset, scale, 75.0f);
    ml_vec3f_add(position, offset);
    scale[0] = ml_sin_deg((ml_remainder_f(this->unk58, BUBBLE_DATA(this)->period) / BUBBLE_DATA(this)->period) * 360.0f) * 0.1f + 1.0f;
    scale[1] = ml_cos_deg((ml_remainder_f(this->unk58, BUBBLE_DATA(this)->period) / BUBBLE_DATA(this)->period) * 360.0f) * 0.15f + 1.0f;
    this->unk7C_12 = _chbubble_entrypoint_0(arg1, position, scale, this->scale, 0.0f);
}
