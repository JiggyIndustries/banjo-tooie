#include "ch/evilmumbo.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} EvilmumboData;

#define EVILMUMBO_DATA(a) ((EvilmumboData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} EvilmumboSpellData;

#define EVILMUMBOSPELL_DATA(a) ((EvilmumboSpellData *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} EvilmumboFadeData;

#define EVILMUMBOFADE_DATA(a) ((EvilmumboFadeData *) (a)->actorData)

typedef struct {
    f32 unk0[10][3];
    f32 unk78[3];
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
    u8 unk90;
    u8 unk91;
    u8 unk92;
    u8 unk93;
    u8 unk94;
    u8 unk95;
    u8 unk96;
}EvilmumboMem;

void func_808000BC_chevilmumbo(Actor*);
void func_80800ECC_chevilmumbo(Actor*, s32);
void func_8080362C_chevilmumbo(Actor*, s32);


void func_80800000_chevilmumbo(Actor* actor);
void func_80800144_chevilmumbo(Actor* arg0, s32 arg1, s32 arg2);
void func_808001F4_chevilmumbo(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3);
void func_80800290_chevilmumbo(Actor* arg0);
void func_808003DC_chevilmumbo(Actor* arg0, s32 arg1);
void func_80800774_chevilmumbo(Actor* actor);
void func_808007C4_chevilmumbo(Actor* arg0, s32 arg1);
void func_80800C50_chevilmumbo(Actor* actor);
s32 func_80800E50_chevilmumbo(Actor* actor);
void func_80800FF8_chevilmumbo(Actor* arg0);
void func_808010C4_chevilmumbo(Actor* actor);
void func_808011F4_chevilmumbo(Actor* actor);
void func_8080129C_chevilmumbo(Actor *actor);
void func_8080241C_chevilmumbo(Actor *actor);
s32 func_80802618_chevilmumbo(Actor *actor, s32 event, s32 event_data);
void func_808023E8_chevilmumbo(Actor* arg0);
void func_808030AC_chevilmumbo(Actor* arg0);
void func_808035A8_chevilmumbo(Actor* arg0, GraphicsBuffers *arg1);
void func_80803358_chevilmumbo(Actor* arg0);
void func_80803388_chevilmumbo(Actor* arg0);
s32 func_808034C8_chevilmumbo(Actor* arg0, s32 eventId, s32 arg2);
void func_80803700_chevilmumbo(Actor* arg0);
void func_80803918_chevilmumbo(Actor *arg0);
void func_80803920_chevilmumbo(Actor* arg0);
s32 func_8080395C_chevilmumbo(Actor *arg0, s32 arg1, s32 arg2);
void func_80803B50_chevilmumbo(Actor* arg0);
void func_8080398C_chevilmumbo(Actor* arg0, GraphicsBuffers *arg1);
void func_80803B48_chevilmumbo(Actor *arg0);
void func_80803B28_chevilmumbo(Actor* arg0);
s32 func_80803C88_chevilmumbo(Actor* arg0, s32 eventId, s32 arg2);

ActorAnimation D_80804090_chevilmumbo[22] = {
    {0.0f, 0, 0},
    {3.0f, ASSET_1AF_ANIM_MUMBO_SLEEP, 1},
    {3.0f, ASSET_1AF_ANIM_MUMBO_SLEEP, 1},
    {4.0f, ASSET_1B0_ANIM_MUMBO_WAKE, 2},
    {6.833f, ASSET_301_ANIM_MUMBO_IDLE_2, 1},
    {3.96f, ASSET_CE_ANIM_MUMBO_JUMP, 2},
    {1.8f, ASSET_CF_ANIM_MUMBO_UNKNOWN, 514},
    {2.5f, ASSET_36E_ANIM_MINGY_JONGO_IDLE, 1},
    {0.7f, ASSET_9F_ANIM_BSMUMATTACK, 66},
    {2.5f, ASSET_36E_ANIM_MINGY_JONGO_IDLE, 1},
    {3.375f, ASSET_36C_ANIM_MINGY_JONGO_DISAPPEAR, 66},
    {1.45f, ASSET_36D_ANIM_MINGY_JONGO_APPEAR, 68},
    {1.45f, ASSET_36D_ANIM_MINGY_JONGO_APPEAR, 66},
    {2.5f, ASSET_36E_ANIM_MINGY_JONGO_IDLE, 1},
    {1.25f, ASSET_377_ANIM_MINGY_JONGO_OW, 66},
    {3.75f, ASSET_378_ANIM_MINGY_JONGO_DEFEATED, 1},
    {3.375f, ASSET_379_ANIM_MINGY_JONGO_DIE, 66},
    {2.5f, ASSET_36E_ANIM_MINGY_JONGO_IDLE, 1},
    {1.96f, ASSET_480_ANIM_MINGY_JONGO_UNKNOWN, 1},
    {1.96f, ASSET_480_ANIM_MINGY_JONGO_UNKNOWN, 1},
    {2.5f, ASSET_36E_ANIM_MINGY_JONGO_IDLE, 1},
    {2.5f, ASSET_36E_ANIM_MINGY_JONGO_IDLE, 1},
};
s16 D_80804140_chevilmumbo[6] = {19, SFX_5FF_DISAPPEAR, 22, 28000, 0, 0};
s16 D_8080414C_chevilmumbo[8] = {19, SFX_5FD_MINGY_JONGO_ATTACK_2, 13, 243, 268, 22, 18000, 0};
s16 D_8080415C_chevilmumbo[8] = {19, SFX_5FE_MINGY_JONGO_IDLE, 13, 243, 268, 22, 18000, 0};
s16 D_8080416C_chevilmumbo[6] = {19, SFX_441_BANJO_RAAOWW, 22, 6000, 0, 0};
s16 D_80804178_chevilmumbo[6] = {19, SFX_442_BANJO_PHEWWW, 22, 6000, 0, 0};
s16 D_80804184_chevilmumbo[6] = {19, SFX_54D_MUMBO_WAKE, 22, 18000, 0, 0};
s16 D_80804190_chevilmumbo[4] = {19, SFX_5FB_MINGY_JONGO_OW_1, 24, 0};
s16 D_80804198_chevilmumbo[6] = {19, SFX_5FC_MINGY_JONGO_OW_2, 10, 256, 24, 0};
s16 D_808041A4_chevilmumbo[14] = {19, SFX_691_MINGY_JONGO_DIE_LOOP, 12, 0, 768, 204, 256, 22, 18000, 1, 3500, 5000, 0, 0};
s16 D_808041C0_chevilmumbo[8] = {19, SFX_5FA_MINGY_JONGO_DIE, 13, 243, 268, 22, 28000, 0};
s16 D_808041D0_chevilmumbo[6] = {19, SFX_404_BANJO_LANDING_04, 22, 18000, 0, 0};
s16 D_808041DC_chevilmumbo[6] = {19, SFX_511_MUMBO_JUMP, 22, 18000, 0, 0};
s16 D_808041E8_chevilmumbo[8] = {19, SFX_62B_UNKNOWN, 13, 243, 268, 22, 18000, 0};
s16 D_808041F8_chevilmumbo[8] = {19, SFX_5AF_UNKNOWN, 13, 243, 268, 22, 18000, 0};
s16 D_80804208_chevilmumbo[12] = {19, SFX_52E_SPARK_LOOP, 22, 8000, 1, 1000, 8000, 14, 192, 217, 384, 0};
s16 D_80804220_chevilmumbo[10] = {19, SFX_413_EXPLOSION_1, 22, 12000, 2, 13, 294, 320, 0, 0};
s16 D_80804234_chevilmumbo[8] = {19, SFX_4AD_MOVE_LOOP, 22, 18000, 1, 2000, 5000, 0};
s16 D_80804244_chevilmumbo[8] = {19, SFX_5C4_UNKNOWN, 22, 18000, 1, 500, 5000, 0};
s16 D_80804254_chevilmumbo[12] = {19, SFX_662_MINGY_JONGO_UNKNOWN, 13, 243, 268, 25, 18000, 24000, 1, 2500, 5000, 0};
s16 D_8080426C_chevilmumbo[8] = {19, SFX_3FF_CLAW_SWIPE, 22, 20000, 1, 250, 2500, 0};
f32 D_8080427C_chevilmumbo[3] = {0.0f, -3e+01f, -275.0f};
f32 D_80804288_chevilmumbo[3] = {0.0f, 67.0f, -4.4e+02f};
f32 D_80804294_chevilmumbo[3] = {0.0f, -68.0f, -75.0f};
s16 D_808042A0_chevilmumbo[24] = {
    2064, 29, ASSET_9DD_SPRITE_SMOKE_1, 27, -550, -650, 32, 16639, 16639, 34, 25, 35, 40, 51, 21, 0, 230, 42,
    0, 10, 512, 640, 0, 0
};
s16 D_808042D0_chevilmumbo[18] = {
    272, 29, ASSET_81D_MODEL_CCL_PARTICLE_UNKNOWN, 43, 1024, 1152, 34, 128, 179, 2560, 3840, 21, 25, 128, 51, 3, 0, 0
};
s16 D_808042F4_chevilmumbo[8] = {19, SFX_41F_ORANGE_SPLAT, 24, 13, 166, 192, 0, 0};
s16 D_80804304_chevilmumbo[36] = {
    29, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 22, 512, 21, 0, 153, 43, 230, 384, 34, 25, 76, 12, 25, 11, 40, 60,
    25, 75, 27, -400, -500, 39, -250, -250, 250, 250, 46, -45, 0, 350, -45, 359, 350, 0
};
s16 D_8080434C_chevilmumbo[30] = {
    29, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 22, 512, 21, 0, 153, 43, 102, 166, 34, 25, 76, 12, 25, 11, 20, 20,
    50, 155, 27, -800, -350, 39, -250, -250, 250, 250, 0, 0
};
f32 D_80804388_chevilmumbo[4] = {0.4798f, 0.52f, 0.56f, -1.0f};
f32 D_80804398_chevilmumbo[3] = {0.2805f, 0.46f, -1.0f};
f32 D_808043A4_chevilmumbo[4] = {0.19f, 0.35f, 0.66f, -1.0f};
f32 D_808043B4_chevilmumbo[4] = {0.24f, 0.4f, 0.57f, -1.0f};
f32 D_808043C4_chevilmumbo[4] = {0.44f, 0.8f, 0.12f, -1.0f};
f32 D_808043D4_chevilmumbo[4] = {0.15f, 0.32f, 0.55f, -1.0f};
f32 D_808043E4_chevilmumbo[4] = {295.0f, 225.0f, 225.0f, 110.0f};
f32 D_808043F4_chevilmumbo[3] = {0.0f, 0.0f, -400.0f};
f32 D_80804400_chevilmumbo[3] = {0.0f, 0.0f, 0.0f};
s16 D_8080440C_chevilmumbo[4] = {14, 8, 16, -1};
s16 D_80804414_chevilmumbo[4] = {28, 22, 30, -1};
s16 D_8080441C_chevilmumbo[6] = {10, 12, 6, 61, -1, 0};
s16 D_80804428_chevilmumbo[4] = {24, 26, 20, -1};
s16 D_80804430_chevilmumbo[2] = {18, -1};
s16 D_80804434_chevilmumbo[2] = {18, -1};
s16 D_80804438_chevilmumbo[2] = {1, -1};
s16 D_8080443C_chevilmumbo[2] = {18, -1};
s16 D_80804440_chevilmumbo[16] = {1, 18, 24, 26, 20, 10, 12, 6, 14, 8, 16, 28, 22, 30, 61, -1};
ActorData D_80804460_chevilmumbo = {MARKER_05B_MINGY_JONGO, PROP_37C_MINGY_JONGO, ASSET_665_MODEL_MUMBO, 1, D_80804090_chevilmumbo, func_8080129C_chevilmumbo, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{128, 356}}, func_808023E8_chevilmumbo, func_80108ED0,
    0x98, 0, func_8080241C_chevilmumbo, actor_new, {{-32768, 1024}}, func_80802618_chevilmumbo,
    NULL};
