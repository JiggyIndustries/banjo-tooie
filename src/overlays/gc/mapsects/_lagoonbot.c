#include "gc/mapsects_lagoonbot.h"

MapSectsSection D_80800230_gcmapsects_lagoonbot[4] = {{{8e+03f, -6.7e+03f, 3e+02f}, {5226.0f, -7059.0f, -3.86e+03f}, {9383.0f, -5327.0f,
    2928.0f}, 7500, ASSET_72E_MODEL_JRL_SEA_BOTTOM_SECTION_1_OPA, 0}, {{1.43e+04f, -6.3e+03f, -4.6e+03f}, {12131.0f, -7777.0f,
    -8084.0f}, {14841.0f, -5135.0f, -246.0f}, 7500, ASSET_72F_MODEL_JRL_SEA_BOTTOM_SECTION_2_OPA, 0}, {{8.5e+03f, -8e+03f,
    -8.2e+03f}, {2.57e+03f, -1.15e+04f, -12886.0f}, {12131.0f, -5047.0f, -3.86e+03f},
    7500, ASSET_731_MODEL_JRL_SEA_BOTTOM_SECTION_3_OPA, 0}, {{1.22e+04f, -3.8e+03f, 5.5e+03f}, {6062.0f, -5877.0f, -246.0f},
    {16887.0f, -329.0f, 11196.0f}, -1425, ASSET_732_MODEL_JRL_SEA_BOTTOM_SECTION_4_OPA, ASSET_738_MODEL_JRL_SEA_BOTTOM_SECTION_4_XLU}};
s16 D_808002E0_gcmapsects_lagoonbot[3][2] = {{0, 2}, {2, 1}, {1, 3}};
s16 D_808002EC_gcmapsects_lagoonbot[4] = {2, 3, 0, 1};
f32 D_808002F4_gcmapsects_lagoonbot[3] = {-9044.0f, 5982.0f, -3273.0f};

void gcmapsects_lagoonbot_entrypoint_0(void) {
    s32 i;

    _gcmapsects_entrypoint_10(4);
    for (i = 0; i < 4; i++) {
        _gcmapsects_entrypoint_0(D_80800230_gcmapsects_lagoonbot[i].unk26, D_80800230_gcmapsects_lagoonbot[i].unk28,
            D_80800230_gcmapsects_lagoonbot[i].unk0, D_80800230_gcmapsects_lagoonbot[i].unkC,
            D_80800230_gcmapsects_lagoonbot[i].unk18, D_80800230_gcmapsects_lagoonbot[i].unk24);
    }
    for (i = 0; i < sizeof(D_808002E0_gcmapsects_lagoonbot) / sizeof(D_808002E0_gcmapsects_lagoonbot[0]); i++) {
        _gcmapsects_entrypoint_3(D_808002E0_gcmapsects_lagoonbot[i][0], D_808002E0_gcmapsects_lagoonbot[i][1]);
    }
    for (i = 0; i < 4; i++) {
        _gcmapsects_entrypoint_1(D_808002EC_gcmapsects_lagoonbot[i], 0);
        _gcmapsects_entrypoint_2(D_808002EC_gcmapsects_lagoonbot[i], 0);
    }
    _gcmapsects_entrypoint_12(_gcmapsects_lagoonbot_entrypoint_1);
    _gcmapsects_entrypoint_14(2);
}

void gcmapsects_lagoonbot_entrypoint_1(MapSects* arg0) {
    f32 position[3];
    f32 rotation[3];

    viewport_getPositionAndRotation(position, rotation);
    rotation[0] = ml_absNormalizeAngle_f(rotation[0]);
    rotation[1] = ml_normalizeAngle_f(rotation[1]);
    if (arg0->unk7E) {
        if (((position[1] < 8000.0f) && (rotation[0] < -20.0f)) || ((position[1] < 6000.0f) && (rotation[0] < 0.0f))) {
            arg0->unk7E = FALSE;
        }
    }
    if (arg0->unk7E) {
        if ((position[1] < 4000.0f) && (0.0f <= rotation[0])) {
            arg0->unk7E = func_800E3E8C(D_808002F4_gcmapsects_lagoonbot, 982.0f);
        }
    }
}
