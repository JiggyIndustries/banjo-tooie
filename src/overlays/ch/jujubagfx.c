#include "ch/jujubagfx.h"

void func_808001A8_chjujubagfx(Actor* arg0);
void func_808003D4_chjujubagfx(Actor* arg0, GraphicsBuffers* arg1);
void func_80800174_chjujubagfx(Actor* arg0);
void func_80800100_chjujubagfx(Actor* arg0);

ActorData D_80800470_chjujubagfx = {MARKER_2BE_JUJU_BAG_FX, PROP_2F9_JUJU_BAG_FX, ASSET_63F_MODEL_JUJU_BAG_FX, 1, NULL, func_808001A8_chjujubagfx, func_80105834, func_808003D4_chjujubagfx,
    0x1388, 0, 0.0f, 0, 0, {{0, 4}}, func_80800174_chjujubagfx, NULL, 0, 0, func_80800100_chjujubagfx,
    actor_new, {{-32768, 2}}, NULL, NULL};

ActorData* chjujubagfx_entrypoint_0(void)
{
    return &D_80800470_chjujubagfx;
}

void func_8080000C_chjujubagfx(Actor* arg0, s32 arg1)
{
    MumboFx *fx;

    func_80101FDC(arg0, arg1);
    switch (arg1) {
        case 2:
            _sumumbofx_entrypoint_0(arg0, 1, 10, ASSET_9E4_SPRITE_RED_SPARKLE);
            fx = actor_getAdditionalMem(arg0, 1);
            _sumumbofx_entrypoint_2(fx);
            _sumumbofx_entrypoint_24(fx, 0.15f);
            _sumumbofx_entrypoint_4(fx);
            _sumumbofx_entrypoint_3(fx, 360.0f);
            _sumumbofx_entrypoint_15(fx, 0.5f);
            _sumumbofx_entrypoint_23(fx, 0.0f);
            _sumumbofx_entrypoint_19(fx, 0);
            break;

        case 4:
            flag_setValueFalse(FLAG3_9F3_MUMBO_CAST_ENDING);
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(arg0, 1), 0.5f);
            arg0->unk64_20 = TRUE;
            break;
    }
}

void func_80800100_chjujubagfx(Actor* arg0)
{
    if (func_8010D278() != 0xD) {
        arg0->unk3C = _subaddiefind_entrypoint_0(arg0->position, PROP_190_NEW_MUMBO, -1, 0)->unk0;
    } else {
        func_8008FE94(1, arg0->position);
    }
    arg0->unk64_20 = FALSE;
    func_8080000C_chjujubagfx(arg0, 2);
}

void func_80800174_chjujubagfx(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _sumumbofx_entrypoint_1(arg0, 1);
    }
}

void func_808001A8_chjujubagfx(Actor* arg0)
{
    f32 sp4C[3] = {0.0f, 0.0f, 0.0f};
    f32 sp40[3] = {0.0f, -14.0f, 0.0f};
    MumboFx *fx;
    s32 pad;

    fx = actor_getAdditionalMem(arg0, 1);
    if (flag_getValue(FLAG3_9F3_MUMBO_CAST_ENDING)) {
        func_8080000C_chjujubagfx(arg0, 4);
    }
    if (!arg0->unk64_20) {
        if (func_8010D278() != 0xD) {
            if (arg0->unk3C != NULL) {
                _chnewmumbo_entrypoint_0(actorList_getFromMarker(arg0->unk3C), arg0->position);
            }
        } else {
            func_8008FE94(1, arg0->position);
        }
    }
    switch (arg0->unk70_10) {
        case 2:
            _sumumbofx_entrypoint_14(fx);
            _sumumbofx_entrypoint_7(fx, 28.0f, 0, 10, arg0->position, sp40, sp4C);
            if (_sumumbofx_entrypoint_21(fx) == 0.0f) {
                _sumumbofx_entrypoint_17(fx, 10.0f);
                func_8080000C_chjujubagfx(arg0, 3);
            }
            break;

        case 3:
            _sumumbofx_entrypoint_14(fx);
            _sumumbofx_entrypoint_7(fx, 28.0f, 0, 10, arg0->position, sp40, sp4C);
            break;

        case 4:
            _sumumbofx_entrypoint_14(fx);
            _sumumbofx_entrypoint_7(fx, 28.0f, 0, 10, arg0->position, sp40, sp4C);
            if (_sumumbofx_entrypoint_22(fx) < 0.05f) {
                actor_mark_delete(arg0);
            }
            break;
    }
}

void func_808003D4_chjujubagfx(Actor* arg0, GraphicsBuffers* arg1)
{
    _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
}

Actor* chjujubagfx_entrypoint_1(void)
{
    f32 sp1C[3];

    func_8010D254(sp1C);
    return actor_spawnWithYaw_f32(PROP_2F9_JUJU_BAG_FX, sp1C, 0);
}

void chjujubagfx_entrypoint_2(void)
{
    _chbaddiesetup_entrypoint_0((void (*)()) _chjujubagfx_entrypoint_1);
}
