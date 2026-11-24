#include "ch/jujubagfx.h"

void func_808001A8_chjujubagfx(Actor* arg0);
void func_808003D4_chjujubagfx(Actor* arg0, GraphicsBuffers* arg1);
void func_80800174_chjujubagfx(Actor* arg0);
void func_80800100_chjujubagfx(Actor* arg0);

ActorData D_80800470_chjujubagfx = {702, 761, 0x63F, 1, NULL, func_808001A8_chjujubagfx, func_80105834, func_808003D4_chjujubagfx,
    0x1388, 0, 0.0f, 0, 0, {{0, 4}}, func_80800174_chjujubagfx, NULL, 0, 0, func_80800100_chjujubagfx,
    func_80107C2C, {{-32768, 2}}, NULL, 0, 0};
Vec3f D_808004B8_chjujubagfx = {{0.0f, 0.0f, 0.0f}};
Vec3f D_808004C4_chjujubagfx = {{0.0f, -14.0f, 0.0f}};

ActorData* chjujubagfx_entrypoint_0()
{
    return &D_80800470_chjujubagfx;
}

void func_8080000C_chjujubagfx(Actor* arg0, s32 arg1)
{
    void* fx;

    func_80101FDC(arg0, arg1);
    switch (arg1) {
        case 2:
            _sumumbofx_entrypoint_0(arg0, 1, 10, 0x9E4);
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
            flag_setValueFalse(FLAG3_9F3_UNK);
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(arg0, 1), 0.5f);
            arg0->unk64_20 = TRUE;
            break;
    }
}

void func_80800100_chjujubagfx(Actor* arg0)
{
    if (func_8010D278() != 0xD) {
        arg0->unk3C = _subaddiefind_entrypoint_0(arg0->position, 0x190, -1, 0)->unk0;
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
    Vec3f sp4C = D_808004B8_chjujubagfx;
    Vec3f sp40 = D_808004C4_chjujubagfx;
    void* fx;
    s32 pad;

    fx = actor_getAdditionalMem(arg0, 1);
    if (flag_getValue(FLAG3_9F3_UNK)) {
        func_8080000C_chjujubagfx(arg0, 4);
    }
    if (!arg0->unk64_20) {
        if (func_8010D278() != 0xD) {
            if (arg0->unk3C != NULL) {
                _chnewmumbo_entrypoint_0(func_80106790(arg0->unk3C), arg0->position);
            }
        } else {
            func_8008FE94(1, arg0->position);
        }
    }
    switch (arg0->unk70_10) {
        case 2:
            _sumumbofx_entrypoint_14(fx);
            _sumumbofx_entrypoint_7(fx, 28.0f, 0, 10, arg0->position, sp40.f, sp4C.f);
            if (_sumumbofx_entrypoint_21(fx) == 0.0f) {
                _sumumbofx_entrypoint_17(fx, 10.0f);
                func_8080000C_chjujubagfx(arg0, 3);
            }
            break;

        case 3:
            _sumumbofx_entrypoint_14(fx);
            _sumumbofx_entrypoint_7(fx, 28.0f, 0, 10, arg0->position, sp40.f, sp4C.f);
            break;

        case 4:
            _sumumbofx_entrypoint_14(fx);
            _sumumbofx_entrypoint_7(fx, 28.0f, 0, 10, arg0->position, sp40.f, sp4C.f);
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
    return func_80108474(0x2F9, sp1C, 0);
}

void chjujubagfx_entrypoint_2(void)
{
    _chbaddiesetup_entrypoint_0(&_chjujubagfx_entrypoint_1);
}
