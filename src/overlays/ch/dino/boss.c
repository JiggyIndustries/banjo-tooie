#include "ch/dino/boss.h"
#include "ch/appearfx.h"
#include "su/baddiefind.h"

// The additional memory of actor 879.
typedef struct {
    /* 0x000 */ s16 unk0;
    /* 0x002 */ s16 unk2;
    /* 0x004 */ f32 unk4[20][3];
    /* 0x0F4 */ s16 unkF4[8];
    /* 0x104 */ f32 unk104[3];
    /* 0x110 */ f32 unk110[3];
    /* 0x11C */ s16 unk11C;
    /* 0x11E */ s16 unk11E;
    /* 0x120 */ s32 unk120;
    /* 0x124 */ f32 unk124;
    /* 0x128 */ u32 unk128_31 : 1;
    /* 0x128 */ u32 unk128_30 : 1;
    /* 0x128 */ u32 pad128_28 : 2;
    /* 0x128 */ u32 unk128_27 : 1;
    /* 0x128 */ u32 pad128_16 : 11;
    /* 0x12A */ u8 unk12A;
    /* 0x12B */ u8 unk12B;
    /* 0x12C */ f32 unk12C;
    /* 0x130 */ f32 unk130;
    /* 0x134 */ f32 unk134;
    /* 0x138 */ s16 unk138;
    /* 0x13A */ s16 unk13A;
    /* 0x13C */ s16 unk13C;
    /* 0x13E */ s16 unk13E;
    /* 0x140 */ f32 unk140;
    /* 0x144 */ f32 unk144;
    /* 0x148 */ f32 unk148[3];
    /* 0x154 */ f32 unk154[3];
    /* 0x160 */ f32 unk160;
    /* 0x164 */ s16 unk164;
    /* 0x166 */ u8 pad166[2];
    /* 0x168 */ f32 unk168;
    /* 0x16C */ f32 unk16C[3];
} DinoBossMem;
// The goo ball's actorData (ch/phlegm.c).
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 velocity[3];
} PhlegmData;

#define PHLEGM_DATA(a) ((PhlegmData *) (a)->actorData)

extern void _subaddiemulti_entrypoint_6(f32 *, f32);
s32 func_80800E2C_chdinoboss(void);
void func_80801A44_chdinoboss(Actor *actor, f32 *out_pos);
void func_8080232C_chdinoboss(Actor *actor, f32 *pos, f32 *unk_2);
void func_8080248C_chdinoboss(Actor *actor, s32 cam_mode, u32 cam_flags);
void func_80800F70_chdinoboss(Actor *actor, s32 state);
void func_80801408_chdinoboss(Actor *actor, s32 dialog_id, s32 result);
void func_80801AE4_chdinoboss(Actor *actor);
f32 func_80801C84_chdinoboss(Actor *actor);
void func_80802540_chdinoboss(Actor *actor);
void func_80802500_chdinoboss(Actor *actor);
void func_80801DC8_chdinoboss(Actor *actor);
void func_80801D08_chdinoboss(Actor *actor, s32 mode);
u8 func_80801C28_chdinoboss(Actor *actor);
void func_808017D0_chdinoboss(Actor *actor);
void func_808016C0_chdinoboss(Actor *actor);
void func_80801660_chdinoboss(Actor *param_0, f32 param_1, f32 param_2);
void func_80801900_chdinoboss(Actor *actor);
void func_80800F28_chdinoboss(Actor *actor, s32 arg);
void func_80800E88_chdinoboss(Actor *actor, s32 arg);
void func_80801FAC_chdinoboss(Actor *actor, s32 mode, s32 unk_2);
void func_808015AC_chdinoboss(Actor *actor);
void func_80802864_chdinoboss(Actor *actor, s32 msg_data);

void func_808017A0_chdinoboss(Actor* arg0);
void func_80801800_chdinoboss(Actor* arg0);
void func_80801830_chdinoboss(Actor* arg0);
void func_808018D0_chdinoboss(Actor* arg0);
void func_80801CDC_chdinoboss(Actor* arg0);
void func_80801E90_chdinoboss(f32 *arg0, f32 *arg1);
void func_80800018_chdinoboss(Actor *actor);
void func_80800220_chdinoboss(Actor *actor);
s32 func_80800C50_chdinoboss(Actor *actor, s32 msg, s32 arg);
void func_80801860_chdinoboss(Actor *actor);
void func_80801ECC_chdinoboss(f32 *pos, f32 *target);
void func_80801F44_chdinoboss(s32 mode);
void func_808025E8_chdinoboss(Actor *actor);
void func_80802684_chdinoboss(Actor *actor);
s32 func_808026D0_chdinoboss(Actor *actor, s32 msg, s32 msg_data);

f32 D_80802A20_chdinoboss[3] = {3e+02f, 1e+01f, -1.5e+02f};
s16 D_80802A2C_chdinoboss[4] = {19, SFX_417_HITTING_AN_ENEMY_3, 2, 0};
s16 D_80802A34_chdinoboss[10] = {19, SFX_538_TERRY_ATTACK, 2, 22, 30000, 13, 243, 268, 0, 0};
s16 D_80802A48_chdinoboss[8] = {19, SFX_3FF_CLAW_SWIPE, 13, 115, 140, 2, 0, 0};
s16 D_80802A58_chdinoboss[8] = {19, SFX_539_TERRY_OW, 2, 24, 13, 243, 268, 0};
ActorAnimation D_80802A68_chdinoboss[27] = {
    {0.0f, 0, 0},    {9.8f, ASSET_163_ANIM_TERRY_IDLE, 1},   {9.8f, ASSET_163_ANIM_TERRY_IDLE, 1},   {9.8f, ASSET_163_ANIM_TERRY_IDLE, 1},   {9.8f, ASSET_163_ANIM_TERRY_IDLE, 1},  {2.0f, ASSET_162_ANIM_TERRY_FLY_ENTER, 2},
    {4.4f, ASSET_161_ANIM_TERRY_FLY, 769}, {4.8f, ASSET_161_ANIM_TERRY_FLY, 1},  {1.0f, ASSET_15F_ANIM_TERRY_ATTACK, 66},  {4.4f, ASSET_161_ANIM_TERRY_FLY, 1},   {0.45f, ASSET_160_ANIM_TERRY_FLY_FAST, 1}, {4.4f, ASSET_161_ANIM_TERRY_FLY, 1},
    {1.0f, ASSET_15F_ANIM_TERRY_ATTACK, 66}, {4.4f, ASSET_161_ANIM_TERRY_FLY, 1},   {4.4f, ASSET_161_ANIM_TERRY_FLY, 1},   {4.4f, ASSET_161_ANIM_TERRY_FLY, 1},   {0.9f, ASSET_15E_ANIM_TERRY_HOVER, 1},  {1.0f, ASSET_15D_ANIM_TERRY_LAND, 770},
    {11.73f, ASSET_1C1_ANIM_TERRY_LOSE, 1}, {11.73f, ASSET_1C1_ANIM_TERRY_LOSE, 1}, {7.23f, ASSET_1F7_ANIM_TERRY_DEFEATED_IDLE, 1}, {7.23f, ASSET_1F7_ANIM_TERRY_DEFEATED_IDLE, 1},  {0.5f, ASSET_15C_ANIM_TERRY_HIT, 2},  {0.5f, ASSET_15C_ANIM_TERRY_HIT, 2},
    {9.8f, ASSET_163_ANIM_TERRY_IDLE, 1},  {4.4f, ASSET_161_ANIM_TERRY_FLY, 1},   {9.8f, ASSET_163_ANIM_TERRY_IDLE, 1}};
