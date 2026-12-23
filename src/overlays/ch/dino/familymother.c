#include "ch/dino/familymother.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x10];
    /* 0x1C */ u32 unk1C;
} DinoFamilymotherData;

#define DINOFAMILYMOTHER_DATA(a) ((DinoFamilymotherData *) (a)->actorData)

void func_808005EC_chdinofamilymother(Actor*, s32);
void func_808008E4_chdinofamilymother(Actor*);
void func_8080096C_chdinofamilymother(Actor*);
void func_80801118_chdinofamilymother(Actor*, ActorMarker*, s32, s32);
void func_8080119C_chdinofamilymother(Actor*, s32, s32, s32);
void func_80801228_chdinofamilymother(Actor*);

s32 func_80800218_chdinofamilymother(Actor *actor, s32 msg, s32 msg_arg);
void func_808000A0_chdinofamilymother(Actor* arg0);
void func_80800000_chdinofamilymother(Actor* arg0);

ActorAnimation D_80801340_chdinofamilymother[11] = {{0.0f, 0, 0}, {7.0f, ASSET_3AC_ANIM_SCROTTY_IDLE, 1}, {7.0f, ASSET_3AC_ANIM_SCROTTY_IDLE, 1}, {7.0f, ASSET_3AC_ANIM_SCROTTY_IDLE, 1}, {7.0f, ASSET_3AC_ANIM_SCROTTY_IDLE, 1},
    {7.0f, ASSET_3AC_ANIM_SCROTTY_IDLE, 1}, {7.0f, ASSET_3AD_ANIM_SCROTTY_THANKS, 1}, {7.0f, ASSET_3AD_ANIM_SCROTTY_THANKS, 1}, {7.0f, ASSET_3AD_ANIM_SCROTTY_THANKS, 1}, {7.0f, ASSET_3AD_ANIM_SCROTTY_THANKS, 1}, {7.0f, ASSET_3AD_ANIM_SCROTTY_THANKS, 1}};
subaddiedialog_UnkStruct0 D_80801398_chdinofamilymother = {FLAG_15D_DIALOG_TDL_SCROTTY, 0x4B0, ASSET_17BA_DIALOG_SCROTTY_FIRST_MEET, ASSET_17C0_DIALOG_SCROTTY_REMINDER, 0x601, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 0, ZOOMBOX_SPRITE_65_SCROTTY, 0, 0xC, 0x20, 0x3C, 0};
subaddiedialog_UnkStruct0 D_808013B4_chdinofamilymother = {FLAG_15D_DIALOG_TDL_SCROTTY, 0x4B0, ASSET_17BB_DIALOG_SCROTTY_FIRST_MEET_SCRUT_RETURNED, ASSET_17C0_DIALOG_SCROTTY_REMINDER, 0x601, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 0, ZOOMBOX_SPRITE_65_SCROTTY, 0, 0xC, 0x20, 0x3C, 0};
f32 D_808013D0_chdinofamilymother[3] = {-8e+02f, 0.0f, -2.3e+03f};
f32 D_808013DC_chdinofamilymother[4] = {6e+02f, 6e+02f, 7e+02f, 2e+02f};

void func_80800000_chdinofamilymother(Actor* arg0)
{
    if (_glcutDll_entrypoint_20() != 0)
    {
        func_808005EC_chdinofamilymother(arg0, 0xA);
    }
    else if ((flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT) != 0) && (flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) == 0) && (flag_getValue(FLAG_15F_MUMBO_MAGIC_ENLARGE_SCRIT) != 0) && (flag_getValue(FLAG_08A_TDL_SCRUT_RETURNED) != 0))
    {
        func_808005EC_chdinofamilymother(arg0, 9);
    }
    ml_vec3f_copy(DINOFAMILYMOTHER_DATA(arg0)->unk0, arg0->position);
    DINOFAMILYMOTHER_DATA(arg0)->unk1C = 0;
    DINOFAMILYMOTHER_DATA(arg0)->unk0[1] = 0.0f;
}

