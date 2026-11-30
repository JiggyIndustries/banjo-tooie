#include "core2/character.h"

Vector* D_801354F0;
unkStructD_801354F8 D_801354F8;
unkStructD_80135520 D_80135520;

void _basetup_entrypoint_2(PlayerState*);


s32 func_800F58F8(s32 arg0);
s32 func_800F5924(s32 arg0);
s32 func_800F6204(s32 arg0);
void func_800F8358(s32 arg0, s32 arg1);

// func_800F88A0
unkStruct800F88A0* transform_getMultiChar(s32 arg0) {
    unkStruct800F88A0* sp1C;
    unkStruct800F88A0* temp_v0;

    sp1C = vector_begin(D_801354F0);
    temp_v0 = vector_end(D_801354F0);
    while (sp1C < temp_v0) 
    {
        if (arg0 == sp1C->unk0) 
        {
            return sp1C;
        }

        sp1C++;
    }

    return NULL;
}

// func_800F8914
s32 bs_multiCharSetData(unkStruct800F88A0* arg0, s32 arg1)
{
    s32 temp;
    character_getCoords(arg1, arg0->unk24);
    character_getRotation(arg1, arg0->unk30);
    _plcamera_entrypoint_14(arg1, arg0->unk4, arg0->unk10);
    arg0->unk2 = func_800F9214(arg1);
    arg0->unk0 = character_getTransform(arg1);
    arg0->unk1 = func_800F65D0(arg1);
    arg0->unk22 = map_getCurrent();
    arg0->unk21 = map_getCurrentExit();
    arg0->unk20 = 2;
    arg0->unk1D = func_800F58F8(arg1);
    temp = func_800F5924(arg1);
    arg0->unk1C = temp;
    return temp;
}

s32 func_800F89BC(void) {
    if (D_801354F8.splitStatus == 2) {
        return 0xB;
    }
    return 1;
}

// func_800F89E4
s32 bs_getSoloSpawnPos(s32 arg0, f32* arg1) {
    s32 sp1C;

#ifdef AVOID_UB
    sp1C = 0;
#endif
    if (arg0 == 0xA) {
        ml_vec3f_copy(arg1, D_801354F8.unk8);
        sp1C = D_801354F8.unk24;
    } else if (arg0 == 0xB) {
        ml_vec3f_copy(arg1, D_801354F8.unk18);
        sp1C = D_801354F8.unk24;
    }
    return sp1C;
}

f32 func_800F8A50(void)
{
	return D_801354F8.unk14;
}

// func_800F8A5C
MapId transform_multiCharGetMap(s32 arg0) {
    return transform_getMultiChar(arg0)->unk22;
}

u8 func_800F8A80(s32 arg0) {
    return *(s16*)&transform_getMultiChar(arg0)->unk20;
}

u8 func_800F8AA4(void) {
    unkStruct800F88A0* sp1C;
    unkStruct800F88A0* var_v1;
    unkStruct800F88A0* temp_v0;

    sp1C = vector_begin(D_801354F0);
    temp_v0 = vector_end(D_801354F0);
    for (var_v1 = sp1C; var_v1 < temp_v0; var_v1++) {
        if (var_v1->unk1 != 0) {
            return var_v1->unk0;
        }
    }
    return 0;
}

// func_800F8B0C
void transform_multiCharGetPosition(s32 arg0, f32* arg1) {
    unkStruct800F88A0* v0;

    v0 = transform_getMultiChar(arg0);
    ml_vec3f_copy(arg1, v0->unk24);
}

// func_800F8B38
void transform_multiCharGetRotation(s32 arg0, f32* arg1) {
    unkStruct800F88A0* v0;

    v0 = transform_getMultiChar(arg0);
    ml_vec3f_copy(arg1, v0->unk30);
}

s32 func_800F8B64(void) {
    return (s32)D_801354F8.unk1;
}

u8 func_800F8B70(void) {
    return D_801354F8.unk4;
}

u8 func_800F8B7C(void) {
    return D_801354F8.unk5;
}

SPLITUP_STATUS bs_getSplitStatus(void) {
    return D_801354F8.splitStatus;
}

