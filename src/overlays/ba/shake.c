#include "ba/shake.h"

BaShakeInfo D_80800100_bashake[5] = {{5.0f, 0.4f, 0.3f}, {15.0f, 0.65f, 0.35f}, {25.0f, 0.85f, 0.45f}, {45.0f, 1.0f,
    0.7f}, {6e+01f, 1.0f, 0.8f}};
BaShakeScale D_8080013C_bashake[6] = {{0.5f, 0.25f}, {0.6f, 0.4f}, {0.7f, 0.6f}, {0.85f, 0.9f}, {0.95f, 1.2f}, {0.0f, 0.0f}};

void bashake_entrypoint_0(PlayerState *self, s32 arg1, s32 arg2) {
    f32 pos[3];

    player_getCoords(self, pos);
    func_800E1610(0, D_80800100_bashake[arg1].unk0, D_8080013C_bashake[arg2].unk0, pos);
    _bamotor_entrypoint_1(self, D_80800100_bashake[arg1].unk4, D_80800100_bashake[arg1].unk8, D_8080013C_bashake[arg2].unk4);
}

void bashake_entrypoint_1(PlayerState *self, s32 arg1, s32 arg2) {
    f32 pos[3];

    player_getCoords(self, pos);
    func_800E1610(0, D_80800100_bashake[arg1].unk0, D_8080013C_bashake[arg2].unk0, pos);
}