void func_808000A0_chdinofamilymother(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    case 1:
        if (flag_getValue(FLAG_08A_TDL_SCRUT_RETURNED) != 0) {
            if (character_getTransform(character_getActiveIndex()) == TRANSFORM_B_KAZOOIE)
            {
                D_808013B4_chdinofamilymother.unk4 = ASSET_1814_DIALOG_SCROTTY_MEET_SCRUT_RETURNED_AS_KAZOOIE;
            }
            if (_subaddiedialog_entrypoint_7(arg0, DINOFAMILYMOTHER_DATA(arg0)->unk0, &D_808013B4_chdinofamilymother) != 0)
            {
                func_8080119C_chdinofamilymother(arg0, 2, 0, 0);
            }
        }
        else
        {
            switch (character_getTransform(character_getActiveIndex()))
            {
            case TRANSFORM_A_BANJO:
                D_80801398_chdinofamilymother.unk4 = ASSET_1812_DIALOG_SCROTTY_MEET_AS_BANJO;
                break;
            case TRANSFORM_B_KAZOOIE:
                D_80801398_chdinofamilymother.unk4 = ASSET_1813_DIALOG_SCROTTY_MEET_AS_KAZOOIE;
                break;
            }
            if (_subaddiedialog_entrypoint_7(arg0, DINOFAMILYMOTHER_DATA(arg0)->unk0, &D_80801398_chdinofamilymother) != 0)
            {
                func_8080119C_chdinofamilymother(arg0, 2, 0, 0);
            }
        }
        break;
    case 9:
        if (_subaddiedialog_entrypoint_4(DINOFAMILYMOTHER_DATA(arg0)->unk0, 0x4B0, 0) != 0)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17C6_DIALOG_SCROTTY_DONE, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
        }
        break;
    }
    func_808008E4_chdinofamilymother(arg0);
    func_8080096C_chdinofamilymother(arg0);
}

