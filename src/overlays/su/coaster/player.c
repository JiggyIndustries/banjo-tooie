#include "su/coasterplayer.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} CoasterPlayerData;

#define COASTERPLAYER_DATA(a) ((CoasterPlayerData *) (a)->actorData)

s32 func_8080076C_sucoasterplayer(Actor* arg0, CoasterMem* arg1);

void sucoasterplayer_entrypoint_0(Actor* arg0)
{
    CoasterMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 2:
        if (!func_8080076C_sucoasterplayer(arg0, mem)) {
            if (sucoasterplayer_entrypoint_3(arg0)) {
                if (_sucoasterdata_entrypoint_2(mem->unk18_28) * (mem->unkC * 0.00390625f) <= mem->unkE) {
                    _sucoaster_entrypoint_9(arg0, 3, 6);
                }
            } else if (func_801021BC(arg0, 7) && func_80016B54(arg0->unk64_27, 1) == 1) {
                _sucoaster_entrypoint_9(arg0, 7, 6);
            }
        }
        sucoasterplayer_entrypoint_2(arg0, 30.0f);
        break;
    case 3:
        _sucoaster_entrypoint_11(arg0, _sucoasterdata_entrypoint_2(mem->unk18_28));
        if (!func_8080076C_sucoasterplayer(arg0, mem)) {
            if (sucoasterplayer_entrypoint_3(arg0)) {
                if (_sucoasterdata_entrypoint_3(mem->unk18_28) * (mem->unkC * 0.00390625f) < mem->unkE) {
                    _sucoaster_entrypoint_9(arg0, 8, 6);
                }
                if (mem->unkE < _sucoasterdata_entrypoint_2(mem->unk18_28) * (mem->unkC * 0.00390625f)) {
                    _sucoaster_entrypoint_9(arg0, 2, 6);
                }
            } else {
                _sucoaster_entrypoint_9(arg0, 2, 6);
            }
        }
        sucoasterplayer_entrypoint_2(arg0, 30.0f);
        break;
    case 8:
        _sucoaster_entrypoint_11(arg0, _sucoasterdata_entrypoint_3(mem->unk18_28));
        if (!func_8080076C_sucoasterplayer(arg0, mem)) {
            if (sucoasterplayer_entrypoint_3(arg0)) {
                if (mem->unkE <= _sucoasterdata_entrypoint_3(mem->unk18_28) * (mem->unkC * 0.00390625f)) {
                    _sucoaster_entrypoint_9(arg0, 3, 6);
                }
            } else {
                _sucoaster_entrypoint_9(arg0, 3, 6);
            }
        }
        sucoasterplayer_entrypoint_2(arg0, 30.0f);
        break;
    case 9:
        _sucoaster_entrypoint_19(arg0);
        _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 1);
        func_80102BF8(arg0, 0.3f, 1.0f, 1000.0f);
        sucoasterplayer_entrypoint_2(arg0, 30.0f);
        _sucoaster_entrypoint_16(arg0, 1);
        _sucoaster_entrypoint_16(arg0, 6);
        if (!mem->unk18_21 && _sucoaster_entrypoint_16(arg0, 5)) {
            _sucoasterhit_entrypoint_2(arg0);
        }
        if (func_80101DDC(arg0)) {
            _sucoaster_entrypoint_9(arg0, 3, 6);
        }
        break;
    case 11:
        _sucoaster_entrypoint_16(arg0, 2);
        if (func_80101DDC(arg0)) {
            _sucoaster_entrypoint_9(arg0, 3, 6);
        }
        break;
    case 12:
    case 13:
    case 18:
        arg0->unk64_24 = 0;
        break;
    case 15:
        _sucoasterhit_entrypoint_1(arg0);
        break;
    case 7:
        _sucoaster_entrypoint_19(arg0);
        sucoasterplayer_entrypoint_3(arg0);
        _sucoaster_entrypoint_16(arg0, 0);
        func_80102BF8(arg0, 0.3f, 1.0f, 1000.0f);
        if (func_80101DDC(arg0)) {
            _sucoaster_entrypoint_9(arg0, 2, 6);
        }
        break;
    }
}

void sucoasterplayer_entrypoint_1(Actor* arg0)
{
    if (!arg0->unk64_29) {
        if (arg0->unk70_10 == 0xC) {
            return;
        }
        if (arg0->unk70_25 == 0 || arg0->unk70_4 == 0) {
            return;
        }
        if (_subaddieDll_entrypoint_3(arg0)) {
            if (arg0->unk70_10 == 2) {
                _sucoaster_entrypoint_9(arg0, rand_percentChance(0.5f) ? 2 : 3, 7);
            }
        } else if (!func_80107070(arg0, 1)) {
            _subaddiefade_entrypoint_3(arg0);
            _sucoaster_entrypoint_10(arg0, 0xE);
        }
        arg0->unk14 |= 0x80000;
    } else {
        arg0->unk14 &= ~0x80000;
        switch (arg0->unk70_10) {
        case 5:
        case 6:
        case 7:
        case 10:
            _sucoaster_entrypoint_9(arg0, 2, 6);
            break;
        case 4:
            _sucoaster_entrypoint_9(arg0, 3, 6);
            break;
        }
    }
    arg0->unk54 = arg0->rotation[1];
}

s32 sucoasterplayer_entrypoint_2(Actor* arg0, f32 arg1)
{
    CoasterMem* mem;
    f32 diff;

    mem = actor_getAdditionalMem(arg0, 0);
    COASTERPLAYER_DATA(arg0)->unkC = func_800F15F8(COASTERPLAYER_DATA(arg0)->unkC, mem->unkE, func_80107C00() * arg1);
    _sucoaster_entrypoint_18(arg0);
    diff = func_800F2094(arg0->unk54, arg0->rotation[1]);
    func_80102BF8(arg0, 0.3f, 1.0f, 1000.0f);
    if (diff >= 100.0f) {
        return TRUE;
    }
    func_8010B990(arg0, 0x205025);
    return TRUE;
}

s32 sucoasterplayer_entrypoint_3(Actor* arg0)
{
    CoasterMem* mem;
    f32 joy;

    mem = actor_getAdditionalMem(arg0, 0);
    joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 1);
    _sucoaster_entrypoint_6(arg0, _sucoasterdata_entrypoint_4(mem->unk18_28) * joy);
    return joy != 0.0f;
}

s32 func_8080076C_sucoasterplayer(Actor* arg0, CoasterMem* arg1)
{
    if (_sucoasterdata_entrypoint_1(arg1->unk18_28)->unk4A && controller_getHeldFrames(arg0->unk64_27, 1) == 1) {
        return _sucoaster_entrypoint_9(arg0, 9, 6);
    }
    return 0;
}
