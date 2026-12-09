#include "ch/armouredcaveman.h"


#define CAVEMAN_DATA(a) ((ArmouredCavemanData*)(a)->actorData)

void func_80800640_charmouredcaveman(Actor* arg0);
void func_8080072C_charmouredcaveman(Actor* arg0);
void func_808008B0_charmouredcaveman(Actor* arg0);
void func_8080092C_charmouredcaveman(Actor* arg0);
void func_8080095C_charmouredcaveman(Actor* arg0);
void func_808009D4_charmouredcaveman(Actor* arg0);

void func_808000EC_charmouredcaveman(Actor* arg0);
void func_8080000C_charmouredcaveman(Actor* arg0);
s32 func_80800370_charmouredcaveman(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800AE0_charmouredcaveman[8] = {
    {0.0f, 0, 0},
    {5.1f, ASSET_430_ANIM_ROCKNUT_IDLE, 1},
    {5.1f, ASSET_430_ANIM_ROCKNUT_IDLE, 1},
    {3.2f, ASSET_431_ANIM_ROCKNUT_OW, 2},
    {1.1f, ASSET_432_ANIM_ROCKNUT_ATTACK, 2},
    {1.5f, ASSET_433_ANIM_ROCKNUT_DIE, 2},
    {1.5f, ASSET_433_ANIM_ROCKNUT_DIE, 132},
    {3.2f, ASSET_431_ANIM_ROCKNUT_OW, 1},
};
ActorData D_80800B20_charmouredcaveman = {MARKER_313_ARMORED_CAVEMAN, PROP_3AB_ARMORED_CAVEMAN, ASSET_8FF_MODEL_ROCKNUT, 1, D_80800AE0_charmouredcaveman, func_808000EC_charmouredcaveman,
    func_80105834, actor_draw, 0x5DC, 0, 2.4f, 0, 0, {{16512, 292}}, NULL, func_80108ED0,
    0, 0, func_8080000C_charmouredcaveman, actor_new, {{-31728, 17424}}, func_80800370_charmouredcaveman,
    NULL};
f32 D_80800B68_charmouredcaveman[4] = {2e+02f, 2e+02f, 2e+02f, 1.2e+02f};
s16 D_80800B78_charmouredcaveman[22] = {29, ASSET_9E3_SPRITE_ORANGE_SPARKLE, 21, 0, 153, 34, 56, 66, 35, 46, 43, 102, 128, 45, 300, 400, 11, 20, 30, 5, 0, 0};
s16 D_80800BA4_charmouredcaveman[6] = {19, SFX_415_HITTING_AN_ENEMY_1, 13, 243, 268, 0};
s16 D_80800BB0_charmouredcaveman[6] = {19, SFX_41D_PULLING_NOISE, 13, 268, 294, 0};
f32 D_80800BBC_charmouredcaveman[4] = {0.44f, 0.54f, 0.62f, -1.0f};
extern s16 D_80800BFC_charmouredcaveman[6];

ActorData* charmouredcaveman_entrypoint_0(void)
{
    return &D_80800B20_charmouredcaveman;
}

void func_8080000C_charmouredcaveman(Actor* arg0)
{
    CAVEMAN_DATA(arg0)->index = arg0->unk74_7 - 0x32;
    CAVEMAN_DATA(arg0)->flag = CAVEMAN_DATA(arg0)->index + FLAG_17A_TDL_ROCKNUT_1_DEFEATED;
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 7);
    } else if (flag_getValue(FLAG_05D_TDL_ROCKNUT_TRIBE_DEFEATED)) {
        if (flag_getMultipleValue(FLAG_17A_TDL_ROCKNUT_1_DEFEATED, 5) == CAVEMAN_DATA(arg0)->index && !collectable_isCollected(JIGGY_31_TDL_ROCKNUT_TRIBE, TYPE_1_JIGGY)) {
            collectable_spawnItem(JIGGY_31_TDL_ROCKNUT_TRIBE, TYPE_1_JIGGY, arg0->position, 3, NULL);
        }
        actor_mark_delete(arg0);
        return;
    } else if (flag_getValue(CAVEMAN_DATA(arg0)->flag)) {
        actor_mark_delete(arg0);
        return;
    }
    func_8010B990(arg0, 0x1000);
}

