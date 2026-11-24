#include "core1/1E389F0.h"

void func_80020EC0(ALHeap* hp, u8* base, s32 len) {
    hp->base = base;
    hp->len = len;
    hp->cur = hp->base;
    hp->count = 0;
}

void* func_80020EE4(u8* file, s32 line, ALHeap* hp, s32 num, s32 size) {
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