s16 D_808044A8_chevilmumbo[30] = {
    29, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 22, 512, 21, 0, 153, 43, 192, 256, 34, 204, 256, 64, 89, 45, 100, 200, 14, 40, 60, 27, -150, -100, 39, -200,
    -200, 200, 200, 0
};
s32 D_808044E4_chevilmumbo[3] = {0xFF, 0x60, 0xFF};
ActorData D_808044F0_chevilmumbo = {MARKER_05C_MINGY_JONGO_SPELL, PROP_37D_MINGY_JONGO_SPELL, ASSET_69D_MODEL_MINGY_JONGO_SPELL, 1, NULL, func_808030AC_chevilmumbo, func_80105834, func_808035A8_chevilmumbo,
    0, 0, 0.0f, 0, 0, {{2, 4100}}, func_80803358_chevilmumbo, func_80108ED0, 0, 0,
    func_80803388_chevilmumbo, actor_new, {{0, 0}}, func_808034C8_chevilmumbo,
    NULL};
f32 D_80804538_chevilmumbo[3] = {661.0f, 0.0f, 310.0f};
ActorData D_80804544_chevilmumbo = {MARKER_05D_MINGY_JONGO_FLOOR_SLAB, PROP_37E_MINGY_JONGO_FLOOR_SLAB, ASSET_823_MODEL_CCL_MINGY_JONGO_FLOOR_SLAB, 1, NULL, func_80803700_chevilmumbo, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3076}}, func_80803918_chevilmumbo, NULL, 0, 0, func_80803920_chevilmumbo,
    actor_new, {{-32768, 2}}, func_8080395C_chevilmumbo, NULL};
ActorData D_8080458C_chevilmumbo = {MARKER_158_GENERIC, PROP_380_MINGY_JONGO_WAND_GLOW, ASSET_6B6_MODEL_WAND_GLOW, 1, NULL, func_80803B50_chevilmumbo, func_80105834, func_8080398C_chevilmumbo,
    0x7D0, 0, 0.0f, 0, 0, {{2, 4}}, func_80803B48_chevilmumbo, NULL, 0, 0, func_80803B28_chevilmumbo,
    actor_new, {{-32768, 2}}, func_80803C88_chevilmumbo, NULL};

void func_80800000_chevilmumbo(Actor* actor)
{
    EvilmumboMem* temp_v0;
    f32 sp20[3];

    temp_v0 = (EvilmumboMem*)actor_getAdditionalMem(actor, 0U);
    if ((temp_v0->unk95 == 3) && (character_inLedgeState(character_getActiveIndex()) == 0))
    {
        ml_vec3f_copy(sp20, actor->position);
        sp20[1] += 100.0f;
        if (_plcamera_entrypoint_9(character_getActiveIndex(), sp20, 0.25f) == 0)
        {
            temp_v0->unk95 = 0;
            func_808000BC_chevilmumbo(actor);
        }
    }
}

void func_80800098_chevilmumbo(Actor* arg0) {
    _capod_entrypoint_3(0U);
}

void func_808000BC_chevilmumbo(Actor* actor)
{
    EvilmumboMem* sp1C;

    sp1C = (EvilmumboMem*)actor_getAdditionalMem(actor, 0U);
    switch (sp1C->unk95)
    {
    case 1:
    case 2:
        func_80800098_chevilmumbo(actor);
    case 0:
    case 3:
        sp1C->unk95 = 3U;
        func_800F4AF4(character_getActiveIndex(), 0x14);
        break;
    }
    func_80800000_chevilmumbo(actor);
}

void func_80800144_chevilmumbo(Actor* arg0, s32 arg1, s32 arg2)
{
    EvilmumboMem* sp1C;

    sp1C = (EvilmumboMem*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        func_800F4B20(character_getActiveIndex());
    case 0:
        _capod_entrypoint_2(arg0->unk0, 3U, 0);
    case 1:
        _capod_entrypoint_8(1);
        sp1C->unk95 = 2;
        _gcdialogcamera_entrypoint_6(arg0->unk0);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }

}
void func_808001F4_chevilmumbo(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3)
{
    EvilmumboMem* sp1C;

    sp1C = (EvilmumboMem*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        func_800F4B20(character_getActiveIndex());
    case 0:
        _capod_entrypoint_2(arg0->unk0, 3U, arg2);
    case 2:
        sp1C->unk95 = 1;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

void func_80800290_chevilmumbo(Actor* arg0)
{
    EvilmumboMem* sp1C;
    sp1C = (EvilmumboMem*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        func_800F4B20(character_getActiveIndex());
        break;
    case 1:
    case 2:
        func_80800098_chevilmumbo(arg0);
    }
    sp1C->unk95 = 0;
}

void func_80800300_chevilmumbo(Actor* arg0)
{
    func_8008F8B0();
    func_8008F8D8(1);
    func_8008F938(1);
    func_8008F904(actor_sendGotoDone, arg0->unk0);
    func_8008F990(D_80804294_chevilmumbo, 200.0f);
}

void func_80800354_chevilmumbo(Actor* arg0, s16 arg1, s32 arg2)
{
    s32 var_a1;
    s32 var_v0;

    if (arg0->unk64_20)
    {
        var_v0 = ZOOMBOX_SPRITE_77_MINGY_JONGO;
    }
    else
    {
        var_v0 = ZOOMBOX_SPRITE_10_MUMBO;
    }
    if (arg2 != 0)
    {
        var_v0 = arg2;
    }
    if (arg1 == ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN)
    {
        var_a1 = 0x46;
    }
    else
    {
        var_a1 = 7;
    }
    gcdialog_showDialog((s32)arg1, var_a1, arg0->position, arg0->unk0, 0, 0, var_v0);
    arg0->unk74_30 = 1;
}

void func_808003DC_chevilmumbo(Actor* arg0, s32 arg1)
{
    EvilmumboMem* sp3C;
    f32 sp30[3];

    sp3C = (EvilmumboMem*)actor_getAdditionalMem(arg0, 0U);
    switch (sp3C->unk90)
    {
        case 1:
            func_80090708(0);
            break;
        case 4:
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1U), 60.0f, 0.0f);
            break;
        case 8:
            func_800F4CC0(character_getActiveIndex());
            func_800FDC28(0xAU);
            func_80800ECC_chevilmumbo(arg0, 1);
            break;
    }
    sp3C->unk90 = (s8)arg1;
    switch (sp3C->unk90)
    {
        case 1:
            func_80090734(2, arg0->position);
            func_800F4CEC(character_getActiveIndex(), 0x3FU);
            func_808001F4_chevilmumbo(arg0, 7, 0x20, NULL);
            return;
        case 10:
            func_80800354_chevilmumbo(arg0, ASSET_11E0_DIALOG_MINGY_JONGO_REVEAL, 0);
            return;
        case 6:
            flag_setValueTrue(FLAG3_A33_CCL_MINGY_JONGO_FIGHT_STARTED);
            if (sp3C->unk96 == 0)
            {
                func_808001F4_chevilmumbo(arg0, 1, 0x20, NULL);
                return;
            }
        default:
            return;
        case 8:
            func_80800354_chevilmumbo(arg0, ASSET_11E3_DIALOG_MINGY_JONGO_NO_ESCAPE, 0);
            return;
        case 4:
            actor_disableCollision(arg0);
            if (game_isReplayMinigame() == 0)
            {
                collectable_spawnItem(0x47U, TYPE_1_JIGGY, NULL, 1U, arg0->unk0);
                func_808001F4_chevilmumbo(arg0, 0xF, 0x20, NULL);
                arg0->unk58 = 2.0f;
                return;
            }
            func_808003DC_chevilmumbo(arg0, 9);
            return;
        case 9:
            func_808001F4_chevilmumbo(arg0, 9, 0x20, NULL);
            ml_vec3f_copy(sp30, arg0->position);
            sp30[1] -= 100.0f;
            _chexploder_entrypoint_3(arg0, sp30, 3U);
            return;
        case 5:
            if (game_isReplayMinigame() != 0) {
                _gcfrontend_entrypoint_10();
            }
            else {
                func_80800290_chevilmumbo(arg0);
                func_80090708(0);
            }
            actor_mark_delete(arg0);
            return;
        case 7:
            flag_setValueTrue(FLAG3_A32_CCL_MINGY_JONGO_FIGHT_ENDED);
            func_808001F4_chevilmumbo(arg0, 3, 0x20, NULL);
            break;
    }
}

