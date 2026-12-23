#include "ch/jollyroger.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ s32 unk10;
} JollyRogerData;

#define JOLLYROGER_DATA(a) ((JollyRogerData*)(a)->actorData)

#ifdef NON_MATCHING
#define D_80801456_chjollyroger (D_80801448_chjollyroger.unkE)
#else
extern u8 D_80801456_chjollyroger;
#endif

void func_8080056C_chjollyroger(Actor* arg0);
s32 func_8080059C_chjollyroger(Actor* arg0, subaddiedialog_UnkStruct1* arg1, s32 arg2, s32 arg3);
void func_80800624_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80800CC4_chjollyroger(Actor* arg0);
void func_80800D28_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80800DD8_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80800E30_chjollyroger(Actor* arg0);
void func_80800E6C_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80800F3C_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80800FBC_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80801194_chjollyroger(Actor* arg0);

extern void _bsbtrot_entrypoint_8(PlayerState *);

void func_80800024_chjollyroger(Actor *this);
void func_80800DB8_chjollyroger(Actor* arg0);
void func_808002E8_chjollyroger(Actor* arg0);
s32 func_80800370_chjollyroger(Actor *actor, s32 msg, s32 arg);
void func_80800930_chjollyroger(Actor* arg0);
void func_80800AEC_chjollyroger(Actor* arg0);
s32 func_80800BA0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_8080103C_chjollyroger(Actor* arg0);
s32 func_808010A0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);

subaddiedialog_UnkStruct1 D_80801200_chjollyroger[7] = {{1, ASSET_FFE_DIALOG_JOLLY_ROGER_FIRST_MEET, 1, 0}, {1, ASSET_FFF_DIALOG_JOLLY_ROGER_REMINDER, 2, 0}, {0x200, ASSET_1050_DIALOG_JOLLY_ROGER_MEET_AS_BANJO, 1, 0}, {0x200, ASSET_FFF_DIALOG_JOLLY_ROGER_REMINDER, 2, 0}, {0x400,
    ASSET_1051_DIALOG_JOLLY_ROGER_MEET_AS_KAZOOIE, 1, 0}, {0x400, ASSET_FFF_DIALOG_JOLLY_ROGER_REMINDER, 2, 0}, {0xFFFEDFFF, ASSET_1210_DIALOG_NPC_REFUSE_SERVE, 3, 0}};
subaddiedialog_UnkStruct1 D_80801238_chjollyroger[7] = {{1, ASSET_1000_DIALOG_JOLLY_ROGER_MAGGIE_RESCUED, 1, 0}, {1, ASSET_1001_DIALOG_JOLLY_ROGER_MAGGIE_RESCUED_REPEAT, 2, 0}, {0x200, ASSET_1052_DIALOG_JOLLY_ROGER_MAGGIE_RESCUED_AS_BANJO, 1, 0}, {0x200, ASSET_1001_DIALOG_JOLLY_ROGER_MAGGIE_RESCUED_REPEAT, 2, 0}, {0x400,
    ASSET_1053_DIALOG_JOLLY_ROGER_MAGGIE_RESCUED_AS_KAZOOIE, 1, 0}, {0x400, ASSET_1001_DIALOG_JOLLY_ROGER_MAGGIE_RESCUED_REPEAT, 2, 0}, {0xFFFEDFFF, ASSET_1210_DIALOG_NPC_REFUSE_SERVE, 3, 0}};
subaddiedialog_UnkStruct1 D_80801270_chjollyroger[7] = {{1, ASSET_FFC_DIALOG_MERRY_MAGGIE_RESCUED, 1, 0}, {1, ASSET_FFD_DIALOG_MERRY_MAGGIE_THANKS_AGAIN, 2, 0}, {0x200, ASSET_FFC_DIALOG_MERRY_MAGGIE_RESCUED, 1, 0}, {0x200, ASSET_1056_DIALOG_MERRY_MAGGIE_RESCUED_REPEAT_AS_BANJO, 2, 0}, {0x400,
    ASSET_1055_DIALOG_MERRY_MAGGIE_RESCUED_AS_KAZOOIE, 1, 0}, {0x400, ASSET_FFD_DIALOG_MERRY_MAGGIE_THANKS_AGAIN, 2, 0}, {0xFFFEDFFF, ASSET_1210_DIALOG_NPC_REFUSE_SERVE, 3, 0}};
