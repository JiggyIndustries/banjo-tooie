#include "in/drv_fx.h"

void func_80800000_indrv_fx(Unk80132ED0 *actor, s32 bone, f32 scale, s32 count, s16 *descriptor);

s16 D_808005B0_indrv_fx[44] = {
    29, ASSET_9B8_SPRITE_PROP_UNKNOWN, 25, 4, 9, 27, -5, -5, 45, 19, 33, 14, 0, 10, 22, 1040, 38, -568, -418, -417, 427, 405,
    347, 34, 0, 0, 852, 852, 21, 40, 46, 43, 209, 222, 47, 23, 25, 25, 0, 0, 0, 238, 0, 0
};
s16 D_80800608_indrv_fx[32] = {
    29, ASSET_9CA_SPRITE_SMOKE_3, 25, 5, 8, 27, -700, 27, 45, 53, 124, 14, 9, 19, 32, 22876, 18026, 36, 202, 253, 42, 0,
    258, 279, 473, 22, 512, 21, 0, 179, 0, 0
};
s16 D_80800648_indrv_fx[30] = {
    29, ASSET_9CA_SPRITE_SMOKE_3, 25, 5, 8, 27, -20, 20, 45, 73, 174, 14, 0, 8, 32, 22876, 18026, 36, 202, 253, 42, 0,
    53, 179, 230, 21, 0, 179, 0, 0
};
s16 D_80800684_indrv_fx[48] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 25, 3, 13, 27, 32, 120, 44, 0, 89, 0, 0, 83, 0, 14, 19, 126, 32, 2559, 317, 38, -33,
    -45, -23, 0, 0, 51, 36, 309, 509, 21, 0, 174, 42, 0, 84, 355, 432, 47, 10, 20, 0, 46, 64, 0,
    238, 0
};
s16 D_808006E4_indrv_fx[30] = {
    29, ASSET_9CA_SPRITE_SMOKE_3, 25, 5, 8, 27, -300, 107, 45, 53, 124, 14, 9, 19, 32, 22876, 18026, 36, 381, 509, 42,
    0, 258, 535, 601, 21, 0, 179, 0, 0
};
s16 D_80800720_indrv_fx[48] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 25, 3, 13, 27, 50, 180, 44, 0, 89, 0, 0, 83, 0, 14, 19, 126, 32, 2559, 317, 38, -33,
    -45, -23, 0, 0, 51, 36, 691, 947, 21, 0, 174, 42, 0, 84, 867, 944, 47, 10, 20, 0, 46, 64, 0,
    238, 0
};
s16 D_80800780_indrv_fx[48] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 25, 3, 13, 27, 5, 30, 44, 0, 10, 0, 0, 20, 0, 14, 19, 126, 32, -32139, 26448, 38, -33,
    -45, -23, 0, 0, 51, 36, 691, 947, 21, 0, 174, 42, 0, 84, 867, 944, 47, 10, 20, 0, 46, 64, 0,
    238, 0
};
s16 D_808007E0_indrv_fx[28] = {
    29, ASSET_9BC_SPRITE_PROP_UNKNOWN, 25, 6, 9, 14, 158, 204, 36, 1116, 1149, 21, 51, 58, 42, 0, 25, 384, 563, 47, 79, 69,
    69, 140, 97, 110, 176, 0
};
s16 D_80800818_indrv_fx[44] = {
    29, ASSET_9BC_SPRITE_PROP_UNKNOWN, 25, 1, 5, 27, 105, 278, 45, 99, 143, 14, 0, 10, 22, 1040, 38, -568, -418, -417, 427,
    405, 347, 34, 0, 0, 4948, 4948, 21, 40, 46, 43, 209, 222, 47, 23, 25, 25, 0, 0, 0, 238, 0, 0
};
s16 D_80800870_indrv_fx[40] = {
    29, ASSET_9BB_SPRITE_PROP_UNKNOWN, 24, 1, 10, 6919, 7255, 27, -201, -99, 45, 247, 369, 14, 7, 10, 31, -1, -256, 22,
    -31744, 38, -316, -273, -281, 230, 220, 180, 36, 17, 20, 21, 0, 194, 42, 0, 202, 1436, 1584, 0
};
s16 D_808008C0_indrv_fx[48] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 25, 3, 13, 27, 30, 150, 44, 0, 89, 0, 0, 83, 0, 14, 19, 126, 32, -247, -155, 38, -33,
    -45, -23, 0, 0, 51, 36, 691, 947, 21, 51, 174, 42, 0, 84, 867, 944, 47, 10, 20, 0, 46, 64, 0,
    238, 0
};
s16 D_80800920_indrv_fx[34] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 25, 3, 11, 44, 0, 116, 0, 0, 135, 0, 32, -1, -206, 39, -107, -80, 0, 56, 34, 110, 135,
    378, 399, 21, 58, 194, 43, 568, 706, 22, 512, 0
};
s16 D_80800964_indrv_fx[34] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 25, 3, 11, 44, 0, 106, 0, 0, 125, 0, 32, -3856, -4046, 39, -107, -80, 0, 56, 34, 622,
    724, 1146, 1167, 21, 58, 194, 43, 824, 1218, 22, 512, 0
};
s16 D_808009A8_indrv_fx[38] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 25, 3, 11, 14, 19, 126, 44, 0, 106, 0, 0, 125, 0, 32, 12850, 12880, 39, -107, -80, 0,
    56, 34, 161, 161, 302, 322, 21, 58, 194, 43, 158, 194, 22, 512, 0, 0
};
s16 D_808009F4_indrv_fx[44] = {
    29, ASSET_9B9_SPRITE_PROP_UNKNOWN, 25, 1, 5, 27, 305, 578, 45, 9, 15, 14, 0, 2, 22, 1024, 38, -268, -218, -217, 227, 205,
    247, 34, 0, 0, 852, 852, 21, 40, 46, 43, 184, 197, 47, 23, 25, 25, 0, 0, 0, 238, 0, 0
};
s16 D_80800A4C_indrv_fx[44] = {
    29, ASSET_9B9_SPRITE_PROP_UNKNOWN, 25, 1, 5, 27, 305, 578, 45, 9, 15, 14, 0, 2, 22, 1024, 38, -268, -218, -217, 227, 205,
    247, 34, 340, 340, 0, 0, 21, 25, 97, 43, 158, 171, 47, 23, 25, 25, 0, 0, 0, 238, 0, 0
};
s16 D_80800AA4_indrv_fx[44] = {
    29, ASSET_9B9_SPRITE_PROP_UNKNOWN, 25, 1, 5, 27, 105, 278, 45, 99, 143, 14, 0, 10, 22, 1040, 38, -568, -418, -417, 427,
    405, 347, 34, 0, 0, 4948, 4948, 21, 40, 46, 43, 209, 222, 47, 23, 25, 25, 0, 0, 0, 238, 0, 0
};
s16 D_80800AFC_indrv_fx[24] = {
    29, ASSET_8CB_MODEL_WORLD_DOOR_UNKNOWN, 38, -29, 0, 0, 351, 375, 417, 34, 10, 17, 16865, 16867, 21, 0, 115, 43, 130, 135, 22,
    16, 0, 0
};
s16 D_80800B2C_indrv_fx[24] = {
    29, ASSET_938_MODEL_CS_UNKNOWN, 38, -29, 0, 0, 351, 375, 417, 34, 10, 17, 16865, 16867, 21, 0, 115, 43, 130, 135, 22,
    16, 0, 0
};
s16 D_80800B5C_indrv_fx[34] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 25, 3, 11, 44, 0, 145, 0, 0, 185, 0, 32, -1, -229, 39, -107, -80, 0, 56, 34, 238, 314,
    890, 911, 21, 58, 194, 43, 568, 665, 22, 512, 0
};
s16 D_80800BA0_indrv_fx[36] = {
    29, ASSET_9E3_SPRITE_ORANGE_SPARKLE, 1, -5, -1309, 0, 6, -976, 0, 44, -380, -256, -300, 382, 495, 300, 31, -26, 27904, 22,
    -0x8000, 36, 23, 28, 21, 0, 140, 43, 240, 286, 4, 245, 22, 512, 0, 0
};
s16 D_80800BE8_indrv_fx[42] = {
    29, ASSET_9DE_SPRITE_WHITE_SPARKLE, 44, -131, -153, -132, 136, 153, 134, 1, 0, 300, 0, 0, 400, 0, 39, -384, -300, 263,
    636, 34, 640, 711, 1075, 1116, 21, 33, 217, 43, 222, 286, 47, 94, 107, 122, 107, 112, 130, 104,
    0, 0
};
s16 D_80800C3C_indrv_fx[52] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 25, 0, 8, 27, 5, 5, 44, 0, 34, 0, 0, 41, 0, 32, 25701, 25937, 22, 1024, 33, 0, 0, 0,
    39, 0, -12, 0, 12, 34, 66, 81, 99, 115, 21, 51, 179, 43, 384, 483, 47, 0, 46, 43, 0, 51, 64,
    250, 22, 512, 0, 0
};
s16 D_80800CA4_indrv_fx[38] = {
    29, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE, 25, 2, 6, 44, -50, -50, 0, 50, 50, 0, 39, 0, -70, 0, 70, 34, 76, 168, 294, 422, 21,
    84, 97, 43, 115, 145, 47, 64, 61, 51, 0, 0, 0, 97, 0, 0
};
s16 D_80800CF0_indrv_fx[32] = {
    29, ASSET_9B2_SPRITE_PARTICLE_UNKNOWN, 25, 0, 9, 27, -504, -638, 45, 275, 565, 14, 7, 10, 22, 16, 39, 0, -905, 0, 838, 36,
    30, 69, 21, 10, 232, 43, 384, 437, 0, 0
};
s16 D_80800D30_indrv_fx[30] = {
    29, ASSET_9B0_SPRITE_SNORE_Z, 44, 48, 90, 0, 42, 100, 0, -27134, 34, 53, 61, 76, 102, 21, 130, 189, 43, 1057, 1057,
    47, 35, 33, 38, 35, 0, 20, 122, 0
};
s16 D_80800D6C_indrv_fx[40] = {
    29, ASSET_9E4_SPRITE_RED_SPARKLE, 27, -794, -865, 45, 645, 687, 14, 5, 6, 22, -0x8000, 38, -134, -404, -245, 203, 335,
    239, 36, 40, 40, 21, 2, 243, 43, 471, 473, 47, 110, 71, 115, 0, 0, 0, 0, 22, 512, 0
};
s16 D_80800DBC_indrv_fx[40] = {
    29, ASSET_9E8_SPRITE_DARK_GREEN_SPARKLE, 27, -794, -865, 45, 645, 687, 14, 5, 6, 22, -0x8000, 38, -134, -404, -245, 203, 335,
    239, 36, 40, 40, 21, 2, 243, 43, 471, 473, 47, 110, 71, 115, 0, 0, 0, 0, 22, 512, 0
};
s16 D_80800E0C_indrv_fx[40] = {
    29, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 27, -794, -865, 45, 645, 687, 14, 5, 6, 22, -0x8000, 38, -134, -404, -245, 203, 335,
    239, 36, 40, 40, 21, 2, 243, 43, 471, 473, 47, 110, 71, 115, 0, 0, 0, 0, 22, 512, 0
};
s16 D_80800E5C_indrv_fx[40] = {
    29, ASSET_9EB_SPRITE_RED_CIRCLE, 27, -794, -865, 45, 645, 687, 14, 5, 6, 22, -0x8000, 38, -134, -404, -245, 203, 335,
    239, 36, 40, 40, 21, 2, 243, 43, 471, 473, 47, 110, 71, 115, 0, 0, 0, 0, 22, 512, 0
};
s16 D_80800EAC_indrv_fx[42] = {
    29, ASSET_9E0_SPRITE_BLUE_SPARKLE, 27, -794, -865, 45, 645, 687, 14, 5, 6, 22, -0x8000, 38, -134, -404, -245, 203, 335,
    239, 36, 40, 40, 21, 2, 243, 43, 471, 473, 47, 110, 71, 115, 0, 0, 0, 0, 22, 512, 0, 0, 0
};

