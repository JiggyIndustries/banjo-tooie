#include "id/worldmake.h"

extern Vector* D_80127EF0[3];

// TU-NOTE: this overlay data is defined here in C; its tables point to functions of this file,
// and IDO schedules some of them differently unless the tables are in the same unit.
extern void _idlight_entrypoint_2();
extern void _idlight_entrypoint_1();
extern void _idscroll_entrypoint_2();
extern void _idscroll_entrypoint_1();
extern void func_800EDB20();
extern void func_800EDAF4();
extern void _idwater_entrypoint_3();
extern void _idwater_entrypoint_2();
extern void _idglow_entrypoint_2();
extern void _idglow_entrypoint_1();
extern void _idwave_entrypoint_2();
extern void _idwave_entrypoint_1();
extern void _idglowa_entrypoint_3();
extern void _idglowa_entrypoint_2();
extern void _idflash_entrypoint_2();
extern void _idflash_entrypoint_1();
extern void _idflasha_entrypoint_3();
extern void _idflasha_entrypoint_2();
extern void func_800EC898();
extern void func_800EC890();
extern void _idwibble_entrypoint_2();
extern void _idwibble_entrypoint_1();
extern void _idbounce_entrypoint_4();
extern void _idbounce_entrypoint_3();
extern void _idtwinkle_entrypoint_4();
extern void _idtwinkle_entrypoint_3();
extern void _idflame_entrypoint_3();
extern void _idflame_entrypoint_2();
extern void _idtwinklea_entrypoint_0();
extern void _idtwinklea_entrypoint_1();
extern void _idtwinklecolour_entrypoint_4();
extern void _idtwinklecolour_entrypoint_3();

IdWorldMakeType D_80800AB0_idworldmake[16] = {{_idlight_entrypoint_2, _idlight_entrypoint_1}, {_idscroll_entrypoint_2, _idscroll_entrypoint_1},
    {func_800EDB20, func_800EDAF4}, {_idwater_entrypoint_3, _idwater_entrypoint_2},
    {_idglow_entrypoint_2, _idglow_entrypoint_1}, {_idwave_entrypoint_2, _idwave_entrypoint_1},
    {_idglowa_entrypoint_3, _idglowa_entrypoint_2}, {_idflash_entrypoint_2, _idflash_entrypoint_1},
    {_idflasha_entrypoint_3, _idflasha_entrypoint_2}, {func_800EC898, func_800EC890},
    {_idwibble_entrypoint_2, _idwibble_entrypoint_1}, {_idbounce_entrypoint_4, _idbounce_entrypoint_3},
    {_idtwinkle_entrypoint_4, _idtwinkle_entrypoint_3}, {_idflame_entrypoint_3, _idflame_entrypoint_2},
    {_idtwinklea_entrypoint_0, _idtwinklea_entrypoint_1}, {_idtwinklecolour_entrypoint_4,
    _idtwinklecolour_entrypoint_3}};

void func_80800000_idworldmake(s32 arg0, s32 meshId, s32 type, s32 arg3, s32 arg4)
{
    unkStruct800EE530* it;

    if (D_80127EF0[2] == NULL) {
        D_80127EF0[2] = vector_new(sizeof(unkStruct800EE530), 2);
    }
    it = vector_push_back(&D_80127EF0[2]);
    it->unk6 = type;
    it->unk0 = arg0;
    it->unk4 = meshId;
    it->unk7 = 1;
    D_80800AB0_idworldmake[it->unk6].init(&it->unk8, arg3, arg0, it->unk4, arg4);
}

void idworldmake_entrypoint_0(s32 arg0, s32 arg1)
{
    s16* data;
    s16* it;
    s32 i;
    s32 id;

    data = _glidmake_entrypoint_1(arg0);
    it = data + 1;
    for (i = 0; i < *data; i++) {
        id = it[0];
        if (id > 100 && id < 200) {
            func_80800000_idworldmake(arg0, id, 1, id - 100, arg1);
        } else if (id >= 200 && id < 300) {
            func_80800000_idworldmake(arg0, id, 0, id - 200, arg1);
        } else if (id >= 300 && id < 400) {
            func_80800000_idworldmake(arg0, id, 3, id - 300, arg1);
        } else if (id >= 400 && id < 500) {
            func_80800000_idworldmake(arg0, id, 2, id - 400, arg1);
        } else if (id >= 500 && id < 600) {
            func_80800000_idworldmake(arg0, id, 4, id - 500, arg1);
        } else if (id >= 600 && id < 700) {
            func_80800000_idworldmake(arg0, id, 2, id - 600, arg1);
        } else if (id >= 700 && id < 800) {
            func_80800000_idworldmake(arg0, id, 5, id - 700, arg1);
        } else if (id >= 800 && id < 900) {
            func_80800000_idworldmake(arg0, id, 6, id - 800, arg1);
        } else if (id >= 900 && id < 1000) {
            func_80800000_idworldmake(arg0, id, 8, id - 900, arg1);
        } else if (id >= 1000 && id < 1100) {
            func_80800000_idworldmake(arg0, id, 7, id - 1000, arg1);
        } else if (id >= 1100 && id < 1200) {
            func_80800000_idworldmake(arg0, id, 9, id - 1100, arg1);
        } else if (id >= 1200 && id < 1700) {
            func_80800000_idworldmake(arg0, id, 10, id - 1200, arg1);
        } else if (id >= 1700 && id < 1800) {
            func_80800000_idworldmake(arg0, id, 11, id - 1700, arg1);
        } else if (id >= 1800 && id < 1900) {
            func_80800000_idworldmake(arg0, id, 12, id - 1800, arg1);
        } else if (id >= 1900 && id < 2000) {
            func_80800000_idworldmake(arg0, id, 13, id - 1900, arg1);
        } else if (id >= 2000 && id < 2100) {
            func_80800000_idworldmake(arg0, id, 14, id - 2000, arg1);
        } else if (id >= 2100 && id < 2200) {
            func_80800000_idworldmake(arg0, id, 10, id - 1200, arg1);
        } else if (id >= 2200 && id < 2300) {
            func_80800000_idworldmake(arg0, id, 15, id - 2200, arg1);
        }
        it += it[1];
        it += 2;
    }
}