f32 D_808012A8_chjollyroger[4] = {315.0f, 1.2e+02f, 8e+01f, 1.6e+02f};
f32 D_808012B8_chjollyroger[4] = {1.8e+02f, 2e+02f, 1.2e+02f, 1.5e+02f};
ActorAnimation D_808012C8_chjollyroger[10] = {
    {0.0f, 0, 0},
    {9.5f, ASSET_154_ANIM_JOLLY_ROGER_IDLE, 1},
    {9.9f, ASSET_154_ANIM_JOLLY_ROGER_IDLE, 1},
    {3.8f, ASSET_3E4_ANIM_JOLLY_ROGER_IDLE_MAGGIE_RESCUED, 1},
    {7.1f, ASSET_155_ANIM_JOLLY_ROGER_IDLE_MAGGIE_RESCUED_2, 2},
    {3.8f, ASSET_3E4_ANIM_JOLLY_ROGER_IDLE_MAGGIE_RESCUED, 1},
    {7.1f, ASSET_155_ANIM_JOLLY_ROGER_IDLE_MAGGIE_RESCUED_2, 1},
    {9.9f, ASSET_154_ANIM_JOLLY_ROGER_IDLE, 1},
    {3.8f, ASSET_3E4_ANIM_JOLLY_ROGER_IDLE_MAGGIE_RESCUED, 1},
    {7.1f, ASSET_155_ANIM_JOLLY_ROGER_IDLE_MAGGIE_RESCUED_2, 1},
};
ActorAnimation D_80801318_chjollyroger[8] = {
    {0.0f, 0, 0},
    {9.0f, ASSET_156_ANIM_MERRY_MAGGIE_IDLE, 1},
    {9.0f, ASSET_156_ANIM_MERRY_MAGGIE_IDLE, 1},
    {9.0f, ASSET_156_ANIM_MERRY_MAGGIE_IDLE, 1},
    {0.8f, ASSET_157_ANIM_MERRY_MAGGIE_MOVE, 1},
    {9.0f, ASSET_156_ANIM_MERRY_MAGGIE_IDLE, 1},
    {9.0f, ASSET_156_ANIM_MERRY_MAGGIE_IDLE, 1},
    {9.0f, ASSET_156_ANIM_MERRY_MAGGIE_IDLE, 1},
};
ActorData D_80801358_chjollyroger = {MARKER_2F3_JOLLY_ROGER, PROP_360_JOLLY_ROGER, ASSET_6D6_MODEL_JOLLY_ROGER, 1, D_808012C8_chjollyroger, func_80800024_chjollyroger, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 1312}}, func_80800DB8_chjollyroger, NULL,
    0x14, 0, func_808002E8_chjollyroger, actor_new, {{-32256, 9474}}, func_80800370_chjollyroger,
    NULL};
ActorData D_808013A0_chjollyroger = {MARKER_2F4_MERRY_MAGGIE, PROP_361_MERRY_MAGGIE, ASSET_6D8_MODEL_MERRY_MAGGIE, 1, D_80801318_chjollyroger, func_80800930_chjollyroger, func_80800930_chjollyroger,
    actor_draw, 0, 0, 1.5f, 0, 0, {{4, 288}}, func_80800DB8_chjollyroger, NULL,
    0, 0, func_80800AEC_chjollyroger, actor_new, {{-32768, 1282}}, func_80800BA0_chjollyroger,
    NULL};