ActorData D_80802B40_chdinoboss = {MARKER_2FA_TERRY, PROP_36F_TERRY, ASSET_6DA_MODEL_TERRY, 1, D_80802A68_chdinoboss, func_80800220_chdinoboss, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{1, 1384}}, NULL, func_80108ED0, 0x178, 0,
    func_80800018_chdinoboss, actor_new, {{-32735, 1056}}, func_80800C50_chdinoboss,
    NULL};
ActorData D_80802B88_chdinoboss = {MARKER_09F_TDL_TERRY_FLIGHT_PAD_SPAWNER, PROP_3D8_TDL_TERRY_FLIGHT_PAD_SPAWNER, 0, 1, NULL, func_80802684_chdinoboss, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_808025E8_chdinoboss, actor_new,
    {{-32768, 1538}}, func_808026D0_chdinoboss, NULL};
subaddiedialog_UnkStruct0 D_80802BD0_chdinoboss = {0, 0x9C4, 0, ASSET_17B7_DIALOG_TERRY_EGGS_REMINDER, 0x601, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 0, ZOOMBOX_SPRITE_57_TERRY, 0, 14, 34, 40, 21};
s16 D_80802BEC_chdinoboss[4] = {19, SFX_4AA_UNKNOWN, 2, 0};
s16 D_80802BF4_chdinoboss[8] = {19, SFX_535_TERRY_IDLE_2, 2, 13, 243, 268, 0, 0};
s16 D_80802C04_chdinoboss[8] = {19, SFX_534_TERRY_IDLE_1, 2, 24, 13, 243, 268, 0};
f32 D_80802C14_chdinoboss[5] = {0.045f, 0.088f, 0.138f, 0.185f, -1.0f};
f32 D_80802C28_chdinoboss[3] = {0.3f, 0.37f, -1.0f};
f32 D_80802C34_chdinoboss[3] = {0.75f, 0.92f, -1.0f};
f32 D_80802C40_chdinoboss[3] = {0.3f, 0.65f, -1.0f};
f32 D_80802C4C_chdinoboss[7] = {0.01f, 0.18f, 0.35f, 0.52f, 0.68f, 0.84f, -1.0f};
s16 D_80802C68_chdinoboss[8] = {19, SFX_512_MUMBO_ATTACK_END_1, 2, 13, 192, 217, 0, 0};
s16 D_80802C78_chdinoboss[8] = {19, SFX_551_UNKNOWN, 2, 13, 243, 268, 0, 0};
f32 D_80802C88_chdinoboss[4] = {0.44f, 0.5f, 0.56f, -1.0f};
s16 D_80802C98_chdinoboss[8] = {19, SFX_535_TERRY_IDLE_2, 2, 13, 153, 179, 0, 0};
f32 D_80802CA8_chdinoboss[3] = {-6700.0f, 1300.0f, -4400.0f};

ActorData* chdinoboss_entrypoint_0(void)
{
    return &D_80802B40_chdinoboss;
}


ActorData*chdinoboss_entrypoint_1(void) {
    return &D_80802B88_chdinoboss;
}

void func_80800018_chdinoboss(Actor *actor)
{
    Prop **id_iter;
    f32 (*dst)[3];
    Prop *actor_ids[18];
    DinoBossMem *boss;
    s32 i;
    f32 *pos;

    boss = actor_getAdditionalMem(actor, 0);
    func_80102FDC(actor, actor->scale * 1.25f);
    pos = actor->position;
    ml_vec3f_copy(boss->unk104, pos);
    boss->unk138 = 0;
    boss->unk164 = 1;
    flag_setValueFalse(TDL_TERRYS_NEST_SPECIFIC_FLAG_1_FIGHT_ACTIVE);
    actor->unk5C[2] = 30;
    boss->unk11C = actor->unk5C[2];
    boss->unk138 = 0;
    func_80109EEC(actor, 0x40);
    func_80109FE8(actor, 0);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(actor, 0x1A);
    } else if (game_isReplayMinigame()) {
        if (flag_getValue(FLAG_172_HAS_ENTERED_TERRY_FIGHT)) {
            func_8080248C_chdinoboss(actor, 0xD, 0x30);
            func_80800F70_chdinoboss(actor, 3);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1801_DIALOG_TERRY_FIGHT_RETURN, 6, pos, ZOOMBOX_SPRITE_57_TERRY);
        } else {
            func_8080248C_chdinoboss(actor, 0x28, 0x30);
            func_80800F70_chdinoboss(actor, 2);
        }
    } else if (flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED)) {
        func_80101FDC(actor, 0x14);
        func_80109EEC(actor, 1);
        if (func_80800E2C_chdinoboss() == 4) {
            func_80101FDC(actor, 0x18);
        }
    }
    if (!game_isReplayMinigame() && !_glcutDll_entrypoint_20()) {
        _chintrotext_entrypoint_2(1);
    }
    boss->unk0 = _gccubesearch_entrypoint_9(PROP_154_POINT_A_UNKNOWN, actor_ids, 20);
    i = 0;
    dst = boss->unk4;
    id_iter = actor_ids;
    if (boss->unk0 > 0) {
        do {
            ml_vec3s_to_vec3f(*dst, (*id_iter)->position);
            dst++;
            i++;
            id_iter++;
        } while (i < boss->unk0);
    }
}

