#include "core2/actorspline.h"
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

FreeList* D_80136EC0;
u8 D_80136EC4[0x4];
u8 D_80136EC8[0x8];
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

void func_80105410(void) {
	D_80136EC0 = freelist_new(0x48, 8);
}

void func_80105438(void)
{
    freelist_free(D_80136EC0);
}

void func_8010545C(void)
{
    if(D_80136EC0)
    {
       D_80136EC0 = freelist_defrag(D_80136EC0);
    }
}

Unk80105494 *func_80105494(Actor* arg0) {
    if (arg0->unk7C_0 == 0) {
        return NULL;
    }
    return freelist_at(D_80136EC0, arg0->unk7C_0);
}

s32 func_801054D4(Actor* actor)
{
    Unk80105494* record;
    s32 ret;

    record = func_80105494(actor);
    ret = func_800D8588(actor, func_800D7DE8(actor), 0x19, 0x19);
    if (record->unk18_31) {
        func_8010B990(actor, 0x6000);
    }
    if (record->unk24_5 && func_80105A5C(actor)) {
        actor_mark_delete(actor);
    }
    return ret;
}

Unk80105494* func_8010556C(Actor* actor)
{
    s32 index;
    Unk80105494* record;

    index = 0;
    record = freelist_next(&D_80136EC0, &index);
    actor->unk7C_0 = index;
    rare_memset(record, 0, sizeof(Unk80105494));
    record->path_index = -1;
    record->unk28_29 = 7;
    record->unk18_31 = 0;
    record->speed = 100.0f;
    record->unk18_30 = func_800E6A00();
    record->unk24_5 = 0;
    return record;
}

void func_80105634(Actor* actor)
{
    if (actor->unk7C_0) {
        freelist_erase(D_80136EC0, actor->unk7C_0);
        actor->unk7C_0 = 0;
        actor->unk74_4 = 0;
    }
}

s32 func_8010568C(Actor* actor, s32 arg1)
{
    Unk80105494* record;

    record = func_80105494(actor);
    if (record == NULL || record->path_index == -1) {
        if (arg1) {
            actor_mark_delete(actor);
        }
        return FALSE;
    }
    return TRUE;
}

void func_801056EC(Actor* actor, f32 arg1)
{
    Unk80105494* record;

    record = func_80105494(actor);
    record->unk10 = record->path_t;
    record->path_t = arg1;
    func_800D86F0(record->path_index, arg1, actor->position);
}

void func_8010573C(Actor* actor, f32 arg1)
{
    f32 sp3C[3];
    f32 sp30[3];
    Unk80105494* record;
    s32 flags;

    record = func_80105494(actor);
    flags = func_800D7DE8(actor);
    record->unk10 = record->path_t;
    record->path_t = arg1;
    func_800D86F0(record->path_index, arg1, actor->position);
    func_800C810C(func_800D7520(record->path_index), record->path_t, sp3C, sp30);
    if (flags & 0x100) {
        if (sp30[1] >= 180.0f) {
            actor->unk54 = sp30[1] - 180.0f;
        } else {
            actor->unk54 = sp30[1] + 180.0f;
        }
    }
    if (flags & 0x200) {
        actor->unk50 = 360.0f - sp30[0];
    }
    actor->rotation[1] = actor->unk54;
    actor->rotation[0] = actor->unk50;
}

void func_80105834(Actor* arg0)
{
    func_801054D4(arg0);
}

void func_80105854(Actor* actor)
{
    func_801054D4(actor);
    if (func_80105A5C(actor)) {
        actor_mark_delete(actor);
    }
}

void func_8010588C(Actor* actor)
{
    actor_disableCollision(actor);
    actor->unk0->unk28_10 = 1;
    func_801054D4(actor);
}

void func_801058C4(Actor* actor, s32 arg1, f32 arg2, u32 arg3)
{
    Unk80105494* record;

    record = func_80105494(actor);
    if (record == NULL) {
        record = func_8010556C(actor);
    }
    if (arg1 != -1) {
        record->path_index = arg1;
    }
    if (arg3) {
        func_800D8648(record->path_index, actor->position);
    }
    record->path_t = 0.0f;
    record->unk10 = 0.0f;
    record->speed = arg2;
    actor->unk74_4 = 1;
    record->unk0_0 = 1;
    record->unk28_29 = 0;
}

s32 func_80105998(Actor* actor, f32 arg1)
{
    Unk80105494* record;
    f32 cur;
    f32 prev;

    record = func_80105494(actor);
    cur = record->path_t;
    prev = record->unk10;
    if (prev == cur) {
        return FALSE;
    }
    return (prev < cur) ? (prev <= arg1 && arg1 < cur) : (prev <= arg1 || arg1 < cur);
}

s32 func_80105A5C(Actor* actor)
{
    Unk80105494* record;

    record = func_80105494(actor);
    return record->path_t == 1.0f;
}

void func_80105A9C(Actor* actor, f32 arg1)
{
    Unk80105494* record;

    record = func_80105494(actor);
    record->speed = arg1;
}

f32 func_80105AC4(Actor* actor)
{
    Unk80105494* record;

    record = func_80105494(actor);
    return record->speed;
}

f32 func_80105AE8(Actor* actor)
{
    Unk80105494* record;

    record = func_80105494(actor);
    return record->path_t;
}

f32 func_80105B0C(Actor* actor, f32 arg1)
{
    f32 sp34[3];
    f32 sp28[3];
    Unk80105494* record;
    s32 flags;
    f32 ret;

    record = func_80105494(actor);
    flags = func_800D7DE8(actor);
    func_800C810C(func_800D7520(record->path_index), record->path_t, sp34, sp28);
    if (flags & 0x100) {
        if (sp28[1] >= 180.0f) {
            ret = sp28[1] - 180.0f;
        } else {
            ret = sp28[1] + 180.0f;
        }
        return ret;
    }
    return sp28[1];
}

void func_80105BAC(Actor* actor)
{
    Unk80105494* record;

    record = func_80105494(actor);
    if (record != NULL) {
        record->unk18_31 = 1;
    }
}

void func_80105BE0(Actor* actor, s32 arg1)
{
    Unk80105494* record;

    record = func_80105494(actor);
    if (record != NULL) {
        record->unk24_5 = arg1;
    }
}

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
