#ifndef __OVERLAYS_H__
#define __OVERLAYS_H__

#include <ultra64.h>
#include "core1/heap.h"
#include "core2/1E837B0.h"

struct OverlayFields {
    u32 entry_hook[6]; // Holds the instructions of initial jump point for all entrypoints
    u32 unk28;
    u16 overlay_index;
    u16 syscall_index;
    s16 load_index;
    s16 unk32;
    void* text_start;
};

struct OverlayHeader {
    u16 text_size;
    u16 rodata_size;
    u16 data_size;
    s16 bss_size;
    u16 num_entrypoints;
    u16 num_relocs;
    u16 unkC;
    u8 name_length;
    u8 flags;
};

struct Overlay {
    struct OverlayHeader header; // Pulled from the ROM
    struct OverlayFields fields; // Populated at runtime
    u8 data[1]; // Variable length
};

typedef struct {
    union {
        s32 unk0;
        struct {
            s32 pad0_26 : 6;
            s32 unk0_25 : 1;
        };
        struct {
            u32 pad0_31 : 6;
            u32 target : 26;
        };
    };
    s32 unk4;
} Syscall;

void func_800815C0(s32);
void func_800815CC(void);
void func_8008160C(s32);
void func_80081724(void);
void func_80081744(void);
void func_800819B4(Syscall*);
u32* func_80081A90(struct Overlay*);
struct Overlay* func_80081AA4(Syscall*);
s32 func_80081D28(void);
//Return the syscall index of the given syscall entry
s32 func_80081D34(void*);
s32 func_80081D80(s32);

#endif
