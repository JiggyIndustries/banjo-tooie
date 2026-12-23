#include "ch/wumbawigwam.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 scale[3];
} WumbaWigwamData;

#define WUMBAWIGWAM_DATA(a) ((WumbaWigwamData*)(a)->actorData)

void func_80800B9C_chwumbawigwam(Actor* this, s32 state);


void func_80800E04_chwumbawigwam(Actor *actor, GraphicsBuffers *draw_arg);
void func_80800158_chwumbawigwam(Actor* this);
void func_80800000_chwumbawigwam(Actor* this);
s32 func_80800FEC_chwumbawigwam(Actor* this, s32 msg, s32 arg2);

f32 B_808011C0_chwumbawigwam[5][3];
Vec3f D_808010E0_chwumbawigwam = {{0.0f, 4e+03f, 1.85e+03f}};
s16 D_808010EC_chwumbawigwam[10] = {19, SFX_41D_PULLING_NOISE, 10, 89, 22, 28000, 1, 3000, 6000, 0};
s16 D_80801100_chwumbawigwam[10] = {19, SFX_41E_KABOING, 10, 256, 22, 28000, 1, 3000, 6000, 0};
s16 D_80801114_chwumbawigwam[34] = {
    29, ASSET_6A0_MODEL_BOULDER_PIECE, 27, -700, -600, 44, -700, 0, -700, 700, 0, 700, 14, 60, 60, 22, 1026, 39, 700, 700,
    1000, 1000, 36, 192, 256, 43, 1280, 1536, 4, 102, 7, 3, 0, 0
};
s16 D_80801158_chwumbawigwam[10] = {19, SFX_41E_KABOING, 10, 256, 1, 3000, 6000, 22, 28000, 0};
ActorData D_8080116C_chwumbawigwam = {MARKER_158_GENERIC, PROP_28D_WUMBA_WIGWAM, ASSET_6F2_MODEL_WUMBAS_WIGWAM, 1, NULL, func_80800158_chwumbawigwam, func_80105834, func_80800E04_chwumbawigwam,
    0x7D0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chwumbawigwam,
    actor_new, {{-32768, 1026}}, func_80800FEC_chwumbawigwam, NULL};

void func_80800000_chwumbawigwam(Actor* this)
{
    if (map_getCurrent() != MAP_112_TDL_TERRYDACTYLAND) {
        return;
    }
    if (flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED) && map_getCurrent() == MAP_112_TDL_TERRYDACTYLAND) {
        this->scale = 2.8f;
    } else {
        this->scale = 1.0f;
    }
    if (func_8010C9FC(this->position, func_80103EAC(this) * (character_includedInTransformMask(character_getActiveIndex(), ALLOW_TREXLARGE) ? 1.0f : 0.6f), character_includedInTransformMask(character_getActiveIndex(), ALLOW_TREXLARGE) ? 40.0f : this->scale * 280.0f, 0)) {
        func_80800B9C_chwumbawigwam(this, 2);
    } else {
        func_80800B9C_chwumbawigwam(this, 3);
    }
    ml_vec3f_assign_value(WUMBAWIGWAM_DATA(this)->scale, 1.0f, 1.0f, 1.0f);
}