void func_80800220_chdinoboss(Actor *actor)
{
    extern s16 D_80802A34_chdinoboss[10];
    extern s16 D_80802A58_chdinoboss[8];
    extern f32 D_80802A20_chdinoboss[];
    extern subaddiedialog_UnkStruct0 D_80802BD0_chdinoboss;

    DinoBossMem *boss;
    f32 probe_pos[3];
    f32 player_pos[3];
    f32 frame_time;
    f32 offset_a;
    f32 offset_b;
    s32 timer_done;
    f32 offset_c;
    f32 offset_d;
    s32 timer_done_2;
    f32 frame_time_2;
    f32 cam_pos[3];
    f32 ref_pos[3];

    boss = actor_getAdditionalMem(actor, 0);

    if (flag_getValue(TDL_TERRYS_NEST_SPECIFIC_FLAG_1_FIGHT_ACTIVE)) {
        func_80801CDC_chdinoboss(actor);
    }

    switch (actor->unk70_10) {
        case 1:
            _subaddieskeleton_entrypoint_2(actor->unk0, 4, boss->unk110);

            ml_vec3f_clear(probe_pos);
            probe_pos[1] = actor->position[1];

            if (func_8010C9B0(probe_pos, 0x6D6) && character_includedInTransformMask(character_getActiveIndex(), 1)) {
                func_8010D254(player_pos);

                if (player_pos[2] < 1000.0f) {
                    if (flag_getValue(FLAG_172_HAS_ENTERED_TERRY_FIGHT)) {
                        func_8080248C_chdinoboss(actor, 0xD, 0x30);

                        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1801_DIALOG_TERRY_FIGHT_RETURN, 6,
                                                      actor->position, ZOOMBOX_SPRITE_57_TERRY);

                        func_80800F70_chdinoboss(actor, 3);
                    } else {
                        func_8080248C_chdinoboss(actor, 0x28, 0x30);

                        func_80800F70_chdinoboss(actor, 2);
                    }

                    event_sendToActorsOfType(PROP_461_TDL_TERRYS_NEST_ENTRANCE_GRILL, EVENT_08_DEACTIVATE, 0);
                }
            }

            func_808016C0_chdinoboss(actor);
            break;

        case 2:
        case 3:
            _subaddieskeleton_entrypoint_2(actor->unk0, 4, boss->unk110);

            func_808016C0_chdinoboss(actor);
            break;

        case 4:
            func_808016C0_chdinoboss(actor);

            if (timer_reachedZero(&actor->unk58)) {
                func_800FDC28(6);
                func_80800F70_chdinoboss(actor, 5);
            }
            break;

        case 5:
            func_808017A0_chdinoboss(actor);

            if (func_80101DDC(actor)) {
                func_80800F70_chdinoboss(actor, 6);
            }
            break;

        case 6:
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                func_80802500_chdinoboss(actor);
                func_80800F70_chdinoboss(actor, 7);

                boss->unk120 = func_80801C28_chdinoboss(actor);

                flag_setValueTrue(FLAG_172_HAS_ENTERED_TERRY_FIGHT);
                _gcfrontend_entrypoint_9(0x27);
            }

            func_80801660_chdinoboss(actor, 0.0f, 0.0f);

            func_80801D08_chdinoboss(actor, 2);
            func_808017D0_chdinoboss(actor);
            break;

        case 7:
            func_80801D08_chdinoboss(actor, 2);
            func_808017D0_chdinoboss(actor);

            if (timer_reachedZero(&actor->unk58)) {
                func_80800F70_chdinoboss(actor, 8);
            }
            break;

        case 8:
            func_80801D08_chdinoboss(actor, 2);

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802A34_chdinoboss,
                                             0.65f);

            if (func_80101E14(actor, 0.7f)) {
                actor_queueSpawnCall(actor, 1);
            }

            if (func_80101DDC(actor)) {
                if (boss->unk120 > 0) {
                    func_80800F70_chdinoboss(actor, 7);

                    actor->unk58 = func_80801C84_chdinoboss(actor);
                } else {
                    func_80800F70_chdinoboss(actor, 9);
                }
            }
            break;

        case 9:
            func_80801D08_chdinoboss(actor, 2);
            func_808017D0_chdinoboss(actor);

            if (!_subaddiefind_entrypoint_2(PROP_398_TERRY_PHLEGM, 0) && timer_reachedZero(&actor->unk58)) {
                func_80800F70_chdinoboss(actor, 0xA);
                actor->unk58 = 12.0f;
            }
            break;

        case 10:
            frame_time = time_getDelta();

            boss->unk130 =
                ml_normalizeAngle_f(boss->unk130 + frame_time * 16.0f);

            func_80801660_chdinoboss(actor, 0.0f, 0.0f);

            func_80801D08_chdinoboss(actor, 1);
            func_80801800_chdinoboss(actor);

            if (timer_reachedZero(&actor->unk58)) {
                if (boss->unk11E == 0) {
                    func_80800F70_chdinoboss(actor, 7);

                    boss->unk120 = func_80801C28_chdinoboss(actor);
                } else {
                    func_80800F70_chdinoboss(actor, 0xB);
                }
            }
            break;

        case 11:
            func_80801D08_chdinoboss(actor, 0);
            func_808017D0_chdinoboss(actor);

            if (timer_reachedZero(&actor->unk58)) {
                func_80800F70_chdinoboss(actor, 0xC);
            }
            break;

        case 12:
            func_80801D08_chdinoboss(actor, 0);

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802A34_chdinoboss,
                                             0.65f);

            if (func_80101E14(actor, 0.7f)) {
                actor_queueSpawnCall(actor, 1);
            }

            if (func_80101DDC(actor)) {
                if (boss->unk120 > 0) {
                    func_80800F70_chdinoboss(actor, 0xC);

                    actor->unk58 = rand_fBounded(0.5f, 1.0f);
                } else {
                    func_80800F70_chdinoboss(actor, 0xD);
                }
            }
            break;

        case 13:
            timer_done = timer_reachedZero(&actor->unk58);

            offset_a = ml_map_f(actor->unk58, 0.0f, 4.0f, -70.0f, 0.0f);

            offset_b = ml_map_f(actor->unk58, 0.0f, 4.0f, 6500.0f, 0.0f);

            func_80801660_chdinoboss(actor, offset_a, offset_b);

            func_80801D08_chdinoboss(actor, 0);
            func_808017D0_chdinoboss(actor);

            if (timer_done) {
                func_80800F70_chdinoboss(actor, 0xE);
                flag_setValueTrue(TDL_TERRYS_NEST_SPECIFIC_FLAG_0_MUCOID_ATTACK_ACTIVE);
            }
            break;

        case 14:
            func_80801D08_chdinoboss(actor, 0);

            if (!_subaddiefind_entrypoint_2(PROP_399_MUCOID, 0) && timer_reachedZero_dupe(&actor->unk58)) {
                func_80800F70_chdinoboss(actor, 0xF);
                flag_setValueFalse(TDL_TERRYS_NEST_SPECIFIC_FLAG_0_MUCOID_ATTACK_ACTIVE);
            }
            break;

        case 15:
            timer_done_2 = timer_reachedZero(&actor->unk58);

            offset_c = ml_map_f(actor->unk58, 0.0f, 4.0f, 0.0f, -70.0f);

            offset_d = ml_map_f(actor->unk58, 0.0f, 4.0f, 0.0f, 6500.0f);

            func_80801660_chdinoboss(actor, offset_c, offset_d);

            func_80801D08_chdinoboss(actor, 0);
            func_808017D0_chdinoboss(actor);

            if (timer_done_2) {
                func_80800F70_chdinoboss(actor, 7);

                boss->unk120 = func_80801C28_chdinoboss(actor);
            }
            break;

        case 16:
            frame_time_2 = time_getDelta();

            boss->unk130 = func_800F1F38(
                boss->unk130, boss->unk124, 25.0f * frame_time_2);

            func_80801660_chdinoboss(actor, 0.0f, 0.0f);

            func_80801D08_chdinoboss(actor, 0);
            func_80801830_chdinoboss(actor);

            if (func_800F2094(boss->unk130, boss->unk124) < 1.5f &&
                func_80102CF4(actor, 4.0f)) {
                actor->rotation[1] = actor->unk54;

                func_80800F70_chdinoboss(actor, 0x11);
                func_8080248C_chdinoboss(actor, 0xA, 0x30);
            }
            break;

        case 17:
            if (_subaddieaudioquick_entrypoint_3(actor, actor->position,
                                                 D_80802A2C_chdinoboss, 0.35f)) {
                func_800E15CC(0, 30.0f, 0.9f);

                func_80018820(0, 2.0f, 0.45f);
            }

            if (func_80101DDC(actor)) {
                func_80800F70_chdinoboss(actor, 0x12);
            }
            break;

        case 18:
            if (timer_reachedZero(&actor->unk58)) {
                if (game_isReplayMinigame()) {
                    func_80802500_chdinoboss(actor);
                    _gcfrontend_entrypoint_10();
                } else {
                    func_80800F70_chdinoboss(actor, 0x13);
                }
            }

            func_80801860_chdinoboss(actor);
            break;

        case 19:
            func_80801860_chdinoboss(actor);

            if (!func_800C9510()) {
                D_80802A68_chdinoboss[21].flags |= 0x200;

                func_80800F70_chdinoboss(actor, 0x15);

                D_80802A68_chdinoboss[21].flags &= 0xFDFF;

                func_8080248C_chdinoboss(actor, 0x13, 0x20);

                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17B6_DIALOG_TERRY_FIGHT_COMPLETE, 0xE,
                                              actor->position, ZOOMBOX_SPRITE_57_TERRY);

                ml_vec3f_clear(cam_pos);

                cam_pos[1] = func_800F1DF4(D_80802A20_chdinoboss, actor->position);

                func_800907C0(D_80802A20_chdinoboss);
                activePlayer_setRotation(cam_pos);
                func_800C964C(4);
            }
            break;

        case 20:
            if (_subaddiedialog_entrypoint_7(actor, actor->position,
                                             &D_80802BD0_chdinoboss)) {
                _capod_entrypoint_13(actor->unk0, 0, 0x27, 0x20);
            }

            func_808018D0_chdinoboss(actor);
            func_80802540_chdinoboss(actor);
            break;

        case 21:
            func_808018D0_chdinoboss(actor);
            func_80802540_chdinoboss(actor);
            break;

        case 22:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802A58_chdinoboss,
                                             0.45f);

            if (func_80101DDC(actor)) {
                if (boss->unk11E == 3) {
                    func_80800F70_chdinoboss(actor, 0xB);
                } else {
                    func_80800F70_chdinoboss(actor, 0xA);
                }
            }
            break;

        case 23:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802A58_chdinoboss,
                                             0.45f);

            if (func_80101DDC(actor)) {
                func_80800F70_chdinoboss(actor, 0x10);
            }
            break;

        case 24:
            func_80802540_chdinoboss(actor);
            func_808016C0_chdinoboss(actor);
            break;

        case 25:
            func_80801D08_chdinoboss(actor, 0);
            func_808017D0_chdinoboss(actor);
            break;

        case 26:
            func_808016C0_chdinoboss(actor);
    }

    func_80801DC8_chdinoboss(actor);

    switch (func_801022E4(actor)) {
        case 0x163:
        case 0x1C1:
        case 0x1F7:
            if (!game_isReplayMinigame()) {
                break;
            }
        default:
            ml_vec3f_clear(ref_pos);
            _subaddiemulti_entrypoint_6(ref_pos, 3062500.0f);
    }
}