ActorData D_808013E8_chjollyroger = {
    MARKER_19C_JOLLYS_ROOM_DOOR, PROP_36A_JOLLYS_ROOM_DOOR, ASSET_763_MODEL_JRL_JOLLYS_ROOM_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0, 0, 0.0f, FLAG_041_JRL_JOLLYS_ROOM_DOOR_BROKEN, 0,
    {{0, 0}}, NULL, func_80108ED0, 0, 0, func_8080103C_chjollyroger, actor_new, {{-32760,
    11264}}, func_808010A0_chjollyroger, NULL
};
s16 D_80801430_chjollyroger[6] = {19, SFX_451_WALKING_NOISE_8, 13, 243, 268, 0};
f32 D_8080143C_chjollyroger[3] = {0.11f, 0.95f, -1.0f};
subaddiedialog_UnkStruct2 D_80801448_chjollyroger = {FLAG_0C3_DIALOG_JRL_JOLLY_ROGER, 0, 0x1F4, ZOOMBOX_SPRITE_55_JOLLY_ROGER, 0, 0xE, 6, 0x3C, 0};
subaddiedialog_UnkStruct2 D_80801458_chjollyroger = {FLAG_0C4_DIALOG_JRL_MERRY_MAGGIE, 0, 0x244, ZOOMBOX_SPRITE_56_MERRY_MAGGIE, 0, 0xE, 6, 0x3C, 6};
s16 D_80801468_chjollyroger[36] = {
    784, 29, 2525, 43, 2048, 2560, 34, 512, 640, 1536, 2048, 21, 0, 38, 25, 0, 7, 45, 50, 80, 32, -8537,
    29120, 10, -50, 25, -50, 50, 40, 50, 794, 0, 0, 0, 0, 0
};

ActorData* chjollyroger_entrypoint_0(void)
{
    return &D_80801358_chjollyroger;
}
ActorData* chjollyroger_entrypoint_1(void)
{
    return &D_808013A0_chjollyroger;
}
ActorData* chjollyroger_entrypoint_2(void)
{
    return &D_808013E8_chjollyroger;
}
void func_80800024_chjollyroger(Actor *this)
{
    ExpressionState *expr;
    f32 item[3];

    expr = _suexpression_entrypoint_20(this);
    if (!flag_getValue(JRL_JOLLYS_SPECIFIC_FLAG_0_JUKEBOX_PLAYING) && !_glcutDll_entrypoint_20()) {
        inventory_showValue(ITEM_4E_DOUBLOON);
    }
    _suexpression_entrypoint_10(expr, this->unk0, 0);
    if (func_801022E4(this) == 0x155) {
        _suexpression_entrypoint_18(expr, 1);
    }
    ml_vec3f_copy(JOLLYROGER_DATA(this)->unk0, this->position);
    if (this->unk7C_12 && _chbadshad_entrypoint_2(this, 3, 1.5, JOLLYROGER_DATA(this)->unk0)) {
        _sudeflect_entrypoint_1(JOLLYROGER_DATA(this)->unk0, 250.0f, 0.0f, 80.0f, 10);
    }
    switch (this->unk70_10) {
        case 1:
            func_8080059C_chjollyroger(this, D_80801200_chjollyroger, 7, 2);
            break;
        case 3:
            if (!func_8080059C_chjollyroger(this, D_80801238_chjollyroger, 7, 5) &&
                func_80101E14(this, 0.999f)) {
                if (this->unk64_19) {
                    this->unk64_19 = 0;
                } else if (flag_getValue(FLAG_0C3_DIALOG_JRL_JOLLY_ROGER) && rand_percentChance(0.35f)) {
                    func_80102424(this, 4);
                    this->unk64_19 = 1;
                }
            }
            break;
        case 4:
            if (func_80101DDC(this)) {
                func_80102424(this, 3);
            } else {
                func_8080059C_chjollyroger(this, D_80801238_chjollyroger, 7, 6);
            }
            func_8080056C_chjollyroger(this);
            break;
        case 6:
            if (func_80101E14(this, 0.999f)) {
                func_80102424(this, 5);
            }
            break;
        case 7:
        case 8:
            func_80103DFC(this, item);
            if (_subaddieitem_entrypoint_3(this, item, actor_getAdditionalMem(this, 0))) {
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_1004_DIALOG_JOLLY_ROGER_RENT_ROOM_PAID, 0xE, this->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
                func_80102424(this, flag_getValue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED) ? 5 : 2);
            }
            break;
        case 9:
            func_8080056C_chjollyroger(this);
    }
    if (func_801022E4(this) == 0x155) {
        this->unk94_30 = 0;
    } else {
        this->unk94_30 = 1;
    }
}

void func_808002E8_chjollyroger(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 9);
    } else if (flag_getValue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED)) {
        func_80102424(arg0, 4);
    }
    _subaddieitem_entrypoint_0(actor_getAdditionalMem(arg0, 0), PROP_4E4_PICKUP_DOUBLOON, -1, 3);
    _subaddieitem_entrypoint_1(actor_getAdditionalMem(arg0, 0), 2);
}