s32 func_80800218_chdinofamilymother(Actor *actor, s32 msg, s32 msg_arg)
{
    switch (msg) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            if (D_80801340_chdinofamilymother[actor->unk70_10].anim_index != ASSET_3AC_ANIM_SCROTTY_IDLE) {
                modelRender_setAppendageVisibility(2, 1);
                modelRender_setAppendageVisibility(3, 2);
            } else {
                modelRender_setAppendageVisibility(3, 1);
            }
            return 1;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (*(s16 *) &msg_arg) {
                case ASSET_17BA_DIALOG_SCROTTY_FIRST_MEET:
                case ASSET_17BB_DIALOG_SCROTTY_FIRST_MEET_SCRUT_RETURNED:
                case ASSET_1812_DIALOG_SCROTTY_MEET_AS_BANJO:
                case ASSET_1813_DIALOG_SCROTTY_MEET_AS_KAZOOIE:
                case ASSET_1814_DIALOG_SCROTTY_MEET_SCRUT_RETURNED_AS_KAZOOIE:
                    func_808005EC_chdinofamilymother(actor, 2);
                    break;
                case ASSET_17BC_DIALOG_SCROTTY_SCRAT_SICK:
                case ASSET_1815_DIALOG_SCROTTY_SCRAT_SICK_AS_BANJO:
                    func_808005EC_chdinofamilymother(actor, 3);
                    break;
                case ASSET_17BD_DIALOG_SCROTTY_SCRIT_SMALL:
                    func_808005EC_chdinofamilymother(actor, 4);
                    break;
                case ASSET_17BE_DIALOG_SCROTTY_SCRUT_MISSING:
                case ASSET_1816_DIALOG_SCROTTY_SCRUT_MISSING_AS_BANJO:
                case ASSET_1817_DIALOG_SCROTTY_SCRUT_MISSING_AS_KAZOOIE:
                    func_808005EC_chdinofamilymother(actor, 5);
                    break;
                case ASSET_17BF_DIALOG_SCROTTY_HELP_ACCEPTED:
                case ASSET_17C0_DIALOG_SCROTTY_REMINDER:
                    func_808005EC_chdinofamilymother(actor, 1);
                    break;
                case ASSET_17C1_DIALOG_SCROTTY_COMPLETE:
                case ASSET_180A_DIALOG_SCROTTY_FAMILY_CURED:
                    func_808005EC_chdinofamilymother(actor, 7);
                    break;
                case ASSET_17C2_DIALOG_SCROTTY_REFUSE_SECOND_JIGGY:
                case ASSET_17C6_DIALOG_SCROTTY_DONE:
                case ASSET_1818_DIALOG_MUMBO_TDL_PASS_SCROTTY_JIGGY:
                    func_808005EC_chdinofamilymother(actor, 9);

                    if (_glcutDll_entrypoint_23()) {
                        _glcutDll_entrypoint_17();
                    }

                    break;
                case ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO:
                    func_80801228_chdinofamilymother(actor);
                    break;
                case ASSET_17C3_DIALOG_SCROTTY_THANKS_SCRAT_HEALED:
                case ASSET_17C4_DIALOG_SCROTTY_THANKS_SCRIT_ENLARGED:
                case ASSET_17C5_DIALOG_SCROTTY_THANKS_SCRUT_RETURNED:
                    func_808005EC_chdinofamilymother(actor, 1);
                    break;
                default:
                    func_80801228_chdinofamilymother(actor);
            }
            return 1;
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (msg_arg) {
                case 9:
                    func_808005EC_chdinofamilymother(actor, 9);
                    break;
                case 0:
                case 2:
                case 4:
                    func_8080119C_chdinofamilymother(actor, 2, 1, 0);
            }
            return 4;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_4(((f32 *) &D_808013D0_chdinofamilymother));
            _gcdialogcamera_entrypoint_3(((f32 *) &D_808013DC_chdinofamilymother), actor->scale);
            return 3;
        case EVENT_57_DIALOG_CAMERA_REQUEST: {
            s32 arg_lo = msg_arg & 0xFFFF;
            s32 arg_hi = (msg_arg & 0xFFFF0000) >> 16;

            if (_gcdialogcamera_entrypoint_0(arg_lo, arg_hi)) {
                func_8080119C_chdinofamilymother(actor, arg_lo, arg_hi, 0);
                return 2;
            }
        }
            return 1;
        case EVENT_33_STYRACOSAURUS_KID_HELPED:
            if (flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT) && !flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) && flag_getValue(FLAG_15F_MUMBO_MAGIC_ENLARGE_SCRIT) &&
                flag_getValue(FLAG_08A_TDL_SCRUT_RETURNED)) {
                func_808005EC_chdinofamilymother(actor, 6);
            } else {
                func_808005EC_chdinofamilymother(actor, 8);

                switch (msg_arg) {
                    case 0:
                        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17C3_DIALOG_SCROTTY_THANKS_SCRAT_HEALED, 12, DINOFAMILYMOTHER_DATA(actor)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
                        break;
                    case 1:
                        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17C4_DIALOG_SCROTTY_THANKS_SCRIT_ENLARGED, 12, DINOFAMILYMOTHER_DATA(actor)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
                        func_8080119C_chdinofamilymother(actor, 3, 1, 0x2000);
                        break;
                    case 2:
                        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17C5_DIALOG_SCROTTY_THANKS_SCRUT_RETURNED, 12, DINOFAMILYMOTHER_DATA(actor)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
                }
            }
            return 1;
    }
    return 0;
}

