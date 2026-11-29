#include "gc/mapsects_lagoonmid.h"

MapSectsSection D_80800230_gcmapsects_lagoonmid[4] = {{{-4.4e+03f, -3.5e+03f, 8.2e+03f}, {-13567.0f, -5.91e+03f, 3.7e+03f}, {2.2e+03f,
    -1e+02f, 14731.0f}, 7500, ASSET_72A_MODEL_JRL_ATLANTIS_SECTION_1_OPA, 0}, {{3.5e+03f, -5.6e+03f, 2.6e+03f}, {-397.0f,
    -7843.0f, -2428.0f}, {6558.0f, -3053.0f, 7587.0f}, 7500, ASSET_730_MODEL_JRL_ATLANTIS_SECTION_2_OPA, 0}, {{3.5e+03f,
    -6e+03f, 1.02e+04f}, {1806.0f, -6485.0f, 7554.0f}, {4588.0f, -4579.0f, 12675.0f},
    7500, ASSET_72D_MODEL_JRL_ATLANTIS_SECTION_3_OPA, 0}, {{-1.69e+04f, -8e+02f, 9.4e+03f}, {-19355.0f, -3666.0f, 7359.0f},
    {-11455.0f, 1631.0f, 11719.0f}, -160, ASSET_733_MODEL_JRL_ATLANTIS_SECTION_4_OPA, ASSET_737_MODEL_JRL_ATLANTIS_SECTION_4_XLU}};
s16 D_808002E0_gcmapsects_lagoonmid[3][2] = {{0, 2}, {0, 3}, {2, 1}};
s16 D_808002EC_gcmapsects_lagoonmid[4] = {0, 3, 1, 2};
f32 D_808002F4_gcmapsects_lagoonmid[3] = {-9044.0f, 5982.0f, -3273.0f};

void gcmapsects_lagoonmid_entrypoint_0(void) {
    s32 i;

    _gcmapsects_entrypoint_10(4);
    for (i = 0; i < 4; i++) {
        _gcmapsects_entrypoint_0(D_80800230_gcmapsects_lagoonmid[i].unk26, D_80800230_gcmapsects_lagoonmid[i].unk28,
            D_80800230_gcmapsects_lagoonmid[i].unk0, D_80800230_gcmapsects_lagoonmid[i].unkC,
            D_80800230_gcmapsects_lagoonmid[i].unk18, D_80800230_gcmapsects_lagoonmid[i].unk24);
    }
    for (i = 0; i < sizeof(D_808002E0_gcmapsects_lagoonmid) / sizeof(D_808002E0_gcmapsects_lagoonmid[0]); i++) {
        _gcmapsects_entrypoint_3(D_808002E0_gcmapsects_lagoonmid[i][0], D_808002E0_gcmapsects_lagoonmid[i][1]);
    }
    for (i = 0; i < 4; i++) {
        _gcmapsects_entrypoint_1(D_808002EC_gcmapsects_lagoonmid[i], 0);
        _gcmapsects_entrypoint_2(D_808002EC_gcmapsects_lagoonmid[i], 0);
    }
    _gcmapsects_entrypoint_12(_gcmapsects_lagoonmid_entrypoint_1);
    _gcmapsects_entrypoint_14(2);
}

void gcmapsects_lagoonmid_entrypoint_1(MapSects* arg0) {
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
            arg0->unk7E = func_800E3E8C(D_808002F4_gcmapsects_lagoonmid, 982.0f);
        }
    }
}