s32 func_80800370_chjollyroger(Actor *actor, s32 msg, s32 arg)
{
    s32 dialog_id;
    ExpressionState *expr;

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (arg) {
                case 1:
                    func_800F7F98(character_getActiveIndex(), 0);
                    if (!flag_getValue(FLAG_0C2_JRL_JOLLYS_ROOM_RENTED) && !flag_getValue(FLAG_041_JRL_JOLLYS_ROOM_DOOR_BROKEN)) {
                        func_80800E6C_chjollyroger(actor, 3, 1);
                        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1002_DIALOG_JOLLY_ROGER_RENT_ROOM_QUESTION, 0x4E,
                                                      actor->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
                        return 4;
                    }
                    func_80800E30_chjollyroger(actor);
                    func_80102424(actor, 3);
                    return 4;
                case 3:
                    dialog_id = flag_getValue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED) ? ASSET_1043_DIALOG_JOLLY_ROGER_ROOM_RENTED_MAGGIE_RESCUED : ASSET_1042_DIALOG_JOLLY_ROGER_ROOM_RENTED_MAGGIE_MISSING;
                    _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0xE, actor->position,
                                                  ZOOMBOX_SPRITE_55_JOLLY_ROGER);
                default:
                    return 3;
            }
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800624_chjollyroger(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            return 1;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808012A8_chjollyroger, actor->scale);
            return 1;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80800DD8_chjollyroger(actor, arg & 0xFFFF,
                                              (arg & 0xFFFF0000) >> 16);
        case EVENT_95_ACTOR_SPAWNED:
            expr = _suexpression_entrypoint_7(actor, 1, 0x55);
            _suexpression_entrypoint_12(expr, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expr, 1000);
            return 1;
        case EVENT_6E_MUSIC_MENU_DANCE:
            actor->unk64_16 = !arg;
            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080056C_chjollyroger(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, JOLLYROGER_DATA(arg0)->unk0, D_80801430_chjollyroger, D_8080143C_chjollyroger);
}

s32 func_8080059C_chjollyroger(Actor* arg0, subaddiedialog_UnkStruct1* arg1, s32 arg2, s32 arg3)
{
    s32 dialog;

    D_80801456_chjollyroger = arg3;
    dialog = _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80801448_chjollyroger, arg1, arg2);
    if (dialog == 0) {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(arg0, dialog, arg1, arg2) != 3) {
        func_80800E6C_chjollyroger(arg0, 3, 0);
    }
    return 1;
}

