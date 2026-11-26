#include "core2/1E8D2C0.h"

Unk800B42FCEntry *func_800B39D0(Unk800B42FC* pool, s32 index)
{
    return (Unk800B42FCEntry *) ((u8*)pool + index * pool->unk0 + 4);
}

void func_800B39E8(Unk800B42FC* pool)
{
    Unk800B42FCEntry* node;

    pool->unk4.unk2 = 0;
    node = &pool->unk4;
    if (pool->unk2 != 0) {
        node->unk0 = 1;
        node = func_800B39D0(pool, node->unk0);
        node->unk0 = 0;
        node->unk2 = pool->unk2 - 1;
    } else {
        pool->unk4.unk0 = 0;
    }
}

void func_800B3A40(Unk800B42FC* pool, Unk800B42FCEntry* prev, s32 index, s32 count)
{
    Unk800B42FCEntry* node;
    Unk800B42FCEntry* next;

    node = func_800B39D0(pool, index);
    if (prev->unk0 == index + count) {
        next = func_800B39D0(pool, prev->unk0);
        node->unk0 = next->unk0;
        node->unk2 = next->unk2 + count;
    } else {
        node->unk0 = prev->unk0;
        node->unk2 = count;
    }
    if (func_800B39D0(pool, index - prev->unk2) == prev) {
        prev->unk2 += node->unk2;
        prev->unk0 = node->unk0;
    } else {
        prev->unk0 = index;
    }
}

void func_800B3B08(Unk800B42FC* pool, s32 index, s32 count)
{
    Unk800B42FCEntry* node;
    s32 end;

    end = index + count;
    for (node = &pool->unk4; node->unk0 != 0; node = func_800B39D0(pool, node->unk0)) {
        if (node->unk0 >= end) {
            break;
        }
    }
    func_800B3A40(pool, node, index, count);
}

void func_800B3B8C(Unk800B42FC* pool, Unk800B42FCEntry* node, Unk800B42FCEntry* prev, s32 count)
{
    Unk800B42FCEntry* rest;

    prev->unk0 += count;
    rest = func_800B39D0(pool, prev->unk0);
    rest->unk0 = node->unk0;
    rest->unk2 = node->unk2 - count;
}

Unk800B42FCEntry *func_800B3BDC(Unk800B42FC* pool, Unk800B42FCEntry* prev)
{
    Unk800B42FCEntry* node;

    node = func_800B39D0(pool, prev->unk0);
    if (node->unk2 == 1) {
        prev->unk0 = node->unk0;
    } else {
        func_800B3B8C(pool, node, prev, 1);
    }
    return node;
}

Unk800B42FCEntry* func_800B3C40(Unk800B42FC** poolp, s32 index, s32 count)
{
    Unk800B42FC* pool;
    s32 oldCount;
    s32 newCount;
    Unk800B42FCEntry* node;
    Unk800B42FCEntry* prev;

    pool = *poolp;
    oldCount = pool->unk2;
    newCount = oldCount + count;
    pool = heap_realloc(pool, pool->unk0 * newCount + 4);
    pool->unk2 = newCount;
    *poolp = pool;
    prev = func_800B39D0(pool, index);
    prev->unk0 = oldCount;
    node = func_800B39D0(pool, prev->unk0);
    node->unk0 = 0;
    node->unk2 = count;
    return prev;
}

void* func_800B3CDC(Unk800B42FC** poolp, Unk800B42FCEntry* handle)
{
    Unk800B42FC* pool;
    Unk800B42FCEntry* node;
    Unk800B42FCEntry* ret;
    s32 end;
    s32 need;
    s32 last;
    s32 start;
    Unk800B42FCEntry *dst;
    Unk800B42FCEntry *src;

    pool = *poolp;
    ret = NULL;
    node = &pool->unk4;
    if (pool->unk4.unk0 == 0) {
        node = func_800B3C40(poolp, 0, 10);
        pool = *poolp;
    }
    if (handle->unk0 == 0) {
        handle->unk0 = node->unk0;
        ret = func_800B3BDC(pool, node);
    } else {
        end = handle->unk0 + handle->unk2;
        for (; node->unk0 != 0; node = func_800B39D0(pool, node->unk0)) {
            if (node->unk0 == end) {
                break;
            }
        }
        if (node->unk0 != 0) {
            ret = func_800B3BDC(pool, node);
        } else {
            need = handle->unk2 + 1;
            start = handle->unk0;
            last = 0;
            for (node = &pool->unk4; node->unk0 != 0; node = ret) {
                ret = func_800B39D0(pool, node->unk0);
                if (ret->unk2 >= need) {
                    break;
                }
                last = node->unk0;
            }
            if (ret == NULL || ret->unk2 < need) {
                node = func_800B3C40(poolp, last, need + 5);
                pool = *poolp;
            }
            dst = func_800B39D0(pool, node->unk0);
            src = func_800B39D0(pool, handle->unk0);
            handle->unk0 = node->unk0;
            func_800B3B8C(pool, dst, node, handle->unk2);
            aligned4_memcpy(dst, src, handle->unk2 * pool->unk0);
            ret = func_800B3BDC(pool, node);
            func_800B3B08(pool, start, handle->unk2);
        }
    }
    handle->unk2++;
    return ret;
}