void func_808000EC_charmouredcaveman(Actor* arg0)
{
    s32 move;
    s32 active;
    s32 hit;

    move = TRUE;
    active = func_8010D23C();
    hit = 0;
    if (arg0->unk70_10 != 6) {
        hit = _sudeflect_entrypoint_1(arg0->position, 250.0f, -10.0f, 140.0f, 0xA) & 8;
    }
    switch (arg0->unk70_10) {
        case 1:
            func_80800640_charmouredcaveman(arg0);
            if (hit) {
                func_808009D4_charmouredcaveman(arg0);
            }
            if (active && func_8010D278() != 0x11 && func_8010C9B0(arg0->position, 400)) {
                arg0->unk64_19 = 0;
                func_80102424(arg0, 4);
            }
            break;

        case 2:
            func_80800640_charmouredcaveman(arg0);
            move = FALSE;
            break;

        case 3:
            func_8080072C_charmouredcaveman(arg0);
            if (func_80101DDC(arg0)) {
                hit = arg0->unk64_20 ? 2 : 1;
                func_80102424(arg0, hit);
            }
            break;

        case 4:
            func_808008B0_charmouredcaveman(arg0);
            if (func_80101DDC(arg0)) {
                if (arg0->unk64_19) {
                    func_8080095C_charmouredcaveman(arg0);
                } else {
                    func_80102424(arg0, 1);
                }
            }
            break;

        case 5:
            move = FALSE;
            func_8080092C_charmouredcaveman(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 6);
                _subaddiefade_entrypoint_5(arg0);
            }
            break;

        case 6:
            move = FALSE;
            hit = !_subaddiefade_entrypoint_0(arg0) ? 0 : 1;
            arg0->unk74_20 = arg0->unk64_16 = hit;
            break;

        case 7:
            func_8080072C_charmouredcaveman(arg0);
            break;
    }
    if (move && active) {
        if (func_8010D278() != 0x11) {
            arg0->unk54 = func_8010CD28(arg0);
        }
        func_80102BF8(arg0, 0.3f, 3.0f, 300.0f);
    }
}

s32 func_80800370_charmouredcaveman(Actor* arg0, s32 msg, s32 arg2)
{
    Unk80132ED0* other;
    f32 otherPos[3];
    s16 id;
    s32 pos[3];
    s32 first;
    s32 textId;
    Unk80132ED0* sender;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            other = *(Unk80132ED0**)&arg2;
            if (other->unk24_22 == MARKER_270_CLOCKWORK_EGG && !_sueggmisc_entrypoint_0(other) && arg0->unk0->unk18_17 == 1) {
                func_800EC398(other, otherPos);
                if (func_800F2094(func_800F1DF4(arg0->position, otherPos), arg0->rotation[1]) > 100.0f) {
                    func_80109600(arg0, other);
                    actor_disableCollision(arg0);
                    func_80102424(arg0, 5);
                    _subaddieDll_entrypoint_4(arg0, 1);
                    func_80103DFC(arg0, (f32*)pos);
                    _chbaddiesetup_entrypoint_5((void (*)()) _chbaddiesetup_entrypoint_10, 4, pos[0], pos[1], pos[2], *(s32*)&arg0->rotation[1]);
                    first = flag_getMultipleValue(FLAG_17A_TDL_ROCKNUT_1_DEFEATED, 5) == 0;
                    flag_setValueTrue(CAVEMAN_DATA(arg0)->flag);
                    if (first) {
                        textId = ASSET_17E3_DIALOG_ROCKNUT_DEFEATED_FIRST;
                    } else if (flag_getMultipleValue(FLAG_17A_TDL_ROCKNUT_1_DEFEATED, 5) == 0x1F) {
                        textId = ASSET_1806_DIALOG_ROCKNUT_TRIBE_DEFEATED;
                        flag_setValueTrue(FLAG_05D_TDL_ROCKNUT_TRIBE_DEFEATED);
                        flag_setMultipleValue(FLAG_17A_TDL_ROCKNUT_1_DEFEATED, CAVEMAN_DATA(arg0)->index, 5);
                        collectable_spawnItem(JIGGY_31_TDL_ROCKNUT_TRIBE, TYPE_1_JIGGY, arg0->position, 1, NULL);
                    } else {
                        textId = ASSET_17E4_DIALOG_ROCKNUT_DEFEATED;
                    }
                    _subaddiedialog_entrypoint_11(arg0->unk0, textId, 0x44, arg0->position, ZOOMBOX_SPRITE_A6_ROCKNUT);
                    arg0->unk74_17 = 0;
                    return TRUE;
                }
            }
            /* fallthrough */
        case EVENT_3E_ACTOR_TOUCHED:
        case EVENT_3F_ACTOR_HIT:
            sender = *(Unk80132ED0**)&arg2;
            if (sender->unk24_22 == 0 && character_includedInTransformMask(sender->unk18_5, ALLOW_CLOCKWORK)) {
                return FALSE;
            }
            func_808009D4_charmouredcaveman(arg0);
            func_80109600(arg0, *(Unk80132ED0**)&arg2);
            break;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return 5 - flag_countTrue(FLAG_17A_TDL_ROCKNUT_1_DEFEATED, 5);

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            id = *(s16*)&arg2;
            if (id == ASSET_17E2_DIALOG_ROCKNUT_FIRST_MEET) {
                flag_setValueTrue(FLAG2_66C_DIALOG_TDL_ROCKNUT_FIRST_MEET);
                arg0->unk64_20 = 0;
                actor_enableCollision(arg0);
                func_80102424(arg0, 1);
            } else {
                actor_mark_delete(arg0);
            }
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800B68_charmouredcaveman, arg0->scale);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800640_charmouredcaveman(Actor* arg0)
{
    s32 played;
    f32 top[3];
    f32 bottom[3];

    played = _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800BA4_charmouredcaveman, D_80800BBC_charmouredcaveman);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800BB0_charmouredcaveman, 0.83f);
    if (played && arg0->unk7C_12) {
        ml_vec3f_copy(top, arg0->position);
        top[1] += arg0->scale * 180.0f;
        ml_vec3f_copy(bottom, top);
        bottom[1] -= arg0->scale * 10.0f;
        func_800BBCB8(top, bottom, 1.0f, 8, D_80800B78_charmouredcaveman);
    }
}

