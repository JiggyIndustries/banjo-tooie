#include "core2/1E7BAB0.h"

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
} BaUnknownB4Entry;

BaUnknownB4Entry D_80119270[44] = {{292, 1, 1}, {185, 1, 1}, {196, 1, 1}, {241, 2, 1}, {231, 1, 1}, {392, 0, 0}, {386,
    0, 0}, {356, 0, 0}, {357, 0, 0}, {358, 0, 0}, {253, 0, 0}, {254, 0, 0}, {284,
    0, 0}, {285, 0, 0}, {228, 0, 0}, {379, 0, 0}, {229, 0, 0}, {380, 0, 0}, {381,
    0, 0}, {387, 0, 0}, {291, 0, 0}, {272, 1, 1}, {252, 1, 1}, {9, 0, 0}, {8, 0,
    0}, {25, 0, 0}, {176, 0, 0}, {389, 0, 0}, {336, 2, 1}, {184, 1, 1}, {199, 1,
    1}, {214, 1, 1}, {423, 1, 1}, {424, 1, 1}, {425, 1, 1}, {274, 1, 1}, {256, 1,
    1}, {295, 1, 1}, {296, 1, 1}, {310, 1, 1}, {-1, 2, 1}, {0, 0, 0}, {0, 0, 0},
    {0, 0, 0}};

s32 func_800A21C0(void) 
{
    return 0x14;
}

void func_800A21C8(PlayerState* self)
{
    s32 map;
    s32 i;
    BaUnknownB4Entry* entry;

    map = map_getCurrent();
    for (i = 0; D_80119270[i].map != -1; i++) {
        if (map == D_80119270[i].map) {
            break;
        }
    }
    entry = &D_80119270[i];
    self->unkB4->unk0 = entry->unk2;
    self->unkB4->unk1 = entry->unk3;
    if (entry->map == -1) {
        if (func_800C8C18() > 0) {
            self->unkB4->unk0 = 2;
            self->unkB4->unk1 = 0;
        }
    }
    if (self->unkB4->unk0 >= 3) {
        self->unkB4->unk0 = 2;
    }
    func_800A25DC(self, self->unkB4->unk0);
}

void func_800A22A8(PlayerState* arg0)
{
    func_800A25DC(arg0,0);
}

void func_800A22C8(s32 arg0[3], s32 arg1[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0[i] = (arg0[i] * arg1[i]) / 256;
    }
}

void func_800A2314(PlayerState* self, s32 arg1[3])
{
    s32 color[3];

    func_800C87B8(color);
    func_800A22C8(color, arg1);
    func_800B38A8(self->unkB4->unk4, color);
}

void func_800A235C(PlayerState* self)
{
    f32 pos[3];
    f32 sp80[3];
    f32 sp7C;
    s32 count;
    s32 color[3];
    Unk800B3310Entry* sp68;
    Unk800B3310Entry* sp64;
    f32 sp58[3];
    s32 sp4C[3];
    s32 i;
    s32 target[3];

    func_800A1F0C(self, color);
    func_800A2314(self, color);
    sp7C = func_80092B8C(self, sp80);
    player_getCoords(self, pos);
    ml_vec3f_add(sp80, pos);
    count = func_800B3494(self->unkB4->unk4, sp80, sp7C);
    func_800B37A4(self->unkB4->unk4, &sp68, &sp64);
    if (count < self->unkB4->unk0 && self->unkB4->unk1) {
        func_800C8960(sp4C, sp58);
        func_800A22C8(sp4C, color);
        count += func_800B36C0(self->unkB4->unk4, sp58, sp4C, (count != 0) ? sp68->unk18 : 500.0f);
    }
    if (count != 0) {
        ml_vec3i_copy(target, sp68->unkC);
        ml_vec3i_copy(sp68->unkC, self->unkB4->unk8);
        for (i = 0; i < 3; i++) {
            if (sp68->unkC[i] < target[i]) {
                sp68->unkC[i] += 40;
                if (target[i] < sp68->unkC[i]) {
                    sp68->unkC[i] = target[i];
                }
            } else if (target[i] < sp68->unkC[i]) {
                sp68->unkC[i] -= 40;
                if (sp68->unkC[i] < target[i]) {
                    sp68->unkC[i] = target[i];
                }
            }
        }
        ml_vec3i_copy(self->unkB4->unk8, sp68->unkC);
    }
}

void func_800A2534(PlayerState* self)
{
    self->unkB4->unk3 = 0;
}

void func_800A2540(PlayerState* self, s32 arg1)
{
    s32 color[3];

    if (!func_800A25D0(self)) {
        func_800A1F0C(self, color);
        modelRender_setEnvColor(color[0], color[1], color[2], arg1);
        return;
    }
    if (!self->unkB4->unk3) {
        func_800A235C(self);
        self->unkB4->unk3 = 1;
    }
    func_800DF660(1, 0, self->unkB4->unk4, arg1);
}

s32 func_800A25D0(PlayerState* self)
{
    return self->unkB4->unk2;
}

void func_800A25DC(PlayerState* self, s32 arg1)
{
    if (arg1) {
        self->unkB4->unk2 = 1;
    } else {
        self->unkB4->unk2 = 0;
    }
    if (self->unkB4->unk2) {
        if (self->unkB4->unk4 == NULL) {
            self->unkB4->unk4 = func_800B3310(self->unkB4->unk0);
        }
    } else if (self->unkB4->unk4 != NULL) {
        func_800B3370(self->unkB4->unk4);
        self->unkB4->unk4 = NULL;
    }
}

void func_800A266C(PlayerState* self)
{
    if (self->unkB4->unk4 != NULL) {
        self->unkB4->unk4 = func_800B38E8(self->unkB4->unk4);
    }
}