void idworldmake_entrypoint_1(s32 arg0, s32 id, s32 meshId, s32 arg3)
{
    s16* data;
    s16* it;
    s32 i;

    data = _glidmake_entrypoint_1(arg0);
    it = data + 1;
    for (i = 0; i < *data; i++) {
        if (meshId == it[0]) {
            if (id > 100 && id < 200) {
                func_80800000_idworldmake(arg0, it[0], 1, id - 100, arg3);
            } else if (id >= 200 && id < 300) {
                func_80800000_idworldmake(arg0, it[0], 0, id - 200, arg3);
            } else if (id >= 300 && id < 400) {
                func_80800000_idworldmake(arg0, it[0], 3, id - 300, arg3);
            } else if (id >= 400 && id < 500) {
                func_80800000_idworldmake(arg0, it[0], 2, id - 400, arg3);
            } else if (id >= 500 && id < 600) {
                func_80800000_idworldmake(arg0, it[0], 4, id - 500, arg3);
            } else if (id >= 600 && id < 700) {
                func_80800000_idworldmake(arg0, it[0], 2, id - 600, arg3);
            } else if (id >= 800 && id < 900) {
                func_80800000_idworldmake(arg0, it[0], 6, id - 800, arg3);
            } else if (id >= 900 && id < 1000) {
                func_80800000_idworldmake(arg0, it[0], 8, id - 900, arg3);
            } else if (id >= 1000 && id < 1100) {
                func_80800000_idworldmake(arg0, it[0], 7, id - 1000, arg3);
            } else if (id >= 1100 && id < 1200) {
                func_80800000_idworldmake(arg0, it[0], 9, id - 1100, arg3);
            } else if (id >= 1700 && id < 1800) {
                func_80800000_idworldmake(arg0, it[0], 11, id - 1700, arg3);
            } else if (id >= 1800 && id < 1900) {
                func_80800000_idworldmake(arg0, it[0], 12, id - 1800, arg3);
            } else if (id >= 1900 && id < 1999) {
                func_80800000_idworldmake(arg0, it[0], 13, id - 1900, arg3);
            } else if (id >= 700 && id < 800) {
                func_80800000_idworldmake(arg0, it[0], 5, id - 700, arg3);
            } else if (id >= 1200 && id < 1700) {
                func_80800000_idworldmake(arg0, it[0], 10, id - 1200, arg3);
            } else if (id >= 2200 && id < 2300) {
                func_80800000_idworldmake(arg0, it[0], 15, id - 2200, arg3);
            }
        }
        it += it[1];
        it += 2;
    }
}

void idworldmake_entrypoint_2(s32 arg0)
{
    unkStruct800EE530* it;
    unkStruct800EE530* end;

    end = vector_end(D_80127EF0[2]);
    for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
        if (arg0 == it->unk0) {
            D_80800AB0_idworldmake[it->unk6].free(&it->unk8);
            vector_erase(D_80127EF0[2], vector_index_of(D_80127EF0[2], it));
            it = vector_begin(D_80127EF0[2]);
            end = vector_end(D_80127EF0[2]);
        }
    }
}

void idworldmake_entrypoint_3(void)
{
    unkStruct800EE530* it;
    unkStruct800EE530* end;

    if (D_80127EF0[2] != NULL) {
        end = vector_end(D_80127EF0[2]);
        for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
            D_80800AB0_idworldmake[it->unk6].free(&it->unk8);
        }
        vector_free(D_80127EF0[2]);
        D_80127EF0[2] = NULL;
    }
}

void idworldmake_entrypoint_4(void) {
}

void idworldmake_entrypoint_5(s32 arg0, s32 arg1)
{
    unkStruct800EE530* it;
    unkStruct800EE530* end;

    end = vector_end(D_80127EF0[2]);
    for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
        if (arg0 == it->unk0) {
            it->unk7 = arg1;
        }
    }
}

void idworldmake_entrypoint_6(s32 arg0, s32 arg1, s32 mask)
{
    unkStruct800EE530* it;
    unkStruct800EE530* end;

    end = vector_end(D_80127EF0[2]);
    for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
        if (arg0 == it->unk0 && !((1 << it->unk6) & mask)) {
            it->unk7 = arg1;
        }
    }
}

void idworldmake_entrypoint_7(s32 arg0, s32 meshId, s32 arg2)
{
    unkStruct800EE530* it;
    unkStruct800EE530* end;

    end = vector_end(D_80127EF0[2]);
    for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
        if (arg0 == it->unk0 && meshId == it->unk4) {
            it->unk7 = arg2;
        }
    }
}
