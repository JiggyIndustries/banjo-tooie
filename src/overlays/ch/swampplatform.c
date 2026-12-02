#include "ch/swampplatform.h"

typedef struct {
    /* 0x00 */ f32 home[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 scale[3];
    /* 0x1C */ f32 size;
} SwampPlatformData;

#define PLATFORM_DATA(a) ((SwampPlatformData*)((a)->actorData))

void func_80800804_chswampplatform(Actor* this);

void func_808000BC_chswampplatform(Actor* this);
void func_8080061C_chswampplatform(Actor* this, GraphicsBuffers* gfx);
void func_80800000_chswampplatform(Actor* this);
s32 func_808007A4_chswampplatform(Actor* this, s32 msg, s32 arg2);

s16 D_808009D0_chswampplatform[10] = {19, SFX_41D_PULLING_NOISE, 10, 128, 22, 28000, 1, 3000, 6000, 0};
s16 D_808009E4_chswampplatform[10] = {19, SFX_41E_KABOING, 10, 256, 22, 28000, 1, 3000, 6000, 0};
ActorData D_808009F8_chswampplatform = {MARKER_158_GENERIC, PROP_28E_SWAMP_PLATFORM, ASSET_6E8_MODEL_TDL_SWAMP_PLATFORM, 7, NULL, func_808000BC_chswampplatform, func_80105834, func_8080061C_chswampplatform,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chswampplatform,
    actor_new, {{-32768, 9218}}, func_808007A4_chswampplatform, NULL};

void func_80800000_chswampplatform(Actor* this)
{
    if (!flag_getValue(FLAG_160_MUMBO_MAGIC_ENLARGE_STEPPING_STONES)) {
        if (!_gccubesearch_entrypoint_10(PROP_28E_SWAMP_PLATFORM, this->unk6C_21)) {
            func_80101FDC(this, 0);
        }
        this->scale = 2.0f;
    } else {
        this->scale = 7.0f;
    }
    ml_vec3f_copy(PLATFORM_DATA(this)->home, this->position);
    ml_vec3f_assign_value(PLATFORM_DATA(this)->scale, 1.0f, 1.0f, 1.0f);
    this->unk64_20 = FALSE;
    this->unk64_19 = FALSE;
    PLATFORM_DATA(this)->size = 0.0f;
}

void func_808000BC_chswampplatform(Actor* this)
{
    s32 color[3];
    f32 t;

    switch (this->unk70_10) {
        case 0:
            func_80103110(this, 0);
            break;

        case 1:
            if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
                color[0] = 0;
                color[1] = 0;
                color[2] = 0;
                _sumumbofx_entrypoint_0(this, 1, 0x32, _chmumbopad_entrypoint_0(8));
                _sumumbofx_entrypoint_2(actor_getAdditionalMem(this, 1));
                _sumumbofx_entrypoint_25(actor_getAdditionalMem(this, 1), 0x7D, color);
                _sumumbofx_entrypoint_24(actor_getAdditionalMem(this, 1), 0.65f);
                _sumumbofx_entrypoint_15(actor_getAdditionalMem(this, 1), 3.0f);
                _capod_entrypoint_13(this->unk0, NULL, 0xA, 0x210);
                func_80101FDC(this, 2);
                func_8010A800(this, 2);
            }
            break;

        case 2:
            func_80800804_chswampplatform(this);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                _sumumbofx_entrypoint_18(actor_getAdditionalMem(this, 1), 4.0f);
                func_80101FDC(this, 3);
            }
            break;

        case 3:
            func_80800804_chswampplatform(this);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            _sumumbofx_entrypoint_5(actor_getAdditionalMem(this, 1), 2.0f);
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                _sumumbofx_entrypoint_17(actor_getAdditionalMem(this, 1), 4.0f);
                func_80101FDC(this, 4);
            }
            break;

        case 4:
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)) > 2.0f) {
                if (!this->unk64_20) {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808009D0_chswampplatform);
                    this->unk64_20 = TRUE;
                }
                t = ml_cos_deg((_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)) - 2.0f) * 0.5f * 90.0f);
                this->unk58 = t;
                this->scale = t * 5.0f * 0.5f + 2.0f;
                PLATFORM_DATA(this)->scale[2] = PLATFORM_DATA(this)->scale[1] = PLATFORM_DATA(this)->scale[0] = t * 2.0f + 1.0f;
            } else {
                if (!this->unk64_19) {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808009E4_chswampplatform);
                    this->unk64_19 = TRUE;
                }
                t = 1.0f - ml_cos_deg(_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)) * 0.5f * 90.0f);
                this->unk58 = t;
                this->scale = (1.0f - t) * 5.0f * 0.5f + 2.0f + 2.5f;
                PLATFORM_DATA(this)->scale[0] = mlAbsF(ml_cos_deg(this->unk58 * 1.5f * 360.0f)) * (this->unk58 * 2.0f) + 1.0f;
                PLATFORM_DATA(this)->scale[1] = mlAbsF(ml_cos_deg(this->unk58 * 2.5f * 360.0f)) * (this->unk58 * 2.0f) + 1.0f;
                PLATFORM_DATA(this)->scale[2] = mlAbsF(ml_cos_deg(this->unk58 * 2.0f * 360.0f)) * (this->unk58 * 2.0f) + 1.0f;
            }
            func_80800804_chswampplatform(this);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                _chglowbo_entrypoint_6();
                func_80101FDC(this, 5);
                _sumumbofx_entrypoint_16(actor_getAdditionalMem(this, 1), 3.0f);
            }
            break;

        case 5:
            func_80800804_chswampplatform(this);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80101FDC(this, 6);
            }
            break;

        case 6:
            _sumumbofx_entrypoint_1(this, 1);
            flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
            flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
            func_8010A800(this, 0);
            flag_setValueTrue(FLAG_160_MUMBO_MAGIC_ENLARGE_STEPPING_STONES);
            func_80101FDC(this, 7);
            break;

        case 7:
            func_80103110(this, 0);
            break;
    }
}

