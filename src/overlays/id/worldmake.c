#include "id/worldmake.h"
#include "core2/meshtween.h"
#include "id/bounce.h"
#include "id/flame.h"
#include "id/flash.h"
#include "id/flasha.h"
#include "id/glow.h"
#include "id/glowa.h"
#include "id/light.h"
#include "id/scroll.h"
#include "id/twinkle.h"
#include "id/twinklea.h"
#include "id/twinklecolour.h"
#include "id/water.h"
#include "id/wave.h"
#include "id/wibble.h"
#include "id/worldeffect.h"

extern Vector* D_80127EF0[3];

IdWorldMakeType D_80800AB0_idworldmake[16] = {
    {(IdInitFunc) _idlight_entrypoint_2, (IdFreeFunc) _idlight_entrypoint_1},
    {(IdInitFunc) _idscroll_entrypoint_2, (IdFreeFunc) _idscroll_entrypoint_1},
    {(IdInitFunc) func_800EDB20, (IdFreeFunc) func_800EDAF4},
    {(IdInitFunc) _idwater_entrypoint_3, (IdFreeFunc) _idwater_entrypoint_2},
    {(IdInitFunc) _idglow_entrypoint_2, (IdFreeFunc) _idglow_entrypoint_1},
    {(IdInitFunc) _idwave_entrypoint_2, (IdFreeFunc) _idwave_entrypoint_1},
    {(IdInitFunc) _idglowa_entrypoint_3, (IdFreeFunc) _idglowa_entrypoint_2},
    {(IdInitFunc) _idflash_entrypoint_2, (IdFreeFunc) _idflash_entrypoint_1},
    {(IdInitFunc) _idflasha_entrypoint_3, (IdFreeFunc) _idflasha_entrypoint_2},
    {(IdInitFunc) func_800EC898, (IdFreeFunc) func_800EC890},
    {(IdInitFunc) _idwibble_entrypoint_2, (IdFreeFunc) _idwibble_entrypoint_1},
    {(IdInitFunc) _idbounce_entrypoint_4, (IdFreeFunc) _idbounce_entrypoint_3},
    {(IdInitFunc) _idtwinkle_entrypoint_4, (IdFreeFunc) _idtwinkle_entrypoint_3},
    {(IdInitFunc) _idflame_entrypoint_3, (IdFreeFunc) _idflame_entrypoint_2},
    {(IdInitFunc) _idtwinklea_entrypoint_0, (IdFreeFunc) _idtwinklea_entrypoint_1},
    {(IdInitFunc) _idtwinklecolour_entrypoint_4, (IdFreeFunc) _idtwinklecolour_entrypoint_3}
};

void func_80800000_idworldmake(GlIdMake *arg0, s32 meshId, s32 type, s32 arg3, s32 arg4)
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
    D_80800AB0_idworldmake[it->unk6].init(it->unk8, arg3, arg0, it->unk4, arg4);
}

void idworldmake_entrypoint_0(GlIdMake *arg0, s32 arg1)
{
    DbId* data;
    DbIdEntry* it;
    s32 i;
    s32 id;

    data = _glidmake_entrypoint_1(arg0);
    it = data->entries;
    for (i = 0; i < data->count; i++) {
        id = it->id;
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
        it = (DbIdEntry*)&it->values[it->count];
    }
}

void idworldmake_entrypoint_1(GlIdMake *arg0, s32 id, s32 meshId, s32 arg3)
{
    DbId* data;
    DbIdEntry* it;
    s32 i;

    data = _glidmake_entrypoint_1(arg0);
    it = data->entries;
    for (i = 0; i < data->count; i++) {
        if (meshId == it->id) {
            if (id > 100 && id < 200) {
                func_80800000_idworldmake(arg0, it->id, 1, id - 100, arg3);
            } else if (id >= 200 && id < 300) {
                func_80800000_idworldmake(arg0, it->id, 0, id - 200, arg3);
            } else if (id >= 300 && id < 400) {
                func_80800000_idworldmake(arg0, it->id, 3, id - 300, arg3);
            } else if (id >= 400 && id < 500) {
                func_80800000_idworldmake(arg0, it->id, 2, id - 400, arg3);
            } else if (id >= 500 && id < 600) {
                func_80800000_idworldmake(arg0, it->id, 4, id - 500, arg3);
            } else if (id >= 600 && id < 700) {
                func_80800000_idworldmake(arg0, it->id, 2, id - 600, arg3);
            } else if (id >= 800 && id < 900) {
                func_80800000_idworldmake(arg0, it->id, 6, id - 800, arg3);
            } else if (id >= 900 && id < 1000) {
                func_80800000_idworldmake(arg0, it->id, 8, id - 900, arg3);
            } else if (id >= 1000 && id < 1100) {
                func_80800000_idworldmake(arg0, it->id, 7, id - 1000, arg3);
            } else if (id >= 1100 && id < 1200) {
                func_80800000_idworldmake(arg0, it->id, 9, id - 1100, arg3);
            } else if (id >= 1700 && id < 1800) {
                func_80800000_idworldmake(arg0, it->id, 11, id - 1700, arg3);
            } else if (id >= 1800 && id < 1900) {
                func_80800000_idworldmake(arg0, it->id, 12, id - 1800, arg3);
            } else if (id >= 1900 && id < 1999) {
                func_80800000_idworldmake(arg0, it->id, 13, id - 1900, arg3);
            } else if (id >= 700 && id < 800) {
                func_80800000_idworldmake(arg0, it->id, 5, id - 700, arg3);
            } else if (id >= 1200 && id < 1700) {
                func_80800000_idworldmake(arg0, it->id, 10, id - 1200, arg3);
            } else if (id >= 2200 && id < 2300) {
                func_80800000_idworldmake(arg0, it->id, 15, id - 2200, arg3);
            }
        }
        it = (DbIdEntry*)&it->values[it->count];
    }
}

void idworldmake_entrypoint_2(GlIdMake *arg0)
{
    unkStruct800EE530* it;
    unkStruct800EE530* end;

    end = vector_end(D_80127EF0[2]);
    for (it = vector_begin(D_80127EF0[2]); it < end; it++) {
        if (arg0 == it->unk0) {
            D_80800AB0_idworldmake[it->unk6].free(it->unk8);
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
            D_80800AB0_idworldmake[it->unk6].free(it->unk8);
        }
        vector_free(D_80127EF0[2]);
        D_80127EF0[2] = NULL;
    }
}

void idworldmake_entrypoint_4(void) {
}

void idworldmake_entrypoint_5(GlIdMake *arg0, s32 arg1)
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

void idworldmake_entrypoint_6(GlIdMake *arg0, s32 arg1, s32 mask)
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

void idworldmake_entrypoint_7(GlIdMake *arg0, s32 meshId, s32 arg2)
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
