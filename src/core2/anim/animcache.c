#include "core2/anim/animcache.h"

typedef struct {
    /* 0x00 */ s16 handle;
    /* 0x02 */ s16 life;
    /* 0x04 */ s16 alive;
} AnimCacheEntry;

typedef struct {
    /* 0x00 */ AnimCacheEntry* start;
    /* 0x04 */ AnimCacheEntry* end;
} AnimCache;

AnimCacheEntry* animCache_getNextFree(s32* index);
void func_8008BBC0(AnimCacheEntry* start, AnimCacheEntry* end);

// The animation cache pool.
AnimCache D_80126CC0;

// func_8008B610
void animCache_init(void)
{
    D_80126CC0.start = heap_alloc(10 * sizeof(AnimCacheEntry));
    D_80126CC0.end = D_80126CC0.start + 10;
    func_8008BBC0(D_80126CC0.start, D_80126CC0.end);
}

// Free all pooled buffers and the pool itself.
// func_8008B64C
void animCache_free(void)
{
    AnimCacheEntry *entry;
    for (entry = D_80126CC0.start; entry < D_80126CC0.end; entry++) {
        if (entry->alive != 0) {
            if (entry->handle != 0) {
                func_800DFCC0(entry->handle);
                entry->handle = 0;
            }
            entry->alive = 0;
        }
    }
    heap_free(D_80126CC0.start);
    D_80126CC0.end = NULL;
    D_80126CC0.start = NULL;
}

// func_8008B6E0
void animCache_flushStale(void)
{
    AnimCacheEntry* entry;

    for (entry = D_80126CC0.start; entry < D_80126CC0.end; entry++) {
        if (entry->alive && entry->handle && entry->life < 0x3B) {
            func_800DFCC0(entry->handle);
            entry->handle = 0;
        }
    }
}

// func_8008B768
void animCache_flushAll(void)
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

// func_8008B850
void animCache_update(void)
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

// func_8008B8E0
s16 animCache_getNew(void)
{
    s32 index;
    AnimCacheEntry* entry = animCache_getNextFree(&index);

    entry->life = 0;
    entry->handle = 0;
    return index;
}

// func_8008B90C
s32 animCache_inUse(s16 index)
{
    AnimCacheEntry* entry = &D_80126CC0.start[index - 1];

    return (entry->handle) ? TRUE : FALSE;
}

// func_8008B954
void animCache_release(s16 index)
{
    AnimCacheEntry* entry = &D_80126CC0.start[index - 1];

    if (entry->handle) {
        func_800DFCC0(entry->handle);
        entry->handle = 0;
    }
    entry->life = entry->alive = 0;
}

// func_8008B9C4
s32 animCache_getBoneTransformList(s16 index, BoneTransformList** xform)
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

// func_8008BA5C
void animCache_defrag(void)
{
    s32 count = D_80126CC0.end - D_80126CC0.start;

    D_80126CC0.start = defrag(D_80126CC0.start);
    D_80126CC0.end = D_80126CC0.start + count;
}

// func_8008BAC0
AnimCacheEntry* animCache_getNextFree(s32* index)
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

// Clears a range of cache entries.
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

    if (animCache_getBoneTransformList(this->animcache_index[arg1], &xform) == 0) {
        boneTransformList_reset(xform);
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
    return animCache_inUse(this->animcache_index[arg1]);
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

    animCache_getBoneTransformList(this->animcache_index[arg1], &xform);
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

// Samples the animation into one of its two cached BoneTransformLists and cross-fades with the other while the
// blend is under 1.
void func_8008BD94(Animation* this)
{
    if (this->reset == 1 && func_8008BC94(this)) {
        this->unk8 = (this->unk8) ? 0 : 1;
    }
    this->reset = 0;
    if (this->duration < 1.0f && func_8008BCB4(this)) {
        animationfilebin_getBoneTransformList(asset_load(this->index), this->timer, this->unk1E, func_8008BD1C(this));
        boneTransformList_interpolate(func_8008BD1C(this), func_8008BD3C(this), func_8008BD1C(this), this->duration);
    } else {
        animationfilebin_getBoneTransformList(asset_load(this->index), this->timer, this->unk1E, func_8008BD1C(this));
    }
}

// The same sampling with the reset modes 1 and 2 and the hold flag (unk1D)?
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
        animationfilebin_getBoneTransformList(asset_load(this->index), this->timer, this->unk1E, func_8008BD74(this));
        boneTransformList_interpolate(func_8008BD1C(this), func_8008BD3C(this), func_8008BD74(this), this->duration);
    } else {
        animationfilebin_getBoneTransformList(asset_load(this->index), this->timer, this->unk1E, func_8008BD1C(this));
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
	return sizeof(Animation);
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
    animCache_release(this->animcache_index[0]);
    animCache_release(this->animcache_index[1]);
    if (this->triple_buffer == 1) {
        animCache_release(this->animcache_index[2]);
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
    this->animcache_index[0] = animCache_getNew();
    this->animcache_index[1] = animCache_getNew();
    if (this->triple_buffer == 1) {
        this->animcache_index[2] = animCache_getNew();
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

// Builds the bone matrices for AnimMtxList handle id from the animation's current BoneTransformList (func_800AE1E8).
void func_8008C200(s16 arg0, DbSkeleton *arg1, Animation* arg2)
{
    func_800AE1E8(arg0, arg1, func_8008BD1C(arg2));
}

void func_8008C238(s16 arg0, DbSkeleton *arg1, Animation* arg2)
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