s32 func_80800C50_chdinoboss(Actor *actor, s32 msg, s32 arg)
{
    switch (msg) {
        case EVENT_3F_ACTOR_HIT:
            func_80800E88_chdinoboss(actor, arg);
            return 1;
        case EVENT_40_ACTOR_KILLED:
            func_80800F28_chdinoboss(actor, arg);
            return 1;
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (arg) {
                case 11:
                    func_80802500_chdinoboss(actor);
                    _glcutDll_entrypoint_6(0x112, 0x33);
                    return 4;
                case 40:
                    func_8080248C_chdinoboss(actor, 1, 0x30);
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17B3_DIALOG_TERRY_FIGHT_INTRO, 6, actor->position,
                                                  ZOOMBOX_SPRITE_57_TERRY);
                    func_80800F70_chdinoboss(actor, 3);
                    return 4;
            }
            return 3;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80801408_chdinoboss(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            return 1;
        case EVENT_31_RETURNED:
            func_8080248C_chdinoboss(actor, 0x1B, 0x30);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17DF_DIALOG_TERRY_EGGS_COMPLETE, 6, actor->position, ZOOMBOX_SPRITE_57_TERRY);
            return 1;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80801900_chdinoboss(actor);
            return 1;
        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame())
                return 0;
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x4E, actor->position, ZOOMBOX_SPRITE_57_TERRY);
            return 1;
        default:
            return 0;
        case EVENT_9F_PLAYER_DIED:
            func_800FDC28(0);
            func_80800F70_chdinoboss(actor, 0x19);
            return 1;
    }
}