void func_80800670_chevilmumbo(Actor* actor)
{
    f32 sp44[3];
    EvilmumboMem* temp_s1;

    temp_s1 = (EvilmumboMem*)actor_getAdditionalMem(actor, 0U);
    ml_vec3f_copy(sp44, actor->position);

    while (ml_vec3f_is_equal(sp44, actor->position) || ml_vec3f_distance_sq(sp44, EVILMUMBO_DATA(actor)->unk0) < 62500.0f)
    {
        ml_vec3f_copy(sp44, temp_s1->unk0[rand_iBounded(0, temp_s1->unk91)]);
    }

    ml_vec3f_copy(actor->position, sp44);
}

void func_80800774_chevilmumbo(Actor* actor)
{
    func_801032B0(actor, ASSET_816_MODEL_MINGY_JONGO, actor->unk0->unk16);
    actor->unk64_20 = 1;
    _suexpression_entrypoint_4(actor_getAdditionalMem(actor, 1U), 0x77);
}

void func_808007C4_chevilmumbo(Actor* arg0, s32 arg1)
{
    EvilmumboMem* sp2C;

    sp2C = (EvilmumboMem*)actor_getAdditionalMem(arg0, 0U);
    switch (arg0->unk70_10)
    {
        case 6:
            func_80800774_chevilmumbo(arg0);
            arg0->unk6C_0 = 0;
            _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 8, 1, 0);
            func_800FDC28(1U);
            break;
        case 4:
            arg0->unk74_29 = 0;
            break;
        case 9:
        case 19:
            arg0->unk74_29 = 0;
            break;
        case 12:
            func_8010A800(arg0, 1);
            break;
        case 11:
            actor_enableCollision(arg0);
            arg0->unk64_16 = 1;
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
        case 21:
            sp2C->unk84 = 2;
            sp2C->unk85 = 1;
            sp2C->unk86 = 2;
            sp2C->unk87 = 1;
            sp2C->unk88 = 2;
            sp2C->unk89 = 2;
            sp2C->unk8A = 1;
            sp2C->unk8B = 2;
            sp2C->unk8C = 2;
            sp2C->unk8D = 2;
            ml_vec3f_copy(arg0->position, D_8080427C_chevilmumbo);
            func_80800774_chevilmumbo(arg0);
            arg0->unk74_29 = 1;
            return;
        case 2:
            func_80800300_chevilmumbo(arg0);
            return;
        case 1:
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1U), 0.0f, 0.0f);
            return;
        case 5:
            func_808001F4_chevilmumbo(arg0, 5, 0x20, NULL);
            return;
        case 4:
            arg0->unk74_29 = 1;
            return;
        case 7:
        case 13:
            arg0->unk74_29 = 1;
            return;
        case 8:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080414C_chevilmumbo);
            arg0->unk6C_0--;
            return;
        case 10:
            func_8010A800(arg0, 2);
            func_80101EE4(arg0, 0.677f);
            func_80101CDC(arg0, 0.75f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804140_chevilmumbo);
            return;
        case 9:
            if ((s32)sp2C->unk93 < 5)
            {
                arg0->unk58 = 0.0f;
                return;
            }
            arg0->unk58 = 0.5f;
            return;
        case 19:
            if ((s32)sp2C->unk93 < 5)
            {
                arg0->unk58 = 2.0f;
            }
            else
            {
                arg0->unk58 = 3.0f;
            }
            arg0->unk74_29 = 0;
            return;
        case 14:
            ml_vec3f_copy(EVILMUMBO_DATA(arg0)->unk10, arg0->position);
            EVILMUMBO_DATA(arg0)->unkC = 500.0f;
            if (rand_percentChance(0.5f) != 0)
            {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804190_chevilmumbo);
                return;
            }
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804198_chevilmumbo);
            return;
        case 18:
            func_808001F4_chevilmumbo(arg0, 0xD, 0x30, NULL);
            func_80800354_chevilmumbo(arg0, ASSET_11E5_DIALOG_MINGY_JONGO_DISGUISE_RUINED, 0);
            return;
        case 12:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804140_chevilmumbo);
            func_80800670_chevilmumbo(arg0);
            arg0->rotation[1] = func_800F1DF4(arg0->position, EVILMUMBO_DATA(arg0)->unk0);
            func_80101CDC(arg0, 0.75f);
            return;
        case 11:
            arg0->unk58 = 0.0f;
            actor_disableCollision(arg0);
            arg0->unk64_16 = 0;
            return;
        case 15:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808041C0_chevilmumbo);
            func_80090734(2, arg0->position);
            sp2C->unk92 = 0;
            func_80800144_chevilmumbo(arg0, 3, 1);
            func_80800354_chevilmumbo(arg0, ASSET_11E1_DIALOG_MINGY_JONGO_DEFEAT, 0);
            arg0->unk50 = arg0->rotation[1];
            EVILMUMBO_DATA(arg0)->unkC = 4.5f;
            return;
        case 16:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808041C0_chevilmumbo);
            arg0->unk58 = 7.0f;
            return;
        case 20:
            if (sp2C->unk95)
            {
                func_80800290_chevilmumbo(arg0);
            }
            func_800FDC28(0U);
        default:
            return;
    }
}

void func_80800C50_chevilmumbo(Actor* actor)
{
    EvilmumboMem* sp1C;
    sp1C = (EvilmumboMem*)actor_getAdditionalMem(actor, 0U);
    actor->unk79_4++;
    sp1C->unk93--;
    switch (actor->unk79_4)
    {
        case 1:
            if (rand_f() != 0.0f)
            {
                sp1C->unk87 = 2;
                sp1C->unk94 = 0;
            }
            else
            {
                sp1C->unk88 = 2;
                sp1C->unk85 = 1;
                sp1C->unk94 = 1;
            }
            break;
        case 2:
            if (rand_f() != 0.0f)
            {
                sp1C->unk89 = 2;
                sp1C->unk94 = 2;
            }
            else
            {
                sp1C->unk8A = 2;
                sp1C->unk94 = 3;
            }
            break;
        case 3:
            if (sp1C->unk88 == 2)
            {
                sp1C->unk87 = 2;
                sp1C->unk94 = 0;
            }
            else
            {
                sp1C->unk88 = 2U;
                sp1C->unk85 = 1;
                sp1C->unk94 = 1;
            }
            break;
        case 4:
            sp1C->unk86 = 2;
            sp1C->unk94 = 5;
            break;
        case 5:
            sp1C->unk8B = 2;
            sp1C->unk8C = 2;
            sp1C->unk94 = 6;
            break;
        case 6:
            if (sp1C->unk8A == 2)
            {
                sp1C->unk89 = 2;
                sp1C->unk94 = 2;
            }
            else
            {
                sp1C->unk8A = 2U;
                sp1C->unk94 = 3;
            }
            break;
        case 7:
            sp1C->unk86 = 3;
            sp1C->unk94 = 4;
            break;
        case 8:
            sp1C->unk94 = 7;
            break;
    }
    if (sp1C->unk93 > 0)
    {
        func_808007C4_chevilmumbo(actor, 0xE);
        _chexploder_entrypoint_3(actor, actor->position, 3U);
        return;
    }
    func_808007C4_chevilmumbo(actor, 0xF);
}

