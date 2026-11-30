#include "core2/mesheffect.h"
#include "core2/meshtween.h"
#include "core2/worldeffect.h"
#include "id/bounce.h"
#include "id/flame.h"
#include "id/flasha.h"
#include "id/glow.h"
#include "id/glowa.h"
#include "id/light.h"
#include "id/scroll.h"
#include "id/water.h"
#include "id/wave.h"
#include "id/wibble.h"

struct MeshEffect {
    /* 0x00 */ struct GlIdMake* idMake;
    /* 0x04 */ s16 kind; // index into sMeshEffectFuncs
    /* 0x06 */ s16 meshId;
    /* 0x08 */ u8 state[sizeof(unkStruct800ECD60)]; // the largest state, 0xA0 on the N64
};

typedef struct {
    /* 0x00 */ IdInitFunc init;
    /* 0x04 */ IdApplyFunc apply; // each frame the actor is drawn
    /* 0x08 */ IdFreeFunc free;
    /* 0x0C */ IdFreeFunc afterDefrag; // fixes the state's pointers after a defrag
} MeshEffectFuncs;

typedef struct {
    /* 0x00 */ FreeList* unk0;
    /* 0x04 */ Vector* unk4;
} Unk80136ED0;

// The freelist of per-actor mesh effect records (unk0), indexed by actor->unk90: the model's GlIdMake and a vector
// of effects.
Unk80136ED0 D_80136ED0;
Unk80132ED0 *D_80136ED8;


// D_80124440
MeshEffectFuncs sMeshEffectFuncs[11] = {
    {(IdInitFunc) _idlight_entrypoint_2, (IdApplyFunc) _idlight_entrypoint_3, (IdFreeFunc) _idlight_entrypoint_1, NULL},
    {(IdInitFunc) _idscroll_entrypoint_2, (IdApplyFunc) _idscroll_entrypoint_3, (IdFreeFunc) _idscroll_entrypoint_1, NULL},
    {(IdInitFunc) func_800EDB20, (IdApplyFunc) func_800EE108, (IdFreeFunc) func_800EDAF4, NULL},
    {(IdInitFunc) _idwater_entrypoint_3, (IdApplyFunc) _idwater_entrypoint_4, (IdFreeFunc) _idwater_entrypoint_2, NULL},
    {(IdInitFunc) _idglow_entrypoint_2, (IdApplyFunc) _idglow_entrypoint_3, (IdFreeFunc) _idglow_entrypoint_1, NULL},
    {(IdInitFunc) _idwave_entrypoint_2, (IdApplyFunc) _idwave_entrypoint_3, (IdFreeFunc) _idwave_entrypoint_1, NULL},
    {(IdInitFunc) _idglowa_entrypoint_3, (IdApplyFunc) _idglowa_entrypoint_4, (IdFreeFunc) _idglowa_entrypoint_2, NULL},
    {(IdInitFunc) _idflasha_entrypoint_3, (IdApplyFunc) _idflasha_entrypoint_4, (IdFreeFunc) _idflasha_entrypoint_2, NULL},
    {(IdInitFunc) _idwibble_entrypoint_2, (IdApplyFunc) _idwibble_entrypoint_3, (IdFreeFunc) _idwibble_entrypoint_1, NULL},
    {(IdInitFunc) _idflame_entrypoint_3, (IdApplyFunc) _idflame_entrypoint_4, (IdFreeFunc) _idflame_entrypoint_2, NULL},
    {(IdInitFunc) _idbounce_entrypoint_4, (IdApplyFunc) _idbounce_entrypoint_5, (IdFreeFunc) _idbounce_entrypoint_3, (IdFreeFunc) func_800EE55C}
};

void func_80105C20(void)
{
    D_80136ED0.unk0 = freelist_new(sizeof(Unk80136ED0Entry), 0);
}

void func_80105C48(void)
{
    s32 count;
    s32 i;

    count = freelist_capacity(D_80136ED0.unk0);
    for (i = 1; i < count; i++) {
        if (freelist_is_element_alive(D_80136ED0.unk0, i)) {
            func_801060E4(i);
        }
    }
    freelist_free(D_80136ED0.unk0);
    D_80136ED0.unk0 = NULL;
}