void func_80800158_chwumbawigwam(Actor* this)
{
    f32 coords[3];
    f32 coords2[3];
    f32 t;
    Vec3f pos;
    f32 t2;

    switch (this->unk70_10) {
        case 1:
            func_80103110(this, 0);
            break;

        case 2:
            character_getCoords(character_getActiveIndex(), coords);
            if (!func_800F00A4(this->position, func_80103EAC(this) * (character_includedInTransformMask(character_getActiveIndex(), ALLOW_TREXLARGE) ? 1.0f : 0.6f), character_includedInTransformMask(character_getActiveIndex(), ALLOW_TREXLARGE) ? 40.0f : this->scale * 280.0f, 0.0f, coords)) {
                func_80800B9C_chwumbawigwam(this, 3);
            }
            break;

        case 3:
            character_getCoords(character_getActiveIndex(), coords2);
            if (func_800F00A4(this->position, func_80103EAC(this) * (character_includedInTransformMask(character_getActiveIndex(), ALLOW_TREXLARGE) ? 1.0f : 0.6f), character_includedInTransformMask(character_getActiveIndex(), ALLOW_TREXLARGE) ? 40.0f : this->scale * 280.0f, 0.0f, coords2)) {
                func_8010A624(this);
                if (flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED) && map_getCurrent() == MAP_112_TDL_TERRYDACTYLAND) {
                    _gcgoto_entrypoint_5(MAP_122_TDL_BIG_WUMBA, 1, func_8010CD28(this) + 180.0f);
                } else {
                    _gcgoto_entrypoint_5(MAP_11E_TDL_SMALL_WUMBA, 1, func_8010CD28(this) + 180.0f);
                }
            }
            break;

        case 4:
            if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
                func_80800B9C_chwumbawigwam(this, 5);
            }
            break;

        case 5:
            _sumumbofx_entrypoint_6(actor_getAdditionalMem(this, 1), func_80103EF4(this), this->unk60_0 * this->scale, 0, 0x28, this->position, NULL, NULL);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800B9C_chwumbawigwam(this, 6);
            }
            break;

        case 6:
            _sumumbofx_entrypoint_6(actor_getAdditionalMem(this, 1), func_80103EF4(this), this->unk60_0 * this->scale, 0, 0x28, this->position, NULL, NULL);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            _sumumbofx_entrypoint_5(actor_getAdditionalMem(this, 1), 3.0f);
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                if (flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED)) {
                    func_80800B9C_chwumbawigwam(this, 8);
                } else {
                    func_80800B9C_chwumbawigwam(this, 7);
                }
            }
            break;

        case 7:
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)) > 2.5f) {
                if (!this->unk64_19) {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808010EC_chwumbawigwam);
                    this->unk64_19 = TRUE;
                }
                WUMBAWIGWAM_DATA(this)->scale[2] = WUMBAWIGWAM_DATA(this)->scale[1] = WUMBAWIGWAM_DATA(this)->scale[0] = func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)), 4.0f, 2.5f, 1.0f, 2.0f);
            } else {
                t = ml_map_f(_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)), 2.5f, 0.0f, 1.0f, 0.0f);
                if (!this->unk64_20) {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_80801100_chwumbawigwam);
                    this->unk64_20 = TRUE;
                }
                WUMBAWIGWAM_DATA(this)->scale[0] = ml_cos_deg(t * 3.0f * 360.0f) * t + 1.0f;
                WUMBAWIGWAM_DATA(this)->scale[1] = ml_cos_deg(t * 5.0f * 360.0f) * t + 1.0f;
                WUMBAWIGWAM_DATA(this)->scale[2] = WUMBAWIGWAM_DATA(this)->scale[0];
                this->scale = func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)), 2.5f, 0.0f, 1.0f, 2.8f);
            }
            _sumumbofx_entrypoint_6(actor_getAdditionalMem(this, 1), func_80103EF4(this) * WUMBAWIGWAM_DATA(this)->scale[1], ml_max_f(WUMBAWIGWAM_DATA(this)->scale[0], WUMBAWIGWAM_DATA(this)->scale[2]) * (this->unk60_0 * this->scale), 0, 0x28, this->position, NULL, NULL);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800B9C_chwumbawigwam(this, 9);
            }
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)) <= 2.0f && !this->unk74_29) {
                pos = D_808010E0_chwumbawigwam;
                func_800BBCB8(pos.f, pos.f, 1.0f, 0xF, D_80801114_chwumbawigwam);
                sfx_playFadeShorthand(0x7FFB5800 + SFX_3F2_WUMBA_WIGWAM_ENLARGE, pos.f, 0x1F4003E8);
                this->unk74_29 = TRUE;
            }
            break;

        case 8:
            t2 = ml_map_f(_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)), 4.0f, 0.0f, 1.0f, 0.0f);
            if (!this->unk64_20) {
                _subaddieaudioquick_entrypoint_2(this, this->position, D_80801158_chwumbawigwam);
                this->unk64_20 = TRUE;
            }
            WUMBAWIGWAM_DATA(this)->scale[0] = ml_sin_deg(t2 * 6.0f * 360.0f) * (t2 * 0.5f) + 1.0f;
            WUMBAWIGWAM_DATA(this)->scale[1] = ml_sin_deg(t2 * 7.0f * 360.0f) * (t2 * 0.5f) + 1.0f;
            WUMBAWIGWAM_DATA(this)->scale[2] = WUMBAWIGWAM_DATA(this)->scale[0];
            this->scale = func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 1)), 4.0f, 2.5f, 2.8f, 1.0f);
            _sumumbofx_entrypoint_6(actor_getAdditionalMem(this, 1), func_80103EF4(this) * WUMBAWIGWAM_DATA(this)->scale[1], ml_max_f(WUMBAWIGWAM_DATA(this)->scale[0], WUMBAWIGWAM_DATA(this)->scale[2]) * (this->unk60_0 * this->scale), 0, 0x28, this->position, NULL, NULL);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800B9C_chwumbawigwam(this, 9);
            }
            break;

        case 9:
            _sumumbofx_entrypoint_6(actor_getAdditionalMem(this, 1), func_80103EF4(this), this->unk60_0 * this->scale, 0, 0x28, this->position, NULL, NULL);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(this, 1))) {
                func_80800B9C_chwumbawigwam(this, 10);
            }
            break;

        case 10:
            func_80800B9C_chwumbawigwam(this, 3);
            break;
    }
}

