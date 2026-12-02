#include "ch/starspinner/star.h"

typedef struct {
    /* 0x00 */ f32 home[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 turnDir;
    /* 0x14 */ f32 moveDir;
    /* 0x18 */ s32 light;
    /* 0x1C */ f32 turnSpeed;
} StarSpinnerStarData;

#define STAR_DATA(a) ((StarSpinnerStarData*)(a)->actorData)

s32 func_80800454_chstarspinnerstar(Actor* this, f32 dt);
void func_808005F8_chstarspinnerstar(Actor* this, s32 arg1);
f32* func_80800660_chstarspinnerstar(Actor* this);

void func_8080000C_chstarspinnerstar(Actor* this);
void func_80800320_chstarspinnerstar(Actor* this);
s32 func_808003F8_chstarspinnerstar(Actor* this, s32 msg, s32 arg2);

f32 B_80800710_chstarspinnerstar[3];
ActorData D_808006B0_chstarspinnerstar = {MARKER_1BF_STAR_SPINNER_STAR, PROP_336_STAR_SPINNER_STAR, ASSET_779_MODEL_WW_STAR_SPINNER_STAR, 1, NULL, func_8080000C_chstarspinnerstar, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{0, 19456}}, NULL, NULL, 0, 0, func_80800320_chstarspinnerstar,
    actor_new, {{-32768, 1042}}, func_808003F8_chstarspinnerstar, NULL};
s16 D_808006F8_chstarspinnerstar[12] = {19, SFX_4E0_UNKNOWN, 10, 204, 22, 7000, 0, 0, 0, 0, 0, 0};

ActorData* chstarspinnerstar_entrypoint_0(void)
{
    return &D_808006B0_chstarspinnerstar;
}

void func_8080000C_chstarspinnerstar(Actor* this)
{
    f32 dt;
    s32 done;
    s32 playing;
    f32 pitch;

    dt = time_getDelta();
    done = flag_getValue(FLAG_0EA_MUMBO_MAGIC_POWER_STAR_SPINNER) || _glcutDll_entrypoint_20();
    STAR_DATA(this)->light = _chstarspinnerctrl_entrypoint_4(this, func_80800660_chstarspinnerstar(this), STAR_DATA(this)->light);
    switch (this->unk70_10) {
        case 1:
            if (done && this->unk64_20) {
                func_80101FDC(this, 2);
                this->unk58 = 1.5f;
            }
            break;

        case 2:
            STAR_DATA(this)->turnSpeed = (flag_getValue(FLAG2_679_WW_STAR_SPINNER_BREAKABLE_BROKEN) ? 30 : 80) * STAR_DATA(this)->turnDir;
            this->rotation[1] = ml_normalizeAngle_f(this->rotation[1] + dt * STAR_DATA(this)->turnSpeed);
            func_80800454_chstarspinnerstar(this, dt);
            if (!this->unk64_20 || !done) {
                this->unk58 -= dt;
                if (this->unk58 < 0.0f || !done) {
                    if (0.0f < STAR_DATA(this)->moveDir) {
                        STAR_DATA(this)->moveDir = -STAR_DATA(this)->moveDir;
                    }
                    func_80101FDC(this, 3);
                }
            } else {
                this->unk58 = 1.5f;
            }
            break;

        case 3:
            STAR_DATA(this)->turnSpeed = (flag_getValue(FLAG2_679_WW_STAR_SPINNER_BREAKABLE_BROKEN) ? 30 : 80) * STAR_DATA(this)->turnDir;
            this->rotation[1] = ml_normalizeAngle_f(this->rotation[1] + dt * STAR_DATA(this)->turnSpeed);
            if (func_80800454_chstarspinnerstar(this, dt)) {
                this->position[1] = STAR_DATA(this)->home[1];
                func_80101FDC(this, 1);
            }
            if (this->unk64_20 && done) {
                func_80101FDC(this, 2);
                this->unk58 = 1.5f;
            }
            break;
    }
    this->unk64_20 = FALSE;
    playing = done && (s32)this->unk70_10 >= 2;
    if (playing || (!playing && this->unk5F)) {
        pitch = ml_map_f(this->position[1] - STAR_DATA(this)->home[1], 0.0f, 1900.0f, 0.8f, 1.2f);
        func_800C4B64(pitch);
        _subaddieaudioloop_entrypoint_4(this, this->position, playing, D_808006F8_chstarspinnerstar);
        _subaddieaudioloop_entrypoint_0(this, pitch);
    }
}

void func_80800320_chstarspinnerstar(Actor* this)
{
    this->unk3C = _subaddiefind_entrypoint_0(this->position, PROP_337_WW_STAR_SPINNER_POWER_CONTROLLER, -1, 0)->unk0;
    STAR_DATA(this)->light = _chstarspinnerctrl_entrypoint_3(this, func_80800660_chstarspinnerstar(this));
    this->unk54 = this->rotation[1];
    ml_vec3f_copy(STAR_DATA(this)->home, this->position);
    STAR_DATA(this)->turnDir = (this->rotation[1] == 1) ? -1.0f : 1.0f;
    this->rotation[1] = 0.0f;
    STAR_DATA(this)->moveDir = 1.0f;
    if (map_getCurrent() != MAP_E6_WW_STAR_SPINNER) {
        func_8010A624(this);
    }
}

s32 func_808003F8_chstarspinnerstar(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_91_ACTOR_STOOD_ON:
            this->unk64_20 = TRUE;
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            func_808005F8_chstarspinnerstar(this, *(s32*)&arg2);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

s32 func_80800454_chstarspinnerstar(Actor* this, f32 dt)
{
    f32 target;
    f32 delta;
    f32 dist;
    f32 step;

    if (STAR_DATA(this)->moveDir < 0.0f) {
        target = STAR_DATA(this)->home[1];
    } else {
        target = STAR_DATA(this)->home[1] + 1900.0f;
    }
    delta = (target - this->position[1]) * 0.05f;
    dist = mlAbsF(delta);
    step = (flag_getValue(FLAG2_679_WW_STAR_SPINNER_BREAKABLE_BROKEN) ? 400 : 1000) * STAR_DATA(this)->moveDir * dt;
    if (dist < 4.0f) {
        if (delta < 0.0f) {
            delta = -4.0f;
        } else {
            delta = 4.0f;
        }
    } else if (mlAbsF(step) < dist) {
        delta = step;
    }
    this->position[1] += delta;
    if (STAR_DATA(this)->moveDir < 0.0f) {
        if (this->position[1] < STAR_DATA(this)->home[1]) {
            STAR_DATA(this)->moveDir = -STAR_DATA(this)->moveDir;
            return TRUE;
        }
    } else if (STAR_DATA(this)->home[1] + 1900.0f < this->position[1]) {
        STAR_DATA(this)->moveDir = -STAR_DATA(this)->moveDir;
        return TRUE;
    }
    return FALSE;
}

void func_808005F8_chstarspinnerstar(Actor* this, s32 arg1)
{
    u8 sfx;

    actor_predrawMethod(this);
    sfx = func_800D731C(this->unk0->unk14);
    if (sfx && !flag_getValue(FLAG_0EA_MUMBO_MAGIC_POWER_STAR_SPINNER) && !_glcutDll_entrypoint_20()) {
        func_800DBE60(sfx, 0, 0);
    }
}

f32* func_80800660_chstarspinnerstar(Actor* this)
{
    ml_vec3f_copy(B_80800710_chstarspinnerstar, this->position);
    B_80800710_chstarspinnerstar[1] += 0.0f;
    return B_80800710_chstarspinnerstar;
}