void func_80105CD0(void)
{
    s32 count;
    s32 i;
    Unk80136ED0Entry* entry;
    MeshEffect* end;
    MeshEffect* it;

    if (D_80136ED0.unk0 != NULL) {
        count = freelist_capacity(D_80136ED0.unk0);
        for (i = 1; i < count; i++) {
            if (freelist_is_element_alive(D_80136ED0.unk0, i)) {
                entry = freelist_at(D_80136ED0.unk0, i);
                func_801063EC(i, defrag(entry->unk0));
                entry->unk4 = vector_defrag(entry->unk4);
                end = vector_end(entry->unk4);
                for (it = vector_begin(entry->unk4); it < end; it++) {
                    if (sMeshEffectFuncs[it->kind].afterDefrag != NULL) {
                        sMeshEffectFuncs[it->kind].afterDefrag(it->state);
                    }
                }
            }
        }
        D_80136ED0.unk0 = freelist_defrag(D_80136ED0.unk0);
        D_80136ED0.unk4 = NULL;
    }
}

void func_80105DFC(Actor* actor)
{
    DbId* ids;
    DbIdEntry* mesh;
    Unk80136ED0Entry* entry;
    s32 index;
    s32 i;

    index = 0;
    if (actor->unk90 == 0) {
        entry = freelist_next(&D_80136ED0.unk0, &index);
        actor->unk90 = index;
        entry->unk0 = _glidmake_entrypoint_5(actor->unk0->unk14, NULL);
        if (entry->unk0 == NULL) {
            freelist_erase(D_80136ED0.unk0, index);
            actor->unk90 = 0;
            return;
        }
        entry->unk4 = vector_new(sizeof(MeshEffect), 0);
        ids = _glidmake_entrypoint_1(entry->unk0);
        mesh = ids->entries;
        for (i = 0; i < ids->count; i++) {
            if (mesh->id >= 101 && mesh->id < 200) {
                meshEffect_add(actor, mesh->id, 1, mesh->id - 100, 0);
            } else if (mesh->id >= 200 && mesh->id < 300) {
                meshEffect_add(actor, mesh->id, 0, mesh->id - 200, 0);
            } else if (mesh->id >= 300 && mesh->id < 400) {
                meshEffect_add(actor, mesh->id, 3, mesh->id - 300, 0);
            } else if (mesh->id >= 400 && mesh->id < 500) {
                meshEffect_add(actor, mesh->id, 2, mesh->id - 400, 0);
            } else if (mesh->id >= 500 && mesh->id < 600) {
                meshEffect_add(actor, mesh->id, 4, mesh->id - 500, 0);
            } else if (mesh->id >= 600 && mesh->id < 700) {
                meshEffect_add(actor, mesh->id, 2, mesh->id - 600, 0);
            } else if (mesh->id >= 700 && mesh->id < 800) {
                meshEffect_add(actor, mesh->id, 5, mesh->id - 700, 0);
            } else if (mesh->id >= 800 && mesh->id < 900) {
                meshEffect_add(actor, mesh->id, 6, mesh->id - 800, 0);
            } else if (mesh->id >= 900 && mesh->id < 1000) {
                meshEffect_add(actor, mesh->id, 7, mesh->id - 900, 0);
            } else if (mesh->id >= 1200 && mesh->id < 1700) {
                meshEffect_add(actor, mesh->id, 8, mesh->id - 1200, 0);
            } else if (mesh->id >= 1700 && mesh->id < 1800) {
                meshEffect_add(actor, mesh->id, 10, mesh->id - 1700, 0);
            } else if (mesh->id >= 1900 && mesh->id < 2000) {
                meshEffect_add(actor, mesh->id, 9, mesh->id - 1900, 0);
            }
            mesh = (DbIdEntry*)&mesh->values[mesh->count];
        }
    }
}

