#include "core2/1EEE680.h"

s32 func_80114D90() 
{
    return 0x8;
}

void func_80114D98(PlayerState* self, s32 arg1) {
    if (arg1 == 0 || arg1 == 1) {
        self->ncUnk8->unk4[arg1] = 1;
        self->ncUnk8->unk0[arg1]++;
    }
}

void func_80114DD8(PlayerState* self) {
    if (self->ncUnk8->unk4[0] == 0) {
        if (self->ncUnk8->unk0[0] >= 5) {
            func_80112E50(self, -5.0f, 2);
        }
        self->ncUnk8->unk0[0] = 0;
    }
    if (self->ncUnk8->unk4[1] == 0) {
        if (self->ncUnk8->unk0[1] >= 5) {
            func_80112E50(self, 5.0f, 2);
        }
        self->ncUnk8->unk0[1] = 0;
    }
    self->ncUnk8->unk4[1] = 0;
    self->ncUnk8->unk4[0] = self->ncUnk8->unk4[1];
}