void func_808005EC_chdinofamilymother(Actor* arg0, s32 arg1)
{
    u32 sp2C;

    switch (arg1)
    {
    case 1:
        func_80801228_chdinofamilymother(arg0);
        break;
    case 2:
        if ((_subaddiefind_entrypoint_2(PROP_52D_SCRAT_HEALED, 0) != NULL) || (_subaddiefind_entrypoint_2(PROP_291_SCRAT_SICK, 0) != NULL))
        {
            func_80801118_chdinofamilymother(arg0, arg0->unk0, 0, 0x10);
            if (character_getTransform(character_getActiveIndex()) == TRANSFORM_A_BANJO)
            {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1815_DIALOG_SCROTTY_SCRAT_SICK_AS_BANJO, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
            }
            else
            {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17BC_DIALOG_SCROTTY_SCRAT_SICK, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
            }
            event_sendToActorsOfType(PROP_291_SCRAT_SICK, EVENT_37_RESTART_ANIM, 0);
            break;
        }
    case 3:
        arg1 = 3;
        if (flag_getValue(FLAG_15F_MUMBO_MAGIC_ENLARGE_SCRIT) == 0)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17BD_DIALOG_SCROTTY_SCRIT_SMALL, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
            func_80801118_chdinofamilymother(arg0, arg0->unk0, 2, 0x10);
            break;
        }

    case 4:
        arg1 = 4;
        if (flag_getValue(FLAG_08A_TDL_SCRUT_RETURNED) == 0)
        {
            switch (character_getTransform(character_getActiveIndex()))
            {
            case TRANSFORM_1_BK:
                sp2C = ASSET_17BE_DIALOG_SCROTTY_SCRUT_MISSING;
                break;
            case TRANSFORM_A_BANJO:
                sp2C = ASSET_1816_DIALOG_SCROTTY_SCRUT_MISSING_AS_BANJO;
                break;
            case TRANSFORM_B_KAZOOIE:
                sp2C = ASSET_1817_DIALOG_SCROTTY_SCRUT_MISSING_AS_KAZOOIE;
                break;
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, sp2C, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
            func_80801118_chdinofamilymother(arg0, arg0->unk0, 4, 0x10);
            break;
        }
    case 5:
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17BF_DIALOG_SCROTTY_HELP_ACCEPTED, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
        break;
    case 6:
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17C1_DIALOG_SCROTTY_COMPLETE, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
        func_80801118_chdinofamilymother(arg0, arg0->unk0, 0x1D, 0x30);
        break;
    case 7:
        if (character_includedInTransformMask(character_getActiveIndex(), 0x1000) != 0)
        {
            collectable_spawnItem(JIGGY_2B_TDL_SCROTTY, TYPE_1_JIGGY, NULL, 1U, NULL);
            func_80801118_chdinofamilymother(arg0, arg0->unk0, 9, 0x10);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1818_DIALOG_MUMBO_TDL_PASS_SCROTTY_JIGGY, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
        }
        else
        {
            collectable_setJiggySpawnedAndCollected(0x2BU, TYPE_1_JIGGY, 0U);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17C2_DIALOG_SCROTTY_REFUSE_SECOND_JIGGY, 0xCU, DINOFAMILYMOTHER_DATA(arg0)->unk0, ZOOMBOX_SPRITE_65_SCROTTY);
        }
        break;
    case 9:
        func_80801228_chdinofamilymother(arg0);
        break;
    }
    func_80102424(arg0, arg1);
}

void func_808008E4_chdinofamilymother(Actor* arg0)
{
    f32 sp24[3] = {-5e+02f, 0.0f, -1.8e+03f};
    f32 sp18[3] = {3.7e+02f, 0.0f, -1935.0f};

    func_8010C93C(arg0, sp24, 0.1f);
    func_8010C93C(arg0, sp18, 0.3f);
}

s16 D_80801404_chdinofamilymother[30] = {
    29, ASSET_9C9_SPRITE_DUST, 22, 4100, 43, 256, 384, 34, 128, 256, 512, 1024, 21, 51, 51, 25, 0, 7, 44, -40, 40,
    -40, 40, 80, 40, 32, -29576, 10400, 0, 0
};
s16 D_80801440_chdinofamilymother[26] = {
    29, ASSET_8A3_MODEL_PARTICLE_UNKNOWN, 22, 5120, 43, 384, 512, 34, 384, 256, 51, 128, 21, 25, 230, 27, -200, -300, 39, 100,
    100, 200, 200, 13, 50, 0
};
ActorData D_80801474_chdinofamilymother = {MARKER_128_SCROTTY, PROP_290_SCROTTY, ASSET_899_MODEL_SCROTTY, 1, D_80801340_chdinofamilymother, func_808000A0_chdinofamilymother,
    func_80105834, actor_drawWithPreDrawEvent, 0x1388, 0, 2.0f, 0, 0, {{0, 1320}}, NULL, NULL,
    0, 0, func_80800000_chdinofamilymother, actor_new, {{-32768, 29702}}, func_80800218_chdinofamilymother,
    NULL};

