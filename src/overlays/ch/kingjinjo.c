#include "ch/kingjinjo.h"

typedef struct {
    /* 0x00 */ RouteResult route;
    /* 0x0C */ f32 unkC;
} KingJinjoMem;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} KingJinjoData;

void func_808009FC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2);
void func_80800AE4_chkingjinjo(Actor* arg0, subaddiedialog_UnkStruct0 *arg1);
void func_80800B28_chkingjinjo(Actor* arg0);
s32 func_80800BBC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2);
void func_80800C18_chkingjinjo(Actor* arg0);
void func_80800C60_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2);
void func_80800CFC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2);

void func_80800194_chkingjinjo(Actor* arg0);
void func_808009D0_chkingjinjo(Actor* arg0);
void func_80800018_chkingjinjo(Actor* arg0);
s32 func_80800634_chkingjinjo(Actor* arg0, s32 msg, s32 arg2);
void func_80800E58_chkingjinjo(Actor* arg0);
void func_80800F74_chkingjinjo(Actor* arg0, GraphicsBuffers *gfx);
void func_80800D80_chkingjinjo(Actor* arg0);
s32 func_80800F60_chkingjinjo(Actor *arg0, s32 arg1, s32 arg2);

ActorAnimation D_80801130_chkingjinjo[12] = {
    {0.0f, 0, 0},
    {12.29f, ASSET_3A9_ANIM_KING_JINGALING_IDLE, 1},
    {12.29f, ASSET_3A9_ANIM_KING_JINGALING_IDLE, 1},
    {12.29f, ASSET_3A9_ANIM_KING_JINGALING_IDLE, 1},
    {12.29f, ASSET_3A9_ANIM_KING_JINGALING_IDLE, 1},
    {12.29f, ASSET_3A9_ANIM_KING_JINGALING_IDLE, 1},
    {1.83f, ASSET_3A6_ANIM_KING_JINGALING_ZOMBIE_WALK, 1},
    {1.05f, ASSET_3A8_ANIM_KING_JINGALING_ZOMBIE_OW, 2},
    {1.83f, ASSET_3A7_ANIM_KING_JINGALING_ZOMBIE_ATTACK, 2},
    {12.29f, ASSET_3A9_ANIM_KING_JINGALING_IDLE, 1},
    {12.29f, ASSET_3A9_ANIM_KING_JINGALING_IDLE, 1},
    {12.29f, ASSET_3A9_ANIM_KING_JINGALING_IDLE, 1},
};
ActorAnimation D_80801190_chkingjinjo[3] = {{0.0f, 0, 0}, {12.29f, ASSET_3AA_ANIM_JINGALING_COUCH_IDLE, 1}, {0.0f, 0, 0}};
ActorData D_808011A8_chkingjinjo = {MARKER_03B_KING_JINGALING, PROP_438_KING_JINGALING, ASSET_896_MODEL_KING_JINGALING, 3, D_80801130_chkingjinjo, func_80800194_chkingjinjo, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 2.0f, 0, 0, {{901, 1312}}, func_808009D0_chkingjinjo, func_80108ED0,
    0x10, 0, func_80800018_chkingjinjo, actor_new, {{-32768, 1026}}, func_80800634_chkingjinjo,
    NULL};
ActorData D_808011F0_chkingjinjo = {MARKER_158_GENERIC, PROP_147_JINGALING_COUCH, ASSET_898_MODEL_JINGALING_COUCH, 1, D_80801190_chkingjinjo, func_80800E58_chkingjinjo, func_80105834,
    func_80800F74_chkingjinjo, 0, 0, 0.0f, 0, 0, {{128, 1284}}, NULL, NULL, 0, 0,
    func_80800D80_chkingjinjo, actor_new, {{-32768, 9218}}, func_80800F60_chkingjinjo,
    NULL};
