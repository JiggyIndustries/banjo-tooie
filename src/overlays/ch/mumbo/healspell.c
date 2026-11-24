#include "ch/mumbo/healspell.h"

void func_80800450_chmumbohealspell(Actor* this, s32 state);
void func_80800740_chmumbohealspell(Actor* this);

void func_80800074_chmumbohealspell(Actor* this);
void func_80800800_chmumbohealspell(Actor* this, GraphicsBuffers* gfx);
void func_80800000_chmumbohealspell(Actor* this);
s32 func_808003A8_chmumbohealspell(Actor* this, s32 msg, s32 arg2);

s32 D_808008D0_chmumbohealspell[3] = {0, 0, 0};
Vec3f D_808008DC_chmumbohealspell = {{9e+01f, 2.7e+02f, 0.0f}};
Vec3f D_808008E8_chmumbohealspell = {{0.0f, 0.0f, 0.0f}};
Vec3f D_808008F4_chmumbohealspell = {{1e+03f, 5e+02f, -1.08e+03f}};
ActorData D_80800900_chmumbohealspell = {344, 1240, 0xFFFF, 1, NULL, func_80800074_chmumbohealspell, func_80105834, func_80800800_chmumbohealspell,
    0, 0, 2.0f, 0, 0, {{0, 1024}}, NULL, func_80108ED0, 0, 0, func_80800000_chmumbohealspell,
    func_80107C2C, {{-32768, 1024}}, func_808003A8_chmumbohealspell, 0, 0};

void func_80800000_chmumbohealspell(Actor* this)
{
    if (flag_getValue(FLAG_15E_UNK) && map_getCurrent() == MAP_155_IOH_CLIFF_TOP) {
        func_800FFA88(this->unk0);
    } else if (!flag_getValue(FLAG_189_UNK)) {
        func_800FFA88(this->unk0);
    }
    func_80103110(this, 0);
}

void func_80800074_chmumbohealspell(Actor* this)
{
    Actor* target;
    Actor* target2;
    void* fx;

    switch (this->unk70_10) {
        case 1:
            break;

        case 2:
            if (flag_getValue(FLAG3_9DE_UNK)) {
                func_80800450_chmumbohealspell(this, 3);
            }
            break;

        case 3:
            func_80800740_chmumbohealspell(this);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(this, 4);
            }
            break;

        case 4:
            func_80800740_chmumbohealspell(this);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 0));
            _sumumbofx_entrypoint_5(actor_getAdditionalMem(this, 0), 4.0f);
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(this, 5);
            }
            break;

        case 5:
            func_80800740_chmumbohealspell(this);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(this, 6);
            }
            break;

        case 6:
            func_80800740_chmumbohealspell(this);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(this, 8);
            }
            break;

        case 7:
            func_800FFA88(this->unk0);
            break;

        case 9:
            target = _subaddiefind_entrypoint_2(0x52D, 0);
            if (target != NULL) {
                fx = actor_getAdditionalMem(this, 0);
                _sumumbofx_entrypoint_7(fx, func_80103EAC(target), 0, 0x3C, target->position, NULL, NULL);
            }
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(this, 0xA);
            }
            break;

        case 10:
            target2 = _subaddiefind_entrypoint_2(0x52D, 0);
            fx = actor_getAdditionalMem(this, 0);
            _sumumbofx_entrypoint_7(fx, func_80103EAC(target2), 0, 0x3C, target2->position, NULL, NULL);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(this, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(this, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(this, 0xB);
            }
            break;

        case 11:
            break;
    }
}

s32 func_808003A8_chmumbohealspell(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x4B:
            func_80800450_chmumbohealspell(this, 2);
            func_80103110(this, 1);
            return 1;

        case 0xB:
            if (arg2 == 0x10) {
                _capod_entrypoint_14();
                func_80800450_chmumbohealspell(this, 7);
                return 4;
            }
            return 3;

        case 0x49:
            if (arg2 == 0x71) {
                func_80800450_chmumbohealspell(this, 9);
                return 1;
            }
            return 0;
    }
    return 0;
}

void func_80800450_chmumbohealspell(Actor* this, s32 state)
{
    s32 color[3];

    switch (state) {
        case 1:
            break;

        case 2:
            func_80103110(this, 1);
            break;

        case 3:
            color[0] = 0;
            color[1] = 0;
            color[2] = 0;
            _sumumbofx_entrypoint_0(this, 0, 0x3C, _chmumbopad_entrypoint_0(0x10));
            _sumumbofx_entrypoint_2(actor_getAdditionalMem(this, 0));
            _sumumbofx_entrypoint_25(actor_getAdditionalMem(this, 0), 0x7D, color);
            _sumumbofx_entrypoint_24(actor_getAdditionalMem(this, 0), 0.65f);
            _sumumbofx_entrypoint_15(actor_getAdditionalMem(this, 0), 3.0f);
            _capod_entrypoint_13(this->unk0, this->unk0, 0x10, 0x800);
            func_8010A800(this, 2);
            break;

        case 4:
            _sumumbofx_entrypoint_18(actor_getAdditionalMem(this, 0), 4.0f);
            _chglowbo_entrypoint_6();
            break;

        case 5:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(this, 0), 3.0f);
            break;

        case 6:
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(this, 0), 3.0f);
            break;

        case 7:
            _glcutDll_entrypoint_6(0x121, 0x71);
            break;

        case 8:
            _sumumbofx_entrypoint_1(this, 0);
            break;

        case 9:
            func_80103110(this, 1);
            _sumumbofx_entrypoint_0(this, 0, 0x3C, _chmumbopad_entrypoint_0(0x10));
            _sumumbofx_entrypoint_2(actor_getAdditionalMem(this, 0));
            _sumumbofx_entrypoint_25(actor_getAdditionalMem(this, 0), 0x7D, D_808008D0_chmumbohealspell);
            _sumumbofx_entrypoint_24(actor_getAdditionalMem(this, 0), 0.65f);
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(this, 0), 3.0f);
            _sumumbofx_entrypoint_3(actor_getAdditionalMem(this, 0), 375.0f);
            _sumumbofx_entrypoint_4(actor_getAdditionalMem(this, 0));
            _capod_entrypoint_13(this->unk0, this->unk0, 0, 0x2900);
            break;

        case 10:
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(this, 0), 3.0f);
            event_sendToActorsOfType(0x52D, 0x33, 0);
            break;

        case 11:
            _sumumbofx_entrypoint_1(this, 0);
            flag_setValueFalse(FLAG3_9DE_UNK);
            flag_setValueTrue(FLAG3_9DF_UNK);
            flag_setValueTrue(FLAG_15E_UNK);
            break;

    }
    func_80102424(this, state);
}

void func_80800740_chmumbohealspell(Actor* this)
{
    Vec3f sp44 = D_808008DC_chmumbohealspell;
    Vec3f sp38 = D_808008E8_chmumbohealspell;
    Vec3f sp2C = D_808008F4_chmumbohealspell;

    _sumumbofx_entrypoint_6(actor_getAdditionalMem(this, 0), 1400.0f, 500.0f, 0, 0x3C, sp38.f, sp2C.f, sp44.f);
}

void func_80800800_chmumbohealspell(Actor* this, GraphicsBuffers* gfx)
{
    if (actor_getAdditionalMem(this, 0) != NULL) {
        _sumumbofx_entrypoint_9(actor_getAdditionalMem(this, 0), gfx);
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(this, 0), gfx);
    }
}

ActorData* chmumbohealspell_entrypoint_0()
{
    return &D_80800900_chmumbohealspell;
}