void func_8080096C_chdinofamilymother(Actor* arg0)
{
    f32 spDC[3];
    f32 spD0[3];
    Emitter *spCC;
    Emitter *spC8;
    f32 spBC[3];
    f32 spB0[3];
    f32 spA4[3];
    Emitter *spA0;
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    Emitter *sp30;

    if (D_80801340_chdinofamilymother[arg0->unk70_10].anim_index == ASSET_3AC_ANIM_SCROTTY_IDLE)
    {
        if ((func_80101E14(arg0, 0.23f) != 0) || (func_80101E14(arg0, 0.57f) != 0) || (func_80101E14(arg0, 0.79f) != 0) || (func_80101E14(arg0, 0.94f) != 0) || (func_80101E14(arg0, 0.99f) != 0)) {
            spCC = func_800B53A4(2);
            spC8 = func_800B53A4(3);
            _subaddieskeleton_entrypoint_0(arg0, 0x35, spDC);
            _subaddieskeleton_entrypoint_0(arg0, 0x37, spD0);
            func_800BABB8(spCC, spDC, NULL, 1.0f, D_80801404_chdinofamilymother);
            func_800BA1D0(spCC, spDC, spD0, 2);
            spD0[1] -= 50.0f;
            func_800BA670(spC8, rand_f() < 0.5f ? ASSET_8A2_MODEL_PARTICLE_UNKNOWN : ASSET_8A3_MODEL_PARTICLE_UNKNOWN);
            func_800BAA60(spC8, spD0, 0x64, 0xC8);
            spD0[1] += 50.0f;
            func_800BABB8(spC8, spD0, NULL, 1.0f, D_80801440_chdinofamilymother);
            func_800BA22C(spC8, 3);
            sfx_playFadeShorthand(0x59957800 + SFX_44B_WALKING_NOISE_2, spD0, 0x0BB80190);
        }
        if (func_80101E14(arg0, 0.92f) != 0)
        {
            spA0 = func_800B53A4(6);
            _subaddieskeleton_entrypoint_0(arg0, 0x10, spBC);
            ml_vec3f_copy(spB0, spBC);
            spB0[1] -= 300.0f;
            mapModel_intersectLine(spBC, spB0, spA4, 0);
            func_800BA670(spA0, rand_f() < 0.5f ? ASSET_8A2_MODEL_PARTICLE_UNKNOWN : ASSET_8A3_MODEL_PARTICLE_UNKNOWN);
            func_800BA930(spA0, -0x15E, 0x96, -0xC8, -0x12C, 0xC8, -0x96);
            func_800BA450(spA0, 0x64, -0x64, 0x32, 0xAF, -0xC8, 0x64);
            func_800BABB8(spA0, spB0, NULL, 1.0f, D_80801440_chdinofamilymother);
            func_800BA22C(spA0, 6);
            func_800BBCB8(spB0, NULL, 1.0f, 3, D_80801404_chdinofamilymother);
            sfx_playFadeShorthand(0x4CAEA000 + SFX_44B_WALKING_NOISE_2, spB0, 0x0BB80190);
        }
        else if ((func_80101E14(arg0, 0.1f) != 0) || (func_80101E14(arg0, 0.18f) != 0) || (func_80101E14(arg0, 0.25f) != 0))
        {
            _subaddieskeleton_entrypoint_0(arg0, 0x10, sp94);
            ml_vec3f_copy(sp88, sp94);
            sp88[1] -= 300.0f;
            mapModel_intersectLine(sp94, sp88, sp7C, 0);
            func_800BBCB8(sp88, NULL, 1.0f, 1, D_80801404_chdinofamilymother);
            sfx_playFadeShorthand(0x4CAEA000 + SFX_44B_WALKING_NOISE_2, sp88, 0x0BB80190);
        }
        if (func_80101E14(arg0, 0.42f) != 0)
        {
            _subaddieskeleton_entrypoint_0(arg0, 0x2B, sp70);
            sfx_playFadeShorthand((((u16)(rand_fBounded(0.45f, 0.55f) * 1023.0f)) << 0x15) + 0xBB800 + SFX_4CA_GOBI_CRYING, sp70, 0x0BB80190);
        }
        if (func_80101E14(arg0, 0.772f) != 0)
        {
            _subaddieskeleton_entrypoint_0(arg0, 0x2B, sp64);
            sfx_playFadeShorthand((((u16)(rand_fBounded(0.75f, 0.85f) * 1023.0f)) << 0x15) + 0xBB800 + SFX_4CA_GOBI_CRYING, sp64, 0x0BB80190);
        }
    }
    else
    {
        if ((func_80101E14(arg0, 0.025f) != 0) || (func_80101E14(arg0, 0.19f) != 0) || (func_80101E14(arg0, 0.36f) != 0) || (func_80101E14(arg0, 0.52f) != 0) || (func_80101E14(arg0, 0.7f) != 0) || (func_80101E14(arg0, 0.85f) != 0))
        {
            _subaddieskeleton_entrypoint_0(arg0, 0x37, sp58);
            func_800BBCB8(sp58, NULL, 1.0f, 1, D_80801404_chdinofamilymother);
            sfx_playFadeShorthand(0x4CB57800 + SFX_44B_WALKING_NOISE_2, sp58, 0x0BB80190);
        }
        if ((func_80101E14(arg0, 0.5f) != 0) || (func_80101E14(arg0, 0.7f) != 0))
        {
            sp30 = func_800B53A4(6);
            _subaddieskeleton_entrypoint_0(arg0, 0x10, sp4C);
            ml_vec3f_copy(sp40, sp4C);
            sp40[1] -= 300.0f;
            mapModel_intersectLine(sp4C, sp40, sp34, 0);
            func_800BA930(sp30, 0x96, 0x96, 0x12C, 0xC8, 0xC8, 0x15E);
            func_800BA450(sp30, -0x32, -0x64, -0x64, -0x64, -0xC8, -0xAF);
            func_800BABB8(sp30, sp40, NULL, 1.0f, D_80801440_chdinofamilymother);
            func_800BA22C(sp30, 6);
            func_800BBCB8(sp40, NULL, 1.0f, 1, D_80801404_chdinofamilymother);
            sfx_playFadeShorthand(0x3FEDA800 + SFX_411_BANJO_LANDING_08, sp40, 0x0BB80190);
        }
    }
}