void func_80800624_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 result;

    switch (arg1) {
        case ASSET_1002_DIALOG_JOLLY_ROGER_RENT_ROOM_QUESTION:
            if (arg2 > 0) {
                if (inventory_getValue(ITEM_4E_DOUBLOON) < 2) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1005_DIALOG_JOLLY_ROGER_RENT_ROOM_NOT_ENOUGH_DOUBLOONS, 0xE, arg0->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
                    return;
                }
                if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK)) {
                    func_80800FBC_chjollyroger(arg0, 0xD, 0);
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1041_DIALOG_JOLLY_ROGER_RENT_ROOM_PAY, 0xE, arg0->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
                    return;
                }
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1225_DIALOG_NPC_JRL_REFUSE_PAY_WITH_EGGS, 0xE, arg0->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
                return;
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1003_DIALOG_JOLLY_ROGER_RENT_ROOM_DECLINED, 0xE, arg0->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
            return;
        case ASSET_1041_DIALOG_JOLLY_ROGER_RENT_ROOM_PAY:
            _subaddieitem_entrypoint_2(actor_getAdditionalMem(arg0, 0));
            func_80102424(arg0, flag_getValue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED) ? 8 : 7);
            return;
        case ASSET_1004_DIALOG_JOLLY_ROGER_RENT_ROOM_PAID:
            event_sendToActorsOfType(PROP_36A_JOLLYS_ROOM_DOOR, EVENT_07_ACTIVATE, 0);
            func_80800F3C_chjollyroger(arg0, 3, 0x10);
            return;
    }
    if (flag_getValue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED)) {
        switch (_subaddiedialog_entrypoint_9(arg0, arg1, D_80801238_chjollyroger, 7)) {
            case 1:
                if (!collectable_isSpawned(JIGGY_24_JRL_MERRY_MAGGIE_MALPASS, TYPE_1_JIGGY)) {
                    func_800F7F98(character_getActiveIndex(), 1);
                    func_80800F3C_chjollyroger(arg0, 1, 0x20);
                    collectable_spawnItem(JIGGY_24_JRL_MERRY_MAGGIE_MALPASS, TYPE_1_JIGGY, NULL, 1, NULL);
                    return;
                }
            case 2:
                if (!flag_getValue(FLAG_0C2_JRL_JOLLYS_ROOM_RENTED) && !flag_getValue(FLAG_041_JRL_JOLLYS_ROOM_DOOR_BROKEN)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1002_DIALOG_JOLLY_ROGER_RENT_ROOM_QUESTION, 0x4E, arg0->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
                    return;
                }
                func_800C01A8(0x64, 0);
                func_800C0850();
        }
        func_80800E30_chjollyroger(arg0);
        func_80102424(arg0, 3);
    } else {
        result = _subaddiedialog_entrypoint_9(arg0, arg1, D_80801200_chjollyroger, 7);
        if (result == 1 || result == 2) {
            if (!flag_getValue(FLAG_0C2_JRL_JOLLYS_ROOM_RENTED) && !flag_getValue(FLAG_041_JRL_JOLLYS_ROOM_DOOR_BROKEN)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1002_DIALOG_JOLLY_ROGER_RENT_ROOM_QUESTION, 0x4E, arg0->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
                return;
            }
            func_800C01A8(0x64, 0);
            func_800C0850();
        }
        func_80800E30_chjollyroger(arg0);
        func_80102424(arg0, 1);
    }
}

void func_80800930_chjollyroger(Actor* arg0)
{
    f32 pos[3];

    _sudeflect_entrypoint_1(arg0->position, 230.0f, 0.0f, 100.0f, 0xA);
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    switch (arg0->unk70_10) {
        case 1:
            if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK) && func_8010CA74(arg0->position, 1200)) {
                func_80102424(arg0, 2);
                func_80800F3C_chjollyroger(arg0, 1, 0x220);
                ml_vec3f_copy(pos, arg0->position);
                ml_translateAngleDist(pos, arg0->rotation[1] + 20.0f, 250.0f);
                func_8008F8B0();
                func_8008F8D8(1);
                func_8008F904(actor_sendGotoDone, arg0->unk0);
                func_8008F990(pos, 250.0f);
            }
            break;
        case 2:
            if (arg0->unk64_20) {
                func_80800CC4_chjollyroger(arg0);
            }
            break;
        case 4:
            func_80105230(arg0, NULL);
            func_80105854(arg0);
            if (func_80105A5C(arg0)) {
                flag_setValueTrue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED);
                flag_setValueFalse(FLAG_0C3_DIALOG_JRL_JOLLY_ROGER);
                func_80800E30_chjollyroger(arg0);
            }
            break;
        case 5:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80801458_chjollyroger, D_80801270_chjollyroger, 7);
            break;
    }
}

void func_80800AEC_chjollyroger(Actor* arg0)
{
    s32 sp1C;

    sp1C = flag_getValue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED) || _glcutDll_entrypoint_20();
    switch (map_getCurrent()) {
        case MAP_ED_JRL_JOLLYS:
            if (!sp1C) {
                actor_mark_delete(arg0);
                break;
            }
            func_80102424(arg0, _glcutDll_entrypoint_20() ? 7 : 5);
            break;
        case MAP_F8_JRL_INSIDE_BIG_FISH:
            if (sp1C) {
                actor_mark_delete(arg0);
            }
            break;
    }
}

