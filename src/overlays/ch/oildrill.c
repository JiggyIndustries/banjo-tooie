#include "ch/oildrill.h"
#include "ch/switch.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0x4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 pad18[0x4];
    /* 0x1C */ f32 speed;
} OilDrillData;

typedef struct {
    /* 0x00 */ f32 time;
    /* 0x04 */ f32 speed;
    /* 0x08 */ u8 flags;
    /* 0x0C */ f32 unkC;
} OilDrillEntry;

#define OILDRILL_DATA(a) ((OilDrillData*)(a)->actorData)

void func_808007DC_choildrill(Actor* arg0, f32 arg1, s32 arg2);
void func_808008AC_choildrill(f32* position);
void func_8080097C_choildrill(Actor* arg0);
void func_808009F8_choildrill(Actor* arg0, s32 arg1);
void func_80800B90_choildrill(Actor* arg0);
void func_80800CF0_choildrill(Actor* arg0, u8 arg1, f32 arg2);

void func_80800104_choildrill(Actor *drill);
void func_80800F08_choildrill(Actor* arg0, GraphicsBuffers* arg1);
void func_80800000_choildrill(Actor* arg0);
s32 func_80800BCC_choildrill(Actor* arg0, s32 arg1, s32 arg2);
void func_808010C0_choildrill(Actor* arg0);
s32 func_80801110_choildrill(Actor* arg0, s32 arg1, s32 arg2);

ActorAnimation D_808012B0_choildrill[10] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 0},
};
Vec3f D_80801300_choildrill = {{-6.46e+03f, 0.0f, 1777.0f}};
OilDrillEntry D_8080130C_choildrill[8] = {{0.0f, 0.0f, 0, 0.0f}, {2.0f, 0.0f, 1, 0.0f}, {6.0f, 0.0f, 5, 1.1f}, {6.5f, 0.3f,
    5, 1.1f}, {7.0f, 0.1f, 5, 1.1f}, {9.0f, 0.4f, 1, 0.0f}, {18.0f, 1.0f, 1, 0.0f},
    {-1.0f, 0.0f, 0, 0.0f}};
s16 D_8080138C_choildrill[6] = {19, SFX_4B4_GENERATOR_RUNNING, 1, 1000, 10000, 0};
s16 D_80801398_choildrill[28] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 24, 0, 19, 5120, 7680, 27, 300, 525, 13, 30, 31, 23130, 23040, 22, 4608, 37, 1280,
    1792, 21, 79, 153, 43, 642, 768, 0, 0
};
f32 D_808013D0_choildrill[3] = {-5.26e+03f, 3.6e+03f, 4.51e+03f};
s16 D_808013DC_choildrill[20] = {
    29, ASSET_9DB_SPRITE_RIPPLE, 22, 4097, 43, 512, 768, 21, 64, 192, 34, 256, 256, 768, 1280, 31, -19286, -29696,
    -30718, 0
};
s16 D_80801404_choildrill[38] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 27, -1000, -900, 45, 300, 400, 22, 4096, 35, 30, 21, 12, 230, 43, 1024, 1024, 47, 128,
    128, 0, 51, 89, 0, 153, 49, -50, -10, 7, 1, 11, 20, 50, 5, 0, 0, 0
};
s16 D_80801450_choildrill[32] = {
    29, ASSET_9F4_MODEL_WEATHER_UNKNOWN, 27, -450, -550, 45, 150, 250, 13, 30, 22, 5120, 38, 250, 250, 0, 400, 400, 0, 34, 179,
    256, 76, 128, 4, 153, 7, 2, 49, -10, -30, 0
};
f32 D_80801490_choildrill[3] = {-5.53e+03f, 3015.0f, 4.6e+03f};
f32 D_8080149C_choildrill[3] = {-6.23e+03f, 2.98e+03f, 6.52e+03f};
ActorData D_808014A8_choildrill = {MARKER_158_GENERIC, PROP_484_HFP_OIL_DRILL, ASSET_91F_MODEL_HFP_OIL_DRILL, 2, D_808012B0_choildrill, func_80800104_choildrill, func_80105834,
    func_80800F08_choildrill, 0xFA0, 0x4E20, 0.0f, 0, 0, {{128, 3104}}, NULL, func_80108ED0,
    0, 0, func_80800000_choildrill, actor_new, {{-32768, 1026}}, func_80800BCC_choildrill,
    NULL};