void func_8080072C_charmouredcaveman(Actor* arg0)
{
    f32 frames[4] = {0.15f, 0.25f, 0.35f, 0.45f};
    f32 pitch[4] = {0.9f, 1.1f, 1.05f, 1.0f};
    s16 sfx[4] = {SFX_5BC_CAVEMAN_TALK_1, SFX_5BD_CAVEMAN_TALK_2, SFX_5BD_CAVEMAN_TALK_2, SFX_5BC_CAVEMAN_TALK_1};
    s16 volume[4] = {28000, 22000, 22000, 22000};
    s32 i;

    if (arg0->unk5F == 0) {
        arg0->unk5F = sfxsource_runCommandList(0, arg0->position, D_80800BFC_charmouredcaveman);
    }
    for (i = 0; i < 4; i++) {
        if (func_80101E14(arg0, frames[i])) {
            sfxsource_setSfxId(arg0->unk5F, sfx[i]);
            sfxsource_setPitch(arg0->unk5F, pitch[i] + rand_fBounded(-0.02f, 0.02f));
            sfxsource_setVolume(arg0->unk5F, volume[i]);
            func_800C3BDC(arg0->unk5F);
            return;
        }
    }
}

s16 D_80800BFC_charmouredcaveman[6] = {774, 1, 200, 3000, 7, 0};
s16 D_80800C08_charmouredcaveman[6] = {19, SFX_5BC_CAVEMAN_TALK_1, 13, 153, 179, 0};
s16 D_80800C14_charmouredcaveman[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 13, 243, 268, 0};
s16 D_80800C20_charmouredcaveman[8] = {19, SFX_5B6_CAVEMAN_SCARED, 13, 243, 268, 24, 0, 0};

void func_808008B0_charmouredcaveman(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C08_charmouredcaveman, 0.3f);
    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C14_charmouredcaveman, 0.5f)) {
        func_80018820(0, 1.0f, 0.4f);
        func_800E15CC(0, 20.0f, 0.85f);
    }
}

void func_8080092C_charmouredcaveman(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C20_charmouredcaveman, 0.1f);
}

void func_8080095C_charmouredcaveman(Actor* arg0)
{
    arg0->unk64_19 = 0;
    if (!flag_getValue(FLAG2_66C_DIALOG_TDL_ROCKNUT_FIRST_MEET)) {
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17E2_DIALOG_ROCKNUT_FIRST_MEET, 0xE, arg0->position, ZOOMBOX_SPRITE_A6_ROCKNUT);
        arg0->unk64_20 = 1;
        actor_disableCollision(arg0);
    }
    func_80102424(arg0, 3);
}

void func_808009D4_charmouredcaveman(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 3:
            break;

        case 4:
            arg0->unk64_19 = 1;
            break;

        default:
            func_8080095C_charmouredcaveman(arg0);
            break;
    }
}