void func_8080061C_chswampplatform(Actor* this, GraphicsBuffers* gfx)
{
    Actor* platforms[5];
    s32 count;
    s32 i;

    if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
        if (actor_getAdditionalMem(this, 1) != NULL) {
            count = _subaddiefind_entrypoint_4(PROP_28E_SWAMP_PLATFORM, platforms, 5);
            _sumumbofx_entrypoint_9(actor_getAdditionalMem(this, 1), gfx);
            for (i = 0; i < count; i++) {
                platforms[i]->position[1] = PLATFORM_DATA(platforms[i])->home[1] - func_80103EF4(platforms[i]) * 0.5f;
                if (PLATFORM_DATA(this)->scale[0] != 0.0f && PLATFORM_DATA(this)->scale[1] != 0.0f && PLATFORM_DATA(this)->scale[2] != 0.0f) {
                    func_800DF500(PLATFORM_DATA(this)->scale[0], PLATFORM_DATA(this)->scale[1], PLATFORM_DATA(this)->scale[2]);
                }
                platforms[i]->scale = this->scale;
                actor_draw(platforms[i], gfx);
            }
            _sumumbofx_entrypoint_8(actor_getAdditionalMem(this, 1), gfx);
        }
    } else {
        this->position[1] = PLATFORM_DATA(this)->home[1] - func_80103EF4(this) * 0.5f;
        actor_draw(this, gfx);
    }
}

s32 func_808007A4_chswampplatform(Actor* this, s32 msg, s32 arg2)
{
    if (msg == EVENT_4B_MUMBO_MAGIC) {
        if (arg2 == 8 && this->unk70_10 == 0) {
            func_80101FDC(this, 1);
            func_80103110(this, 1);
        }
        return 1;
    }
    return 0;
}

void func_80800804_chswampplatform(Actor* this)
{
    Actor* platforms[5];
    f32 height;
    f32 size;
    f32 maxScale;
    s32 count;
    f32 pos[3];
    s32 step;
    s32 i;

    height = func_80103EAC(this);
    maxScale = (PLATFORM_DATA(this)->scale[2] < ((PLATFORM_DATA(this)->scale[1] < PLATFORM_DATA(this)->scale[0]) ? PLATFORM_DATA(this)->scale[0] : PLATFORM_DATA(this)->scale[1]))
        ? ((PLATFORM_DATA(this)->scale[1] < PLATFORM_DATA(this)->scale[0]) ? PLATFORM_DATA(this)->scale[0] : PLATFORM_DATA(this)->scale[1])
        : PLATFORM_DATA(this)->scale[2];
    size = maxScale * height;
    count = _subaddiefind_entrypoint_4(PROP_28E_SWAMP_PLATFORM, platforms, 5);
    step = 50 / count;
    if (PLATFORM_DATA(this)->size < size) {
        PLATFORM_DATA(this)->size = size;
    } else {
        size = PLATFORM_DATA(this)->size;
    }
    for (i = 0; i < count; i++) {
        func_80103DFC(platforms[i], pos);
        _sumumbofx_entrypoint_7(actor_getAdditionalMem(this, 1), size, i * step, (i + 1) * step, pos, NULL, NULL);
    }
}

ActorData* chswampplatform_entrypoint_0(void)
{
    return &D_808009F8_chswampplatform;
}