s32 func_80800E50_chevilmumbo(Actor* actor)
{
    f32 temp_f0;

    temp_f0 = mlDiffDegF(actor->unk54, actor->rotation[1]);

    if ((temp_f0 < -3.0f) || (temp_f0 > 3.0f))
    {

        actor->rotation[1] += temp_f0 * 0.1f;
        return 0;
    }
    else
    {
        return 1;
    }
}

void func_80800ECC_chevilmumbo(Actor* actor, s32 arg1) 
{
    if (((EvilmumboMem*)actor_getAdditionalMem(actor, 0U))->unk93 < 5)
    {
        if (!(actor->unk6C_0))
        {
            actor->unk6C_0 = 4;
        }
    }
    else
    {
        actor->unk6C_0 = 4;
    }
    if (arg1 != 0)
    {
        func_808007C4_chevilmumbo(actor, 7);
        return;
    }
    func_808007C4_chevilmumbo(actor, 8);
}

void func_80800F60_chevilmumbo(Actor* arg0, f32* arg1, f32* arg2)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg1);
    ml_vec3f_copy(sp28, arg1);
    sp34[1] += 50.0f;
    sp28[1] -= 50.0f;
    if (mapModel_intersectLine(sp34, sp28, sp1C, arg0->unk14) != 0)
    {
        arg1[1] = sp28[1];
        func_800F1B78(arg2, sp1C, arg0->rotation[1], 1.0f);
    }
}

void func_80800FF8_chevilmumbo(Actor* arg0)
{
    f32 sp34[3];
    Emitter *sp30;

    _subaddieskeleton_entrypoint_2(arg0->unk0, 0xC, sp34);
    sp30 = func_800BABB8(0, sp34, NULL, arg0->scale, D_808042A0_chevilmumbo);
    func_800BA994(sp30, -0x4B, arg0->unk50, 0x96, -0x4B, arg0->unk50, 0xFA);
    func_800BA22C(sp30, 8);
    arg0->unk50 += EVILMUMBO_DATA(arg0)->unkC;
    if (rand_percentChance(0.2f) != 0)
    {
        EVILMUMBO_DATA(arg0)->unkC = -EVILMUMBO_DATA(arg0)->unkC;
    }
}

void func_808010C4_chevilmumbo(Actor* actor)
{
    f32 sp3C[3];
    f32 sp30[3];
    Emitter *temp_v0;

    _subaddieskeleton_entrypoint_2(actor->unk0, 0xC, sp30);
    sp3C[1] = actor->rotation[1];
    sp3C[0] = 0.0f;
    sp3C[2] = 0.0f;
    func_80800F60_chevilmumbo(actor, sp30, sp3C);
    temp_v0 = func_800BABB8(0, sp30, NULL, actor->scale * 0.25f, D_808042D0_chevilmumbo);
    func_800BA77C(temp_v0, sp3C[0], sp3C[1], sp3C[2]);
    func_800BA22C(temp_v0, 1);
    _subaddieaudioquick_entrypoint_2(actor, sp30, D_808042F4_chevilmumbo);
}

void func_808011B8_chevilmumbo(Actor* arg0)
{
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 1, D_80804304_chevilmumbo);
}
void func_808011F4_chevilmumbo(Actor* actor)
{
    Emitter *sp34;
    f32 sp28[3];
    f32 tempf;

    sp34 = func_800B53A4(4);
    tempf = actor->unk58 * 720.0f;
    ml_vec3f_getVecFromYaw(sp28, tempf, 30);
    ml_vec3f_add(sp28, actor->position);
    func_800BABB8(sp34, sp28, NULL, 1.0f, D_8080434C_chevilmumbo);
    func_800BA22C(sp34, 4);
    if (rand_percentChance(0.4f) != 0)
    {
        func_808011B8_chevilmumbo(actor);
    }
}


