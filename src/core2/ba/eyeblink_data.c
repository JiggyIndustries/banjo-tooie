#include "ba/eyeblink_data.h"

Unk80117CC0 D_80117CC0[5] = {{0.3f, 1, 0.1f}, {0.034f, 0, 0.1f}, {0.3f, 1, 0.1f}, {0.034f, 0, 0.1f}, {1.0f, 4, 0.0f}};
Unk80117CC0 D_80117CFC[11] = {{2.0f, 1, 0.1f}, {0.034f, 0, 0.1f}, {5.0f, 1, 0.06f}, {0.034f, 0, 0.06f}, {0.2f,
    1, 0.09f}, {0.034f, 0, 0.09f}, {1.0f, 1, 0.1f}, {0.034f, 0, 0.1f}, {5.0f, 1,
    0.1f}, {0.034f, 0, 0.1f}, {1.0f, 4, 0.0f}};
Unk80117CC0 D_80117D80[4] = {{0.0f, 1, 0.1f}, {0.034f, 0, 0.1f}, {0.0f, 4, 0.0f}, {0.0f, 0, 0.0f}};

s32 func_800908A0(void) {
    return sizeof(BaUnknown20);
}

Unk80117CC0 *func_800908A8(s32 arg0) {
    switch (arg0) {
    case 0:
        return D_80117D80;

    case 1:
        return D_80117CFC;
    
    case 2:
        return D_80117CC0;

    default:
        return NULL;
    }
}

void func_800908F0(PlayerState *self, s32 arg1) {
    self->unk20->unk9 = arg1;
    if (arg1 == 1) {
        func_8009ADF0(self, 4, 0);
    } else {
        func_8009ADF0(self, 4, 1);
    }
}

void func_80090938(PlayerState *self) {
    self->unk20->unk0 = 0;
    self->unk20->unk4 = 0.0f;
    self->unk20->unk8 = 0;
    self->unk20->unk9 = 0;
    func_800908F0(self, 1);

}

void func_8009097C(PlayerState *self, s32 arg1) {
    self->unk20->unk0 = arg1;
    self->unk20->unk8 = 0;
    self->unk20->unk4 = func_800908A8(arg1)->unk0;
    func_800908F0(self, 2);
}

void func_800909CC(PlayerState *self) {
    func_8009097C(self, 1);
}

void func_800909EC(PlayerState *self) {
    func_8009097C(self, 0);
}

void func_80090A0C(PlayerState *self) {
    func_8009097C(self, 2);
}

void func_80090A2C(PlayerState *self) {
    func_800908F0(self, 1);
}

void func_80090A4C(PlayerState *self) {
    f32 dt;
    Unk80117CC0 *entry;

    dt = time_getDelta();
    while (0.0f < dt) {
        self->unk20->unk4 -= dt;
        if (0.0f < self->unk20->unk4) {
            return;
        }
        dt = mlAbsF(self->unk20->unk4);
        entry = &func_800908A8(self->unk20->unk0)[self->unk20->unk8];
        func_800950FC(self, entry->unk4, entry->unk8);
        entry++;
        if (entry->unk4 == 4) {
            if (entry->unk0 == 0.0f) {
                func_800908F0(self, 1);
                return;
            }
            entry = func_800908A8(self->unk20->unk0);
            self->unk20->unk8 = 0;
        } else {
            self->unk20->unk8++;
        }
        self->unk20->unk4 = entry->unk0;
    }
}