// Counts the set bits of flag 0x175 (eggs returned).
s32 func_80800E2C_chdinoboss(void)
{
    s32 count = 0;
    s32 flags = flag_getMultipleValue(FLAG_175_TDL_TERRY_EGG_1_RETURNED, 4);
    if (flags & 1) {
        count++;
    }
    if (flags & 2) {
        count++;
    }
    if (flags & 4) {
        count++;
    }
    if (flags & 8) {
        count++;
    }
    return count;
}

void func_80800E88_chdinoboss(Actor *actor, s32 arg)
{
    DinoBossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);
    if (!flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED) && actor->unk70_10 == 0xA) {
        boss->unk11E++;
        if (boss->unk11E == 3)
            func_80109FE8(actor, 0);
        if (actor->unk70_10 != 0x16)
            func_80800F70_chdinoboss(actor, 0x16);
    }
}

void func_80800F28_chdinoboss(Actor *actor, s32 arg)
{
    if (flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED) == 0) {
        func_80800F70_chdinoboss(actor, 0x17);
        func_8080248C_chdinoboss(actor, 0x2A, 0x438);
    }
}

void func_80800F70_chdinoboss(Actor *actor, s32 state)
{
    DinoBossMem *rec;
    s32 cam_mode;
    s32 cam_flag;
    f32 angles[2];
    f32 ref_pos[3];

    rec = actor_getAdditionalMem(actor, 0);
    cam_mode = 0;
    cam_flag = 0;
    func_80102424(actor, state);
    switch (state) {
        case 3:
            func_800FDC28(1);
            break;
        case 4:
            func_8080248C_chdinoboss(actor, 4, 0x30);
            break;
        case 5:
            flag_setValueTrue(TDL_TERRYS_NEST_SPECIFIC_FLAG_1_FIGHT_ACTIVE);
            break;
        case 6:
            if (!flag_getValue(FLAG_172_HAS_ENTERED_TERRY_FIGHT)) {
                _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 1, 1, 0);
            }
            func_808015AC_chdinoboss(actor);
            break;
        case 7:
            rec->unk12C = 30.0f;
            rec->unk134 = 2500.0f;
            func_80801660_chdinoboss(actor, 0.0f, 0.0f);
            actor->unk58 = rand_fBounded(2.0f, 4.0f);
            cam_mode = 1;
            break;
        case 8:
            rec->unk120 = rec->unk120 - 1;
            cam_mode = 1;
            break;
        case 9:
            actor->unk58 = 0.7f;
            rec->unk11E = 0;
            cam_mode = 1;
            break;
        case 10:
            rec->unk12C = 40.0f;
            rec->unk134 = 3500.0f;
            func_80801660_chdinoboss(actor, 0.0f, 0.0f);
            if (rec->unk12A == 0) {
                rec->unk12A = 1;
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17FC_DIALOG_TERRY_FIGHT_VANTAGE_POINT, 0x44, actor->position, ZOOMBOX_SPRITE_57_TERRY);
            }
            func_80109FE8(actor, 1);
            rec->unk11C = actor->unk5C[2];
            break;
        case 11:
            rec->unk12C = 30.0f;
            rec->unk134 = 2500.0f;
            func_80801660_chdinoboss(actor, 0.0f, 0.0f);
            func_80109FE8(actor, 0);
            actor->unk58 = rand_fBounded(1.0f, 2.0f);
            rec->unk2 = func_80801C28_chdinoboss(actor);
            rec->unk120 = rec->unk2;
            func_80801AE4_chdinoboss(actor);
            cam_mode = 1;
            cam_flag = 1;
            break;
        case 12:
            if (!rec->unk128_30) {
                rec->unk128_30 = 1;
                if (gcdialog_getCurrentTextId() == ASSET_17FC_DIALOG_TERRY_FIGHT_VANTAGE_POINT) {
                    func_800C067C(ASSET_17FC_DIALOG_TERRY_FIGHT_VANTAGE_POINT);
                }
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17B4_DIALOG_TERRY_FIGHT_MUCOIDS, 0x44, actor->position, ZOOMBOX_SPRITE_57_TERRY);
            }
            rec->unk120 = rec->unk120 - 1;
            cam_mode = 1;
            cam_flag = 1;
            break;
        case 13:
            rec->unk12C = 40.0f;
            rec->unk134 = 3500.0f;
            func_80801660_chdinoboss(actor, 0.0f, 0.0f);
            actor->unk58 = 4.0f;
            cam_mode = 2;
            cam_flag = 1;
            break;
        case 14:
            actor->unk64_16 = 0;
            actor->unk58 = 2.0f;
            break;
        case 15:
            if (!rec->unk128_27) {
                rec->unk128_27 = 1;
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1802_DIALOG_TERRY_FIGHT_SNOTTY_BUDDIES_GONE, 0x44, actor->position, ZOOMBOX_SPRITE_57_TERRY);
            }
            actor->unk64_16 = 1;
            actor->unk58 = 4.0f;
            cam_mode = 3;
            cam_flag = 1;
            break;
        case 23:
            ml_vec3f_clear(ref_pos);
            func_800F18FC(rec->unk110, ref_pos, angles);
            rec->unk12C = ml_normalizeAngle_f(-angles[0]);
            rec->unk134 = ml_vec3f_magnitude(rec->unk110);
            rec->unk124 = ml_absNormalizeAngle_f(rec->unk124);
            func_80801660_chdinoboss(actor, 0.0f, 0.0f);
            func_80109EEC(actor, 1);
            func_80109FE8(actor, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17B5_DIALOG_TERRY_DEFEATED, 0x44, actor->position, ZOOMBOX_SPRITE_57_TERRY);
            flag_setValueTrue(FLAG_0E5_TDL_TERRY_DEFEATED);
            flag_setValueFalse(TDL_TERRYS_NEST_SPECIFIC_FLAG_1_FIGHT_ACTIVE);
            func_800FDC28(0);
            actor->unk5C[2] = 0;
            func_80801CDC_chdinoboss(actor);
            break;
        case 16:
            cam_flag = 1;
            break;
        case 17:
            ml_vec3f_copy(actor->position, rec->unk104);
            break;
        case 18:
            actor->unk58 = 10.0f;
            break;
        case 19:
            func_800C964C(3);
    }
    func_80801FAC_chdinoboss(actor, cam_mode, cam_flag);
}