void func_800F8B94(void) {
    unkStruct800F88A0* begin;
    unkStruct800F88A0* end;
    unkStruct800F88A0* entry;
    s32 player;

    begin = vector_begin(D_801354F0);
    end = vector_end(D_801354F0);
    for (entry = begin; entry < end; entry++) {
        if (map_getCurrent() == entry->unk22) {
            player = func_800F6204(0);
            func_800F7E64(player, entry->unk0);
            func_800F8268(player, entry->unk1D, entry->unk1C);
            if (D_801354F8.unk1 && (entry->unk0 == 0xA || entry->unk0 == 0xB)) {
                func_800F8294(player, (entry->unk0 == 0xA) ? D_801354F8.unk8 : D_801354F8.unk18);
            } else {
                func_800F8294(player, entry->unk24);
            }
            character_setRotation(player, entry->unk30);
            if (entry->unk1) {
                func_800F80D8(player);
            }
            if (D_801354F8.splitStatus != SPLIT_STATE_NOTSPLIT && (entry->unk0 == 0xA || entry->unk0 == 0xB)) {
                func_800F8358(player, 1);
            }
            switch (entry->unk2) {
                case 1:
                    break;
                case 2:
                    func_800F608C(player, 2);
                    break;
            }
            if (entry->unk1) {
                func_800F8D80(player, entry);
            }
        }
    }
}

void func_800F8D50(s32 arg0, s32 arg1) {
    func_800F8D80(arg0, transform_getMultiChar(arg1));
}

void func_800F8D80(s32 arg0, unkStruct800F88A0* arg1) {
    _plcamera_entrypoint_12(arg0, arg1->unk4, arg1->unk10);
}

