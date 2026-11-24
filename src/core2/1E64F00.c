#include "core2/1E64F00.h"

typedef struct {
    /* 0x00 */ s16 handle;
    /* 0x02 */ s16 life;
    /* 0x04 */ s16 alive;
} AnimCacheEntry;

typedef struct {
    /* 0x00 */ AnimCacheEntry* start;
    /* 0x04 */ AnimCacheEntry* end;
} AnimCache;

AnimCacheEntry* func_8008BAC0(s32* index);
void func_8008BBC0(AnimCacheEntry* start, AnimCacheEntry* end);

typedef struct {
    s16 handle, ttl, used;
} LocalEntry;
typedef struct {
    LocalEntry *start, *end;
} LocalPool;
typedef union {
    LocalPool p;
    u32 a[2];
    s32 s;
} Pool80126CC0;

AnimCache D_80126CC0;

void func_8008B610(void)
{
    D_80126CC0.start = heap_alloc(10 * sizeof(AnimCacheEntry));
    D_80126CC0.end = D_80126CC0.start + 10;
    func_8008BBC0(D_80126CC0.start, D_80126CC0.end);
}

// Free all pooled buffers and the pool itself.
void func_8008B64C(void)
{
    s16 *entry;
    for (entry = (s16 *) (*(Pool80126CC0 *)&D_80126CC0).a[0]; entry < (s16 *) (*(Pool80126CC0 *)&D_80126CC0).a[1]; entry += 3) {
        if (entry[2] != 0) {
            if (entry[0] != 0) {
                func_800DFCC0(entry[0]);
                entry[0] = 0;
            }
            entry[2] = 0;
        }
    }
    heap_free((void *) (*(Pool80126CC0 *)&D_80126CC0).a[0]);
    (*(Pool80126CC0 *)&D_80126CC0).a[1] = 0;
    (*(Pool80126CC0 *)&D_80126CC0).a[0] = 0;
}

void func_8008B6E0(void)
{
    AnimCacheEntry* entry;

    for (entry = D_80126CC0.start; entry < D_80126CC0.end; entry++) {
        if (entry->alive && entry->handle && entry->life < 0x3B) {
            func_800DFCC0(entry->handle);
            entry->handle = 0;
        }
    }
}

void func_8008B768(void)
{
    AnimCacheEntry* entry;
    s32 count = 0;

    for (entry = D_80126CC0.start; entry < D_80126CC0.end; entry++) {
        if (entry->alive) {
            entry->life = 0;
            func_800DFCC0(entry->handle);
            entry->handle = 0;
            count = (entry - D_80126CC0.start) + 1;
        }
    }
    if (count < 10) {
        count = 10;
    }
    D_80126CC0.start = heap_realloc(D_80126CC0.start, count * sizeof(AnimCacheEntry));
    D_80126CC0.end = D_80126CC0.start + count;
}

void func_8008B850(void)
{
    AnimCacheEntry* entry;

    for (entry = D_80126CC0.start; entry < D_80126CC0.end; entry++) {
        if (!entry->alive) {
            continue;
        }
        if (entry->handle && --entry->life <= 0) {
            func_800DFCC0(entry->handle);
            entry->handle = 0;
        }
    }
}

s16 func_8008B8E0(void)
{
    s32 index;
    AnimCacheEntry* entry = func_8008BAC0(&index);

    entry->life = 0;
    entry->handle = 0;
    return index;
}

s32 func_8008B90C(s16 index)
{
    AnimCacheEntry* entry = &D_80126CC0.start[index - 1];

    return (entry->handle) ? TRUE : FALSE;
}

void func_8008B954(s16 index)
{
    AnimCacheEntry* entry = &D_80126CC0.start[index - 1];

    if (entry->handle) {
        func_800DFCC0(entry->handle);
        entry->handle = 0;
    }
    entry->life = entry->alive = 0;
}

s32 func_8008B9C4(s16 index, BoneTransformList** xform)
{
    AnimCacheEntry* entry = &D_80126CC0.start[index - 1];

    entry->life = 0x3C;
    if (entry->handle) {
        *xform = func_800DFCE8(entry->handle);
        return FALSE;
    } else {
        entry->handle = func_800DFD10();
        *xform = func_800DFCE8(entry->handle);
        return TRUE;
    }
}

void func_8008BA5C(void)
{
    s32 count = D_80126CC0.end - D_80126CC0.start;

    D_80126CC0.start = defrag(D_80126CC0.start);
    D_80126CC0.end = D_80126CC0.start + count;
}

AnimCacheEntry* func_8008BAC0(s32* index)
{
    AnimCacheEntry* entry;
    s32 count;
    s32 new_count;

    for (entry = D_80126CC0.start; entry < D_80126CC0.end; entry++) {
        if (!entry->alive) {
            break;
        }
    }
    if (entry == D_80126CC0.end) {
        count = D_80126CC0.end - D_80126CC0.start;
        new_count = count + 10;
        D_80126CC0.start = heap_realloc(D_80126CC0.start, new_count * sizeof(AnimCacheEntry));
        D_80126CC0.end = D_80126CC0.start + new_count;
        entry = D_80126CC0.start + count;
        func_8008BBC0(entry, D_80126CC0.end);
    }
    entry->alive = TRUE;
    *index = (entry - D_80126CC0.start) + 1;
    return entry;
}

void func_8008BBC0(AnimCacheEntry* start, AnimCacheEntry* end)
{
    AnimCacheEntry* entry;

    for (entry = start; entry < end; entry++) {
        entry->handle = 0;
        entry->life = entry->alive = 0;
    }
}