subaddiedialog_UnkStruct0 D_80801238_chkingjinjo = {0, 350, 0, ASSET_14FE_DIALOG_KING_JINGALING_REMINDER, 513, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_AE_KING_JINGALING, 0, 14, 6, 60, 4};
s16 D_80801254_chkingjinjo[8] = {774, 19, SFX_697_ZOMBIE_JINGALING_WALK, 13, 243, 268, 17, 0};
s16 D_80801264_chkingjinjo[8] = {19, SFX_531_ZOMBIE_JINGALING_OW, 13, 140, 166, 24, 0, 0};
s16 D_80801274_chkingjinjo[8] = {19, SFX_617_BIGFOOT_ALERT, 13, 140, 166, 24, 0, 0};
subaddiedialog_UnkStruct0 D_80801284_chkingjinjo = {FLAG_1A5_DIALOG_JV_KING_JINGALING, 350, ASSET_1556_DIALOG_KING_JINGALING_REVIVED_FIRST_MEET_1, ASSET_1557_DIALOG_KING_JINGALING_REVIVED_REPEAT_1, 513, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_AE_KING_JINGALING, 0, 14, 6, 60, 10};
f32 D_808012A0_chkingjinjo[4] = {4e+02f, 3e+02f, 1.3e+02f, 1.8e+02f};
f32 D_808012B0_chkingjinjo[4] = {4.5e+02f, 1.5e+02f, 2.5e+02f, 2.5e+02f};
s16 D_808012C0_chkingjinjo[8] = {19, SFX_5CA_UNKNOWN, 13, 243, 268, 22, 26000, 0};
s16 D_808012D0_chkingjinjo[6] = {19, SFX_562_UNKNOWN, 13, 320, 345, 0};
s16 D_808012DC_chkingjinjo[6] = {19, SFX_562_UNKNOWN, 13, 281, 307, 0};
f32 D_808012E8_chkingjinjo[4] = {0.71f, 0.78f, 0.86f, -1.0f};
f32 D_808012F8_chkingjinjo[3] = {0.55f, 0.58f, -1.0f};
f32 D_80801304_chkingjinjo[3] = {0.76f, 0.84f, -1.0f};

ActorData* chkingjinjo_entrypoint_0(void)
{
    return &D_808011A8_chkingjinjo;
}
ActorData* chkingjinjo_entrypoint_1(void)
{
    return &D_808011F0_chkingjinjo;
}
void func_80800018_chkingjinjo(Actor* arg0)
{
    KingJinjoMem* mem;
    MarkerRecord record;

    mem = actor_getAdditionalMem(arg0, 0);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 0xB);
        arg0->unk74_20 = FALSE;
    } else if (flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED)) {
        _subaddiemarker_entrypoint_1(arg0, PROP_154_POINT_A_UNKNOWN, 0x32, &record, 1);
        ml_vec3f_copy(arg0->position, record.position);
        arg0->rotation[1] = rand_fBounded(0.0f, 360.0f);
        _subaddieDll_entrypoint_1(arg0);
        _subaddierouteDll_entrypoint_3(arg0, &mem->route,arg0->position);
        func_80102424(arg0, 6);
        actor_enableCollision(arg0);
        func_80104E78(arg0);
        arg0->unk74_20 = TRUE;
        arg0->unk58 = rand_fBounded(8.0f, 12.0f);
        mem->unkC = rand_fBounded(4.0f, 6.0f);
        arg0->unk78_1 = TRUE;
    } else if (flag_getValue(FLAG_03B_KING_JINGALING_REVIVED)) {
        if (!flag_getValue(FLAG_043_CK_HAG_1_DEFEATED)) {
            actor_mark_delete(arg0);
            return;
        }
        func_80102424(arg0, 9);
        arg0->unk74_20 = FALSE;
    } else {
        arg0->unk74_20 = FALSE;
    }
}

