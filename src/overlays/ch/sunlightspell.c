#include "ch/sunlightspell.h"


void func_80800404_chsunlightspell(Actor* this, s32 state);
void func_80800668_chsunlightspell(Actor* this);
void func_80800704_chsunlightspell(Actor* this, f32 size);

void func_80800048_chsunlightspell(Actor* this);
void func_80800768_chsunlightspell(Actor* this, GraphicsBuffers* gfx);
void func_80800000_chsunlightspell(Actor* this);
s32 func_808007CC_chsunlightspell(Actor* this, s32 msg, s32 arg2);

s16 D_80800890_chsunlightspell[10] = {19, SFX_673_UNKNOWN, 32, 2, 10, 281, 22, 20000, 0, 0};

void func_80800000_chsunlightspell(Actor* this)
{
    if (flag_getValue(FLAG_0E9_MUMBO_MAGIC_SUNLIGHT_OXYGENATED_WATER)) {
        actorMarker_mark_delete(this->unk0);
    } else {
        func_80800404_chsunlightspell(this, 1);
    }
}

void func_80800048_chsunlightspell(Actor* this)
{
    f32 grow;
    f32 shrink;
    f32 fade;

    switch (this->unk70_10) {
        case 1:
            break;

        case 2:
            if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
                func_80800404_chsunlightspell(this, 3);
            }
            break;

        case 3:
            func_80800668_chsunlightspell(this);
            func_80800704_chsunlightspell(this, 100.0f);
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800404_chsunlightspell(this, 4);
            }
            break;

        case 4:
            func_80800668_chsunlightspell(this);
            func_80800704_chsunlightspell(this, 100.0f);
            _sumumbofx_entrypoint_5(actor_getAdditionalMem(this, 1), 4.5f);
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800404_chsunlightspell(this, 5);
            }
            break;

        case 5:
            grow = _sumumbofx_entrypoint_26(actor_getAdditionalMem(this, 1));
            func_80800668_chsunlightspell(this);
            func_80800704_chsunlightspell(this, func_800F12D4(grow, 0.0f, 1.0f, 100.0f, 10.0f));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800404_chsunlightspell(this, 6);
            }
            break;

        case 6:
            shrink = _sumumbofx_entrypoint_26(actor_getAdditionalMem(this, 1));
            func_80800668_chsunlightspell(this);
            func_80800704_chsunlightspell(this, func_800F12D4(shrink, 0.0f, 1.0f, 10.0f, 100.0f));
            this->scale = func_800F12D4(shrink, 0.0f, 1.0f, 0.01f, 1.0f);
            _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800890_chsunlightspell);
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800404_chsunlightspell(this, 7);
            }
            break;

        case 7:
            func_80800668_chsunlightspell(this);
            func_80800704_chsunlightspell(this, 100.0f);
            _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800890_chsunlightspell);
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800404_chsunlightspell(this, 8);
            }
            break;

        case 8:
            func_80800668_chsunlightspell(this);
            func_80800704_chsunlightspell(this, 100.0f);
            fade = 1.0f - _sumumbofx_entrypoint_26(actor_getAdditionalMem(this, 1));
            this->alpha = fade * 255.0f;
            _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800890_chsunlightspell);
            _subaddieaudioloop_entrypoint_1(this, fade * 20000.0f);
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800404_chsunlightspell(this, 9);
            }
            break;

        case 9:
            break;
    }
}

void func_80800404_chsunlightspell(Actor* this, s32 state)
{
    switch (state) {
        case 1:
            this->unk64_19 = FALSE;
            break;

        case 2:
            func_80103110(this, 1);
            this->unk7A_14 = 2;
            break;

        case 3:
            { s32 color[3] = {255, 255, 255};
            _sumumbofx_entrypoint_0(this, 1, 0x2E, _chmumbopad_entrypoint_0(6));
            _sumumbofx_entrypoint_2(actor_getAdditionalMem(this, 1));
            _sumumbofx_entrypoint_15(actor_getAdditionalMem(this, 1), 3.0f);
            _sumumbofx_entrypoint_24(actor_getAdditionalMem(this, 1), 0.5f);
            _sumumbofx_entrypoint_25(actor_getAdditionalMem(this, 1), 0, color);
            _capod_entrypoint_13(this->unk0, NULL, 0x12, 0x10);
            break; }

        case 4:
            _sumumbofx_entrypoint_18(actor_getAdditionalMem(this, 1), 6.0f);
            break;

        case 5:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(this, 1), 2.0f);
            break;

        case 6:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(this, 1), 6.0f);
            this->unk64_19 = TRUE;
            this->scale = 0.01f;
            break;

        case 7:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(this, 1), 1.5f);
            this->scale = 1.0f;
            break;

        case 8:
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(this, 1), 3.0f);
            break;

        case 9:
            _sumumbofx_entrypoint_1(this, 1);
            flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
            flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
            flag_setValueTrue(FLAG_0E9_MUMBO_MAGIC_SUNLIGHT_OXYGENATED_WATER);
            _subaddiedialog_entrypoint_11(this->unk0, ASSET_1035_DIALOG_MUMBO_JRL_SUNLIGHT_OXYGENATED_WATER, 7, this->position, ZOOMBOX_SPRITE_10_MUMBO);
            this->unk64_16 = FALSE;
            _subaddieaudioloop_entrypoint_2(this);
            actor_mark_delete(this);
            break;
    }
    func_80102424(this, state);
}

f32 D_808008B0_chsunlightspell[3] = {-9e+03f, 8e+03f, -3.1e+03f};
ActorData D_808008BC_chsunlightspell = {MARKER_131_SUNLIGHT_SPELL, PROP_297_SUNLIGHT_SPELL, ASSET_928_MODEL_JRL_SUNLIGHT_SPELL, 1, NULL, func_80800048_chsunlightspell, func_80105834, func_80800768_chsunlightspell,
    0, 0, 0.0f, 0, 0, {{2, 4096}}, NULL, NULL, 0, 0, func_80800000_chsunlightspell,
    actor_new, {{-32768, 1026}}, func_808007CC_chsunlightspell, NULL};

void func_80800668_chsunlightspell(Actor* this)
{
    f32 target[3];
    f32 origin[3];
    f32 rot[2];

    if (func_800BFFB4(0, 4, target)) {
        viewport_getPosition_vec3f(origin);
        func_800F18FC(origin, target, rot);
        func_800EEBF0(target, rot, 1000.0f);
        ml_vec3f_sum(this->position, origin, target);
        func_800F18FC(this->position, D_808008B0_chsunlightspell, rot);
        this->rotation[1] = rot[1];
        this->rotation[0] = rot[0];
    }
}

void func_80800704_chsunlightspell(Actor* this, f32 size)
{
    _sumumbofx_entrypoint_7(actor_getAdditionalMem(this, 1), size, 0, 0x2E, this->position, NULL, NULL);
    _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
}

void func_80800768_chsunlightspell(Actor* this, GraphicsBuffers* gfx)
{
    if (actor_getAdditionalMem(this, 1) != NULL) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(this, 1), gfx);
    }
    if (this->unk64_19) {
        actor_draw(this, gfx);
    }
}

s32 func_808007CC_chsunlightspell(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_4B_MUMBO_MAGIC:
            _subaddieDll_entrypoint_0(this);
            func_80800404_chsunlightspell(this, 2);
            return 1;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            actorMarker_mark_delete(this->unk0);
            return 1;
    }
    return 0;
}

ActorData* chsunlightspell_entrypoint_0(void)
{
    return &D_808008BC_chsunlightspell;
}