void func_800B3EDC(Unk800B42FC** poolp, s32 arg1)
{
    Unk800B42FC* pool;
    Unk800B42FCEntry* node;
    Unk800B42FCEntry* prev;
    s32 index;
    s32 shrink;
    s32 count;

    pool = *poolp;
    index = 0;
    prev = NULL;
    node = &pool->unk4;
    if (pool->unk4.unk0 != 0) {
        do {
            prev = node;
            index = node->unk0;
            node = func_800B39D0(pool, node->unk0);
        } while (node->unk0 != 0);
    }
    if (node->unk2 + index == pool->unk2 && node->unk2 >= arg1) {
        shrink = (arg1 > 0) ? arg1 : node->unk2;
        count = pool->unk2 - shrink;
        if (arg1 == 0 || arg1 == node->unk2) {
            prev->unk0 = 0;
        } else {
            node->unk2 = node->unk2 - arg1;
        }
        pool = heap_realloc(pool, pool->unk0 * count + 4);
        pool->unk2 = count;
        *poolp = pool;
    }
}

void func_800B3FD0(Unk800B42FC** poolp, Unk800B42FCEntry* handle, s32 index)
{
    Unk800B42FC* pool;
    s32 done;
    Unk800B42FCEntry* node;
    s32 last;
    s32 count;
    Unk800B42FCEntry *dst;

    pool = *poolp;
    done = FALSE;
    if (index == 0) {
        node = &pool->unk4;
        last = 0;
        while (node->unk0 != 0) {
            if (node->unk2 + last == handle->unk0) {
                func_800B3B08(pool, handle->unk0, 1);
                handle->unk0++;
                done = TRUE;
                break;
            }
            last = node->unk0;
            node = func_800B39D0(pool, node->unk0);
        }
    }
    if (!done) {
        count = handle->unk2 - index - 1;
        if (count > 0) {
            dst = func_800B39D0(pool, handle->unk0 + index);
            aligned4_memcpy(dst, func_800B39D0(pool, handle->unk0 + index + 1), pool->unk0 * count);
        }
        func_800B3B08(pool, handle->unk0 + handle->unk2 - 1, 1);
    }
    func_800B3EDC(poolp, 10);
    handle->unk2--;
    if (handle->unk2 == 0) {
        handle->unk0 = 0;
    }
}

s32 func_800B4134(Unk800B42FC** poolp, Unk800B42FCEntry* handle)
{
    Unk800B42FC* pool;
    Unk800B42FCEntry* node;
    Unk800B42FCEntry* prev;
    s32 last;
    s32 size;

    pool = *poolp;
    prev = NULL;
    last = 0;
    node = &pool->unk4;
    while (node->unk0 != 0) {
        if (node->unk2 + last == handle->unk0) {
            prev->unk0 = node->unk0;
            size = node->unk2;
            aligned4_memcpy(node, func_800B39D0(pool, handle->unk0), handle->unk2 * pool->unk0);
            handle->unk0 = last;
            func_800B3B08(pool, handle->unk0 + handle->unk2, size);
            return TRUE;
        }
        prev = node;
        last = node->unk0;
        node = func_800B39D0(pool, node->unk0);
    }
    return FALSE;
}

void func_800B422C(Unk800B42FC** poolp, Unk800B42FCEntry* handle)
{
    Unk800B42FC* pool;
    s32 start;

    pool = *poolp;
    start = handle->unk0;
    if (start != 0) {
        func_800B3B08(pool, start, handle->unk2);
        func_800B3EDC(poolp, 10);
        handle->unk0 = handle->unk2 = 0;
    }
}

void func_800B4290(Unk800B42FCEntry* handle)
{
    handle->unk0 = handle->unk2 = 0;
}

void* func_800B42A0(Unk800B42FC* pool, Unk800B42FCEntry* handle)
{
    return (handle->unk0 != 0) ? func_800B39D0(pool, handle->unk0) : NULL;
}

void func_800B42DC(Unk800B42FC *arg0)
{
    heap_free(arg0);
}

Unk800B42FC* func_800B42FC(s32 size, s32 count)
{
    Unk800B42FC* pool;

    count++;
    pool = heap_alloc(size * count + 4);
    pool->unk0 = size;
    pool->unk2 = count;
    func_800B39E8(pool);
    return pool;
}

void func_800B4354(Unk800B42FC** poolp)
{
    func_800B3EDC(poolp, 0);
}

s32 func_800B4374(Unk800B42FC* pool)
{
    return pool->unk4.unk0;
}
