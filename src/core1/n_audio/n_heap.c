#include "core1/n_audio/n_heap.h"

// func_80020EC0
void n_alHeapInit(ALHeap* hp, u8* base, s32 len) {
    hp->base = base;
    hp->len = len;
    hp->cur = hp->base;
    hp->count = 0;
}

// func_80020EE4
void* n_alHeapDBAlloc(u8* file, s32 line, ALHeap* hp, s32 num, s32 size) {
    s32 bytes;
    u8* ptr = NULL;

    bytes = (num * size + 15) & ~15;
    if (hp->cur + bytes <= hp->base + hp->len) {
        ptr = hp->cur;
        hp->cur += bytes;
    } else {
    }
    return ptr;
}