ActorData D_808014F0_choildrill = {MARKER_158_GENERIC, PROP_485_HFP_OIL_DRILL_SWITCH, ASSET_932_MODEL_HFP_OIL_DRILL_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, func_80108ED0, 0, 0, func_808010C0_choildrill,
    actor_new, {{-32768, 11266}}, func_80801110_choildrill, NULL};

void func_80800000_choildrill(Actor* arg0)
{
    f32 pos[3];
    f32 sp28[3];

    if (map_getCurrent() == MAP_111_GI_BASEMENT_WASTE_DISPOSAL) {
        if (collectable_isCollected(JIGGY_42_HFP_OIL_DRILL, TYPE_1_JIGGY)) {
            actor_mark_delete(arg0);
        } else if (collectable_isSpawned(JIGGY_42_HFP_OIL_DRILL, TYPE_1_JIGGY)) {
            func_808009F8_choildrill(arg0, 8);
        } else {
            func_808009F8_choildrill(arg0, 1);
        }
    } else {
        func_808009F8_choildrill(arg0, 2);
        if (flag_getValue(FLAG_351_HFP_OIL_DRILL_SWITCH_PRESSED)) {
            func_80103110(arg0, 0);
        } else {
            _subaddieskeleton_entrypoint_0(arg0, 0x2B, pos);
            ml_vec3f_assign_value(OILDRILL_DATA(arg0)->unk0, pos[0], pos[1] - 5000.0f, pos[2]);
            mapModel_intersectLine(pos, OILDRILL_DATA(arg0)->unk0, sp28, 0);
        }
    }
}