void func_80800194_chkingjinjo(Actor* arg0)
{
    KingJinjoMem* mem;
    f32 coords[3];
    s32 pad;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 3:
            func_80800AE4_chkingjinjo(arg0, &D_80801238_chkingjinjo);
            break;

        case 5:
            if (timer_reachedZero(&arg0->unk58)) {
                character_getCoords(character_getActiveIndex(), coords);
                coords[1] += 200.0f;
                collectable_spawnItem(JIGGY_5A_IOH_JV_KING_JINGALING_INTRO, TYPE_1_JIGGY, coords, 1, NULL);
                func_80102424(arg0, 4);
            }
            break;

        case 6:
            if (timer_reachedZero(&mem->unkC)) {
                if (!arg0->unk5F) {
                    arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
                }
                arg0->unk5F = sfxsource_runCommandList(arg0->unk5F, arg0->position, D_80801254_chkingjinjo);
                mem->unkC = rand_fBounded(4.0f, 6.0f);
            }
            if (!gcdialog_hasCurrentTextId() && func_8010CAC0(arg0->position, 1000) && timer_reachedZero_dupe(&arg0->unk58)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0, 6) + 0x152F, 0x44, arg0->position, ZOOMBOX_SPRITE_A5_ZOMBIE_JINGALING);
                arg0->unk58 = rand_fBounded(8.0f, 12.0f);
            }
            if (func_8010D248() && func_8010C500(arg0)) {
                arg0->unk54 = func_8010CD28(arg0);
            }
            ((KingJinjoData*)arg0->actorData)->unkC =arg0->scale * 60.0f;
            _subaddierouteDll_entrypoint_7(arg0, &mem->route, arg0->rotation[1], arg0->unk54, 400.0f, 0x4000);
            _subaddierouteDll_entrypoint_6(arg0, &mem->route, mem->route.flags, 0x7F, 0.2f, 0x14, 0x28);
            _subaddierouteDll_entrypoint_5(arg0, &mem->route, mem->route.flags, 0.1f, 4.0f, 80.0f);
            func_8010B990(arg0, 0x1405);
            if (func_8010C9B0(arg0->position, 200) && func_8010CD88(arg0, 180.0f, 60.0f)) {
                func_80102424(arg0, 8);
            }
            break;

        case 7:
            if (func_80101E14(arg0, 0.3f)) {
                if (arg0->unk5F && func_800C3D78(arg0->unk5F)) {
                    sfxSource_triggerCallbackByIndex(arg0->unk5F);
                }
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801264_chkingjinjo);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 6);
            }
            break;

        case 8:
            if (func_8010D248() && func_8010C500(arg0)) {
                arg0->unk54 = func_8010CD28(arg0);
            }
            func_80102BF8(arg0, 0.1f, 4.0f, 80.0f);
            if (func_80101E14(arg0, 0.3f)) {
                if (arg0->unk5F && func_800C3D78(arg0->unk5F)) {
                    sfxSource_triggerCallbackByIndex(arg0->unk5F);
                }
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801274_chkingjinjo);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 6);
            }
            break;

        case 9:
            func_80800AE4_chkingjinjo(arg0, &D_80801284_chkingjinjo);
            break;
    }
    if (flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED)) {
        func_800F4EC8(character_getActiveIndex(), arg0->position, arg0->scale * 300.0f, 0.0f, arg0->scale * 90.0f);
    } else if (func_801022E4(arg0) == 0x3A9 && func_80102320(arg0, 0.55f, 0.95f)) {
        _suexpression_entrypoint_18(_suexpression_entrypoint_20(arg0), 1);
    }
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
}

s32 func_80800634_chkingjinjo(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* other;
    ExpressionState *expression;
    MarkerRecord record;
    s32 player;
    MarkerRecord record2;
    s32 player2;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808009FC_chkingjinjo(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_3F_ACTOR_HIT:
            if (arg0->unk70_10 != 7) {
                func_80102424(arg0, 7);
            }
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            func_80800B28_chkingjinjo(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            other = _subaddiefind_entrypoint_2(PROP_147_JINGALING_COUCH, NULL);
            if (other != NULL) {
                arg0->unk3C = other->unk0;
            } else {
                arg0->unk3C = NULL;
            }
            if (flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED)) {
                func_801032B0(arg0, ASSET_897_MODEL_ZOMBIE_JINGALING, arg0->unk0->unk16);
                _subaddierouteDll_entrypoint_1(arg0);
            } else {
                if (!flag_getValue(FLAG_1A5_DIALOG_JV_KING_JINGALING) && !flag_getValue(FLAG_03B_KING_JINGALING_REVIVED) && !_glcutDll_entrypoint_20()) {
                    player = character_getActiveIndex();
                    _subaddiemarker_entrypoint_1(arg0, PROP_154_POINT_A_UNKNOWN, 0x33, &record, 1);
                    func_800F497C(player);
                    func_800F49A8(player, 1);
                    func_800F49D4(player, actor_sendGotoDone, arg0->unk0);
                    func_800F4A58(player, record.position, 300.0f);
                    func_80800CFC_chkingjinjo(arg0, 5, 0x20);
                    func_80102424(arg0, 1);
                }
                func_801032B0(arg0, ASSET_896_MODEL_KING_JINGALING, arg0->unk0->unk16);
            }
            if (arg0->unk70_10 == 2) {
                player2 = character_getActiveIndex();
                _subaddiemarker_entrypoint_1(arg0, PROP_154_POINT_A_UNKNOWN, 0x34, &record2, 1);
                func_800F497C(player2);
                func_800F49A8(player2, 1);
                func_800F49D4(player2, actor_sendGotoDone, arg0->unk0);
                func_800F4A58(player2, record2.position, 300.0f);
                func_80800CFC_chkingjinjo(arg0, 0x17, 0x2020);
            }
            expression = _suexpression_entrypoint_7(arg0, 1, flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED) ? 0xA5 : 0xAE);
            _suexpression_entrypoint_12(expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 0x5DC);
            break;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80800BBC_chkingjinjo(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 1) {
                func_80800C60_chkingjinjo(arg0, 3, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1535_DIALOG_KING_JINGALING_SEE_JIGGYWIGGY, 6, arg0->position, ZOOMBOX_SPRITE_AE_KING_JINGALING);
                return 4;
            }
            return 3;

        case EVENT_32_PLAYER_GOTO_DONE:
            switch (arg0->unk70_10) {
                case 1:
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_14FD_DIALOG_KING_JINGALING_MEET, 0xE, arg0->position, ZOOMBOX_SPRITE_AE_KING_JINGALING);
                    break;

                case 2:
                    _gcgoto_entrypoint_1(0x142, 1);
                    break;
            }
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(3, 0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808009D0_chkingjinjo(Actor* arg0)
{
    func_80800C18_chkingjinjo(arg0);
    _suexpression_entrypoint_8(arg0, 1);
}

void func_808009FC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case ASSET_14FD_DIALOG_KING_JINGALING_MEET:
            flag_setValueTrue(FLAG_1A5_DIALOG_JV_KING_JINGALING);
            func_80800CFC_chkingjinjo(arg0, 1, 0x30);
            func_80102424(arg0, 5);
            arg0->unk58 = 0.4f;
            break;

        case ASSET_1535_DIALOG_KING_JINGALING_SEE_JIGGYWIGGY:
            func_80800C18_chkingjinjo(arg0);
            func_80102424(arg0, 2);
            _glcutDll_entrypoint_6(0x143, 0x65);
            break;

        default:
            if (!flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED)) {
                if (arg0->unk6C_0) {
                    func_80800C18_chkingjinjo(arg0);
                }
                func_80102424(arg0, flag_getValue(FLAG_03B_KING_JINGALING_REVIVED) ? 9 : 3);
            }
            break;
    }
}

