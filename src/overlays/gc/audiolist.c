#include "gc/audiolist.h"

s16 D_80800080_gcaudiolist[6] = {19, 1110, 24, 27, 0, 0};
s16 D_8080008C_gcaudiolist[6] = {19, 1143, 24, 27, 0, 0};
s16 D_80800098_gcaudiolist[8] = {19, 1129, 10, 281, 30, 27, 32, 0};
s16 D_808000A8_gcaudiolist[8] = {19, 1130, 10, 281, 30, 27, 32, 0};
s16 D_808000B8_gcaudiolist[6] = {19, 1132, 30, 27, 32, 0};
s16 D_808000C4_gcaudiolist[6] = {19, 1131, 30, 27, 32, 0};
s16 D_808000D0_gcaudiolist[8] = {19, 1694, 22, 21000, 27, 32, 0, 0};
s16 D_808000E0_gcaudiolist[8] = {19, 1694, 22, 21000, 27, 32, 0, 0};
s16* D_808000F0_gcaudiolist[8] = {D_80800080_gcaudiolist, D_8080008C_gcaudiolist, D_80800098_gcaudiolist, D_808000A8_gcaudiolist,
    D_808000B8_gcaudiolist, D_808000C4_gcaudiolist, D_808000D0_gcaudiolist, D_808000E0_gcaudiolist};

void gcaudiolist_entrypoint_0(s32 arg0) {
    sfx_playCommandList(NULL, D_808000F0_gcaudiolist[arg0]);
}

void gcaudiolist_entrypoint_1(s32 arg0, s32 arg1) {
    func_800C4B70(arg1);
    sfx_playCommandList(NULL, D_808000F0_gcaudiolist[arg0]);
}