void func_80801408_chdinoboss(Actor *actor, s32 dialog_id, s32 result)
{
    switch (dialog_id) {
        case ASSET_17B3_DIALOG_TERRY_FIGHT_INTRO:
        case ASSET_1801_DIALOG_TERRY_FIGHT_RETURN:
            func_80800F70_chdinoboss(actor, 4);
            actor->unk58 = 0.75f;
        case ASSET_17B4_DIALOG_TERRY_FIGHT_MUCOIDS:
        case ASSET_17B5_DIALOG_TERRY_DEFEATED:
        case ASSET_17FC_DIALOG_TERRY_FIGHT_VANTAGE_POINT:
            break;
        case ASSET_17B6_DIALOG_TERRY_FIGHT_COMPLETE:
            collectable_spawnItem(JIGGY_2C_TDL_BOSS_TERRY, TYPE_1_JIGGY, 0, 1, 0);
            func_8080248C_chdinoboss(actor, 0xB, 0x10);
            func_80800F70_chdinoboss(actor, 0x14);
            event_sendToActorsOfType(PROP_461_TDL_TERRYS_NEST_ENTRANCE_GRILL, EVENT_07_ACTIVATE, 0);
            event_sendToActorsOfType(PROP_469_TDL_TERRYS_NEST_FLOOR_GRILL, EVENT_07_ACTIVATE, 0);
            break;
        case ASSET_17B7_DIALOG_TERRY_EGGS_REMINDER:
        case ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION:
            func_80800F70_chdinoboss(actor, 0x14);
            _capod_entrypoint_14();
            break;
        case ASSET_17DF_DIALOG_TERRY_EGGS_COMPLETE:
            collectable_spawnItem(JIGGY_2F_TDL_TERRYS_BABIES_HATCHED, TYPE_1_JIGGY, 0, 1, 0);
            func_8080248C_chdinoboss(actor, 0x22, 0x10);
            func_80102424(actor, 0x18);
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (result > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
            break;
        default:
            if (flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED)) {
                func_80800F70_chdinoboss(actor, 0x14);
            }
    }
}

void func_808015AC_chdinoboss(Actor *actor)
{
    f32 angle[2];
    f32 ref_pos[3];
    DinoBossMem *boss;

    boss = actor_getAdditionalMem(actor, 0);
    if (!boss->unk128_31) {
        boss->unk128_31 = 1;
        ml_vec3f_copy(actor->position, boss->unk110);
        ml_vec3f_clear(ref_pos);
        func_800F18FC(actor->position, ref_pos, angle);
        boss->unk124 = boss->unk130 = ml_normalizeAngle_f(actor->rotation[1] + 180.0f);
        boss->unk12C = ml_absNormalizeAngle_f(-angle[0]);
        boss->unk134 = ml_vec3f_magnitude(actor->position);
    }
}

void func_80801660_chdinoboss(Actor *actor, f32 offset_a, f32 offset_b)
{
    DinoBossMem *boss;

    boss = actor_getAdditionalMem(actor, 0);
    func_800EEC30(actor->position, boss->unk12C + offset_a,
                  boss->unk130, boss->unk134 + offset_b);
}

void func_808016C0_chdinoboss(Actor *actor)
{
    f32 *pos;

    pos = actor->position;
    if (_subaddieaudioquick_entrypoint_3(actor, pos, D_80802A2C_chdinoboss, 0.94f)) {
        func_800E15CC(0, 30.0f, 0.9f);
        func_80018820(0, 1.0f, 0.3f);
    }
    _subaddieaudioquick_entrypoint_4(actor, pos, D_80802BEC_chdinoboss,
                                     D_80802C28_chdinoboss);
    _subaddieaudioquick_entrypoint_4(actor, pos, D_80802A48_chdinoboss,
                                     D_80802C14_chdinoboss);
    _subaddieaudioquick_entrypoint_4(actor, pos, D_80802BF4_chdinoboss,
                                     D_80802C34_chdinoboss);
    _subaddieaudioquick_entrypoint_3(actor, pos, D_80802C04_chdinoboss, 0.07f);
}

void func_808017A0_chdinoboss(Actor* arg0) {
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80802A48_chdinoboss, D_80802C40_chdinoboss);
}

void func_808017D0_chdinoboss(Actor *actor)
{
    _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80802A48_chdinoboss,
                                     D_80802C4C_chdinoboss);
}

void func_80801800_chdinoboss(Actor* arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80802A48_chdinoboss, 0.23f);
}

void func_80801830_chdinoboss(Actor* arg0) 
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80802A48_chdinoboss, 0.28f);
}

void func_80801860_chdinoboss(Actor *actor)
{
    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802A2C_chdinoboss, 0.8f);
    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802C68_chdinoboss, 0.65f);
    _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80802C78_chdinoboss, D_80802C88_chdinoboss);
}


void func_808018D0_chdinoboss(Actor* arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80802C98_chdinoboss, 0.1f);
}

// Spawns a goo ball (actor 0x398) from bone 5 toward the target.
void func_80801900_chdinoboss(Actor *actor)
{
    DinoBossMem *boss;
    Actor *goo;
    f32 bone_pos[3];
    f32 target_pos[3];
    f32 angles[2];

    boss = actor_getAdditionalMem(actor, 0);
    if (actor->unk70_10 == 8)
        func_80801A44_chdinoboss(actor, target_pos);
    else
        ml_vec3f_copy(
            target_pos,
            boss->unk4[boss->unkF4[boss->unk120]]);
    _subaddieskeleton_entrypoint_1(actor, 5, bone_pos);
    func_800F18FC(bone_pos, target_pos, angles);
    goo = func_80108528(PROP_398_TERRY_PHLEGM, bone_pos, (s32) angles[1], &actor);
    func_80102FDC(goo, rand_fBounded(2.0f, 4.0f));
    ml_getdiff_vec3f(PHLEGM_DATA(goo)->velocity, target_pos, bone_pos);
    ml_vec3f_set_length(PHLEGM_DATA(goo)->velocity, 3500.0f);
    if (actor->unk70_10 == 8)
        goo->unk64_20 = 0;
    else
        goo->unk64_20 = 1;
}