void func_80801118_chdinofamilymother(Actor* arg0, ActorMarker* arg1, s32 arg2, s32 arg3)
{
    switch (DINOFAMILYMOTHER_DATA(arg0)->unk1C)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x27U, arg3 | 0x10);
    case 1:
        DINOFAMILYMOTHER_DATA(arg0)->unk1C = 2;
    case 2:
        _capod_entrypoint_6(arg1, arg2, arg3);
        return;
    }
}

void func_8080119C_chdinofamilymother(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    switch (DINOFAMILYMOTHER_DATA(arg0)->unk1C)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x27U, arg3 | 0x10);
    case 2:
        _capod_entrypoint_8(1);
        DINOFAMILYMOTHER_DATA(arg0)->unk1C = 1;
        _gcdialogcamera_entrypoint_6(arg0->unk0);
        _gcdialogcamera_entrypoint_8();
    case 1:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void func_80801228_chdinofamilymother(Actor* arg0)
{
    if (DINOFAMILYMOTHER_DATA(arg0)->unk1C != 0)
    {
        _capod_entrypoint_3(0U);
        DINOFAMILYMOTHER_DATA(arg0)->unk1C = 0;
    }
}

ActorData* chdinofamilymother_entrypoint_0(void)
{
    return &D_80801474_chdinofamilymother;
}
