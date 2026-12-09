#include "ch/dingpot.h"


void func_808002B4_chdingpot(Actor* arg0, f32* arg1);
s32 func_80800350_chdingpot(Actor* arg0);
void func_80800388_chdingpot(Actor* arg0);

void func_80800040_chdingpot(Actor* arg0);
void func_8080000C_chdingpot(Actor* arg0);
s32 func_8080021C_chdingpot(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_808004B0_chdingpot[5] = {
    {1, ASSET_CE9_DIALOG_DINGPOT_MEET, 1, 0},
    {0x601, ASSET_CEA_DIALOG_DINGPOT_RETURN, 2, 0},
    {512, ASSET_D08_DIALOG_DINGPOT_MEET_AS_BANJO, 1, 0},
    {0x400, ASSET_D09_DIALOG_DINGPOT_MEET_AS_KAZOOIE, 1, 0},
    {0xFFFEDFFF, ASSET_120F_DIALOG_NPC_REFUSE_STRANGER, 3, 0},
};
ActorAnimation D_808004D8_chdingpot[5] = {{0.0f, 0, 0}, {6.4f, ASSET_2B0_ANIM_DINGPOT_IDLE, 1}, {6.4f, ASSET_2B0_ANIM_DINGPOT_IDLE, 1}, {3.4f, ASSET_2B1_ANIM_DINGPOT_PLAYER_INSIDE, 2}, {1.0f, ASSET_2B2_ANIM_DINGPOT_LAUNCH, 2}};
ActorData D_80800500_chdingpot = {MARKER_32F_DINGPOT, PROP_3D1_DINGPOT, ASSET_7A7_MODEL_DINGPOT, 1, D_808004D8_chdingpot, func_80800040_chdingpot, func_80105834,
    actor_draw, 0x9C4, 0, 4.0f, 0, 0, {{0, 2312}}, NULL, NULL, 0, 0, func_8080000C_chdingpot,
    actor_new, {{-32768, 1026}}, func_8080021C_chdingpot, NULL};
f32 D_80800548_chdingpot[8] = {0.571f, 0.608f, 0.645f, 0.685f, 0.716f, 0.75f, 0.791f, -1.0f};
f32 D_80800568_chdingpot[15] = {
    0.293f, 0.376f, 0.42f, 0.453f, 0.488f, 0.522f, 0.556f, 0.59f, 0.626f, 0.661f, 0.693f, 0.729f,
    0.764f, 0.863f, -1.0f
};
f32 D_808005A4_chdingpot[4] = {4e+02f, 4e+02f, 4e+02f, 1.8e+02f};
extern s16 D_808005B8_chdingpot[8];

ActorData* chdingpot_entrypoint_0(void)
{
    return &D_80800500_chdingpot;
}

void func_8080000C_chdingpot(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.5f);
}

void func_80800040_chdingpot(Actor* arg0)
{
    f32 sp24[3];

    switch (arg0->unk70_10) {
        case 1:
            func_808002B4_chdingpot(arg0, D_80800548_chdingpot);
            if (!func_80800350_chdingpot(arg0)) {
                func_80800388_chdingpot(arg0);
            }
            break;

        case 2:
            func_808002B4_chdingpot(arg0, D_80800548_chdingpot);
            break;

        case 3:
            func_808002B4_chdingpot(arg0, D_80800568_chdingpot);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 4);
            }
            break;

        case 4:
            if (func_80101E14(arg0, 0.596f)) {
                func_800C3F48(0x6CBF4000 + SFX_41E_KABOING);
            }
            if (func_80101E14(arg0, 0.63f)) {
                ml_vec3f_copy(sp24, arg0->position);
                ml_translateAngleDist(sp24, arg0->rotation[1], 400.0f);
                func_800F4CC0(character_getActiveIndex());
                func_800F82D4(character_getActiveIndex(), 0);
                func_800F7844(character_getActiveIndex(), sp24, 1620.0f, -4100.0f);
                inventory_addValue(ITEM_40_NORMAL_EGGS, 9999);
                inventory_addValue(ITEM_41_FIRE_EGGS, 9999);
                inventory_addValue(ITEM_42_ICE_EGGS, 9999);
                inventory_addValue(ITEM_43_GRENADE_EGGS, 9999);
                inventory_addValue(ITEM_44_CLOCKWORK_KAZOOIE_EGGS, 9999);
                inventory_addValue(ITEM_46_RED_FEATHER, 9999);
                inventory_addValue(ITEM_47_GOLD_FEATHER, 9999);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 1);
                _subaddieDll_entrypoint_4(arg0, 0);
            }
            break;
    }
}

s32 func_8080021C_chdingpot(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80102424(arg0, 1);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808005A4_chdingpot, arg0->scale);
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            func_800F7F98(character_getActiveIndex(), 0);
            return 3;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808002B4_chdingpot(Actor* arg0, f32* arg1)
{
    s16 sfx[2] = {SFX_555_CAULDRON_SQUEAK_1, SFX_556_CAULDRON_SQUEAK_2};

    if (func_80101E4C(arg0, arg1)) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        }
        sfxsource_setSfxId(arg0->unk5F, sfx[rand_iBounded(0, 2)]);
        sfxsource_runCommandList(arg0->unk5F, arg0->position, D_808005B8_chdingpot);
        func_800C3BDC(arg0->unk5F);
    }
}

s16 D_808005B8_chdingpot[8] = {774, 13, 256, 281, 22, 11000, 3, 0};
subaddiedialog_UnkStruct2 D_808005C8_chdingpot = {FLAG_1AC_DIALOG_CK_DINGPOT, 0, 350, ZOOMBOX_SPRITE_A4_DINGPOT, 0, 12, 6, 60, 2};
s16 D_808005D8_chdingpot[12] = {19, SFX_41F_ORANGE_SPLAT, 13, 192, 217, 0, 0, 0, 0, 0, 0, 0};

s32 func_80800350_chdingpot(Actor* arg0)
{
    return _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808005C8_chdingpot, D_808004B0_chdingpot, 5);
}

void func_80800388_chdingpot(Actor* arg0)
{
    s32 player;
    f32 sp28[3];

    if (!flag_getValue(FLAG_1AC_DIALOG_CK_DINGPOT)) {
        return;
    }
    player = _marker_getCharacterOnTop(arg0->unk0);
    if (player != character_getActiveIndex() || player == -1 || !character_includedInTransformMask(player, 0xB)) {
        return;
    }
    character_getCoords(player, sp28);
    if (ml_vec3f_distance_sq(arg0->position, sp28) < 10000.0f) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808005D8_chdingpot);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_80102424(arg0, 3);
        func_800F82D4(player, 2);
        func_800F7F98(player, 1);
        _capod_entrypoint_13(arg0->unk0, NULL, 2, 0x10);
        func_800F4CEC(player, 0x60);
        func_800C9C04(0.5f, 0x15, 0x55F0);
    }
}