void func_80801A44_chdinoboss(Actor *actor, f32 *out_pos)
{
    f32 ray_start[3];
    f32 target[3];
    f32 hit_pos[3];
    func_8010D09C(character_getActiveIndex(), target, 1.0f);
    ml_vec3f_copy(ray_start, target);
    ray_start[1] += 400.0f;
    target[1] -= 350.0f;
    if (func_800C6A7C(ray_start, target, hit_pos, actor->unk14)) {
        ml_vec3f_copy(out_pos, target);
    } else {
        func_8010D254(out_pos);
    }
}

void func_80801AE4_chdinoboss(Actor *actor)
{
    s32 i;
    s32 candidate;
    s32 j;
    s32 unique;
    DinoBossMem *route;
    f32 player_pos[3];

    route = actor_getAdditionalMem(actor, 0);
    func_8010D254(player_pos);
    for (i = 0; i < route->unk2; i++) {
        route->unkF4[i] = -1;
        do {
            candidate = rand_iBounded(0, route->unk0);
            unique = 1;
            for (j = i - 1; j >= 0; j--) {
                if (candidate == route->unkF4[j]) {
                    unique = 0;
                    break;
                }
            }
            if (unique) {
                if (ml_vec3f_distance_sq(player_pos, route->unk4[candidate]) > 160000.0f)
                    route->unkF4[i] = candidate;
                else
                    unique = 0;
            }
        } while (!unique);
    }
}

u8 func_80801C28_chdinoboss(Actor *actor)
{
    if (actor->unk5C[2] < 7) {
        return 6;
    }
    if (actor->unk5C[2] < 13) {
        return 5;
    }
    if (actor->unk5C[2] < 19) {
        return 4;
    }
    if (actor->unk5C[2] < 0x19) {
        return 3;
    }
    return 2;
}

f32 func_80801C84_chdinoboss(Actor *actor)
{
    return ml_map_f(actor->unk5C[2], 0.0f, 30.0f, 0.3f, 1.8f);
}

void func_80801CDC_chdinoboss(Actor* arg0) 
{
    func_800D2498(0xC8U, arg0->unk5C[2], 0U);
}

void func_80801D08_chdinoboss(Actor *actor, s32 mode)
{
    f32 target[3];

    switch (mode) {
        case 0:
            ml_vec3f_clear(target);
            actor->unk54 = func_80102D78(actor, target);
            break;
        case 1:
            ml_vec3f_clear(target);
            actor->unk54 = func_80102D78(actor, target) - 90.0f;
            break;
        case 2:
            func_8010D254(target);
            actor->unk54 = func_80102D78(actor, target);
    }

    func_80102BF8(actor, 0.1f, 0.05f, 120.0f);
}

void func_80801DC8_chdinoboss(Actor *actor)
{
    DinoBossMem *state;
    f32 ref_pos[3];
    f32 cam_pos[3];

    state = actor_getAdditionalMem(actor, 0);

    switch (state->unk138) {
        case 0:
            break;
        case 1:
            activePlayer_getCoords(ref_pos);
            func_800EEC30(cam_pos, 60.0f, state->unk160, 2800.0f);
            ml_vec3f_yaw_rotate_copy(cam_pos, cam_pos, actor->rotation[1]);
            ml_vec3f_add(cam_pos, actor->position);
            func_8080232C_chdinoboss(actor, cam_pos, ref_pos);
            break;
        case 2:
        case 3:
            func_8080232C_chdinoboss(actor, state->unk16C, actor->position);
    }
}

void func_80801E90_chdinoboss(f32 *arg0, f32 *arg1)
{
    func_8010FFB0(character_getCamera(character_getActiveIndex()), arg0, arg1);
}

void func_80801ECC_chdinoboss(f32 *pos, f32 *target)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i) != 0) {
            func_8010FE14(character_getCamera(i), pos, target);
        }
    }
}

void func_80801F44_chdinoboss(s32 mode)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        if (func_800F6438(i)) {
            func_8010F9C0(character_getCamera(i), mode);
        }
    }
}

void func_80801FAC_chdinoboss(Actor *actor, s32 mode, s32 unk_2)
{
    f32 player_pos[3];
    DinoBossMem *cam;
    s32 in_cutscene;
    s32 reset_blend;
    f32 cam_pos[3];
    f32 offset[3];
    f32 cam_target[3];
    f32 angle;
    Actor *actor_alias;
    f32 target_angle;

    cam = actor_getAdditionalMem(actor, 0);
    in_cutscene = 0;
    reset_blend = 1;
    if (cam->unk13A && !unk_2) {
        func_80090708(0);
        cam->unk13A = 0;
    }
    if (!cam->unk13A && unk_2) {
        func_80090708(2);
        cam->unk13A = 1;
    }
    if (mode != cam->unk138) {
        func_80801E90_chdinoboss(cam->unk148, cam->unk154);
        actor_alias = actor;

        switch (cam->unk138) {
            case 1:
            case 2:
                if (1) {
                }
            case 3:
                break;
            case 0:
                func_800F7B9C(character_getActiveIndex(), 0x93);
        }

        switch (mode) {
            case 0:
                activePlayer_getCoords(player_pos);
                func_80801E90_chdinoboss(cam_pos, cam_target);
                ml_getdiff_vec3f(offset, cam_pos, player_pos);
                ml_vec3f_set_length(offset, 600.0f);
                ml_vec3f_add(player_pos, offset);
                func_80801ECC_chdinoboss(player_pos, cam_target);
                func_80801F44_chdinoboss(2);
                reset_blend = 0;
                break;
            case 1:
                func_80801F44_chdinoboss(6);
                target_angle = func_80102D78(actor_alias, cam->unk148);
                if (!func_800F1EA4(actor_alias->position, &angle)) {
                    angle = actor_alias->rotation[1];
                }
                if (mlDiffDegF(target_angle, angle) > 0.0f) {
                    cam->unk160 = -100.0f;
                } else {
                    cam->unk160 = 100.0f;
                }
                if (cam->unk164) {
                    reset_blend = 0;
                    cam->unk164 = 0;
                }
                if (actor_alias->unk70_10 == 0xB || actor->unk70_10 == 0xC) {
                    in_cutscene = 1;
                }
                break;
            case 2:
                func_80801F44_chdinoboss(6);
                cam->unk168 = 0.0f;
                ml_vec3f_getVecFromYaw(
                    cam->unk16C,
                    ml_normalizeAngle_f((rand_percentChance(0.5f) ? -35.0f : 35.0f) + actor->rotation[1]),
                    6000.0f);
                ml_vec3f_add(cam->unk16C, actor->position);
                in_cutscene = 1;
                reset_blend = 0;
                break;
            case 3:
                func_80801F44_chdinoboss(6);
                in_cutscene = 1;
                reset_blend = 0;
        }

        if (in_cutscene && !cam->unk13C) {
            _glcutDll_entrypoint_6(map_getCurrent(), 0x79);
            func_800C52F4(0, 2);
            cam->unk13C = 1;
        }

        if (!in_cutscene && cam->unk13C) {
            _glcutDll_entrypoint_17();
            func_800C53EC(0, 2);
            cam->unk13C = 0;
        }

        cam->unk138 = mode;

        if (reset_blend) {
            cam->unk13E = 1;
            cam->unk144 = 1.0f;
            cam->unk140 = 1.0f;
            return;
        }

        cam->unk13E = 0;
    }
}

