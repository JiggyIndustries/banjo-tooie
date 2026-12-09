#include "ch/mole_training.h"

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s8 ability;
    /* 0x5 */ s8 unk5;
    /* 0x6 */ u8 pad6[2];
} MoleTrainingEntry;
extern void _chmole_training_entrypoint_0(Unk80132ED0 *, NewOptionMenu *, s32, s32);
extern s32 _sumole_entrypoint_6(Actor *, s32, f32);
void func_80800270_chmole_training(Actor *actor);
void func_808003D4_chmole_training(Actor *actor);
void func_80800A48_chmole_training(Actor *actor);
void func_80800BA8_chmole_training(Actor *actor);
void func_80800C3C_chmole_training(Actor *actor);
void func_80800C28_chmole_training(Actor *actor);

void func_80800034_chmole_training(Actor *actor, GraphicsBuffers *unk_1);
void func_80800088_chmole_training(Actor *actor);
void func_808004D0_chmole_training(Actor *actor, NewOptionMenu *menu);
void chmole_training_entrypoint_0(Unk80132ED0 *menu, NewOptionMenu *unk_1, s32 index, s32 event);
void func_808008E4_chmole_training(Actor *actor, NewOptionMenu *menu, s32 count);
void func_80800988_chmole_training(Actor *actor, s32 unk_1, s32 count);
void func_80800C70_chmole_training(Actor *actor);
void func_80800000_chmole_training(Actor* arg0);
void _gcnewoption_entrypoint_32(NewOptionMenu *, s16);

MoleTrainingEntry D_80800E30_chmole_training[27] = {
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {-1, -1, -1, -1},
    {0xD59, ASSET_D59_DIALOG_BOTTLES_BASIC_JUMP_REFRESHER, 0xA, 0x3C},
    {0xD5A, ASSET_D5A_DIALOG_BOTTLES_CLIMB_REFRESHER, 0x5, 0x40},
    {0xD5D, ASSET_D5D_DIALOG_BOTTLES_SHOCK_JUMP_REFRESHER, 0xD, 0x45},
    {0xD62, ASSET_D62_DIALOG_BOTTLES_CAMERA_CONTROL_REFRESHER, -1, -1},
    {0xD5B, ASSET_D5B_DIALOG_BOTTLES_BEAK_BARGE_REFRESHER, -1, -1},
    {0xD5C, ASSET_D5C_DIALOG_BOTTLES_BEAK_BUSTER_REFRESHER, -1, -1},
    {0xD60, ASSET_D60_DIALOG_BOTTLES_FLY_REFRESHER, -1, -1},
    {0xD61, ASSET_D61_DIALOG_BOTTLES_BEAK_BOMB_REFRESHER, -1, -1},
    {0xD5E, ASSET_D5E_DIALOG_BOTTLES_SURFACE_SWIM_AND_DIVE_REFRESHER, -1, -1},
    {0xD5F, ASSET_D5F_DIALOG_BOTTLES_SWIM_UNDERWATER_REFRESHER, -1, -1},
    {0xD52, ASSET_D52_DIALOG_BOTTLES_BASIC_MOVEMENT_REFRESHER, -1, -1},
    {0xD53, ASSET_D53_DIALOG_BOTTLES_TURBO_TRAINERS_REFRESHER, -1, -1},
    {0xD54, ASSET_D54_DIALOG_BOTTLES_WADING_BOOTS_REFRESHER, -1, -1},
    {0xD55, ASSET_D55_DIALOG_BOTTLES_BASIC_ATTACK_REFRESHER, -1, -1},
    {0xD56, ASSET_D56_DIALOG_BOTTLES_EGG_FIRING_REFRESHER, -1, -1},
    {0xD57, ASSET_D57_DIALOG_BOTTLES_WONDERWING_REFRESHER, -1, -1},
    {0xD58, ASSET_D58_DIALOG_BOTTLES_TALON_TROT_REFRESHER, -1, -1},
};
s16 D_80800F08_chmole_training[4] = {0xA, 0x15, 0x16, 0x0};
s16 D_80800F10_chmole_training[4] = {0xB, 0xC, 0x1A, 0x0};
s16 D_80800F18_chmole_training[4] = {0x17, 0x18, 0x19, 0x0};
s16 D_80800F20_chmole_training[2] = {0x14, 0xD};
s16 D_80800F24_chmole_training[2] = {0xE, 0xF};
s16 D_80800F28_chmole_training[2] = {0x10, 0x11};
s16 D_80800F2C_chmole_training[2] = {0x12, 0x13};
ActorData D_80800F30_chmole_training = {MARKER_2EA_MOLE, PROP_1A9_BOTTLES_TRAINING, 0xFFFF, 1, NULL, func_80800088_chmole_training, NULL, func_80800034_chmole_training,
    0x1F4, 0, 0.0f, 0, 0, {{10, 4}}, func_80800000_chmole_training, NULL, 0, 0, func_80800C70_chmole_training,
    actor_new, {{-32768, 8194}}, NULL, NULL};

