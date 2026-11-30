#include "id/world.h"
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

IdApplyFunc D_808002C0_idworld[16] = {
    (IdApplyFunc) _idlight_entrypoint_3,
    (IdApplyFunc) _idscroll_entrypoint_3,
    (IdApplyFunc) func_800EE108,
    (IdApplyFunc) _idwater_entrypoint_4,
    (IdApplyFunc) _idglow_entrypoint_3,
    (IdApplyFunc) _idwave_entrypoint_3,
    (IdApplyFunc) _idglowa_entrypoint_4,
    (IdApplyFunc) _idflash_entrypoint_3,
    (IdApplyFunc) _idflasha_entrypoint_4,
    (IdApplyFunc) func_800EC9E0,
    (IdApplyFunc) _idwibble_entrypoint_3,
    (IdApplyFunc) _idbounce_entrypoint_5,
    (IdApplyFunc) _idtwinkle_entrypoint_5,
    (IdApplyFunc) _idflame_entrypoint_4,
    (IdApplyFunc) _idtwinklea_entrypoint_2,
    (IdApplyFunc) _idtwinklecolour_entrypoint_5
};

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

IdGlowa *idworld_entrypoint_0(s32 arg0)
{
    unkStruct800EE530* it;

    it = func_80800000_idworld(arg0, 6);
    return (it != NULL) ? (IdGlowa *) it->unk8 : NULL;
}

IdFlasha *idworld_entrypoint_1(s32 arg0)
{
    unkStruct800EE530* it;

    it = func_80800000_idworld(arg0, 8);
    return (it != NULL) ? (IdFlasha *) it->unk8 : NULL;
}

IdTwinkle *idworld_entrypoint_2(s32 arg0)
{
    unkStruct800EE530* it;

    it = func_80800000_idworld(arg0, 0xC);
    return (it != NULL) ? (IdTwinkle *) it->unk8 : NULL;
}

unkStruct800ECD60 *idworld_entrypoint_3(s32 arg0)
{
    unkStruct800EE530* it;

    it = func_80800000_idworld(arg0, 2);
    return (it != NULL) ? (unkStruct800ECD60 *) it->unk8 : NULL;
}

IdWibble *idworld_entrypoint_4(struct GlIdMake *arg0, s32 arg1)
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
            return (IdWibble *) it->unk8;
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
            D_808002C0_idworld[it->unk6](it->unk8, it->unk0, it->unk4);
        }
    }
}
