#include "core1/1E32FE0.h"
#include "vector.h"

typedef struct
{
    void* unk0;
    s32 unk4;
} UNKD_8007BF10;

// Allocations the defragmenter may move, reached through their index (a handle); 0 is never used.
UNKD_8007BF10 D_8007BF10[250];
s32 D_8007C6E0;
s32 D_8007C6E4;

void func_8001B4B0(void)
{
    s32 index;

    for (index = 1; index < 0xFA; index++)
    {
        D_8007BF10[index].unk0 = 0;
    }
}

void func_8001B4E8(void) {
    s32 index;

    for (index = 1; index < 0xFA; index++) {
        if (D_8007BF10[index].unk0 != NULL) {
        }
    }
}

void func_8001B50C(void)
{
    D_8007C6E0 = 0;
}

// Defragments the handles' allocations, all of them when full, else the next 19, and fixes the pointers inside the
// moved ones by their type.
void func_8001B518(s32 full) {
    s32 i;
    s32 count;
    void* old;
    void* new;

    if (D_8007C6E0 && !full) {
        return;
    }
    D_8007C6E0 = 1;
    count = full ? 0xFA : 0x14;
    for (i = 1; i < count; i++) {
        if (++D_8007C6E4 >= 0xFA) {
            D_8007C6E4 = 0;
        }
        if (D_8007BF10[D_8007C6E4].unk0 != NULL) {
            old = D_8007BF10[D_8007C6E4].unk0;
            new = defrag(D_8007BF10[D_8007C6E4].unk0);
            D_8007BF10[D_8007C6E4].unk0 = new;
            if (new != old) {
                switch (D_8007BF10[D_8007C6E4].unk4) {
                    case 0:
                        break;
                    case 1:
                        func_800E0040(D_8007BF10[D_8007C6E4].unk0);
                        break;
                    case 3:
                        func_800E0AC0(D_8007BF10[D_8007C6E4].unk0);
                        break;
                    case 5:
                        vector_update_pointers(D_8007BF10[D_8007C6E4].unk0);
                        break;
                }
            }
        }
    }
}

// func_8001B668
s16 handle_alloc(s32 arg0, s32 arg1)
{
    s32 index = 1;
    while (D_8007BF10[index].unk0 != 0)
    {
        index++;
    }
    if (index < 0xFA)
    {
        D_8007BF10[index].unk0 = heap_alloc_sided(arg1, 2);
        D_8007BF10[index].unk4 = arg0;
        func_8001B3A0(D_8007BF10[index].unk0);
        return index;
    }
    return 0;
}

// func_8001B710
void* handle_realloc(s16 arg0, s32 arg1)
{
    D_8007BF10[arg0].unk0 = heap_realloc(D_8007BF10[arg0].unk0, arg1);
    return D_8007BF10[arg0].unk0;
}

// func_8001B754
void handle_free(s16 arg0)
{
    heap_free(D_8007BF10[arg0].unk0);
    D_8007BF10[arg0].unk0 = NULL;
}

// func_8001B798
void* handle_getPointer(s16 arg0)
{
    return D_8007BF10[arg0].unk0;
}

// func_8001B7B8
s32 handle_getSize(s16 arg0) 
{
    return heap_get_allocation_size(D_8007BF10[arg0].unk0);
}

void func_8001B7F0(s16 arg0, u8 arg1, s32 arg2)
{
    rare_memset(D_8007BF10[arg0].unk0, arg1, arg2);
}