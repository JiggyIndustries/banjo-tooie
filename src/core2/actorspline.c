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

FreeList* D_80136EC0;
u8 D_80136EC4[0x4];
u8 D_80136EC8[0x8];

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