// Boss update: per-state behaviour.
void func_8080129C_chevilmumbo(Actor *actor)
{
    extern s16 D_8080415C_chevilmumbo[8];
    extern s16 D_8080416C_chevilmumbo[6];
    extern s16 D_80804178_chevilmumbo[6];
    extern s16 D_80804184_chevilmumbo[6];
    extern s16 D_808041A4_chevilmumbo[14];
    extern s16 D_808041D0_chevilmumbo[6];
    extern s16 D_808041DC_chevilmumbo[6];
    extern s16 D_808041E8_chevilmumbo[8];
    extern s16 D_808041F8_chevilmumbo[8];
    extern s16 D_80804244_chevilmumbo[8];
    extern s16 D_80804254_chevilmumbo[12];
    extern s16 D_8080426C_chevilmumbo[8];
    extern f32 D_80804388_chevilmumbo[4];
    extern f32 D_80804398_chevilmumbo[3];
    extern f32 D_808043A4_chevilmumbo[4];
    extern f32 D_808043B4_chevilmumbo[4];
    extern f32 D_808043C4_chevilmumbo[4];
    extern f32 D_808043D4_chevilmumbo[4];

    f32 delta_time;
    EvilmumboMem *data;
    f32 player_pos[3];
    f32 value;

    delta_time = time_getDelta();
    data = actor_getAdditionalMem(actor, 0);

    if (actor->unk7C_12) {
        if (data->unk85 == 1) {
            _subaddieskeleton_entrypoint_2(actor->unk0, 0xB, data->unk78);
        } else {
            _subaddieskeleton_entrypoint_2(actor->unk0, 0xA, data->unk78);
        }
    }

    if (func_8010D23C() != 0) {
        if (func_8010D278() != 0x11) {
            func_8010D254(EVILMUMBO_DATA(actor)->unk0);
        }
    }

    actor->unk54 = func_800F1DF4(actor->position, EVILMUMBO_DATA(actor)->unk0);

    func_8008FB10(actor->position, actor->scale * 300.0f, actor->scale * -25.0f,
                  actor->scale * 150.0f);

    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);

    switch (actor->unk70_10) {
        default:
            break;

        case 1:
            actor->unk74_0 = 2;

            data->unk8F = 1;
            data->unk8E = 0;

            if (func_80101E14(actor, 0.3f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_8080416C_chevilmumbo);
            } else if (func_80101E14(actor, 0.7f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80804178_chevilmumbo);
            }

            if (data->unk90 == 0 && activePlayer_includedInTransformMask(1)) {
                if (_subaddiedialog_entrypoint_3(actor->position, (s32) actor->rotation[1],
                                                 0x1F4, 0x5A, 6)) {
                    func_808007C4_chevilmumbo(actor, 2);
                }
            }
            break;

        case 2:
            actor->unk74_0 = 2;

            data->unk8F = 1;
            data->unk8E = 0;

            if (func_80101E14(actor, 0.3f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_8080416C_chevilmumbo);
            } else if (func_80101E14(actor, 0.7f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80804178_chevilmumbo);
            }

            if (data->unk90 == 1 && func_80101E14(actor, 0.999f)) {
                func_808003DC_chevilmumbo(actor, 0);

                actor->unk74_0 = 1;

                actor->unk7A_9 = 3;

                actor->unk7A_12 = 3;
                actor->unk6C_0 = 0;
                actor->unk70_22 = 1;

                func_808007C4_chevilmumbo(actor, 3);
            }
            break;

        case 3:
            if (func_80101E14(actor, 0.2f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80804184_chevilmumbo);
            }

            if (actor->unk6C_0 < 100) {
                actor->unk6C_0++;
                if (actor->unk6C_0 < 20) {
                    actor->unk7A_9 = 3;
                } else if (actor->unk6C_0 < 40) {
                    actor->unk7A_9 = 2;
                } else if (actor->unk6C_0 < 60) {
                    actor->unk7A_9 = 1;
                } else {
                    actor->unk7A_9 = 0;
                    actor->unk7A_12 = 1;
                }
            } else if (rand_percentChance(0.3f) && (s32) actor->unk7A_9 < 3) {
                actor->unk7A_12 = 1;
            } else if (rand_percentChance(0.05f) && (s32) actor->unk7A_9 > 0) {
                actor->unk7A_12 = 2;
            }

            if (func_80101E14(actor, 0.999f)) {
                actor->unk74_0 = 1;

                func_80800354_chevilmumbo(actor, ASSET_11DF_DIALOG_MINGY_JONGO_DISGUISED_MEET, 0);
                func_80800144_chevilmumbo(actor, 3, 1);
                func_808007C4_chevilmumbo(actor, 4);
            }
            break;

        case 5:
            if (func_80101DDC(actor)) {
                data->unk8F = 0;
                func_808007C4_chevilmumbo(actor, 6);
                ml_vec3f_copy(actor->position, ((f32 *)&D_8080427C_chevilmumbo));
            } else if (func_80101E14(actor, 0.87f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808041D0_chevilmumbo);
            } else if (func_80101E14(actor, 0.76f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808041DC_chevilmumbo);
            } else if (func_80101E4C(actor, D_80804388_chevilmumbo)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808041E8_chevilmumbo);
            }
            break;

        case 17:
            if (!actor->unk74_30) {
                func_8010D254(player_pos);

                if (player_pos[1] >= -70.0f && func_8008FA60(1, 0) && activePlayer_isStable()) {
                    func_800FDC28(1);
                    func_80090734(1, actor->position);

                    func_808001F4_chevilmumbo(actor, 0xB, 0x20, 0);

                    func_80800354_chevilmumbo(actor, ASSET_11E2_DIALOG_MINGY_JONGO_RETURN, 0);

                    flag_setValueTrue(FLAG3_A33_CCL_MINGY_JONGO_FIGHT_STARTED);
                }
            }
            break;

        case 6:
            if (func_80101E14(actor, 0.79f)) {
                data->unk8E = 1;
            }

            if (rand_percentChance(0.2f)) {
                if (data->unk8D == 1) {
                    data->unk8D = 2;
                } else {
                    data->unk8D = 1;
                }
            }

            if (func_80101DDC(actor)) {
                _gcfrontend_entrypoint_9(0x2B);
                flag_setValueTrue(FLAG_408_HAS_ENTERED_MINGY_JONGO_FIGHT);
                func_808007C4_chevilmumbo(actor, 8);
            } else if (func_80101E4C(actor, D_80804398_chevilmumbo)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808041F8_chevilmumbo);
            }
            break;

        case 7:
            func_80800E50_chevilmumbo(actor);

            if (data->unk90 == 3) {
                actor->unk74_29 = 0;

                if (func_80800E50_chevilmumbo(actor)) {
                    func_808003DC_chevilmumbo(actor, 0);
                    func_808007C4_chevilmumbo(actor, 8);
                }
            } else {
                actor->unk74_29 = 1;

                if (func_80101E14(actor, 0.999f)) {
                    func_808003DC_chevilmumbo(actor, 3);
                }
            }
            break;

        case 8:
            if (func_80101E14(actor, 0.25f)) {
                actor_queueSpawnCall(actor, 2);
            } else if (func_80101E14(actor, 0.52f)) {
                actor_queueSpawnCall(actor, 1);

                sfx_playFadeShorthand(((((s32) rand_fBounded(18000.0f, 24000.0f) >> 5) & 0x3FF) << 11) +
                                  ((u16) (u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) +
                                  SFX_48F_GRUNTY_SPELL_ATTACK_1,
                              actor->position, 0x138809C4);
            } else if (func_80101E14(actor, 0.3f)) {
                sfx_playFadeShorthand(((((s32) rand_fBounded(18000.0f, 24000.0f) >> 5) & 0x3FF) << 11) +
                                  ((u16) (u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) +
                                  SFX_5F9_MINGY_JONGO_ATTACK_1,
                              actor->position, 0x138809C4);
            } else if (func_80101DDC(actor)) {
                if (!actor->unk64_19) {
                    func_808003DC_chevilmumbo(actor, 2);
                    func_808007C4_chevilmumbo(actor, 0xD);
                } else {
                    if (actor->unk6C_0 != 0) {
                        func_808007C4_chevilmumbo(actor, 9);
                    } else {
                        func_808007C4_chevilmumbo(actor, 0x13);
                    }
                }
            }

            func_80800E50_chevilmumbo(actor);
            break;

        case 13:
            switch (data->unk90) {
                case 8:
                case 10:
                    break;
                case 2:
                    if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                        func_808003DC_chevilmumbo(actor, 0xA);
                    }
                    break;

                case 6:
                    if (flag_getValue(FLAG3_A33_CCL_MINGY_JONGO_FIGHT_STARTED)) {
                        func_808003DC_chevilmumbo(actor, 8);
                    }
            }
            break;

        case 9:
            if (data->unk90 == 0) {
                if (actor->unk58 >= 0.0f) {
                    actor->unk58 -= delta_time;
                } else {
                    if (data->unk93 >= 5) {
                        func_808007C4_chevilmumbo(actor, 8);
                    } else {
                        func_808007C4_chevilmumbo(actor, 0xA);
                    }
                }
            }

            func_80800E50_chevilmumbo(actor);
            break;

        case 19:
            switch (data->unk90) {
                case 2:
                    break;
                case 0:
                    if (actor->unk58 >= 0.0f) {
                        actor->unk58 -= delta_time;
                    } else {
                        // Matching: both branches are identical on purpose.
                        if (data->unk93 >= 5) {
                            func_808007C4_chevilmumbo(actor, 0xA);
                        } else {
                            func_808007C4_chevilmumbo(actor, 0xA);
                        }
                    }
            }

            func_80800E50_chevilmumbo(actor);
            break;

        case 10:
            actor->unk58 += delta_time;

            if (func_80101DDC(actor)) {
                func_808007C4_chevilmumbo(actor, 0xB);
                _subaddiefade_entrypoint_1(actor, 0);
            } else {
                value = ml_map_f(func_80101F24(actor), 0.66f, 0.95f, 255.0f, 0.0f);

                _subaddiefade_entrypoint_1(actor, (s32) value);

                _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80804244_chevilmumbo,
                                                 0.19f);
            }

            if (func_80101F24(actor) < 0.95f) {
                func_808011F4_chevilmumbo(actor);
            }
            break;

        case 11:
            actor->unk58 += delta_time;

            if (actor->unk58 >= 1.0f) {
                func_808007C4_chevilmumbo(actor, 0xC);
            }
            break;

        case 12:
            actor->unk58 += delta_time;

            if (func_80101DDC(actor)) {
                _subaddiefade_entrypoint_8(actor, 0xFF);
                func_80800ECC_chevilmumbo(actor, 0);
                break;
            } else {
                value = ml_map_f(func_80101F24(actor), 0.0f, 0.8f, 0, 255.0f);

                _subaddiefade_entrypoint_1(actor, (s32) value);
            }

            if (func_80101F24(actor) < 0.75f) {
                func_808011F4_chevilmumbo(actor);
            }
            break;

        case 14:
            if (EVILMUMBO_DATA(actor)->unkC > 0.0f ||
                EVILMUMBO_DATA(actor)->unk10[1] < actor->position[1]) {
                actor->position[1] += EVILMUMBO_DATA(actor)->unkC * delta_time;

                EVILMUMBO_DATA(actor)->unkC -= 2500.0f * delta_time;
            }

            if (actor->position[1] < EVILMUMBO_DATA(actor)->unk10[1]) {
                actor->position[1] = EVILMUMBO_DATA(actor)->unk10[1];
            }

            if (actor->position[1] == EVILMUMBO_DATA(actor)->unk10[1] &&
                func_80101DDC(actor)) {
                if (!flag_getAndSetValue(FLAG_423_DIALOG_CCL_MINGY_JONGO_DISGUISE_RUINED, 1)) {
                    func_808007C4_chevilmumbo(actor, 0x12);
                } else {
                    func_808007C4_chevilmumbo(actor, 0xA);
                }
            }
            break;

        case 18:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80804244_chevilmumbo,
                                             0.19f);
            break;

        case 15:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80804244_chevilmumbo,
                                             D_808043A4_chevilmumbo);
            break;

        case 16:
            switch (data->unk90) {
                case 4:
                case 9:
                    break;
                case 0:
                    value = func_80101F24(actor);

                    if (value > 0.25f && value < 0.6f) {
                        _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                                        D_808041A4_chevilmumbo);
                    }

                    if (func_80101E14(actor, 0.6f)) {
                        _chexploder_entrypoint_3(actor, actor->position, 0);
                    }

                    if (actor->unk7C_12) {
                        if (func_80101F24(actor) > 0.38f) {
                            if (globalTimer_getTimeMasked(1)) {
                                func_80800FF8_chevilmumbo(actor);
                            }
                        }

                        if (func_80101E14(actor, 0.9f)) {
                            func_808010C4_chevilmumbo(actor);
                        }
                    }

                    if (func_80101E14(actor, 0.8f)) {
                        func_800FDC28(0);
                    }

                    actor->unk58 -= time_getDelta();

                    if (func_80101DDC(actor) && actor->unk58 <= 0.0f) {
                        func_808003DC_chevilmumbo(actor, 4);
                    }
                    break;

                case 7:
                    if (!flag_getValue(FLAG3_A32_CCL_MINGY_JONGO_FIGHT_ENDED)) {
                        func_808003DC_chevilmumbo(actor, 5);
                    }
            }

        case 20:
            break;
    }

    switch (func_801022E4(actor)) {
        case 0x36E:
            if (actor->unk74_29) {
                _subaddieaudioquick_entrypoint_4(actor, actor->position, D_8080415C_chevilmumbo,
                                                 D_808043B4_chevilmumbo);
            }

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_8080426C_chevilmumbo,
                                             0.78f);
            break;
        case 0x480:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80804254_chevilmumbo,
                                             D_808043C4_chevilmumbo);
            break;
        case 0x36C:
            if (func_80101E4C(actor, D_808043D4_chevilmumbo)) {
                _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80804254_chevilmumbo,
                                                 D_808043D4_chevilmumbo);
            }
    }

    if ((s32) actor->unk70_10 >= 7) {
        if (actor->unk7A_9 == 3) {
            data->unk8D = 2;
        }
    }

    if (data->unk92 == 1) {
        func_800D2498(0xFB, data->unk93, 0);
    }

    func_80800000_chevilmumbo(actor);
}