void func_80800000_chmole_training(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0U) != NULL)
    {
        _gcnewoption_entrypoint_6(arg0, 0U);
    }
}

void func_80800034_chmole_training(Actor *actor, GraphicsBuffers *unk_1)
{
    u32 state = actor->unk70_10;
    if (state == 5 || state == 7 || state == 6) {
        _gcnewoption_entrypoint_1(actor_getAdditionalMem(actor, 0), unk_1);
    }
}

void func_80800088_chmole_training(Actor *actor)
{
    s32 ability;
    if (actor->unk3C != NULL) {
        switch (actor->unk70_10) {
            case 1:
                func_80800270_chmole_training(actor);
                break;
            case 2:
                func_808003D4_chmole_training(actor);
                break;
            case 3:
                actor->unk70_10 = 4;
                break;
            case 4:
                func_80800A48_chmole_training(actor);
                break;
            case 5:
                _gcnewoption_entrypoint_0(actor_getAdditionalMem(actor, 0));
                break;
            case 7:
                _gcnewoption_entrypoint_6(actor, 0);
                ability = D_80800E30_chmole_training[(s32) actor->unk54].ability;
                if (ability != -1 && !ability_getValue(ability)) {
                    func_80101FDC(actor, 8);
                    return;
                }
                func_80101FDC(actor, 10);
                break;
            case 6:
                _gcnewoption_entrypoint_6(actor, 0);
                func_80101FDC(actor, 11);
                break;
            case 10:
                if (_sumole_entrypoint_17(
                        actor, D_80800E30_chmole_training[(s32) actor->unk54].unk2,
                        -1, 0)) {
                    _sumole_entrypoint_19(actor, 0);
                    func_80101FDC(actor, 12);
                }
                break;
            case 9:
                func_80800BA8_chmole_training(actor);
                break;
            case 11:
                func_80800C28_chmole_training(actor);
                break;
            case 12:
                func_80800C3C_chmole_training(actor);
                break;
            case 13:
                _sumole_entrypoint_19(actor, 0);
                actor->unk70_10 = 12;
        }
    }
}