s32 func_80800BA0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    ExpressionState *expression;
    s16* temp = (s16*)&arg2;

    switch (arg1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800D28_chjollyroger(arg0, temp[0], temp[1]);
            break;
        case EVENT_32_PLAYER_GOTO_DONE:
            arg0->unk64_20 = TRUE;
            func_800F8300(character_getActiveIndex(), 1, arg0->position);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80800DD8_chjollyroger(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808012B8_chjollyroger, arg0->scale);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            expression = _suexpression_entrypoint_7(arg0, 1, 0x56);
            _suexpression_entrypoint_12(expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 1000);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800CC4_chjollyroger(Actor* arg0)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO) ? ASSET_1054_DIALOG_MERRY_MAGGIE_MEET_AS_BANJO : ASSET_FFB_DIALOG_MERRY_MAGGIE_FIRST_MEET, 6, arg0->position, ZOOMBOX_SPRITE_56_MERRY_MAGGIE);
    func_80102424(arg0, 3);
}

void func_80800D28_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == ASSET_FFB_DIALOG_MERRY_MAGGIE_FIRST_MEET || arg1 == ASSET_1054_DIALOG_MERRY_MAGGIE_MEET_AS_BANJO) {
        func_80102424(arg0, 4);
        func_80105A9C(arg0, 350.0f);
        func_80105BAC(arg0);
        func_800F82D4(character_getActiveIndex(), 0);
        func_80800F3C_chjollyroger(arg0, 4, 0x30);
        return;
    }
    func_80102424(arg0, 5);
}

void func_80800DB8_chjollyroger(Actor* arg0)
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_80800DD8_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0) {
        if (JOLLYROGER_DATA(arg0)->unk10 != 2) {
            func_80800E6C_chjollyroger(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800E30_chjollyroger(Actor* arg0)
{
    if (JOLLYROGER_DATA(arg0)->unk10 != 0) {
        _capod_entrypoint_3(0);
        JOLLYROGER_DATA(arg0)->unk10 = 0;
    }
}

void func_80800E6C_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (JOLLYROGER_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x10, 0);
        case 1:
        case 3:
            _capod_entrypoint_8(1);
            JOLLYROGER_DATA(arg0)->unk10 = 2;
            _gcdialogcamera_entrypoint_3((arg0->unk6C_9 == PROP_360_JOLLY_ROGER) ? D_808012A8_chjollyroger : D_808012B8_chjollyroger, arg0->scale);
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_5(arg0->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            return;
    }
}

void func_80800F3C_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (JOLLYROGER_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x10, arg2);
        case 2:
        case 3:
            JOLLYROGER_DATA(arg0)->unk10 = 1;
        case 1:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            return;
    }
}

void func_80800FBC_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (JOLLYROGER_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x10, arg2);
        case 1:
        case 2:
            JOLLYROGER_DATA(arg0)->unk10 = 1;
        case 3:
            _capod_entrypoint_20(arg0->unk0, arg1, arg2);
            return;
    }
}

void func_8080103C_chjollyroger(Actor* arg0)
{
    if (_chdoormake_entrypoint_0(arg0, -120.0f, 0x8000, FLAG_0C2_JRL_JOLLYS_ROOM_RENTED)) {
        _chdoormake_entrypoint_8(arg0, 1);
        _chdoormake_entrypoint_5(arg0, 3.5f);
    }
    func_8010A800(arg0, 0);
    func_8010A63C(arg0);
}

s32 func_808010A0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 pos[3];
    Actor* actor;

    switch (arg1) {
        case EVENT_90_EXPLODER_CREATED:
            func_80801194_chjollyroger(arg0);
            break;
        case EVENT_40_ACTOR_KILLED:
            actor = _subaddiefind_entrypoint_2(PROP_360_JOLLY_ROGER, NULL);
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1] - 90.0f, 100.0f);
            pos[1] += 25.0f;
            _chexploder_entrypoint_3(arg0, pos, 0x28);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1044_DIALOG_JOLLY_ROGER_ROOM_DOOR_BROKEN, 0x4C, actor->position, ZOOMBOX_SPRITE_55_JOLLY_ROGER);
            func_80102424(actor, 2);
            break;
        default:
            return _chdoor_eventHandler(arg0, arg1, arg2);
    }
    return 1;
}

void func_80801194_chjollyroger(Actor* arg0)
{
    _chexploder_entrypoint_12(actorList_getFromMarker(event_getPointer()), 0x3C);
    flag_setValueTrue(FLAG_041_JRL_JOLLYS_ROOM_DOOR_BROKEN);
}