void func_8080232C_chdinoboss(Actor *actor, f32 *pos, f32 *unk_2)
{
    DinoBossMem *cam;
    f32 target[3];
    f32 blend_pos[3];
    f32 from_angles[2];
    f32 to_angles[2];
    f32 from_dist;
    f32 blend_dist;
    f32 t;
    s32 i;
    s32 pad;
    s32 finished;

    cam = actor_getAdditionalMem(actor, 0);
    if (cam->unk13E) {
        finished = timer_reachedZero(&cam->unk140);
        t =
            func_800F12D4(cam->unk140, 0.0f, cam->unk144, 1.0f, 0.0f);
        func_800F1A88(cam->unk148, from_angles);
        func_800F1A88(pos, to_angles);
        from_dist = ml_vec3f_magnitude(cam->unk148);
        blend_dist = (ml_vec3f_magnitude(pos) - from_dist) * t + from_dist;
        for (i = 0; i < 2; i++) {
            to_angles[i] = from_angles[i] + mlDiffDegF(to_angles[i], from_angles[i]) * t;
        }
        func_800EEBF0(blend_pos, to_angles, blend_dist);
        func_800A516C(target, unk_2, blend_pos);
        func_80801ECC_chdinoboss(blend_pos, target);
        if (finished)
            cam->unk13E = 0;
    } else {
        func_800A516C(target, unk_2, pos);
        func_80801ECC_chdinoboss(pos, target);
    }
}

void func_8080248C_chdinoboss(Actor *actor, s32 cam_mode, u32 cam_flags)
{
    DinoBossMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk12B) {
        _capod_entrypoint_14();
        cam_flags = cam_flags | 0x2000;
    }
    _capod_entrypoint_13(actor->unk0, 0, cam_mode, cam_flags);
    data->unk12B = 1;
}

// Ends the camera override started by func_8080248C.
void func_80802500_chdinoboss(Actor *actor)
{
    DinoBossMem *data;
    DinoBossMem *data_alias;

    data = actor_getAdditionalMem(actor, 0);
    data_alias = data;
    if (data->unk12B != 0) {
        _capod_entrypoint_14();
        data_alias = data;
    }
    data_alias->unk12B = 0;
}

void func_80802540_chdinoboss(Actor *actor)
{
    f32 bone_pos[3];
    func_800F4F34(character_getActiveIndex(), actor->position, 5e+02f, 5e+02f);
    if (_subaddieskeleton_entrypoint_0(actor, 6, bone_pos))
        func_800F4F34(character_getActiveIndex(), bone_pos, 0.0f, 3e+02f);
    if (_subaddieskeleton_entrypoint_0(actor, 20, bone_pos))
        func_800F4F34(character_getActiveIndex(), bone_pos, 0.0f, 3e+02f);
}

void func_808025E8_chdinoboss(Actor *actor)
{
    s32 map_id;
    s32 despawn;

    map_id = map_getCurrent();
    despawn = 1;
    actor->actorData[4] = -1;
    if (!_glcutDll_entrypoint_19(0x33)) {
        if (flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED) && map_id == 0x112 && !_subaddiefind_entrypoint_2(PROP_234_FLIGHT_PAD, 0)) {
            actor_queueSpawnCall(actor, 0);
            despawn = 0;
        }
    } else {
        despawn = 0;
    }
    if (despawn) {
        actor_mark_delete(actor);
    }
}

void func_80802684_chdinoboss(Actor *actor)
{
    if (timer_reachedZero(&actor->unk58) && actor->actorData[4] == 0x1D) {
        actor_queueSpawnCall(actor, 0);
    }
}

s32 func_808026D0_chdinoboss(Actor *actor, s32 msg, s32 msg_data)
{
    s32 map_id;
    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (msg_data) {
                case 0x1D:
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(actor->unk0, 0, 0x25, 0x2820);
                    actor->actorData[4] = 0x25;
                    return 4;
                case 0x25:
                    _glcutDll_entrypoint_24(0x115, 0x113, 0x33);
                    actor->actorData[4] = -1;
                    return 2;
                case 4:
                    _glcutDll_entrypoint_17();
                    actor->actorData[4] = -1;
            }
            return 2;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80802864_chdinoboss(actor, msg_data);
            return 1;
        case EVENT_49_MAP_LOADED:
            map_id = map_getCurrent();
            if (msg_data != 0x33) {
                return 0;
            }
            switch (map_id) {
                case 0x112:
                    actor->unk58 = 0.8f;
                    actor->actorData[4] = 0x1D;
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17FB_DIALOG_TERRY_EGG_HUNT_HELP, 0x44, 0, ZOOMBOX_SPRITE_57_TERRY);
                    _capod_entrypoint_13(actor->unk0, 0, 0x1D, 0x2820);
                    break;
                case 0x115:
                    actor->actorData[4] = 4;
                    _capod_entrypoint_13(actor->unk0, 0, 4, 0x2820);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80802864_chdinoboss(Actor *actor, s32 msg_data)
{
    Actor *fx;

    if (msg_data == 0) {
        fx = func_80108528(PROP_234_FLIGHT_PAD, D_80802CA8_chdinoboss, 0x5A, &actor);
        func_80102FDC(fx, 0.8f);
        if (_glcutDll_entrypoint_19(0x33) != 0) {
            _chappearfx_entrypoint_1(fx, 0x22, 2, 1.0f);
            return;
        }
        actor_mark_delete(actor);
    }
}