void func_80800270_chmole_training(Actor *actor)
{
    switch ((u32) actor->unk54) {
        case 6:
            if (!flag_getValue(FLAG_053_SM_BOTTLES_MOLEHILL_6_UNUSED)) {
                if (_sumole_entrypoint_6(actor, -1, 350.0f))
                    func_80101FDC(actor, 2);
            } else if ((activePlayer_getTransformationBit() & 0x701) && _sumole_entrypoint_1(actor, -1, 0, 0)) {
                func_80101FDC(actor, 2);
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if ((activePlayer_getTransformationBit() & 0x701) && _sumole_entrypoint_1(actor, -1, 0, 0))
                func_80101FDC(actor, 2);
    }
}

void func_808003D4_chmole_training(Actor *actor)
{
    switch ((u32) actor->unk54) {
        case 6:
            if (!flag_getValue(FLAG_053_SM_BOTTLES_MOLEHILL_6_UNUSED)) {
                flag_setValue(FLAG_053_SM_BOTTLES_MOLEHILL_6_UNUSED, 1);
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            _sumole_entrypoint_19(actor, 3);
            actor->unk70_10 = 3;
    }
}

void func_808004D0_chmole_training(Actor *actor, NewOptionMenu *menu)
{
    switch ((u32) actor->unk54) {
        case 1:
            _gcnewoption_entrypoint_12(menu,0, 0xa);
            _gcnewoption_entrypoint_12(menu,1, 0x15);
            _gcnewoption_entrypoint_12(menu,2, 0x16);
            break;

        case 2:
            _gcnewoption_entrypoint_12(menu,0, 0xb);
            _gcnewoption_entrypoint_12(menu,1, 0xc);
            _gcnewoption_entrypoint_12(menu,2, 0x1a);
            break;

        case 4:
            _gcnewoption_entrypoint_12(menu,0, 0x17);
            _gcnewoption_entrypoint_12(menu,1, 0x18);
            _gcnewoption_entrypoint_12(menu,2, 0x19);
            break;

        case 0:
            _gcnewoption_entrypoint_12(menu,0, 0x14);
            _gcnewoption_entrypoint_12(menu,1, 0xd);
            break;

        case 3:
            _gcnewoption_entrypoint_12(menu,0, 0xe);
            _gcnewoption_entrypoint_12(menu,1, 0xf);
            break;

        case 7:
            _gcnewoption_entrypoint_12(menu,0, 0x10);
            _gcnewoption_entrypoint_12(menu,1, 0x11);
            break;

        case 5:
            _gcnewoption_entrypoint_12(menu,0, 0x12);
            _gcnewoption_entrypoint_12(menu,1, 0x13);
    }
}

void chmole_training_entrypoint_0(Unk80132ED0 *menu, NewOptionMenu *unk_1, s32 index, s32 event)
{
    Actor *actor;

    actor = actorList_getFromMarker(menu);
    switch (event) {
        case 3:
            switch ((u32) actor->unk54) {
                case 1:
                    actor->unk54 = D_80800F08_chmole_training[index];
                    break;
                case 2:
                    actor->unk54 = D_80800F10_chmole_training[index];
                    break;
                case 4:
                    actor->unk54 = D_80800F18_chmole_training[index];
                    break;
                case 0:
                    actor->unk54 = D_80800F20_chmole_training[index];
                    break;
                case 3:
                    actor->unk54 = D_80800F24_chmole_training[index];
                    break;
                case 7:
                    actor->unk54 = D_80800F28_chmole_training[index];
                    break;
                case 5:
                    actor->unk54 = D_80800F2C_chmole_training[index];
                    break;
            }
            func_80101FDC(actor, 7);
            break;
        case 0:
            func_808004D0_chmole_training(actor, unk_1);
            break;
        case 2:
            func_80101FDC(actor, 6);
    }
}

void func_808008E4_chmole_training(Actor *actor, NewOptionMenu *menu, s32 count)
{
    s32 i;
    _gcnewoption_entrypoint_32(menu, flag_getValue(FLAG_578_BOTTLES_ENERGY_RESTORED) ? ZOOMBOX_SPRITE_0F_BOTTLES : ZOOMBOX_SPRITE_9E_ANGEL_BOTTLES);
    for (i = 0; i < count; i++) {
        _gcnewoption_entrypoint_31(menu, i, (i & 1) ? ZOOMBOX_SPRITE_0D_KAZOOIE : ZOOMBOX_SPRITE_0C_BANJO);
    }
}

// Opens the move-category option menu.
void func_80800988_chmole_training(Actor *actor, s32 unk_1, s32 count)
{
    NewOptionMenu *menu;

    _gcnewoption_entrypoint_4(actor, 0, _chmole_training_entrypoint_0, 0, ASSET_184A_DIALOG_BOTTLES_TRAINING_MENU);
    menu = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_8(menu, unk_1);
    _gcnewoption_entrypoint_9(menu, count);
    _gcnewoption_entrypoint_10(menu, 0);
    func_808008E4_chmole_training(actor, menu, count);
    _gcnewoption_entrypoint_14(menu, 0, 1, 3, 4.0f);
    _gcnewoption_entrypoint_11(menu);
    func_80101FDC(actor, 5);
}

void func_80800A48_chmole_training(Actor *actor)
{
    switch ((u32) actor->unk54) {
        case 1:
            func_80800988_chmole_training(actor, 3, 3);
            break;
        case 2:
            func_80800988_chmole_training(actor, 3, 3);
            break;
        case 4:
            func_80800988_chmole_training(actor, 3, 3);
            break;
        case 0:
            func_80800988_chmole_training(actor, 2, 2);
            break;
        case 3:
            func_80800988_chmole_training(actor, 2, 2);
            break;
        case 7:
            func_80800988_chmole_training(actor, 2, 2);
            break;
        case 5:
            func_80800988_chmole_training(actor, 2, 2);
            break;
        case 6:
            func_80101FDC(actor, 4);
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            func_80101FDC(actor, 4);
    }
}

void func_80800BA8_chmole_training(Actor *actor)
{
    switch ((s32) actor->unk54) {
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            actor->unk54 = (s32) actor->rotation[1];
            actor->unk70_10 = 4;
            break;
        default:
            actor->unk70_10 = 11;
    }
}

void func_80800C28_chmole_training(Actor *actor)
{
    actor->unk70_10 = 13;
}

void func_80800C3C_chmole_training(Actor *actor)
{
    actor->unk54 = (f32) (s32) actor->rotation[1];
    actor->unk70_10 = 1;
}

void func_80800C70_chmole_training(Actor *actor)
{
    actor->unk54 = (f32) (s32) actor->rotation[1];
    _sumole_entrypoint_0(actor, 1);
}

ActorData* chmole_training_entrypoint_1(void)
{
    return &D_80800F30_chmole_training;
}
