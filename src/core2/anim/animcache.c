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
