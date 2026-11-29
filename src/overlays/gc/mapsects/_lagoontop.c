#include "gc/mapsects_lagoontop.h"

MapSectsSection D_80800630_gcmapsects_lagoontop[5] = {{{-9e+03f, 9e+03f, -8e+03f}, {-17203.0f, 5.2e+03f, -1.43e+04f}, {2632.0f, 1.195e+04f,
    361.0f}, -1, ASSET_727_MODEL_JRL_JOLLY_ROGERS_LAGOON_TOWN_OPA, 0}, {{-9e+03f, 9e+03f, -9.2e+03f}, {-12523.0f, 8.6e+03f, -1.25e+04f},
    {-5.4e+03f, 1.05e+04f, -5.9e+03f}, -1, ASSET_734_MODEL_JRL_JOLLY_ROGERS_LAGOON_TOWN_BUILDINGS, 0}, {{-9e+03f, 2e+03f, -3.2e+03f},
    {-12654.0f, -5.4e+02f, -5457.0f}, {-6872.0f, 5.2e+03f, -134.0f}, 7500, ASSET_728_MODEL_JRL_JOLLY_ROGERS_LAGOON_SECTION_3_OPA,
    0}, {{-5.5e+03f, 1.2e+03f, -7.1e+03f}, {-7229.0f, 895.0f, -8981.0f}, {-3359.0f,
    1694.0f, -5101.0f}, 7500, ASSET_72B_MODEL_JRL_JOLLY_ROGERS_LAGOON_SECTION_4_OPA, 0}, {{-5.4e+03f, -1.2e+03f, 1.2e+03f}, {-7253.0f,
    -1.84e+03f, -517.0f}, {-4243.0f, -115.0f, 3.7e+03f}, 7500, ASSET_72C_MODEL_JRL_JOLLY_ROGERS_LAGOON_SECTION_5_OPA, 0}};
s16 D_8080070C_gcmapsects_lagoontop[4][2] = {{1, 0}, {0, 2}, {2, 4}, {2, 3}};
s16 D_8080071C_gcmapsects_lagoontop[2] = {3, 4};
f32 D_80800720_gcmapsects_lagoontop[3] = {-9044.0f, 5.05e+03f, -3273.0f};
f32 D_8080072C_gcmapsects_lagoontop[3] = {-9044.0f, 5.15e+03f, -3273.0f};
f32 D_80800738_gcmapsects_lagoontop[3] = {-6767.0f, -5.2e+02f, -103.0f};
f32 D_80800744_gcmapsects_lagoontop[3] = {-9044.0f, 5982.0f, -3273.0f};

void gcmapsects_lagoontop_entrypoint_0(void) {
    s32 i;

    _gcmapsects_entrypoint_10(5);
    for (i = 0; i < 5; i++) {
        _gcmapsects_entrypoint_0(D_80800630_gcmapsects_lagoontop[i].unk26, D_80800630_gcmapsects_lagoontop[i].unk28,
            D_80800630_gcmapsects_lagoontop[i].unk0, D_80800630_gcmapsects_lagoontop[i].unkC,
            D_80800630_gcmapsects_lagoontop[i].unk18, D_80800630_gcmapsects_lagoontop[i].unk24);
    }
    for (i = 0; i < sizeof(D_8080070C_gcmapsects_lagoontop) / sizeof(D_8080070C_gcmapsects_lagoontop[0]); i++) {
        _gcmapsects_entrypoint_3(D_8080070C_gcmapsects_lagoontop[i][0], D_8080070C_gcmapsects_lagoontop[i][1]);
    }
    for (i = 0; i < 2; i++) {
        _gcmapsects_entrypoint_1(D_8080071C_gcmapsects_lagoontop[i], 0);
        _gcmapsects_entrypoint_2(D_8080071C_gcmapsects_lagoontop[i], 0);
    }
    _gcmapsects_entrypoint_12(_gcmapsects_lagoontop_entrypoint_1);
}

void gcmapsects_lagoontop_entrypoint_1(MapSects* arg0) {
    f32 position[3];
    f32 rotation[3];
    s32 pad;

    viewport_getPositionAndRotation(position, rotation);
    rotation[0] = ml_absNormalizeAngle_f(rotation[0]);
    rotation[1] = ml_normalizeAngle_f(rotation[1]);
    if (arg0->unk68[1].unk4C_31) {
        if (position[1] < 5100.0f) {
            arg0->unk68[1].unk4C_31 = FALSE;
            arg0->unk68[1].unk4C_30 = FALSE;
        }
        if ((-5800.0f < position[2]) && (95.0f < rotation[1]) && (rotation[1] < 240.0f)) {
            arg0->unk68[1].unk4C_31 = FALSE;
            arg0->unk68[1].unk4C_30 = FALSE;
        }
    }
    if (arg0->unk68[0].unk4C_31) {
        if ((position[1] < 4200.0f) && (rotation[0] < 0.0f)) {
            arg0->unk68[0].unk4C_31 = FALSE;
        } else if ((position[1] < 5050.0f) && !func_800E3E8C(D_80800720_gcmapsects_lagoontop, 1250.0f)) {
            arg0->unk68[0].unk4C_31 = FALSE;
            arg0->unk68[0].unk4C_30 = FALSE;
        }
    }
    if (arg0->unk68[4].unk4C_31) {
        if (4300.0f < position[1]) {
            arg0->unk68[4].unk4C_31 = FALSE;
            arg0->unk68[4].unk4C_30 = FALSE;
        }
    }
    if (arg0->unk68[2].unk4C_31) {
        if ((0.0f < position[2]) && (160.0f < rotation[1]) && (rotation[1] < 320.0f)) {
            arg0->unk68[2].unk4C_31 = FALSE;
            arg0->unk68[2].unk4C_30 = FALSE;
        } else if ((5150.0f < position[1]) && !func_800E3E8C(D_8080072C_gcmapsects_lagoontop, 1000.0f)) {
            arg0->unk68[2].unk4C_31 = FALSE;
            arg0->unk68[2].unk4C_30 = FALSE;
        } else if ((-4700.0f < position[0]) && (position[1] < 10000.0f)) {
            arg0->unk68[2].unk4C_31 = FALSE;
            arg0->unk68[2].unk4C_30 = FALSE;
        }
    }
    if (arg0->unk68[4].unk4C_31) {
        if (4000.0f < position[2]) {
            if ((90.0f < rotation[1]) && (rotation[1] < 270.0f)) {
                arg0->unk68[4].unk4C_31 = FALSE;
                arg0->unk68[4].unk4C_30 = FALSE;
            }
        } else if (!arg0->unk68[4].unk4C_30 && !func_800E3E8C(D_80800738_gcmapsects_lagoontop, 450.0f)) {
            arg0->unk68[4].unk4C_31 = FALSE;
            arg0->unk68[4].unk4C_30 = FALSE;
        }
    }
    if (arg0->unk7E) {
        if (((position[1] < 8000.0f) && (rotation[0] < -20.0f)) || ((position[1] < 6000.0f) && (rotation[0] < 0.0f))) {
            arg0->unk7E = FALSE;
        }
    }
    if (arg0->unk7E) {
        if ((position[1] < 4000.0f) && (0.0f <= rotation[0])) {
            arg0->unk7E = func_800E3E8C(D_80800744_gcmapsects_lagoontop, 982.0f);
        }
    }
    if (arg0->unk68[0].unk4C_30) {
        arg0->unk68[1].unk4C_30 = TRUE;
    }
}