void func_80800B9C_chwumbawigwam(Actor* this, s32 state)
{
    s32 color[3];
    s32 pad;

    switch (state) {
        case 4:
            _subaddieDll_entrypoint_4(this, 1);
            this->unk64_20 = FALSE;
            this->unk64_19 = FALSE;
            this->unk74_29 = FALSE;
            func_8010A800(this, 2);
            break;

        case 5:
            color[0] = 0;
            color[1] = 0;
            color[2] = 0;
            _sumumbofx_entrypoint_0(this, 1, 0x28, _chmumbopad_entrypoint_0(9));
            _sumumbofx_entrypoint_2(actor_getAdditionalMem(this, 1));
            _sumumbofx_entrypoint_25(actor_getAdditionalMem(this, 1), 0x7D, color);
            _sumumbofx_entrypoint_24(actor_getAdditionalMem(this, 1), flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED) ? 1.5f : 1.5f);
            _sumumbofx_entrypoint_15(actor_getAdditionalMem(this, 1), 3.0f);
            event_sendToActorsOfType(PROP_2B0_MUMBO_PAD, EVENT_BB_MUMBO_MAGIC_DONE, 9);
            _capod_entrypoint_13(this->unk0, NULL, 0xE, 0x210);
            flag_setValueTrue(FLAG_57D_MUMBO_MAGIC_ENLARGE_WUMBAS_WIGWAM);
            break;

        case 6:
            _sumumbofx_entrypoint_18(actor_getAdditionalMem(this, 1), 3.0f);
            break;

        case 7:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(this, 1), 4.0f);
            flag_setValueTrue(FLAG_18A_TDL_WIGWAM_ENLARGED);
            break;

        case 8:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(this, 1), 4.0f);
            flag_setValueFalse(FLAG_18A_TDL_WIGWAM_ENLARGED);
            break;

        case 9:
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(this, 1), 3.0f);
            if (flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED)) {
                this->scale = 2.8f;
            } else {
                this->scale = 1.0f;
            }
            WUMBAWIGWAM_DATA(this)->scale[0] = 1.0f;
            WUMBAWIGWAM_DATA(this)->scale[1] = 1.0f;
            WUMBAWIGWAM_DATA(this)->scale[2] = 1.0f;
            _chglowbo_entrypoint_6();
            break;

        case 10:
            _sumumbofx_entrypoint_1(this, 1);
            func_8010A800(this, 0);
            flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
            _subaddieDll_entrypoint_4(this, 0);
            break;
    }
    func_80101FDC(this, state);
}

void func_80800E04_chwumbawigwam(Actor *actor, GraphicsBuffers *draw_arg)
{
    f32 *unk_0;
    f32 *unk_1;
    s32 i;
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _sumumbofx_entrypoint_9(actor_getAdditionalMem(actor, 1), draw_arg);
    }
    if (actor->unk70_10 == 7 || actor->unk70_10 == 8) {
        for (i = 4, unk_0 = B_808011C0_chwumbawigwam[4],
            unk_1 = B_808011C0_chwumbawigwam[3];
             i != 0; i--, unk_0 -= 3, unk_1 -= 3) {
            ml_vec3f_copy(unk_0, unk_1);
            if (unk_0[0] != 0.0f && unk_0[1] != 0.0f && unk_0[2] != 0.0f) {
                func_800DF500(unk_0[0], unk_0[1], unk_0[2]);
                _subaddiefade_entrypoint_1(actor, 160 - i * 30);
                actor->unk7A_14 = 2;
                actor_draw(actor, draw_arg);
            }
        }
        ml_vec3f_copy(B_808011C0_chwumbawigwam[0], WUMBAWIGWAM_DATA(actor)->scale);
        if (WUMBAWIGWAM_DATA(actor)->scale[0] != 0.0f && WUMBAWIGWAM_DATA(actor)->scale[1] != 0.0f &&
            WUMBAWIGWAM_DATA(actor)->scale[2] != 0.0f) {
            func_800DF500(WUMBAWIGWAM_DATA(actor)->scale[0], WUMBAWIGWAM_DATA(actor)->scale[1],
                          WUMBAWIGWAM_DATA(actor)->scale[2]);
        }
        actor->unk7A_14 = 1;
    }
    _subaddiefade_entrypoint_1(actor, 255);
    actor_draw(actor, draw_arg);
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(actor, 1), draw_arg);
    }
}

s32 func_80800FEC_chwumbawigwam(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_4B_MUMBO_MAGIC:
            if (arg2 == 9 && (s32)this->unk70_10 < 5) {
                func_80800B9C_chwumbawigwam(this, 4);
                return TRUE;
            }
            return FALSE;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            return TRUE;

        case EVENT_0B_CAMERA_PATH_ENDED:
            flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
            return 3;
    }
    return FALSE;
}

ActorData* chwumbawigwam_entrypoint_0(void)
{
    return &D_8080116C_chwumbawigwam;
}