void func_8008BBF0(Animation* this, s32 arg1)
{
    BoneTransformList* xform;

    if (func_8008B9C4(this->animcache_index[arg1], &xform) == 0) {
        func_800DFAD0(xform);
    }
}

void func_8008BC2C(Animation* this)
{
    func_8008BBF0(this, this->unk8);
}

void func_8008BC4C(Animation* arg0)
{
    func_8008BBF0(arg0,0x2);
}

s32 func_8008BC6C(Animation* this, s32 arg1)
{
    return func_8008B90C(this->animcache_index[arg1]);
}

s32 func_8008BC94(Animation* this)
{
    return func_8008BC6C(this, this->unk8);
}

s32 func_8008BCB4(Animation* this)
{
    return func_8008BC6C(this, (this->unk8 != 0) ? 0 : 1);
}

BoneTransformList* func_8008BCEC(Animation* this, s32 arg1)
{
    BoneTransformList* xform;

    func_8008B9C4(this->animcache_index[arg1], &xform);
    return xform;
}

BoneTransformList* func_8008BD1C(Animation* this)
{
    return func_8008BCEC(this, this->unk8);
}

BoneTransformList* func_8008BD3C(Animation* this)
{
    return func_8008BCEC(this, (this->unk8 != 0) ? 0 : 1);
}

BoneTransformList* func_8008BD74(Animation* arg0)
{
    return func_8008BCEC(arg0,0x2);
}

void func_8008BD94(Animation* this)
{
    if (this->reset == 1 && func_8008BC94(this)) {
        this->unk8 = (this->unk8) ? 0 : 1;
    }
    this->reset = 0;
    if (this->duration < 1.0f && func_8008BCB4(this)) {
        func_800E0170(asset_load(this->index), this->timer, this->unk1E, func_8008BD1C(this));
        func_800DFD64(func_8008BD1C(this), func_8008BD3C(this), func_8008BD1C(this), this->duration);
    } else {
        func_800E0170(asset_load(this->index), this->timer, this->unk1E, func_8008BD1C(this));
    }
}

void func_8008BEB4(Animation* this)
{
    if (this->reset == 1 && this->unk1D == 0) {
        if (func_8008BC94(this)) {
            this->unk8 = (this->unk8) ? 0 : 1;
            func_8008BC4C(this);
        }
    } else if (this->reset == 2) {
        func_8008BC2C(this);
    }
    this->reset = 0;
    if ((this->duration < 1.0f || this->unk1A) && func_8008BCB4(this) && !this->unk1D) {
        this->unk1A = 0;
        func_800E0170(asset_load(this->index), this->timer, this->unk1E, func_8008BD74(this));
        func_800DFD64(func_8008BD1C(this), func_8008BD3C(this), func_8008BD74(this), this->duration);
    } else {
        func_800E0170(asset_load(this->index), this->timer, this->unk1E, func_8008BD1C(this));
        if (this->unk1D && this->index) {
            this->unk1D = 0;
        }
    }
}

void func_8008C038(Animation* this)
{
    if (this->triple_buffer == 1) {
        func_8008BEB4(this);
    } else {
        func_8008BD94(this);
    }
    if (this->matrices) {
        this->matrices(func_8008BD1C(this), this->unk4);
    }
}

void func_8008C0AC(Animation* this)
{
    this->reset = 1;
}

s32 func_8008C0B8(void)
{
	return 0x20;
}

s32 func_8008C0C0(Animation* this)
{
    return this->index;
}

f32 func_8008C0C8(Animation* this)
{
    return this->timer;
}

f32 func_8008C0D0(Animation* this)
{
    return this->duration;
}

void func_8008C0D8(Animation* this)
{
    func_8008B954(this->animcache_index[0]);
    func_8008B954(this->animcache_index[1]);
    if (this->triple_buffer == 1) {
        func_8008B954(this->animcache_index[2]);
    }
}

void func_8008C124(Animation* this, s32 triple_buffer)
{
    this->triple_buffer = triple_buffer;
    func_8008C1B8(this, 0);
    func_8008C1C0(this, 0.0f);
    func_8008C1E4(this, 1.0f);
    func_8008C1D4(this, NULL);
    this->reset = 0;
    this->unk1D = 1;
    this->unk1A = 0;
    this->unk8 = 0;
    this->animcache_index[0] = func_8008B8E0();
    this->animcache_index[1] = func_8008B8E0();
    if (this->triple_buffer == 1) {
        this->animcache_index[2] = func_8008B8E0();
    }
}

void func_8008C1B8(Animation* this, s32 index)
{
    this->index = index;
}

void func_8008C1C0(Animation* this, f32 timer)
{
    this->timer = timer;
}

void func_8008C1CC(Animation* this, s32 arg1)
{
    this->unk1E = arg1;
}

void func_8008C1D4(Animation* this, void (*matrices)(BoneTransformList*, s32))
{
    this->matrices = matrices;
}

void func_8008C1DC(Animation* this, s32 arg1)
{
    this->unk4 = arg1;
}

void func_8008C1E4(Animation* this, f32 duration)
{
    this->duration = duration;
}

void func_8008C1F0(Animation* this, s32 arg1)
{
    this->unk1A = 1;
}

void func_8008C200(s16 arg0, void* arg1, Animation* arg2)
{
    func_800AE1E8(arg0, arg1, func_8008BD1C(arg2));
}

void func_8008C238(s16 arg0, void* arg1, Animation* arg2)
{
    func_800AE290(arg0, arg1, func_8008BD1C(arg2));
}

void func_8008C270(Animation* this)
{
    this->reset = 2;
}

BoneTransformList* func_8008C27C(Animation* this)
{
    return func_8008BD1C(this);
}