void func_808023E8_chevilmumbo(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_8080241C_chevilmumbo(Actor *actor)
{
    Prop *props[10];
    EvilmumboMem *state;
    s32 unk_2;
    s32 i;

    state = actor_getAdditionalMem(actor, 0);
    unk_2 = _glcutDll_entrypoint_20();
    ml_vec3f_copy(actor->position, D_80804288_chevilmumbo);
    if (collectable_isSpawned(JIGGY_47_CCL_BOSS_MINGY_JONGO, TYPE_1_JIGGY) && !unk_2 && !game_isReplayMinigame()) {
        _chintrotext_entrypoint_2(1);
        actor_mark_delete(actor);
        return;
    }
    state->unk91 = _gccubesearch_entrypoint_9(PROP_226_POINT_C_UNKNOWN, props, 10);
    for (i = 0; i < state->unk91; i++) {
        ml_vec3s_to_vec3f(state->unk0[i], props[i]->position);
    }
    actor->scale = 0.5f;
    state->unk84 = 1;
    state->unk85 = 0;
    state->unk86 = 1;
    state->unk87 = 1;
    state->unk88 = 1;
    state->unk89 = 1;
    state->unk8A = 1;
    state->unk8B = 1;
    state->unk8C = 1;
    state->unk8D = 1;
    _suexpression_entrypoint_7(actor, 1, 16);
    if (!unk_2) {
        actor_queueSpawnCall(actor, 0);
    }
    flag_setValueFalse(FLAG3_A32_CCL_MINGY_JONGO_FIGHT_ENDED);
    flag_setValueFalse(FLAG3_A33_CCL_MINGY_JONGO_FIGHT_STARTED);
    state->unk93 = 8;
    state->unk92 = 0;
    actor->unk64_19 = flag_getValue(FLAG_408_HAS_ENTERED_MINGY_JONGO_FIGHT);
    if (unk_2) {
        func_808007C4_chevilmumbo(actor, 21);
        return;
    }
    if (flag_getValue(FLAG_408_HAS_ENTERED_MINGY_JONGO_FIGHT)) {
        func_80800774_chevilmumbo(actor);
        func_808007C4_chevilmumbo(actor, 17);
        state->unk96 = 1;
        ml_vec3f_copy(actor->position, ((f32 *)&D_8080427C_chevilmumbo));
        return;
    }
    func_808007C4_chevilmumbo(actor, 1);
}

s32 func_80802618_chevilmumbo(Actor *actor, s32 event, s32 event_data)
{
    extern f32 D_808043E4_chevilmumbo[4];
    extern f32 D_808043F4_chevilmumbo[3];
    extern f32 D_80804400_chevilmumbo[3];
    extern s16 D_8080440C_chevilmumbo[4];
    extern s16 D_80804414_chevilmumbo[4];
    extern s16 D_8080441C_chevilmumbo[6];
    extern s16 D_80804428_chevilmumbo[4];
    extern s16 D_80804430_chevilmumbo[2];
    extern s16 D_80804434_chevilmumbo[2];
    extern s16 D_80804438_chevilmumbo[2];
    extern s16 D_8080443C_chevilmumbo[2];
    extern s16 D_80804440_chevilmumbo[16];

    EvilmumboMem *state;
    s32 arg_lo;
    s32 arg_hi;

    state = actor_getAdditionalMem(actor, 0);

    switch (event) {
        case EVENT_32_PLAYER_GOTO_DONE:
            func_808003DC_chevilmumbo(actor, 1);
            break;

        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return 0;
            }

            func_80800354_chevilmumbo(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0);

            break;

        case EVENT_9F_PLAYER_DIED:
            func_808007C4_chevilmumbo(actor, 0x14);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (((s16 *) &event_data)[0]) {
                case ASSET_11DF_DIALOG_MINGY_JONGO_DISGUISED_MEET:
                    func_808007C4_chevilmumbo(actor, 5);
                    break;

                case ASSET_11E2_DIALOG_MINGY_JONGO_RETURN:
                    state->unk92 = 1;
                    func_80800ECC_chevilmumbo(actor, 1);
                    func_80090708(0);
                    func_800FDC28(0xA);
                    func_808000BC_chevilmumbo(actor);
                    break;

                case ASSET_11E0_DIALOG_MINGY_JONGO_REVEAL:
                    actor->unk64_19 = 1;
                    state->unk92 = 1;
                    func_808003DC_chevilmumbo(actor, 6);
                    break;

                case ASSET_11E1_DIALOG_MINGY_JONGO_DEFEAT:
                    func_80800144_chevilmumbo(actor, 2, 1);
                    func_808003DC_chevilmumbo(actor, 0);
                    func_808007C4_chevilmumbo(actor, 0x10);
                    func_808001F4_chevilmumbo(actor, 0x11, 0x20, 0);
                    break;

                case ASSET_11E3_DIALOG_MINGY_JONGO_NO_ESCAPE:
                    func_800A51C0();
                    func_808003DC_chevilmumbo(actor, 0);
                    func_808000BC_chevilmumbo(actor);
                    break;

                case ASSET_11E5_DIALOG_MINGY_JONGO_DISGUISE_RUINED:
                    func_808000BC_chevilmumbo(actor);
                    func_808007C4_chevilmumbo(actor, 0xA);
                    break;
                case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
                    if (((s16 *) &event_data)[1] == 1) {
                        _gcfrontend_entrypoint_11();
                    } else {
                        _gcfrontend_entrypoint_10();
                    }
            }

            actor->unk74_30 = 0;
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (event_data) {
                case 1:
                    func_80800144_chevilmumbo(actor, 3, 1);
                    return 4;

                case 3:
                    func_80800290_chevilmumbo(actor);
                    return 4;

                case 0xF:
                    func_808003DC_chevilmumbo(actor, 9);
                    return 4;

                case 9:
                    func_808003DC_chevilmumbo(actor, 7);
                    return 4;

                case 2:
                default:
                    return 3;
            }

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808043E4_chevilmumbo,
                                         actor->scale);

            if ((s32) actor->unk70_10 < 5) {
                _gcdialogcamera_entrypoint_4(D_808043F4_chevilmumbo);
            }

            break;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            arg_lo = event_data & 0xFFFF;
            arg_hi = (event_data & 0xFFFF0000) >> 16;

            if (_gcdialogcamera_entrypoint_0(arg_lo, arg_hi)) {
                func_80800144_chevilmumbo(actor, arg_lo, arg_hi);
            }

            break;

        case EVENT_40_ACTOR_KILLED:
            switch (actor->unk70_10) {
                case 7:
                case 8:
                case 9:
                case 19:
                    func_80800C50_chevilmumbo(actor);
                    break;

                case 10:
                    if (func_80101F24(actor) < 0.75f) {
                        func_80800C50_chevilmumbo(actor);
                    }
                    break;

                case 12:
                    if (func_80101F24(actor) > 0.25f) {
                        func_80800C50_chevilmumbo(actor);
                    }
            }

            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (event_data) {
                case 2: {
                    Actor *spawned;
                    if (actor->unk7C_12) {
                        spawned = spawn_child_actor(PROP_380_MINGY_JONGO_WAND_GLOW, &actor);
                        spawned->unk3C = actor->unk0;
                    }
                    break;
                }
                case 1: {
                    Actor *spawned;
                    f32 spawn_pos[3];
                    if (actor->unk7C_12) {
                        ml_vec3f_copy(spawn_pos, state->unk78);
                    } else {
                        ml_vec3f_copy(spawn_pos, actor->position);
                        spawn_pos[1] += 100.0f;
                    }

                    spawned = func_80108528(PROP_37D_MINGY_JONGO_SPELL, spawn_pos, 0, &actor);
                    spawned->unk3C = actor->unk0;
                    break;
                }

                case 0: {
                    Actor *spawned;
                    spawned = func_80108528(PROP_37E_MINGY_JONGO_FLOOR_SLAB, D_80804400_chevilmumbo, 0, &actor);
                    spawned->unk3C = actor->unk0;
                }
            }

            break;

        case EVENT_90_EXPLODER_CREATED: {
            Actor *exploder;
            exploder = actorList_getFromMarker(event_getPointer());

            actor->unk64_16 = 1;

            _chexploder_entrypoint_9(exploder, 0x15, 0);

            switch (state->unk94) {
                case 0:
                    _chexploder_entrypoint_10(exploder, D_8080440C_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xA, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.25f);
                    break;

                case 1:
                    _chexploder_entrypoint_10(exploder, D_80804414_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xB, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.25f);
                    break;

                case 2:
                    _chexploder_entrypoint_10(exploder, D_8080441C_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xD, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.25f);
                    break;

                case 3:
                    _chexploder_entrypoint_10(exploder, D_80804428_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xC, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.25f);
                    break;

                case 4:
                    _chexploder_entrypoint_10(exploder, D_80804430_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 8, 5);
                    _chexploder_entrypoint_15(exploder, 3, 0.5f);
                    break;

                case 5:
                    _chexploder_entrypoint_10(exploder, D_80804434_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 8, 4);
                    _chexploder_entrypoint_15(exploder, 3, 0.5f);
                    break;

                case 6:
                    _chexploder_entrypoint_10(exploder, D_80804438_chevilmumbo);
                    _chexploder_entrypoint_9(exploder, 0xE, 3);
                    _chexploder_entrypoint_15(exploder, 3, 0.4f);
                    break;

                case 7:
                    _chexploder_entrypoint_16(exploder, ASSET_697_MODEL_MINGY_JONGO_HEAD);
                    _chexploder_entrypoint_10(exploder, D_8080443C_chevilmumbo);
                    _chexploder_entrypoint_15(exploder, 2, 0.4f);
                    _chexploder_entrypoint_6(exploder, 600.0f, 800.0f);
                    _chexploder_entrypoint_13(exploder, 7);
                    _chexploder_entrypoint_14(exploder, 4);
                    _chexploder_entrypoint_12(exploder, 0x3C);

                    sfx_playFadeShorthand(0x7FF19000 + SFX_413_EXPLOSION_1, actor->position, 0x138801F4);

                    state->unk94 = 8;
                    break;

                case 8:
                    sfx_playFadeShorthand(0x7FFF4000 + SFX_413_EXPLOSION_1, actor->position, 0x138801F4);

                    _chexploder_entrypoint_9(exploder, 0xA, 4);
                    _chexploder_entrypoint_9(exploder, 0xB, 4);
                    _chexploder_entrypoint_9(exploder, 0xD, 4);
                    _chexploder_entrypoint_9(exploder, 0xC, 4);
                    _chexploder_entrypoint_9(exploder, 8, 0);
                    _chexploder_entrypoint_9(exploder, 0xE, 4);
                    _chexploder_entrypoint_15(exploder, 2, 0.35f);

                    _chexploder_entrypoint_10(exploder, D_80804440_chevilmumbo);

                    _chexploder_entrypoint_6(exploder, 600.0f, 800.0f);

                    timed_playSfxAtPosition(0.4f, SFX_5F3_EXPLODE, 1.0f, 0x7FFF, actor->position, 2.5e+02f, 5400.0f);

                    actor->unk64_16 = 0;
            }

            break;
        }

        case EVENT_1F_ACTOR_PRE_DRAW:
            func_800DF3E0();
            actor_predrawMethod(actor);

            if (actor->unk64_20) {
                modelRender_setAppendageVisibility(0x21, actor->unk7A_9 + 1);
                modelRender_setAppendageVisibility(4, state->unk84);
                modelRender_setAppendageVisibility(0x14, state->unk85);
                modelRender_setAppendageVisibility(8, state->unk86);
                modelRender_setAppendageVisibility(0xA, state->unk87);
                modelRender_setAppendageVisibility(0xB, state->unk88);
                modelRender_setAppendageVisibility(0xD, state->unk89);
                modelRender_setAppendageVisibility(0xC, state->unk8A);
                modelRender_setAppendageVisibility(0xE, state->unk8B);
                modelRender_setAppendageVisibility(0x15, state->unk8C);
                modelRender_setAppendageVisibility(0x11, state->unk8D);
                modelRender_setAppendageVisibility(0x16, 1);
            } else {
                if (state->unk8F != 0) {
                    modelRender_setAppendageVisibility(5, 1);
                    modelRender_setAppendageVisibility(6, 1);
                } else {
                    modelRender_setAppendageVisibility(5, 0);
                    modelRender_setAppendageVisibility(6, 0);
                }

                if (state->unk8E != 0) {
                    modelRender_setAppendageVisibility(4, 1);
                } else {
                    modelRender_setAppendageVisibility(4, 0);
                }
            }

            break;

        default:
            return 0;
    }
    return 1;
}

