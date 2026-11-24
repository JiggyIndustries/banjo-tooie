#include "id/world.h"

extern Vector* D_80127EF0[3];

// TU-NOTE: this overlay's .data is defined here in C; its tables point to functions of this file,
// and IDO schedules some of them differently unless the tables are in the same unit.
extern void _idlight_entrypoint_3();
extern void _idscroll_entrypoint_3();
extern void func_800EE108();
extern void _idwater_entrypoint_4();
extern void _idglow_entrypoint_3();
extern void _idwave_entrypoint_3();
extern void _idglowa_entrypoint_4();
extern void _idflash_entrypoint_3();
extern void _idflasha_entrypoint_4();
extern void func_800EC9E0();
extern void _idwibble_entrypoint_3();
extern void _idbounce_entrypoint_5();
extern void _idtwinkle_entrypoint_5();
extern void _idflame_entrypoint_4();
extern void _idtwinklea_entrypoint_2();
extern void _idtwinklecolour_entrypoint_5();

void (*D_808002C0_idworld[16])(void*, s32, s32) = {_idlight_entrypoint_3, _idscroll_entrypoint_3, func_800EE108, _idwater_entrypoint_4,
    _idglow_entrypoint_3, _idwave_entrypoint_3, _idglowa_entrypoint_4, _idflash_entrypoint_3,
    _idflasha_entrypoint_4, func_800EC9E0, _idwibble_entrypoint_3, _idbounce_entrypoint_5,
    _idtwinkle_entrypoint_5, _idflame_entrypoint_4, _idtwinklea_entrypoint_2, _idtwinklecolour_entrypoint_5};

unkStruct800EE530* func_80800000_idworld(s32 arg0, s32 type)
{
    unkStruct800EE530* it;
    unkStruct800EE530* end;
    Vector* vec;

    vec = D_80127EF0[2];
    if (vec == NULL) {
        return NULL;
    }
    end = vector_end(vec);
    for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
        if (type == it->unk6 && arg0 == it->unk4) {
            return it;
        }
    }
    return NULL;
}

void* idworld_entrypoint_0(s32 arg0)
{
    unkStruct800EE530* it;

    it = func_80800000_idworld(arg0, 6);
    return (it != NULL) ? &it->unk8 : NULL;
}

void* idworld_entrypoint_1(s32 arg0)
{
    unkStruct800EE530* it;

    it = func_80800000_idworld(arg0, 8);
    return (it != NULL) ? &it->unk8 : NULL;
}

void* idworld_entrypoint_2(s32 arg0)
{
    unkStruct800EE530* it;

    it = func_80800000_idworld(arg0, 0xC);
    return (it != NULL) ? &it->unk8 : NULL;
}

void* idworld_entrypoint_3(s32 arg0)
{
    unkStruct800EE530* it;

    it = func_80800000_idworld(arg0, 2);
    return (it != NULL) ? &it->unk8 : NULL;
}

void* idworld_entrypoint_4(s32 arg0, s32 arg1)
{
    unkStruct800EE530* it;
    unkStruct800EE530* end;
    Vector* vec;

    vec = D_80127EF0[2];
    if (vec == NULL) {
        return NULL;
    }
    end = vector_end(vec);
    for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
        if (it->unk6 == 0xA && arg0 == it->unk0 && arg1 == it->unk4) {
            return &it->unk8;
        }
    }
    return NULL;
}

void idworld_entrypoint_5(void)
{
    unkStruct800EE530* end;
    unkStruct800EE530* it;

    end = vector_end(D_80127EF0[2]);
    for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
        if (it->unk7) {
            D_808002C0_idworld[it->unk6](&it->unk8, it->unk0, it->unk4);
        }
    }
}
