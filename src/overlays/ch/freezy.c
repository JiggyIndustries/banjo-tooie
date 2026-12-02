#include "ch/freezy.h"

void func_8080003C_chfreezy(Actor* this);
void func_8080044C_chfreezy(Actor* this, Actor* owner, s32 setScale);
void func_808004B8_chfreezy(Actor* this, Actor* owner, s32 setScale);
void func_80800538_chfreezy(Actor* this);
void func_808006C0_chfreezy(Actor* this);

void func_80800080_chfreezy(Actor* this);
void func_8080000C_chfreezy(Actor* this);
s32 func_80800190_chfreezy(Actor* this, s32 msg, s32 arg2);

ActorData D_80800700_chfreezy = {MARKER_2F6_FREEZY, PROP_363_FREEZY, ASSET_75D_MODEL_FREEZY_ICE, 1, NULL, func_80800080_chfreezy, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16, 0}}, NULL, func_80108ED0, 0, 8, func_8080000C_chfreezy,
    actor_new, {{-32736, 0}}, func_80800190_chfreezy, NULL};
s16 D_80800748_chfreezy[12] = {19, SFX_4DC_SIZZLING_NOISE, 13, 256, 332, 21, 0, 128, 102, 0, 0, 0};

ActorData* chfreezy_entrypoint_0(void)
{
    return &D_80800700_chfreezy;
}

void func_8080000C_chfreezy(Actor* this)
{
    _sufreezy_entrypoint_1(this);
    this->scale = 0.2f;
}

void func_8080003C_chfreezy(Actor* this)
{
    func_8010A828(_subaddielink_entrypoint_4(actor_getAdditionalMem(this, 1)), this->unk79_4);
}

void func_80800080_chfreezy(Actor* this)
{
    Actor* linked;

    linked = _subaddielink_entrypoint_4(actor_getAdditionalMem(this, 1));
    if (this->unk64_17) {
        return;
    }
    if (linked == NULL || linked->unk64_17) {
        func_808006C0_chfreezy(this);
        return;
    }
    this->scale = func_800F15F8(this->scale, this->unk50, (this->unk50 - this->scale) * 0.1f);
    if (!linked->unk78_2) {
        func_808006C0_chfreezy(this);
        return;
    }
    _sudeflect_entrypoint_0(this->position, 0.0f, this->scale * 100.0f, 2);
    func_80800538_chfreezy(this);
    if (timer_reachedZero(&this->unk58)) {
        _sufreezy_entrypoint_4(this->unk0, 0x10);
        func_808006C0_chfreezy(this);
    }
}

s32 func_80800190_chfreezy(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            func_8080003C_chfreezy(this);
            _sufreezy_entrypoint_5(this->unk0, *(Unk80132ED0**)&arg2);
            _sufreezy_entrypoint_4(this->unk0, 0x10);
            func_808006C0_chfreezy(this);
            break;

        case EVENT_3F_ACTOR_HIT:
            _sufreezy_entrypoint_6(this->unk0, arg2);
            break;

        case EVENT_40_ACTOR_KILLED:
            func_8080003C_chfreezy(this);
            _sufreezy_entrypoint_7(this->unk0, arg2);
            _sufreezy_entrypoint_4(this->unk0, 0x10);
            actor_mark_delete(this);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (!_subaddielink_entrypoint_3(actor_getAdditionalMem(this, 1))) {
                actor_mark_delete(this);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void chfreezy_entrypoint_1(Actor* this, s16 pos[3])
{
    s32 x;
    s32 y;
    s32 z;

    if (!this->unk64_17) {
        if (this->unk74_24) {
            this->unk74_24 = FALSE;
            _subaddieaudioquick_entrypoint_2(this, this->position, D_80800748_chfreezy);
        } else if (!this->unk64_17 && !this->unk78_2) {
            x = pos[0];
            y = pos[1];
            z = pos[2];
            this->unk7A_2 = TRUE;
            func_80102190(this, 1);
            actor_disableCollision(this);
            event_sendToActor(this, EVENT_03_FROZEN, 0);
            _sufreezy_entrypoint_3(this);
            _chbaddiesetup_entrypoint_5(_chfreezy_entrypoint_2, (s32)this->unk0, 0, x, y, z);
        }
    }
}

void chfreezy_entrypoint_2(Unk80132ED0* marker, s32 setScale, s32 x, s32 y, s32 z)
{
    Actor* owner;
    Actor* freezy;

    owner = actorList_getFromMarker(marker);
    freezy = _chnewfreezy_entrypoint_0(owner->unk0, x, y, z);
    if (freezy == NULL) {
        freezy = spawn_child_actor(PROP_363_FREEZY, &owner);
    } else {
        owner = actorList_getFromMarker(marker);
    }
    if (freezy != NULL) {
        _subaddielink_entrypoint_1(actor_getAdditionalMem(freezy, 1), marker);
        func_8080044C_chfreezy(freezy, owner, setScale);
        freezy->unk79_4 = func_8010A848(owner);
        func_8010A828(owner, 1);
    }
}

void func_8080044C_chfreezy(Actor* this, Actor* owner, s32 setScale)
{
    if (this->unk0->unk24_22 == MARKER_2F6_FREEZY) {
        ml_vec3f_copy(this->rotation, owner->rotation);
        func_80103DFC(owner, this->position);
        func_808004B8_chfreezy(this, owner, setScale);
    }
}

void func_808004B8_chfreezy(Actor* this, Actor* owner, s32 setScale)
{
    f32 size;
    f32 ratio;

    if (this->unk0->unk24_22 == MARKER_2F6_FREEZY) {
        size = func_800EC708(owner->unk0);
        ratio = func_800EC708(this->unk0) / this->scale;
        this->unk50 = size / ratio;
        if (setScale) {
            this->scale = this->unk50;
        }
    }
}

void func_80800538_chfreezy(Actor* this)
{
    f32 pos[3];
    f32 cam[3];
    f32 offset[3];
    f32 rot[2];
    s32 i;

    if (this->unk6C_0) {
        this->unk6C_0--;
    }
    if (!this->unk7C_12 || this->unk58 < 1.0f || this->unk6C_0 != 0) {
        return;
    }
    viewport_getPosition_vec3f(cam);
    func_800F18FC(this->position, cam, rot);
    for (i = 0; i < 2; i++) {
        rot[i] += rand_fBounded(0.0f, 160.0f) - 80.0f;
    }
    func_800EEBF0(offset, rot, this->scale * 100.0f);
    ml_vec3f_sum(pos, this->position, offset);
    _fxtwinkle_entrypoint_1(pos, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE);
    this->unk6C_0 = time_secondsToFrames(rand_fBounded(0.5f, 0.8f));
}

void func_808006C0_chfreezy(Actor* this)
{
    _sufreezy_entrypoint_2(this);
    actor_mark_delete(this);
}