// Spawns a particle emitter at the actor (or at one of its bones) when bone is -1 or the actor is active.
void func_80800000_indrv_fx(Unk80132ED0 *actor, s32 bone, f32 scale, s32 count,
                            s16 *descriptor)
{
    f32 pos[3];
    Actor *target;

    target = actorList_getFromMarker(actor);
    if (target->unk7C_12 || bone == -1) {
        if (bone == -1) {
        } // Matching: empty test steers uopt register coloring.
        if (bone != -1) {
            func_800DBEFC(actor->unk4, bone, pos);
        } else {
            ml_vec3s_to_vec3f(pos, &actor->unk0->unk4);
        }
        func_800BBCB8(pos, pos, scale, count, descriptor);
    }
}

void indrv_fx_entrypoint_0(Unk80132ED0* marker, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 2, D_808005B0_indrv_fx);
            break;
        case 1:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 5, D_80800608_indrv_fx);
            break;
        case 2:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 5, D_80800648_indrv_fx);
            break;
        case 3:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800684_indrv_fx);
            break;
        case 4:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 4, D_808006E4_indrv_fx);
            break;
        case 5:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800720_indrv_fx);
            break;
        case 10:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800780_indrv_fx);
            break;
        case 6:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 3, D_808007E0_indrv_fx);
            break;
        case 7:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 6, D_80800818_indrv_fx);
            break;
        case 8:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 32, D_80800870_indrv_fx);
            break;
        case 9:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_808008C0_indrv_fx);
            break;
        case 11:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800920_indrv_fx);
            break;
        case 12:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800964_indrv_fx);
            break;
        case 13:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_808009A8_indrv_fx);
            break;
        case 14:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 2, D_808009F4_indrv_fx);
            break;
        case 15:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 2, D_80800A4C_indrv_fx);
            break;
        case 16:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 3, D_80800AA4_indrv_fx);
            break;
        case 17:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800AFC_indrv_fx);
            break;
        case 18:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800B2C_indrv_fx);
            break;
        case 19:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800B5C_indrv_fx);
            break;
        case 20:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 30, D_80800BA0_indrv_fx);
            break;
        case 21:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 6, D_80800BE8_indrv_fx);
            break;
        case 22:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800C3C_indrv_fx);
            break;
        case 23:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800CA4_indrv_fx);
            break;
        case 24:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 32, D_80800CF0_indrv_fx);
            break;
        case 25:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 1, D_80800D30_indrv_fx);
            break;
        case 26:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 32, D_80800D6C_indrv_fx);
            break;
        case 27:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 32, D_80800DBC_indrv_fx);
            break;
        case 28:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 32, D_80800E0C_indrv_fx);
            break;
        case 29:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 32, D_80800E5C_indrv_fx);
            break;
        case 30:
            func_80800000_indrv_fx(marker, arg2, 1.0f, 32, D_80800EAC_indrv_fx);
            break;
    }
}