ActorData* chevilmumbo_entrypoint_0(void)
{
    return &D_80804460_chevilmumbo;
}
void func_8080300C_chevilmumbo(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        arg0->unk6C_0 = _chlightfader_entrypoint_1(arg0->unk6C_0, 1.4f, 3);
    }
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 0xC, D_808044A8_chevilmumbo);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804220_chevilmumbo);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void func_808030AC_chevilmumbo(Actor* arg0)
{
    f32 sp44;
    Actor* sp40;
    EvilmumboMem* sp3C;
    f32 sp30[3];
    f32 sp2C;

    sp44 = time_getDelta();
    sp40 = actorList_getFromMarker(arg0->unk3C);
    sp3C = actor_getAdditionalMem(sp40, 0U);
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1U, D_80804208_chevilmumbo);
    if (sp3C) {}
    EVILMUMBOSPELL_DATA(arg0)->unk0 += (sp44 * 500.0f);
    if (arg0->unk70_10 == 1)
    {
        func_800C8E54(arg0->unk6C_0, arg0->scale * 400.0f, arg0->scale * 1000.0f);
        light_setColors(arg0->unk6C_0, D_808044E4_chevilmumbo);
        light_setPosition(arg0->unk6C_0, arg0->position);
        if (collectable_isSpawned(JIGGY_47_CCL_BOSS_MINGY_JONGO, TYPE_1_JIGGY) == 0)
        {
            ml_vec3f_copy(sp30, EVILMUMBO_DATA(sp40)->unk0);
            sp30[1] += 100.0f;
            arg0->unk54 = func_800F1DF4(arg0->position, sp30);
            arg0->unk50 = func_800F1828(arg0->position, sp30);
            sp2C = EVILMUMBOSPELL_DATA(arg0)->unk1C * mlDiffDegF(arg0->unk54, arg0->rotation[1]);
            arg0->rotation[1] += sp2C;
            arg0->rotation[0] += mlDiffDegF(arg0->unk50, arg0->rotation[0]) * EVILMUMBOSPELL_DATA(arg0)->unk1C;
            if (!(arg0->unk79_0))
            {
                EVILMUMBOSPELL_DATA(arg0)->unk4 += sp2C > 0.0f ? sp2C : -sp2C;
                if (EVILMUMBOSPELL_DATA(arg0)->unk4 > 720.0f)
                {
                    _subaddiefade_entrypoint_3(arg0);
                }
            }
            if (EVILMUMBOSPELL_DATA(arg0)->unk8 > 0.0f)
            {
                EVILMUMBOSPELL_DATA(arg0)->unk8 -= sp44;
            }
            else
            {
                EVILMUMBOSPELL_DATA(arg0)->unk1C *= 0.5f;
            }
        }
        func_800EEC30(EVILMUMBOSPELL_DATA(arg0)->unk10, arg0->rotation[0], arg0->rotation[1], EVILMUMBOSPELL_DATA(arg0)->unkC);
        if (func_8010B990(arg0, 0x400007) & 0x20) {
            func_8080300C_chevilmumbo(arg0);
        }
        EVILMUMBOSPELL_DATA(arg0)->unkC -= (200.0f * sp44);
        if (arg0->unk58 > 0.0f) {
            arg0->unk58 = arg0->unk58 - sp44;
            return;
        }
        actor_mark_delete(arg0);
    }
}

void func_80803358_chevilmumbo(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        func_800C8B84(arg0->unk6C_0);
    }
}

void func_80803388_chevilmumbo(Actor* arg0)
{
    Actor* sp34;
    EvilmumboMem* sp30;
    f32 sp24[3];

    sp34 = actorList_getFromMarker(arg0->unk3C);
    sp30 = (EvilmumboMem*)actor_getAdditionalMem(sp34, 0U);
    arg0->scale = 0.4f;
    arg0->unk6C_0 = light_createNew();
    if (sp30->unk93 < 5)
    {
        EVILMUMBOSPELL_DATA(arg0)->unkC = 1000.0f;
    }
    else
    {
        EVILMUMBOSPELL_DATA(arg0)->unkC = 1000.0f;
    }
    arg0->unk58 = 2.5f;
    if (sp30->unk93 < 5)
    {
        EVILMUMBOSPELL_DATA(arg0)->unk8 = 0.5f;
    }
    else
    {
        EVILMUMBOSPELL_DATA(arg0)->unk8 = 0.25f;
    }
    if (sp30->unk93 < 5)
    {
        EVILMUMBOSPELL_DATA(arg0)->unk1C = 0.7999878f;
    }
    else
    {
        EVILMUMBOSPELL_DATA(arg0)->unk1C = 0.3999939f;
    }
    ml_vec3f_copy(sp24, EVILMUMBO_DATA(sp34)->unk0);
    sp24[1] += 100.0f;
    arg0->rotation[1] = func_800F1DF4(arg0->position, sp24);
    arg0->rotation[0] = func_800F1828(arg0->position, sp24);
}

