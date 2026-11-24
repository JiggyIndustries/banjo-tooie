#include "memory.h"

// __heap_align
s32 func_8001BD30(s32 size) {
    s32 misalign = size & 0xf;
    return(misalign) ? (size - misalign + 0x10) : size;
}

s32 func_8001BD50(f32 ratio) {
    s32 largest;

    heap_largest_free(&largest);
    return largest < heap_bytes_free() * ratio;
}

void* func_8001BDAC(s32* size, s32 n) {
    struct EmptyHeapBlock* block;

    block = LAST_BLOCK();
    while (n != 0) {
        block = block->prev_free;
        if (block == FIRST_BLOCK()) {
            return NULL;
        }
        n--;
    }
    *size = GET_BLOCK_MEM_SIZE(&block->header);
    return GET_BLOCK_CONTENTS(block);
}

struct HeapHeader* func_8001BE94(s32 size) {
    struct HeapHeader* block;
    u32 aligned;

    block = LAST_BLOCK()->header.prev;
    aligned = func_8001BD30(size > 0 ? size : 1);
    while ((GET_BLOCK_MEM_SIZE(block) < aligned || block->state != HEAP_BLOCK_STATE_EMPTY) && block->prev != (struct HeapHeader*)D_8007E990) {
        block = block->prev;
    }
    if (block->state != HEAP_BLOCK_STATE_EMPTY) {
        return NULL;
    }
    if (GET_BLOCK_MEM_SIZE(block) < aligned) {
        return NULL;
    }
    return block;
}

struct EmptyHeapBlock* func_8001BF80(s32 size) {
    struct EmptyHeapBlock* block;
    u32 aligned;

    block = FIRST_BLOCK()->next_free;
    aligned = func_8001BD30(size > 0 ? size : 1);
    while (GET_BLOCK_MEM_SIZE(&block->header) < aligned && block->next_free != LAST_BLOCK()) {
        block = block->next_free;
    }
    return (GET_BLOCK_MEM_SIZE(&block->header) < aligned) ? NULL : block;
}

s32 func_8001C070(s32 size) {
    return func_8001BF80(size) ? TRUE : FALSE;
}

struct HeapHeader* func_8001C0A0(s32 size) {
    struct HeapHeader* block;
    u32 aligned;

    block = FIRST_BLOCK()->header.next;
    aligned = func_8001BD30(size > 0 ? size : 1);
    while ((GET_BLOCK_MEM_SIZE(block) < aligned || block->state != HEAP_BLOCK_STATE_EMPTY) && block->next != &LAST_BLOCK()->header) {
        block = block->next;
    }
    if (block->state != HEAP_BLOCK_STATE_EMPTY) {
        return NULL;
    }
    if (GET_BLOCK_MEM_SIZE(block) < aligned) {
        return NULL;
    }
    return block;
}
