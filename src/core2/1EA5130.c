#include "core2/1EA5130.h"

typedef struct {
    s16 unk0;
    Actor *unk4;
} Struct_8012AE70;

extern Struct_8012AE70 D_8012AE70;

void func_800CB840(s32 arg0, Actor *arg1) {
    D_8012AE70.unk0 = arg0;
    D_8012AE70.unk4 = arg1;
}

s16 func_800CB854(s32* arg0) {
    if (arg0 != NULL) {
        *arg0 = D_8012AE70.unk4;
    }
    return D_8012AE70.unk0;
}

void func_800CB870(void) {
    D_8012AE70.unk0 = 0;
    D_8012AE70.unk4 = 0;
}
