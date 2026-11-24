#include "gc/audiolist.h"

// TU-NOTE: the overlay .data is defined here in C (values taken from the ROM).
u32 D_80800080_gcaudiolist[3] = {0x130456, 0x18001B, 0x0};
u32 D_8080008C_gcaudiolist[3] = {0x130477, 0x18001B, 0x0};
u32 D_80800098_gcaudiolist[4] = {0x130469, 0xA0119, 0x1E001B, 0x200000};
u32 D_808000A8_gcaudiolist[4] = {0x13046A, 0xA0119, 0x1E001B, 0x200000};
u32 D_808000B8_gcaudiolist[3] = {0x13046C, 0x1E001B, 0x200000};
u32 D_808000C4_gcaudiolist[3] = {0x13046B, 0x1E001B, 0x200000};
u32 D_808000D0_gcaudiolist[4] = {0x13069E, 0x165208, 0x1B0020, 0x0};
u32 D_808000E0_gcaudiolist[4] = {0x13069E, 0x165208, 0x1B0020, 0x0};
void* D_808000F0_gcaudiolist[8] = {D_80800080_gcaudiolist, D_8080008C_gcaudiolist, D_80800098_gcaudiolist, D_808000A8_gcaudiolist,
    D_808000B8_gcaudiolist, D_808000C4_gcaudiolist, D_808000D0_gcaudiolist, D_808000E0_gcaudiolist};

void gcaudiolist_entrypoint_0(s32 arg0) {
    func_800C4AF0(NULL, D_808000F0_gcaudiolist[arg0]);
}

void gcaudiolist_entrypoint_1(s32 arg0, s32 arg1) {
    func_800C4B70(arg1);
    func_800C4AF0(NULL, D_808000F0_gcaudiolist[arg0]);
}