s32 func_800F8DA8(s32 arg0) {
    s32 var_v1;

    if (transform_getMultiChar(arg0) != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

void func_800F8DD8(void) {
    func_800F9A24();
    vector_free(D_801354F0);
    D_801354F0 = NULL;
}

// func_800F8E08
void bs_multiCharSetup(void) {
    D_801354F0 = vector_new(0x3C, 2);
    D_801354F8.unk1 = 0;
    D_801354F8.unk4 = 0;
    D_801354F8.unk5 = 0;
    D_801354F8.splitStatus = 0;
    bs_setSplitStatus(1);
    ml_vec3f_clear(D_801354F8.unk8);
    ml_vec3f_clear(D_801354F8.unk18);
    D_801354F8.unk24 = 0;
    func_800F9A44();
}

// func_800F8E78
void bs_multiCharErase(s32 arg0) {
    unkStruct800F88A0 *temp_v0;

    temp_v0 = transform_getMultiChar(arg0);
    if (temp_v0 != NULL) {
        vector_erase(D_801354F0, vector_index_of(D_801354F0, temp_v0));
    }
}

void func_800F8EBC(s32 a0)
{
    bs_multiCharErase(character_getTransform(a0));
}

// func_800F8EE4
void bs_multiCharCreate(s32 arg0) {
    unkStruct800F88A0 *temp_v0;

    temp_v0 = transform_getMultiChar(character_getTransform(arg0));
    if (temp_v0 != NULL) {
        bs_multiCharSetData(temp_v0, arg0);
        return;
    }
    bs_multiCharSetData(vector_push_back(&D_801354F0), arg0);
}

void func_800F8F3C(void) {
    unkStruct800F88A0* temp_v0;
    unkStruct800F88A0* temp_s2;
    unkStruct800F88A0* s0;

    if (D_801354F8.splitStatus == 2 && D_801354F0 != 0) {
        temp_s2 = vector_begin(D_801354F0);
        temp_v0 = vector_end(D_801354F0);
        for (s0 = temp_s2; s0 < temp_v0; s0++) {
            if (s0->unk0 == 0xA) {
                ml_vec3f_copy(s0->unk24, D_801354F8.unk8);
                s0->unk22 = (s16)D_801354F8.unk24;
                ml_vec3f_assign_value(s0->unk30, 0.0f, D_801354F8.unk14, 0.0f);
            } else if (s0->unk0 == 0xB) {
                ml_vec3f_copy(s0->unk24, D_801354F8.unk18);
                s0->unk22 = (s16)D_801354F8.unk24;
                ml_vec3f_assign_value(s0->unk30, 0.0f, D_801354F8.unk14, 0.0f);
            }
        }
    }
}

void func_800F9070(s32 arg0, s32 arg1) {
    unkStruct800F88A0* result = transform_getMultiChar(arg0);
    result->unk1 = arg1;
}

// func_800F9098
void bs_setSoloSpawnPos(s32 arg0, f32* arg1) {
    if (arg0 == 0xA) {
        ml_vec3f_copy(D_801354F8.unk8, arg1);
    } else if (arg0 == 0xB) {
        ml_vec3f_copy(D_801354F8.unk18, arg1);
    }
    D_801354F8.unk24 = map_getCurrent();
}

void func_800F90EC(f32 arg0) {
    D_801354F8.unk14 = arg0;
}

void func_800F90F8(s32 arg0) {
    D_801354F8.unk1 = arg0;
}

void func_800F9104(s32 arg0) {
    D_801354F8.unk4 = arg0;
}

void func_800F9110(s32 arg0) {
    D_801354F8.unk5 = arg0;
}

// func_800F911C
void bs_setSplitStatus(s32 arg0) {
    if (D_801354F8.splitStatus == 3) {
        hudtimer_pauseAirMeter(0);
    }
    if ((D_801354F8.splitStatus = arg0) == 3) {
        hudtimer_pauseAirMeter(1);
    }
}

void func_800F9178(void) {
    D_801354F8.unk2 = 0;
}

s32 func_800F9184(void) {
    return D_801354F8.unk2 == 0;
}

void func_800F9198(void) {
    if (D_801354F8.unk2 == 0) {
        func_800F90F8(0);
        func_800F9104(0);
        func_800F9110(0);
        D_801354F8.unk2 = 1;
    }
    func_800F9C6C();
}

void func_800F91EC(void) {
    D_801354F0 = vector_defrag(D_801354F0);
}

s32 func_800F9214(s32 arg0) {
    if (func_800F6720(arg0) != 0) {
        return 2;
    }
    return 1;
}

void func_800F9240(f32* arg0, s32 arg1) {
    f32 buf[3];
    character_getCoords(arg1, buf);
    buf[0] += 200.0f;
    ml_vec3f_assign_value(arg0, buf[0], buf[1], buf[2] + 200.0f);
}

TransformationId func_800F929C(void) {
    if (bs_getSplitStatus() == SPLIT_STATE_SPLIT) {
        return TRANSFORM_B_KAZOOIE;
    }
    return TRANSFORM_1_BK;
}

void func_800F92CC(s32* arg0, enum transform_e* arg1, s32* arg2, enum transform_e* arg3) {
    enum transform_e temp_v0_2;
    s32 temp_v0;

    temp_v0 = character_getActiveIndex();
    *arg0 = temp_v0;
    temp_v0_2 = character_getTransform(temp_v0);
    *arg1 = temp_v0_2;
    switch (temp_v0_2) {
    case TRANSFORM_A_BANJO:
        *arg3 = 0xB;
        break;
    case TRANSFORM_B_KAZOOIE:
        *arg3 = 0xA;
        break;
    }
    *arg2 = _character_findCharOfTransform(*arg3);
}

void func_800F9354(s32* arg0, enum transform_e* arg1, enum transform_e* arg2) {
    enum transform_e temp_v0_2;
    s32 temp_v0;

    temp_v0 = character_getActiveIndex();
    *arg0 = temp_v0;
    temp_v0_2 = character_getTransform(temp_v0);
    *arg1 = temp_v0_2;
    switch (temp_v0_2) {
    case TRANSFORM_A_BANJO:
        *arg2 = 0xB;
        return;
    case TRANSFORM_B_KAZOOIE:
        *arg2 = 0xA;
        return;
    }
}

// func_800F93C4
void bs_getActiveCharAndTransform(s32* arg0, enum transform_e *arg1) {
    s32 temp = character_getActiveIndex();
    *arg0 = temp;
    *arg1 = character_getTransform(temp);
}

void func_800F9400(s32 arg0) {
    if ((arg0 == 0xA) || (arg0 == 1)) {
        func_800C964C(0xC);
        return;
    }
    func_800C964C(0xE);
}

void func_800F9444(s32 arg0) {
    if ((arg0 == 0xA) || (arg0 == 1)) {
        func_800C964C(0xD);
        return;
    }
    func_800C964C(0xF);
}

void func_800F9488(s32 arg0) {
    enum transform_e sp5C;
    s32 sp58;
    enum transform_e sp54;
    s32 sp50;
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    switch (D_80135520.unk0) 
    {
    case 3: 
        if (arg0 == 1) {
            func_800F92CC(&sp58, &sp5C, &sp50, &sp54);
            func_800F82D4(sp58, 0);
            func_800F8268(sp58, 1, 1);
        }
        break;
    case 6: 
        if (arg0 == 1) {
            func_800F9354(&sp58, &sp5C, &sp54);
            func_800F8EBC(sp58);
            func_800F8268(sp58, 1, 1);
            func_800F82D4(sp58, 0);
        }
        break;
    case 9: 
        if (arg0 == 1) {
            bs_getActiveCharAndTransform(&sp58, &sp5C);
            func_800F8EBC(sp58);
            func_800F8268(sp58, 1, 1);
            func_800F82D4(sp58, 0);
        }
        break;
    case 15:
        if (arg0 == 1) {
            bs_getActiveCharAndTransform(&sp58, &sp5C);
            bs_multiCharErase(0xA);
        }
        break;
    }
    D_80135520.unk0 = (u8) arg0;
    switch (D_80135520.unk0) 
    {
    case 2: 
        func_800F92CC(&sp58, &sp5C, &sp50, &sp54);
        func_800F82D4(sp58, 2);
        func_800F8268(sp58, 0, 1);
        func_800F9444(sp5C);
        return;
    case 3: 
        func_800F92CC(&sp58, &sp5C, &sp50, &sp54);
        func_800F8128(sp50);
        bs_multiCharCreate(sp58);
        func_800F8EBC(sp50);
        func_800F9400(sp54);
        return;
    case 4: 
        func_800F9354(&sp58, &sp5C, &sp54);
        func_800F82D4(sp58, 2);
        func_800F9444(sp5C);
        return;
    case 5: 
        func_800F9354(&sp58, &sp5C, &sp54);
        func_800F9070(sp54, 1);
        func_800F8268(sp58, 0, 1);
        bs_multiCharCreate(sp58);
        func_800F9070(sp5C, 0);
        transitionToMap(transform_multiCharGetMap(sp54), 0, 0);
        return;
    case 6: 
        func_800F9354(&sp58, &sp5C, &sp54);
        func_800F82D4(sp58, 2);
        func_800F9400(sp5C);
        return;
    case 7: 
        func_800F9444(func_800F929C());
        return;
    case 8: 
        sp54 = func_800F929C();
        func_800F9070(sp54, 1);
        if (func_800DB9B0() == 0) {
            transitionToMap(transform_multiCharGetMap(sp54), 0, 0);
            return;
        }
    default:
        return;
    case 9: 
        bs_getActiveCharAndTransform(&sp58, &sp5C);
        func_800F82D4(sp58, 2);
        func_800F9400(sp5C);
        return;
    case 10:
        bs_getActiveCharAndTransform(&sp58, &sp5C);
        sp50 = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
        func_800F8128(sp58);
        func_800F759C(sp50);
        func_800F8268(sp58, 1, 1);
        return;
    case 11:
        sp50 = D_80135520.unk2;
        sp58 = D_80135520.unk1;
        func_800F8128(sp50);
        func_800F759C(sp58);
        func_800F8268(sp50, 1, 1);
        return;
    case 13:
        bs_getActiveCharAndTransform(&sp58, &sp5C);
        func_800F82D4(sp58, 2);
        func_800F9444(TRANSFORM_B_KAZOOIE);
        return;
    case 14:
        func_800F9070(TRANSFORM_A_BANJO, 1);
        transitionToMap(transform_multiCharGetMap(TRANSFORM_A_BANJO), 0, 0);
        return;
    case 15:
        bs_getActiveCharAndTransform(&sp58, &sp5C);
        sp50 = character_createNew(sp58);
        func_800F7E64(sp50, TRANSFORM_B_KAZOOIE);
        func_800F608C(sp50, 1);
        func_800F9240(sp44, sp58);
        func_800F7CF4(sp50, 0x50, sp44);
        func_800F9400(TRANSFORM_A_BANJO);
        return;
    case 16:
        sp58 = _character_findCharOfTransform(TRANSFORM_B_KAZOOIE);
        sp50 = _character_findCharOfTransform(TRANSFORM_A_BANJO);
        character_getCoords(sp58, sp20);
        character_getCoords(sp50, sp2C);
        if (ml_vec3f_distance_sq(sp20, sp2C) < 48400.0f) {
            ml_vec3f_copy(sp38, sp20);
        } else {
            func_800F9240(sp38, sp50);
        }
        func_800F7CF4(sp58, 0x50, sp38);
        func_800F8128(sp50);
        func_800F8EBC(sp50);
        func_800F8268(sp50, 1, 1);
        return;
    case 17:
        sp58 = _character_findCharOfTransform(TRANSFORM_B_KAZOOIE);
        sp50 = _character_findCharOfTransform(TRANSFORM_A_BANJO);
        func_800F759C(sp58);
        func_800D5234(0);
        func_800A16BC(0);
        func_800F8128(sp50);
        func_800F8EBC(sp50);
        func_800F7B9C(sp50, 0x60U);
        func_800F8268(sp50, 1, 1);
        break;
    }
}

s32 func_800F99E8(void) {
    return D_80135520.unk0 != 1;
}

s32 func_800F99FC(void) {
    if (D_80135520.unk0 == 0xE) {
        return 1;
    }
    return 0;
}

void func_800F9A24(void) {
    func_800F9488(0);
}

void func_800F9A44(void) {
    D_80135520.unk0 = 0;
    func_800F9488(1);
}

void func_800F9A6C(void) {
    if (_character_soloCharactersExist() != 0) {
        func_800F9488(2);
        return;
    }
    func_800F9488(4);
}

void func_800F9AAC(s32 arg0, s32 arg1) {
    D_80135520.unk1 = arg0;
    D_80135520.unk2 = arg1;
    func_800F9488(0xB);
}

void func_800F9ADC(void)
{
    func_800F9488(0xC);
}

void func_800F9AFC(void) {
    enum transform_e sp24;
    s32 sp20;
    s32 sp1C;

    bs_getActiveCharAndTransform(&sp20, &sp24);
    sp1C = _character_findCharOfTransform(func_800F929C());
    func_800F8128(sp1C);
    func_800F8EBC(sp1C);
    func_800F8268(sp1C, 1, 1);
}

void func_800F9B54(void) {
    u32 sp1C;
    s32 sp18;

    sp1C = character_getActiveIndex();
    sp18 = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
    func_800F8128(sp1C);
    func_800F8268(sp1C, 1, 1);
    func_800F82C0(sp18);
}

void func_800F9BA4(void)
{
    func_800D9240(0x11);
}

void func_800F9BC4(void) {
    if (bs_getSplitStatus() != SPLIT_STATE_TALON_TORPEDO) {
        return;
    }
    if (func_800DB9B0() != 0) {
        return;
    }
    switch (D_80135520.unk0) {
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            break;
        default:
            func_800BEAF4();
            func_800F9488(0x12);
            break;
    }
}

void func_800F9C38(void) {
    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
        func_800F9488(0x13);
    }
}

void func_800F9C6C(void) {
    s32 temp;
    s32 sp18;

    switch (D_80135520.unk0) {
    case 2:
        if (func_800C9510() == 0) {
            func_800F9488(3);
            return;
        }
    default:
        return;
    case 3:
        if (func_800C95D4() != 0) {
            func_800F9488(1);
            return;
        }
        break;
    case 4:
        if (func_800C9510() == 0) {
            func_800F9488(5);
            return;
        }
        break;
    case 5:
        func_800F9488(6);
        return;
    case 6:
        if (func_800C95D4() != 0) {
            func_800F9488(1);
            return;
        }
        break;
    case 7:
        if (func_800C9510() == 0) {
            func_800F9488(8);
            return;
        }
        break;
    case 8:
        func_800F9488(9);
        return;
    case 9:
        if (func_800C95D4() != 0) {
            func_800F9488(1);
            return;
        }
        break;
    case 10:
        func_800F9488(1);
        return;
    case 11:
        func_800F9488(1);
        return;
    case 12:
        if (_character_findCharOfTransform(func_800F929C()) == -1) {
            func_800F9488(7);
            return;
        }
        func_800F9488(0xA);
        return;
    case 13:
        if (func_800C9510() == 0) {
            func_800F9488(0xE);
            return;
        }
        break;
    case 14:
        func_800F9488(0xF);
        return;
    case 15:
        if (func_800C95D4() != 0) {
            func_800F9488(1);
            return;
        }
        break;
    case 16:
        func_800F9488(1);
        return;
    case 17:
        func_800F9488(1);
        return;
    case 18:
        sp18 = transform_multiCharGetMap(0xA);
        if (map_getCurrent() == sp18) {
            func_800F9488(0x10);
            return;
        }
        func_800F9488(0xD);
        return;
    case 19:
        sp18 = transform_multiCharGetMap(0xA);
        if (map_getCurrent() == sp18) 
        {
            func_800F9488(0x11);
        }
        break;
    }
}
