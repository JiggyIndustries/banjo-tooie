#include "gc/dialogDll.h"

void gcdialogDll_entrypoint_0(DialogDll* arg0) {
    s32 i;

    arg0->unk100 = 0;
    for (i = 0; i < 2; i++) {
        arg0->unk104[i] = 0;
        arg0->unk114[i] = 0;
        arg0->unk120[i] = 0;
        arg0->unk116[i] = 0;
        arg0->unk118[i] = -1;
        arg0->unk10C[i] = 0;
        arg0->unk11C[i].unk0_7 = 0;
        arg0->unk11C[i].unk0_5 = 0;
    }
    for (i = 0; i < 4; i++) {
        arg0->unk184[i].unk0 = -1;
        arg0->unk184[i].unk2 = 0;
        arg0->unk184[i].unk10 = 0;
        arg0->unk184[i].unk14 = 0;
        arg0->unk184[i].unk18 = 0;
        arg0->unk184[i].unk1C = 0;
        arg0->unk184[i].unk20 = 0;
        arg0->unk184[i].unk24 = 0;
        ml_vec3f_clear(arg0->unk184[i].unk4);
    }
    arg0->unk15C = 0;
    arg0->unk15A = arg0->unk15E_5 = 0;
    arg0->unk15F_6 = arg0->unk15F_4 = arg0->unk15F_2 = arg0->unk15F_0 = 0;
    arg0->unk15D = arg0->unk15E_7 = 0;
    arg0->unk15E_6 = 1;
    arg0->unk160 = -1;
    arg0->unk161_4 = arg0->unk161_0 = 0;
    arg0->unk162 = -1;
    arg0->unk164 = -1;
    arg0->unk168 = 0;
    arg0->unk170 = 0;
    arg0->unk174 = 0;
    arg0->unk178 = 0;
    arg0->unk166 = 0xC;
    arg0->unk159 = 0;
    arg0->unk158 = -1;
    arg0->unk15E_3 = 1;
    arg0->unk180 = 1;
}