// Matching: the line breaks in this function are needed for the match.
void func_80800104_choildrill(Actor *drill)
{
    s32 key_reached;
    s32 event_5;
    Vec3f bounce_dir;
    s32 event_2;
    f32 rock_a;
    f32 rock_b;
    f32 sparkle_pos[3];
    Unkfunc_800E0960_1 *model;
    f32 blend;
    f32 rand_angle;
    s32 i;
    f32 value;
    s32 event_9;

    switch (drill->unk70_10) {
        case 1:
            actor_mark_delete(drill);
            break;
        case 4:
            key_reached = timer_reachedValueInc(&drill->unk58, D_8080130C_choildrill[drill->unk74_7].time);
            OILDRILL_DATA(drill)->speed = ml_map_f(drill->unk58, D_8080130C_choildrill[(s32) drill->unk74_7 - 1].time, D_8080130C_choildrill[drill->unk74_7].time, D_8080130C_choildrill[(s32) drill->unk74_7 - 1].speed, D_8080130C_choildrill[drill->unk74_7].speed) * 180.0f;
            if (drill->unk58 > 3.0f) {
                func_808007DC_choildrill(drill, ml_map_f(OILDRILL_DATA(drill)->speed, 0.0f, 180.0f, 0.2f, 0.5f), 1);
            }
            if (key_reached) {
                if (D_8080130C_choildrill[drill->unk74_7].flags) {
                    func_80800CF0_choildrill(drill, D_8080130C_choildrill[drill->unk74_7].flags, D_8080130C_choildrill[drill->unk74_7].unkC);
                }
                drill->unk74_7++;
                if (D_8080130C_choildrill[drill->unk74_7].time == -1.0f) {
                    func_808009F8_choildrill(drill, 5);
                }
            }
            break;
        case 5:
            if (timer_reachedZero_dupe(&OILDRILL_DATA(drill)->unkC)) {
                func_800C3F48(0x8CBB5800 + SFX_3E9_UNKNOWN);
                OILDRILL_DATA(drill)->unkC = OILDRILL_DATA(drill)->unk14 = rand_fBounded(0.4f, 0.5f);
            }
            timer_reachedZero_dupe(&drill->unk58);
            func_808007DC_choildrill(drill, 0.5f, 1);
            break;
        case 6:
            bounce_dir = D_80801300_choildrill;
            if (timer_reachedZero_dupe(&drill->unk58)) {
                drill->unk79_4--;
                if (drill->unk79_4 == 0) {
                    func_800C3F48(0x7FFFF800 + SFX_409_SMALL_WATER_SPLASH);
                    func_808009F8_choildrill(drill, 7);
                    ml_vec3f_copy(drill->position, OILDRILL_DATA(drill)->unk0);
                } else {
                    func_800C3F48(0x7FFFF800 + SFX_40A_BANJO_LANDING_07);
                    drill->unk58 = 0.75f;
                }
                func_808008AC_choildrill(drill->position);
            }
            if (drill->unk79_4) {
                blend = ml_map_f(drill->unk58, 0.75f, 0.0f, 0.25f, 0.0f);
                ml_vec3f_interpolate(drill->position, OILDRILL_DATA(drill)->unk0, bounce_dir.f, ml_map_f((f32) drill->unk79_4 - 1, 3.0f, 0.0f, 1.0f, 0.0f) + blend);
                value = ml_map_f(drill->unk58, 0.75f, 0.0f, 0.0f, 180.0f);
                drill->position[1] += ml_sin_deg(value) * drill->unk79_4 * 50.0f;
            }
            break;
        case 7:
            func_8080097C_choildrill(drill);
            break;
        case 8:
            func_8080097C_choildrill(drill);
            break;
        case 9:
            OILDRILL_DATA(drill)->speed = ml_map_f(drill->unk58, 4.0f, 0.0f, 180.0f, 0.0f);
            if (timer_reachedZero_dupe(&drill->unk58)) {
                func_808009F8_choildrill(drill, 2);
                func_80103110(drill, 0);
            }
    }
    if (drill->unk0->unk14 == ASSET_91F_MODEL_HFP_OIL_DRILL) {
        value = time_getDelta();
        drill->unk50 += OILDRILL_DATA(drill)->speed * value;
        if (drill->unk50 >= 360.0f)
            drill->unk50 -= 360.0f;
        event_9 = (drill->unk50 > 272.0f && drill->unk54 < 272.0f) ? 9 : 0; event_5 = (drill->unk50 > 92.0f && drill->unk54 < 92.0f) ? 5 : 0; event_2 = (drill->unk50 > 180.0f && drill->unk50 < 270.0f) ? 2 : 0; func_80800CF0_choildrill(drill, event_2 | event_5 | event_9, ml_map_f(OILDRILL_DATA(drill)->speed, 0.0f, 180.0f, 0.8f, 1.1f));
        drill->unk54 = drill->unk50;
        model = func_8010262C(drill->unk0, 2);
        if (model) {
            value = ml_sin_deg(drill->unk50);
            rock_a = ml_normalizeAngle_f(value * 20.0f);
            rock_b = ml_normalizeAngle_f(-rock_a);
            func_800E0AFC(model, 0x2A, -1.0f, rock_a, 0.0f, 0.0f);
            func_800E0AFC(model, 0x2B, -1.0f, rock_b, 0.0f, 0.0f);
        }
    } else {
        if (drill->unk7C_12) {
            for (i = 0; i != 4; i++) {
                if (rand_f() < 0.015f) {
                    func_80103DFC(drill, sparkle_pos);
                    rand_angle = rand_fBounded(0.0f, 360.0f);
                    ml_translateAngleDist_3D(sparkle_pos, rand_angle, rand_fBounded(0.0f, 360.0f), 40.0f);
                    _fxtwinkle_entrypoint_2(sparkle_pos, ASSET_9E2_SPRITE_GOLD_SPARKLE);
                }
            }
        }
        value = time_getDelta();
        drill->rotation[1] += value * 230.0f;
        drill->rotation[1] = ml_normalizeAngle_f(drill->rotation[1]);
    }
}

void func_808007DC_choildrill(Actor* arg0, f32 arg1, s32 arg2)
{
    if (arg2) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080138C_choildrill);
        _subaddieaudioloop_entrypoint_0(arg0, arg1);
        if (rand_f() < 0.4f) {
            func_800BBCB8(D_808013D0_choildrill, NULL, 1.0f, 1, D_80801398_choildrill);
        }
    } else {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
}