void func_80800AE4_chkingjinjo(Actor* arg0, subaddiedialog_UnkStruct0 *arg1)
{
    s32 text;

    text = _subaddiedialog_entrypoint_7(arg0, arg0->position, arg1);
    if (text != 0 && text != 0x1208) {
        func_80800C60_chkingjinjo(arg0, 3, 0);
    }
}

void func_80800B28_chkingjinjo(Actor* arg0)
{
    f32 position[3];

    if (func_801022E4(arg0) == 0x3A9) {
        ml_vec3f_copy(position, arg0->position);
        ml_translateAngleDist(position, arg0->rotation[1], -50.0f);
        _gcdialogcamera_entrypoint_3(D_808012A0_chkingjinjo, arg0->scale);
        _gcdialogcamera_entrypoint_4(position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
    } else {
        _gcdialogcamera_entrypoint_3(D_808012B0_chkingjinjo, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
    }
}

s32 func_80800BBC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->unk6C_0 != 2) {
            func_80800C60_chkingjinjo(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800C18_chkingjinjo(Actor* arg0)
{
    if (arg0->unk6C_0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

void func_80800C60_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x17, 0);
        case 1:
            _capod_entrypoint_8(1);
            arg0->unk6C_0 = 2;
            func_80800B28_chkingjinjo(arg0);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void func_80800CFC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x17, arg2);
        case 2:
            arg0->unk6C_0 = 1;
        case 1:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            break;
    }
}

void func_80800D80_chkingjinjo(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        arg0->unk64_19 = TRUE;
        arg0->unk6C_0 = 1;
    } else if (flag_getValue(FLAG_03B_KING_JINGALING_REVIVED) && !flag_getValue(FLAG_043_CK_HAG_1_DEFEATED)) {
        arg0->unk6C_0 = 1;
    } else if (flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED)) {
        func_80102424(arg0, 2);
        arg0->unk64_19 = FALSE;
        arg0->unk6C_0 = 2;
    } else {
        arg0->unk64_19 = TRUE;
        arg0->unk6C_0 = 1;
    }
}

void func_80800E58_chkingjinjo(Actor* arg0)
{
    f32 min[3];
    f32 max[3];

    if (arg0->unk70_10 == 1 && arg0->unk64_19) {
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012C0_chkingjinjo, D_808012E8_chkingjinjo);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012D0_chkingjinjo, D_808012F8_chkingjinjo);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012DC_chkingjinjo, D_80801304_chkingjinjo);
    }
    ml_vec3f_assign_value(min, -280.0f, 0.0f, -250.0f);
    ml_vec3f_assign_value(max, 170.0f, 400.0f, 80.0f);
    ml_vec3f_apply_scale(min, arg0->scale);
    ml_vec3f_apply_scale(max, arg0->scale);
    ml_vec3f_add(min, arg0->position);
    ml_vec3f_add(max, arg0->position);
    _sudeflect_entrypoint_2(min, max, 0xA);
}

s32 func_80800F60_chkingjinjo(Actor *arg0, s32 arg1, s32 arg2) 
{
    return 0;
}
void func_80800F74_chkingjinjo(Actor* arg0, GraphicsBuffers *gfx)
{
    modelRender_setAppendageVisibility(3, arg0->unk6C_0);
    modelRender_setAppendageVisibility(4, arg0->unk64_19);
    actor_draw(arg0, gfx);
}