s32 func_808034C8_chevilmumbo(Actor* arg0, s32 eventId, s32 arg2)
{
    s32 pad2;
    BoneTransformList *sp38;
    f32 sp2C[3];
    float sp1C[4];
    switch (eventId)
    {
        case EVENT_40_ACTOR_KILLED:
            func_8080300C_chevilmumbo(arg0);
            break;
        case EVENT_1C_PLAYER_HURT:
            if (actorList_getFromMarker(arg0->unk3C)->unk64_19)
            {
                return 2;
            }
            else
            {
                return 1;
            }
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            sp38 = func_801040D0();
            actor_predrawMethod(arg0);
            modelRender_setBoneTransformList(sp38);
            ml_vec3f_assign_value(sp2C, EVILMUMBOSPELL_DATA(arg0)->unk0, 0.0f, 0.0f);
            func_800D93A0(sp1C, sp2C);
            boneTransformList_setBoneRotation(sp38, 0x2A, sp1C);
            break;

        default:
            return 0;
    }
    return 1;
}

void func_808035A8_chevilmumbo(Actor* arg0, GraphicsBuffers *arg1)
{
    arg0->rotation[0] = -arg0->rotation[0];
    func_80101970(arg0);
    modelRender_setDepthMode(2);
    func_800DE448(arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(ASSET_69E_MODEL_MINGY_JONGO_SPELL_PART));
    actor_drawWithPreDrawEvent(arg0, arg1);
    arg0->rotation[0] = -arg0->rotation[0];
}

ActorData* chevilmumbo_entrypoint_1(void)
{
    return &D_808044F0_chevilmumbo;
}
void func_8080362C_chevilmumbo(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
        case 4:
            arg0->unk64_19 = 1;
            break;
        case 2:
            arg0->unk64_16 = 1;
            arg0->unk64_19 = 1;
            break;
        case 3:
            flag_setValueFalse(FLAG3_A33_CCL_MINGY_JONGO_FIGHT_STARTED);
            ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
            break;

        case 1:
            flag_setValueFalse(FLAG3_A32_CCL_MINGY_JONGO_FIGHT_ENDED);
            ml_vec3f_copy(arg0->position, EVILMUMBO_DATA(arg0)->unk0);
            arg0->unk64_16 = 0;
            break;
    }

    arg0->unk58 = 0.0f;
}

void func_80803700_chevilmumbo(Actor* arg0)
{
    f32 sp2C;
    f32 temp_f12;
    f32 temp_f12_2;

    sp2C = time_getDelta();
    switch (arg0->unk70_10)
    {
    case 1:
        if (flag_getValue(FLAG3_A33_CCL_MINGY_JONGO_FIGHT_STARTED) != 0)
        {
            func_8080362C_chevilmumbo(arg0, 2);
            return;
        }
        return;
    case 2:
        temp_f12 = arg0->unk58;
        if (temp_f12 <= 2.5f)
        {
            ml_getScaledVec3f(arg0->position, EVILMUMBO_DATA(arg0)->unk0, ml_map_f(temp_f12, 0.0f, 2.5f, 1.0f, 0.0f));
            arg0->unk58 += sp2C;
            _subaddieaudioloop_entrypoint_4(arg0, D_80804538_chevilmumbo, 1U, D_80804234_chevilmumbo);
            return;
        }
        if (arg0->unk64_19)
        {
            sfx_playFadeShorthand(0x66519000U + SFX_4CC_MOVE_STOP, D_80804538_chevilmumbo, 0x138809C4U);
            arg0->unk64_19 = 0;
        }
        func_8080362C_chevilmumbo(arg0, 3);
        return;
    case 3:
        if (flag_getValue(FLAG3_A32_CCL_MINGY_JONGO_FIGHT_ENDED) != 0) {
            func_8080362C_chevilmumbo(arg0, 4);
            return;
        }
        break;
    case 4:
        temp_f12_2 = arg0->unk58;
        if (temp_f12_2 <= 3.0f) {
            ml_getScaledVec3f(arg0->position, EVILMUMBO_DATA(arg0)->unk0, ml_map_f(temp_f12_2, 0.0f, 3.0f, 0.0f, 1.0f));
            arg0->unk58 += sp2C;
            _subaddieaudioloop_entrypoint_4(arg0, D_80804538_chevilmumbo, 1U, D_80804234_chevilmumbo);
            return;
        }
        if (arg0->unk64_19) {
            sfx_playFadeShorthand(0x7FEBB800U + SFX_4CC_MOVE_STOP, D_80804538_chevilmumbo, 0x138809C4U);
            arg0->unk64_19 = 0;
        }
        func_8080362C_chevilmumbo(arg0, 1);
        break;
    }
}

void func_80803918_chevilmumbo(Actor *arg0) 
{
}
void func_80803920_chevilmumbo(Actor* arg0)
{
    ml_vec3f_assign_value(EVILMUMBO_DATA(arg0)->unk0, -130.0f, 0.0f, -430.0f);
    func_8080362C_chevilmumbo(arg0, 1);
}

s32 func_8080395C_chevilmumbo(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_0B_CAMERA_PATH_ENDED)
    {
        return 3;
    }
    return 0;
}

ActorData* chevilmumbo_entrypoint_2(void)
{
    return &D_80804544_chevilmumbo;
}

void func_8080398C_chevilmumbo(Actor* arg0, GraphicsBuffers *arg1)
{
    s32 pad;
    f32 sp38[3];
    EvilmumboMem* temp_v0;
    temp_v0 = (EvilmumboMem*)actor_getAdditionalMem(actorList_getFromMarker(arg0->unk3C), 0U);
    ml_vec3f_copy(arg0->position, temp_v0->unk78);
    ml_vec3f_assign_value(sp38, 0.0f, 0.0f, 0.0f);
    modelRender_setPreDrawCallback((void (*)(void *)) actor_sendPreDrawEvent, arg0);
    func_800DE448(arg0->position, sp38, arg0->scale, NULL, actor_getModel(arg0->unk0));
}

void func_80803A24_chevilmumbo(Actor* arg0, s32 arg1)
{
    f32 temp_f0;

    switch (arg1)
    {
    case 2:
        EVILMUMBOFADE_DATA(arg0)->unk10 = 0.3f;
        EVILMUMBOFADE_DATA(arg0)->unk14 = 0.0f;
        break;
    case 3:
        EVILMUMBOFADE_DATA(arg0)->unk14 = 1.0f;
        arg0->scale = 1.0f;
        EVILMUMBOFADE_DATA(arg0)->unk10 = 0.15f;
        break;
    case 4:
        arg0->scale = 1.0f;
        temp_f0 = ml_map_f(EVILMUMBOFADE_DATA(arg0)->unk14, 0.0f, 1.0f, 0.0f, 0.2f);
        EVILMUMBOFADE_DATA(arg0)->unk10 = temp_f0;
        if (temp_f0 == 0.0f)
        {
            EVILMUMBOFADE_DATA(arg0)->unk10 += +0.01f;
        }
        break;
    case 5:
        EVILMUMBOFADE_DATA(arg0)->unk14 = 0.0f;
        break;
    }
    arg0->unk70_10 = arg1;
}

void func_80803B28_chevilmumbo(Actor* arg0)
{
    func_80803A24_chevilmumbo(arg0,0x2);
}

void func_80803B48_chevilmumbo(Actor *arg0) 
{
}
void func_80803B50_chevilmumbo(Actor* arg0)
{

    switch (arg0->unk70_10)
    {
    case 2:
        EVILMUMBOFADE_DATA(arg0)->unk14 = ml_map_f(EVILMUMBOFADE_DATA(arg0)->unk10, 0.0f, 0.3f, 1, 0.0f);
        if (timer_reachedZero(&EVILMUMBOFADE_DATA(arg0)->unk10) != 0)
        {
            func_80803A24_chevilmumbo(arg0, 3);
            return;
        }
        return;
    case 3:
        if (arg0->scale == 1.0f)
        {
            arg0->scale = 0.75f;
        }
        else
        {
            arg0->scale = 1.0f;
        }
        if (timer_reachedZero(&EVILMUMBOFADE_DATA(arg0)->unk10) != 0)
        {
            func_80803A24_chevilmumbo(arg0, 4);
            return;
        }
        break;
    case 4:
        EVILMUMBOFADE_DATA(arg0)->unk14 = ml_map_f(EVILMUMBOFADE_DATA(arg0)->unk10, 0, 0.2f, 0, 1);
        if (timer_reachedZero(&EVILMUMBOFADE_DATA(arg0)->unk10) != 0)
        {
            func_80803A24_chevilmumbo(arg0, 5);
            return;
        }
        break;
    case 5:
        actor_mark_delete(arg0);
        break;
    }
}
s32 func_80803C88_chevilmumbo(Actor* arg0, s32 eventId, s32 arg2)
{
    switch (eventId)
    {
        case EVENT_1F_ACTOR_PRE_DRAW:
        {
            modelRender_setAlpha((s32)ml_map_f(EVILMUMBOFADE_DATA(arg0)->unk14, 0.0f, 1.0f, 0.0f, 255.0f));
            modelRender_setDepthMode(2);
            break;
        }
        default:
            return 0;
    }
    return 1;
}

ActorData* chevilmumbo_entrypoint_3(void)
{
    return &D_8080458C_chevilmumbo;
}