void choildrill_entrypoint_0(Emitter *arg0, f32* position)
{
    func_800BBCB8(position, NULL, 1.0f, 1, D_808013DC_choildrill);
}

void func_808008AC_choildrill(f32* position)
{
    Emitter *handle;
    f32 y;

    handle = func_800B53A4(8);
    y = position[1];
    position[1] = func_800C6920(position, 200.0f, -200.0f, 0) + 5.0f;
    func_800BABB8(handle, position, position, 1.0f, D_80801404_choildrill);
    func_800BA4D0(handle, position[1]);
    func_800BA544(handle, &_choildrill_entrypoint_0);
    func_800BA22C(handle, 8);
    choildrill_entrypoint_0(0, position);
    position[1] = y;
}

void func_8080097C_choildrill(Actor* arg0)
{
    f32 pos[3];

    if (timer_reachedZero_dupe(&arg0->unk58)) {
        ml_vec3f_copy(pos, arg0->position);
        pos[1] = func_800C6920(pos, 200.0f, -200.0f, 0) + 5.0f;
        choildrill_entrypoint_0(0, pos);
        arg0->unk58 = rand_f() * 2.0f;
    }
}

void func_808009F8_choildrill(Actor* arg0, s32 arg1)
{
    switch (arg1) {
        case 1:
            func_80800B90_choildrill(arg0);
            arg0->unk64_16 = 0;
            break;
        case 2:
            arg0->unk50 = 0.0f;
            arg0->unk54 = 0.0f;
            OILDRILL_DATA(arg0)->speed = 0.0f;
            break;
        case 3:
            break;
        case 4:
            arg0->unk58 = 0.0f;
            _capod_entrypoint_13(arg0->unk0, NULL, 0x54, 0x810);
            func_800C3F48(0x7FFFF800 + SFX_51C_UNKNOWN);
            arg0->unk74_7 = 1;
            break;
        case 5:
            comusic_playTrack(0x18);
            OILDRILL_DATA(arg0)->speed = 180.0f;
            OILDRILL_DATA(arg0)->unkC = OILDRILL_DATA(arg0)->unk14 = rand_fBounded(0.4f, 0.5f);
            arg0->unk58 = 5.0f;
            break;
        case 6:
            ml_vec3f_copy(OILDRILL_DATA(arg0)->unk0, arg0->position);
            func_80800B90_choildrill(arg0);
            arg0->unk79_4 = 4;
            arg0->unk58 = 0.75f;
            break;
        case 7:
            arg0->unk58 = rand_f() * 2.0f;
            break;
        case 8:
            func_80800B90_choildrill(arg0);
            arg0->unk58 = rand_f() * 2.0f;
            break;
        case 9:
            OILDRILL_DATA(arg0)->speed = 180.0f;
            arg0->unk58 = 4.0f;
            func_808007DC_choildrill(arg0, 0.0f, 0);
            break;
    }
    func_80102424(arg0, arg1);
}

void func_80800B90_choildrill(Actor* arg0)
{
    func_8010A624(arg0);
    actor_enableCollision(arg0);
    func_80103140(arg0, ASSET_610_MODEL_JIGGY, arg0->unk0->unk16);
}

s32 func_80800BCC_choildrill(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x54) {
                func_808009F8_choildrill(arg0, 9);
                collectable_spawnItem(JIGGY_42_HFP_OIL_DRILL, TYPE_1_JIGGY, arg0->position, 3, NULL);
                _glcutDll_entrypoint_6(MAP_111_GI_BASEMENT_WASTE_DISPOSAL, 0x85);
            }
            return 3;
        case EVENT_49_MAP_LOADED:
            if (arg2 == 0x85) {
                func_808009F8_choildrill(arg0, 6);
                _capod_entrypoint_13(arg0->unk0, NULL, 8, 0x900);
                return 1;
            }
            return 0;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            _chjigsawcollect_entrypoint_1(&arg0, JIGGY_42_HFP_OIL_DRILL, 0);
            actor_mark_delete(arg0);
            return 1;
        case EVENT_3E_ACTOR_TOUCHED:
            actor_queueSpawnCall(arg0, 0);
            collectable_collectItem(JIGGY_42_HFP_OIL_DRILL, TYPE_1_JIGGY);
            return 1;
        case EVENT_0A_TRIGGER:
            func_808009F8_choildrill(arg0, 4);
            return 1;
    }
    return 0;
}