void func_801060E4(s16 index)
{
    Unk80136ED0Entry* entry;

    entry = freelist_at(D_80136ED0.unk0, index);
    vector_free(entry->unk4);
    _glidmake_entrypoint_4(entry->unk0);
    freelist_erase(D_80136ED0.unk0, index);
}

void func_80106138(Actor* actor)
{
    Unk80136ED0Entry* entry;
    MeshEffect* end;
    MeshEffect* it;

    entry = func_801063C0(actor);
    end = vector_end(entry->unk4);
    for (it = vector_begin(entry->unk4); it < end; it++) {
        sMeshEffectFuncs[it->kind].free(it->state);
    }
    func_801060E4(actor->unk90);
    actor->unk90 = 0;
}

void func_801061D8(Actor* actor)
{
    Unk80136ED0Entry* entry;
    ModelBin *model;
    MeshEffect* end;
    MeshEffect* it;

    entry = func_801063C0(actor);
    model = func_80103AA0(actor->unk0);
    if (model != NULL) {
        func_800D62E4(actor->unk0->unk14);
        _glid_entrypoint_5(entry->unk0, actor_getCurrentVertexList(actor, model));
        if (actor->unk70_24) {
            _glid_entrypoint_6(entry->unk0, func_80103D00(actor, model));
        }
        if (actor->unk7C_12 && !actor->unk74_22) {
            end = vector_end(entry->unk4);
            D_80136ED0.unk4 = entry->unk4;
            for (it = vector_begin(entry->unk4); it < end; it++) {
                sMeshEffectFuncs[it->kind].apply(it->state, it->idMake, it->meshId);
            }
        }
    } else if (actor->unk70_3) {
        actor_freeModel(actor);
    }
}

Unk80132ED0 *func_80106314(void)
{
    return D_80136ED8;
}

// func_80106320
MeshEffect* meshEffect_add(Actor* actor, s32 meshId, s32 kind, s32 arg3, s32 arg4)
{
    Unk80136ED0Entry* entry;
    MeshEffect* elem;

    entry = func_801063C0(actor);
    elem = vector_push_back(&entry->unk4);
    elem->kind = kind;
    elem->idMake = entry->unk0;
    elem->meshId = meshId;
    D_80136ED8 = actor->unk0;
    sMeshEffectFuncs[elem->kind].init(elem->state, arg3, elem->idMake, elem->meshId, 4);
    return elem;
}

Unk80136ED0Entry* func_801063C0(Actor* actor)
{
    return freelist_at(D_80136ED0.unk0, actor->unk90);
}

void func_801063EC(s16 index, GlIdMake* model)
{
    Unk80136ED0Entry* entry;
    MeshEffect* it;
    MeshEffect* end;

    entry = freelist_at(D_80136ED0.unk0, index);
    if (model != entry->unk0) {
        end = vector_end(entry->unk4);
        for (it = vector_begin(entry->unk4); it < end; it++) {
            it->idMake = model;
        }
        entry->unk0 = model;
    }
}

void func_8010647C(Actor* actor, GlIdMake *arg1)
{
    func_801063EC(actor->unk90, arg1);
}

void* func_8010649C(Actor* actor, s32 id)
{
    MeshEffect* it;
    MeshEffect* end;
    Unk80136ED0Entry* entry;

    entry = func_801063C0(actor);
    end = vector_end(entry->unk4);
    for (it = vector_begin(entry->unk4); it < end; it++) {
        if (it->kind == 2 && id == it->meshId) {
            return it->state;
        }
    }
    return NULL;
}

IdFlasha *func_80106520(s32 id)
{
    MeshEffect* it;
    MeshEffect* end;
    MeshEffect* begin;

    end = vector_end(D_80136ED0.unk4);
    begin = vector_begin(D_80136ED0.unk4);
    for (it = begin; it < end; it++) {
        if (it->kind == 7 && id == it->meshId) {
            return (IdFlasha *) it->state;
        }
    }
    return NULL;
}

GlIdMake *func_801065A4(Actor* actor)
{
    if (actor->unk90 != 0) {
        return func_801063C0(actor)->unk0;
    }
    return 0;
}