void func_80800CF0_choildrill(Actor* arg0, u8 arg1, f32 arg2)
{
    if (arg1 & 4) {
        sfx_playFadeShorthand(((u16)(arg2 * 1023.0f) << 21) + 0x9C000 + SFX_608_UNKNOWN, arg0->position, 0x12C000FA);
    }
    if (arg1 & 8) {
        sfx_playFadeShorthand(((u16)(arg2 * 1023.0f) << 21) + 0x9C000 + SFX_609_UNKNOWN, arg0->position, 0x12C000FA);
    }
    if ((arg1 & 2) && OILDRILL_DATA(arg0)->speed > 135.0f && globalTimer_getTimeMasked(1)) {
        func_800BBCB8(OILDRILL_DATA(arg0)->unk0, OILDRILL_DATA(arg0)->unk0, 1.0f, 1, D_80801450_choildrill);
    }
}

void func_80800F08_choildrill(Actor* arg0, GraphicsBuffers* arg1)
{
    ModelBin *model;
    f32 t;
    f32 pos[3];
    f32 rot[3];
    f32 sp3C[3];
    s32 pad;
    f32 sp34;

    actor_draw(arg0, arg1);
    if (arg0->unk70_10 == 5) {
        model = asset_load(ASSET_610_MODEL_JIGGY);
        t = ml_map_f(arg0->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
        ml_vec3f_interpolate(pos, D_80801490_choildrill, D_8080149C_choildrill, t);
        rot[0] = rot[2] = 0.0f;
        rot[1] = t * 360.0f;
        t = ml_map_f(OILDRILL_DATA(arg0)->unkC, OILDRILL_DATA(arg0)->unk14, 0.0f, 0.0f, 1.0f);
        sp34 = ml_map_f(OILDRILL_DATA(arg0)->unk14, 0.5f, 0.4f, 300.0f, 200.0f);
        pos[1] += ml_sin_deg(180.0f * t) * sp34;
        sp34 = rand_fBounded(0.0f, 360.0f);
        func_800EEC30(sp3C, sp34, rand_fBounded(0.0f, 360.0f), 40.0f);
        ml_vec3f_add(sp3C, pos);
        _fxtwinkle_entrypoint_0(sp3C);
        modelRender_setDepthMode(1);
        modelRender_draw(arg1, pos, rot, 1.0f, NULL, model);
    }
}

ActorData* choildrill_entrypoint_1(void)
{
    return &D_808014A8_choildrill;
}
void func_808010C0_choildrill(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG_351_HFP_OIL_DRILL_SWITCH_PRESSED);
    _chswitch_entrypoint_9(arg0);
    arg0->unk64_20 = flag_getValue(FLAG_351_HFP_OIL_DRILL_SWITCH_PRESSED);
}

s32 func_80801110_choildrill(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case EVENT_91_ACTOR_STOOD_ON:
            if (func_800F6B94(character_getActiveIndex())) {
                if (!arg0->unk74_29 && !flag_getValue(FLAG_351_HFP_OIL_DRILL_SWITCH_PRESSED)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12BE_DIALOG_JAMJARS_HFP_OIL_DRILL_SWITCH, 0xC, arg0->position, ZOOMBOX_SPRITE_6F_JAMJARS);
                    arg0->unk74_29 = 1;
                    return _chswitch_entrypoint_10(arg0, arg1, arg2);
                }
            } else if (!arg0->unk74_30 && !flag_getValue(FLAG_351_HFP_OIL_DRILL_SWITCH_PRESSED)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12BD_DIALOG_JAMJARS_HFP_OIL_DRILL_SWITCH_TOO_LIGHT, 4, arg0->position, ZOOMBOX_SPRITE_6F_JAMJARS);
                arg0->unk74_30 = 1;
            }
            return 0;
        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_484_HFP_OIL_DRILL, EVENT_0A_TRIGGER, 0);
            break;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

ActorData* choildrill_entrypoint_2(void)
{
    return &D_808014F0_choildrill;
}
