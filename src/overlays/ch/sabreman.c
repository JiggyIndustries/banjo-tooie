#include "common.h"
#include "core2/taxi.h"
#include "core2/gc/bound.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/musicplayer.h"
#include "core2/rand.h"
#include "su/baddietaxi.h"
#include "su/deflect.h"
#include "ca/pod.h"
#include "ch/baddiesetup.h"
#include "core1/init.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddielink.h"
#include "su/baddiepallette.h"
#include "su/baddieskeleton.h"
#include "ch/lifeforcespell.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} SabremanData;

#define SABREMAN_DATA(a) ((SabremanData *) (a)->actorData)

typedef struct {
    /* 0x000 */ BaddiePalette palette;
    /* 0x810 */ BaddieLink unk810;
    /* 0x818 */ s16 unk818;
    /* 0x81A */ s16 unk81A[3];
    /* 0x820 */ s16 unk820;
    /* 0x822 */ u8 pad822[2];
} SabremanMem;


extern Unk80132ED0 *_chlifeforcespell_entrypoint_1(Actor **, f32 *, s32, f32, s32);
f32 func_8080112C_chsabreman(Actor *actor);
void func_80801724_chsabreman(Actor *actor, s32 unk_0, s32 unk_1);
void func_80800D30_chsabreman(Actor *actor, ModelBin *arg);
void func_80801218_chsabreman(Actor *actor);
void func_808017D8_chsabreman(Actor *actor, s32 unk_0, s32 unk_1);
void func_808011AC_chsabreman(Actor *actor);
void func_808016E4_chsabreman(Actor *actor);
s32 func_8080167C_chsabreman(Actor *actor, s32 unk_0, s32 unk_1);
void func_80801010_chsabreman(Actor *actor, s32 unk_0);

void func_808011F8_chsabreman(Actor *actor, s32 state);
TaxiCallbacks *chsabreman_entrypoint_0(void);
int func_80800030_chsabreman(Actor *actor);
void func_80800218_chsabreman(Actor *actor);
s32 func_808008C8_chsabreman(Actor *actor, s32 msg, s32 arg);
void func_80800CDC_chsabreman(Actor *actor, GraphicsBuffers *value);
void func_80800F04_chsabreman(s32 unk_0, f32 *pos, f32 unk_1, s32 unk_2);
s32 func_80800F74_chsabreman(s32 unk_0, f32 *pos, f32 *target_pos);
void func_8080158C_chsabreman(Actor *actor);
void func_808015D4_chsabreman(Actor *actor);
void func_80801620_chsabreman(Actor *actor, GraphicsBuffers *unk_0);
void func_80801864_chsabreman(Actor *actor);
void func_808018DC_chsabreman(Actor *actor);
void func_8080193C_chsabreman(Actor *actor, GraphicsBuffers *unk_0);
s32 func_808019A4_chsabreman(Actor *actor, s32 msg, s32 payload);

TaxiCallbacks D_80801BE0_chsabreman = {func_80800F74_chsabreman, func_80800F04_chsabreman};
f32 D_80801BE8_chsabreman[4] = {260.0f, 245.0f, 245.0f, 180.0f};
subaddiedialog_UnkStruct1 D_80801BF8_chsabreman[5] = {
    {1, ASSET_1272_DIALOG_SABREMAN_THAWED_RETURN, 2, 0},
    {512, ASSET_1272_DIALOG_SABREMAN_THAWED_RETURN, 2, 0},
    {0x400, ASSET_1272_DIALOG_SABREMAN_THAWED_RETURN, 2, 0},
    {0x1000, ASSET_1272_DIALOG_SABREMAN_THAWED_RETURN, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80801C20_chsabreman[4] = {{0x401, ASSET_1274_DIALOG_SABREMAN_WARMED_RETURN, 2, 0}, {512, ASSET_12DA_DIALOG_SABREMAN_WARMED_RETURN_AS_BANJO, 2, 0}, {0x1000, ASSET_12DB_DIALOG_SABREMAN_WARMED_RETURN_AS_MUMBO, 2, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
ActorAnimation D_80801C40_chsabreman[26] = {
    {0.0f, 0, 0},
    {5.36f, ASSET_2F7_ANIM_SABREMAN_FROZEN, 32},
    {5.36f, ASSET_2F7_ANIM_SABREMAN_FROZEN, 32},
    {5.36f, ASSET_2F7_ANIM_SABREMAN_FROZEN, 2},
    {1.02f, ASSET_2F8_ANIM_SABREMAN_THAW, 2},
    {5.65f, ASSET_2F9_ANIM_SABREMAN_COLD_IDLE, 1},
    {5.65f, ASSET_2F9_ANIM_SABREMAN_COLD_IDLE, 1},
    {1.2f, ASSET_2FA_ANIM_SABREMAN_HIT, 2},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {2.67f, ASSET_2FB_ANIM_SABREMAN_WARMED, 2},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
    {1.4f, ASSET_2FD_ANIM_SABREMAN_WALK, 1},
    {1.4f, ASSET_2FD_ANIM_SABREMAN_WALK, 1},
    {1.4f, ASSET_2FD_ANIM_SABREMAN_WALK, 1},
    {0.7f, ASSET_2FE_ANIM_SABREMAN_SLEEP_ENTER, 2},
    {1.93f, ASSET_2FF_ANIM_SABREMAN_SLEEP, 1},
    {1.93f, ASSET_2FF_ANIM_SABREMAN_SLEEP, 1},
    {7.8f, ASSET_2FC_ANIM_SABREMAN_IDLE, 1},
};
ActorAnimation D_80801D10_chsabreman[4] = {{0.0f, 0, 0}, {5.36f, ASSET_2EC_ANIM_SABREMAN_COMPANION_UNKNOWN, 32}, {5.36f, ASSET_2EC_ANIM_SABREMAN_COMPANION_UNKNOWN, 2}, {5.36f, ASSET_2EC_ANIM_SABREMAN_COMPANION_UNKNOWN, 132}};
ActorData D_80801D30_chsabreman = {MARKER_0B0_SABREMAN, PROP_346_SABREMAN, ASSET_7EF_MODEL_SABREMAN, 1, D_80801C40_chsabreman, func_80800218_chsabreman, func_80105834,
    func_80800CDC_chsabreman, 0xBB8, 0, 2.0f, 0, 0, {{132, 356}}, NULL, func_80108ED0,
    0x824, 0, NULL, actor_new, {{-31744, 16}}, func_808008C8_chsabreman, NULL};
ActorData D_80801D78_chsabreman = {MARKER_0B0_SABREMAN, PROP_347_SABREMAN_SLEEPING, ASSET_7EF_MODEL_SABREMAN, 23, D_80801C40_chsabreman, func_808015D4_chsabreman, func_80105834,
    func_80801620_chsabreman, 0xBB8, 0, 0.0f, 0, ASSET_7F1_PALETTE_SABREMAN_WARM, {{132, 32}}, NULL, NULL,
    0, 0, func_8080158C_chsabreman, actor_new, {{-31744, 9234}}, NULL, NULL};
ActorData D_80801DC0_chsabreman = {MARKER_158_GENERIC, PROP_1FE_SABREMAN_COMPANION, ASSET_7ED_MODEL_SABREMAN_COMPANION, 1, D_80801D10_chsabreman, func_808018DC_chsabreman, func_80105834,
    func_8080193C_chsabreman, 0, 0, 0.0f, 0, 0, {{0, 2060}}, NULL, NULL, 0, 0, func_80801864_chsabreman,
    actor_new, {{-32768, 10754}}, func_808019A4_chsabreman, NULL};
subaddiedialog_UnkStruct2 D_80801E08_chsabreman = {0, 0, 300, ZOOMBOX_SPRITE_AA_SABREMAN, 0, 14, 6, 60, 0};
Vec3f D_80801E18_chsabreman = {0.24f, 0.28f, -1.0f};
extern s16 D_80801E30_chsabreman[8];
extern s16 D_80801E40_chsabreman[8];
extern s16 D_80801E50_chsabreman[8];
extern s16 D_80801E60_chsabreman[22];
extern s16 D_80801E8C_chsabreman[8];
extern f32 D_80801E9C_chsabreman[10];
extern s16 D_80801EC4_chsabreman[8];
extern s16 D_80801ED4_chsabreman[20];
extern s16 D_80801EFC_chsabreman[6];
extern s16 D_80801F08_chsabreman[6];
extern s16 D_80801F14_chsabreman[12];
extern s16 D_80801F2C_chsabreman[12];
extern s16 D_80801F44_chsabreman[12];
extern f32 D_80801F5C_chsabreman[4];
extern s16 D_80801F6C_chsabreman[6];
extern s16 D_80801F78_chsabreman[8];
extern s16 D_80801F88_chsabreman[8];
extern s16 D_80801F98_chsabreman[12];

TaxiCallbacks *chsabreman_entrypoint_0(void)
{
    return &D_80801BE0_chsabreman;
}
ActorData* chsabreman_entrypoint_1(void)
{
    return &D_80801D30_chsabreman;
}
ActorData* chsabreman_entrypoint_2(void)
{
    return &D_80801D78_chsabreman;
}
ActorData* chsabreman_entrypoint_3(void)
{
    return &D_80801DC0_chsabreman;
}
// Sets up Sabreman according to his progress flag 0x1CA.
int func_80800030_chsabreman(Actor *actor)
{
    SabremanMem *data;
    data = actor_getAdditionalMem(actor, 0);
    func_80102FDC(actor, 0.45f);
    func_801088A8(actor, 0x10002000, 0, 0);
    _subaddielink_entrypoint_0(&data->unk810);
    if (_glcutDll_entrypoint_20()) {
        _subaddiepalette_entrypoint_0(actor, actor_getAdditionalMem(actor, 0), ASSET_7F1_PALETTE_SABREMAN_WARM);
        func_80102424(actor, 0x19);
        actor->position[1] = func_8080112C_chsabreman(actor);
        return 1;
    }
    switch (flag_getMultipleValue(FLAG_1CA_SABREMAN_STATE, 2)) {
        case 0:
            func_8010A85C(actor, 2);
            _subaddiepalette_entrypoint_0(actor, actor_getAdditionalMem(actor, 0), ASSET_7F0_PALETTE_SABREMAN_COLD);
            actor_queueSpawnCall(actor, 0);
            func_808011F8_chsabreman(actor, 1);
            actor_disableCollision(actor);
            actor->unk74_20 = 0;
            break;
        case 1:
            _subaddiepalette_entrypoint_0(actor, actor_getAdditionalMem(actor, 0), ASSET_7F0_PALETTE_SABREMAN_COLD);
            if (func_800CB3E0(0xB) == 1) {
                actor_queueSpawnCall(actor, 0);
            }
            func_808011F8_chsabreman(actor, 5);
            actor_enableCollision(actor);
            actor->position[1] = func_8080112C_chsabreman(actor);
            break;
        case 2:
            _subaddiepalette_entrypoint_0(actor, actor_getAdditionalMem(actor, 0), ASSET_7F1_PALETTE_SABREMAN_WARM);
            func_808011F8_chsabreman(actor, 10);
            actor_enableCollision(actor);
            actor->position[1] = func_8080112C_chsabreman(actor);
            break;
        case 3:
            actor_mark_delete(actor);
            return 0;
    }
    return 1;
}

// Per-frame state machine (state in unk70_10).
void func_80800218_chsabreman(Actor *actor)
{
#ifdef NON_MATCHING
#define D_80801E16_chsabreman (D_80801E08_chsabreman.unkE)
#else
    extern u8 D_80801E16_chsabreman;
#endif
    extern subaddiedialog_UnkStruct2 D_80801E08_chsabreman;
    extern subaddiedialog_UnkStruct1 D_80801BF8_chsabreman[5];
    extern subaddiedialog_UnkStruct1 D_80801C20_chsabreman[4];

    SabremanMem *data;
    s32 unk_0;
    s32 unk_1;
    s32 text_id;

    data = actor_getAdditionalMem(actor, 0);
    unk_0 = 2;
    unk_1 = 8;

    switch (actor->unk70_10) {
        case 1:
        case 24:
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                func_808011F8_chsabreman(actor, 3);
                event_sendToActorsOfType(PROP_1FE_SABREMAN_COMPANION, EVENT_0A_TRIGGER, 0);
                func_8010A85C(actor, 1);
                actor->unk74_20 = 1;
            }
            break;

        case 3:
            if (func_80101DDC(actor)) {
                func_808011F8_chsabreman(actor, 4);
            }
            break;

        case 4:
            if (func_80101DDC(actor)) {
                func_80801724_chsabreman(actor, 3, 1);
                actor_enableCollision(actor);

                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1271_DIALOG_SABREMAN_THAWED, 0xE, actor->position, ZOOMBOX_SPRITE_AA_SABREMAN);

                func_808011F8_chsabreman(actor, 6);
                flag_setMultipleValue(FLAG_1CA_SABREMAN_STATE, 1, 2);
            }
            break;

        case 5:
            unk_1 = 0;
            D_80801E16_chsabreman = 6;

            _subaddiedialog_entrypoint_8(actor, actor->position, &D_80801E08_chsabreman,
                                         D_80801BF8_chsabreman, 5);
            break;

        case 7:
            if (func_80101DDC(actor)) {
                _subaddieDll_entrypoint_4(actor, 0);

                if (actor->unk50s >= 3) {
                    func_800F82D4(character_getActiveIndex(), 0);
                    if (!func_800F6CC8(character_getActiveIndex())) {
                        data = actor_getAdditionalMem(actor, 0);

                        _subaddiepalette_entrypoint_2(actor, &data->palette, ASSET_7F1_PALETTE_SABREMAN_WARM, 3.0f);

                        func_808011F8_chsabreman(actor, 8);
                        func_808017D8_chsabreman(actor, 1, 0x30);
                    } else {
                        func_808011F8_chsabreman(actor, 5);
                    }
                } else {
                    func_808011F8_chsabreman(actor, 5);
                }
            }
            break;

        case 8:
            data = actor_getAdditionalMem(actor, 0);

            if (data->palette.state == 0) {
                func_808011F8_chsabreman(actor, 9);
                actor->unk64_20 = 0;
            }
            break;

        case 9:
            if (func_80101E14(actor, 0.23f)) {
                event_sendToActorsOfType(PROP_1FE_SABREMAN_COMPANION, EVENT_48_SABREMAN_WARMED, 3);
                actor->unk64_20 = 1;
            }

            if (func_80101DDC(actor)) {
                if (character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
                    text_id = ASSET_12D9_DIALOG_SABREMAN_WARMED_AS_KAZOOIE;
                } else {
                    text_id = ASSET_1273_DIALOG_SABREMAN_WARMED;
                }

                func_808011F8_chsabreman(actor, 0xB);
                flag_setMultipleValue(FLAG_1CA_SABREMAN_STATE, 2, 2);
                func_80801724_chsabreman(actor, 2, 1);

                _subaddiedialog_entrypoint_11(actor->unk0, text_id, 0xE, actor->position, ZOOMBOX_SPRITE_AA_SABREMAN);
            }
            break;

        case 10:
            func_808011AC_chsabreman(actor);
            D_80801E16_chsabreman = 0xB;

            _subaddiedialog_entrypoint_8(actor, actor->position, &D_80801E08_chsabreman,
                                         D_80801C20_chsabreman, 4);
            break;

        case 11:
            func_808011AC_chsabreman(actor);
            break;

        case 13:
            unk_0 = 0;
            break;

        case 14:
            unk_0 = 0;
            func_808011AC_chsabreman(actor);

            if (_subaddietaxi_entrypoint_1(actor, 0xB)) {
                func_808011F8_chsabreman(actor, 0x11);

                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1275_DIALOG_SABREMAN_COMPLETE, 0xE, actor->position, ZOOMBOX_SPRITE_AA_SABREMAN);

                flag_setMultipleValue(FLAG_1CA_SABREMAN_STATE, 3, 2);
            }
            break;

        case 15:
            if (_subaddietaxi_entrypoint_11(actor, 0xB)) {
                if (_subaddietaxi_entrypoint_5(actor, 0xB)) {
                    _subaddietaxi_entrypoint_14(actor, 0xB);
                    func_808011F8_chsabreman(actor, 0x12);
                    actor_enableCollision(actor);
                }
            }

            unk_0 = _subaddietaxi_entrypoint_12(actor, 0xB);
            break;

        case 16:
            func_808011AC_chsabreman(actor);
            break;

        case 17:
            func_808011AC_chsabreman(actor);
            break;

        case 18:
            if (_subaddietaxi_entrypoint_15(actor, 0xB)) {
                func_808011F8_chsabreman(actor, 0xC);
            }
            break;

        case 19: {
            f32 target[3];
            ml_vec3s_to_vec3f(target, data->unk81A);

            actor->unk54 = func_80102D78(actor, target);

            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);

            if (func_80102CF4(actor, 8.0f)) {
                func_808011F8_chsabreman(actor, 0x14);
                SABREMAN_DATA(actor)->unkC = 50.0f;
            }
            break;
        }
        case 20: {
            f32 target[3];
            ml_vec3s_to_vec3f(target, data->unk81A);

            actor->unk54 = func_80102D78(actor, target);

            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);

            func_8010B990(actor, 0x1005);

            if (ml_vec3f_distance_sq(actor->position, target) < 2500.0f) {
                func_808011F8_chsabreman(actor, 0x15);
            }
            break;
        }
        case 21:
            actor->unk54 = (f32) data->unk818;

            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);

            if (func_80102CF4(actor, 8.0f)) {
                func_808011F8_chsabreman(actor, 0x16);
            }
            break;

        case 22:
            if (func_80101DDC(actor)) {
                func_808011F8_chsabreman(actor, 0x17);
            }
            break;

        case 23:
            if (!gcdialog_hasCurrentTextId() && timer_reachedZero_dupe(&actor->unk58) &&
                func_8010CAC0(actor->position, 0x190) && actor->unk58 <= 0.0f) {
                _subaddiedialog_entrypoint_11(actor->unk0, rand_iBounded(0, 3) + 0x1293, 0,
                                              actor->position, ZOOMBOX_SPRITE_AA_SABREMAN);

                func_80102424(actor, 0x18);

                actor->unk58 = rand_fBounded(8.0f, 12.0f);
            }
    }

    _subaddietaxi_entrypoint_9(actor, 0xB);

    data = actor_getAdditionalMem(actor, 0);
    _subaddiepalette_entrypoint_1(actor, &data->palette);

    func_80801218_chsabreman(actor);

    if ((unk_0 | unk_1) != 0) {
        f32 effect_pos[3];
        if (_subaddieskeleton_entrypoint_0(actor, 1, effect_pos)) {
            _sudeflect_entrypoint_0(effect_pos, 0.0f, 90.0f, unk_0 | unk_1);
        }
    }
}

s32 func_808008C8_chsabreman(Actor *actor, s32 msg, s32 arg)
{
    extern TaxiCallbacks *_chsabreman_entrypoint_0(void);
    SabremanMem *data;
    Actor *companion;

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            if (flag_getMultipleValue(FLAG_1CA_SABREMAN_STATE, 2) == 2) {
                if (_subaddietaxi_entrypoint_2(actor, 0xB)) {
                    func_808011F8_chsabreman(actor, 0xD);
                }
            }

            break;

        case EVENT_40_ACTOR_KILLED:
            if (flag_getMultipleValue(FLAG_1CA_SABREMAN_STATE, 2) == 1) {
                if (actor->unk70_10 == 5) {
                    func_800FC660(0xE);
                    func_808011F8_chsabreman(actor, 7);
                    _subaddieDll_entrypoint_4(actor, 1);

                    ++actor->unk50s;

                    if (actor->unk50s == 3) {
                        func_800F8300(character_getActiveIndex(), 2, actor->position);
                    }
                }
            }

            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            data = actor_getAdditionalMem(actor, 0);

            switch (arg) {
                case 0:
                    companion = spawn_child_actor(PROP_1FE_SABREMAN_COMPANION, &actor);

                    _subaddielink_entrypoint_1(&data->unk810, companion->unk0);

                    func_80102FDC(companion, actor->scale);

                    companion->unk3C = actor->unk0;
                    break;

                case 1:
                    actor->unk3C = _chlifeforcespell_entrypoint_1(&actor, actor->position,
                                                                    0x64, 4.0f, 0x12);

                    func_808017D8_chsabreman(actor, 0x1B, 0x30);
            }

            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (actor->unk70_10) {
                case 6:
                    func_808016E4_chsabreman(actor);
                    func_808011F8_chsabreman(actor, 5);
                    _subaddieDll_entrypoint_4(actor, 0);
                    break;

                case 0x0B:
                    func_808016E4_chsabreman(actor);
                    func_808011F8_chsabreman(actor, 0xA);
                    break;

                case 0x18:
                    func_808011F8_chsabreman(actor, 0x17);
            }

            if (((s16 *) &arg)[0] == ASSET_1275_DIALOG_SABREMAN_COMPLETE) {
                func_800C01A8(0x64, 0);

                func_808017D8_chsabreman(actor, 8, 0x2030);

                collectable_spawnItem(JIGGY_3F_HFP_SABREMAN, TYPE_1_JIGGY, 0, 1, 0);
            }

            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg == 8) {
                func_808016E4_chsabreman(actor);
                func_808011F8_chsabreman(actor, 0x13);
                return 4;
            }

            return 3;

        case EVENT_44_TAXI_PASSENGER_SPAWNED:
            func_80801010_chsabreman(actor, arg);
            break;

        case EVENT_4B_MUMBO_MAGIC:
            actor_queueSpawnCall(actor, 1);
            _subaddieDll_entrypoint_4(actor, 1);
            func_808011F8_chsabreman(actor, 2);
            actor->unk58 = 14.0f;
            break;

        case EVENT_4C_SPELL_EFFECT_ENDED:
            actor->unk3C = NULL;
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80801BE8_chsabreman, actor->scale);
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80800D30_chsabreman(actor, (ModelBin *) arg);
            break;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_8080167C_chsabreman(actor, arg & 0xFFFF,
                                            (arg & 0xFFFF0000) >> 16);

        case EVENT_95_ACTOR_SPAWNED:
            actor->unk50s = 0;

            if (_glcutDll_entrypoint_20() ||
                _subaddietaxi_entrypoint_13(actor, 0xB, _chsabreman_entrypoint_0, 3)) {
                func_80800030_chsabreman(actor);
            } else if (actor->unk78_5) {
                actor_mark_delete(actor);
            }

            break;

        case EVENT_29_MODEL_LOADED:
            data = actor_getAdditionalMem(actor, 0);
            _subaddiepalette_entrypoint_4(actor, &data->palette);
            break;

        default:
            return 0;
    }
    return 1;
}

void func_80800CDC_chsabreman(Actor *actor, GraphicsBuffers *value)
{
    Actor *linked;
    if (actor_drawWithPreDraw(actor, actor_sendPreDrawEvent)) {
        linked = _subaddielink_entrypoint_4(&((SabremanMem *) actor_getAdditionalMem(actor, 0))->unk810);
        if (linked != NULL) {
            func_8010A764(linked, value);
        }
    }
}

void func_80800D30_chsabreman(Actor *actor, ModelBin *arg)
{
    s32 anim_id;
    s32 spell_color[3];
    s32 saved_color[3];
    s32 early;
    s32 window_a;
    s32 window_b;

    anim_id = func_801022E4(actor);
    if (actor->unk3C) {
        _subaddiefade_entrypoint_9(actor, saved_color);
        _chlifeforcespell_entrypoint_2(actor, actor->unk3C, spell_color);
        _subaddiefade_entrypoint_11(actor, spell_color);
        actor_predrawMethod(actor);
        _subaddiefade_entrypoint_11(actor, saved_color);
    } else {
        actor_predrawMethod(actor);
    }
    switch (anim_id) {
        case 0x2FB:
            if (func_80101F24(actor) < 0.602f)
                early = 1;
            else
                early = 0;
            window_a = func_80102320(actor, 0.602f, 0.819f);
            modelRender_setAppendageVisibility(5, 1);
            modelRender_setAppendageVisibility(3, 0);
            modelRender_setAppendageVisibility(6, early && actor->unk64_20);
            modelRender_setAppendageVisibility(4, window_a);
            break;
        case 0x2FA:
            window_b = func_80102320(actor, 0.33f, 0.93f);
            modelRender_setAppendageVisibility(5, !window_b);
            modelRender_setAppendageVisibility(3, window_b);
            modelRender_setAppendageVisibility(6, 0);
            modelRender_setAppendageVisibility(4, 0);
            break;
        default:
            modelRender_setAppendageVisibility(5, 1);
            modelRender_setAppendageVisibility(3, 0);
            modelRender_setAppendageVisibility(6, 0);
            modelRender_setAppendageVisibility(4, 0);
    }
    _subaddiepalette_entrypoint_3(actor, actor_getAdditionalMem(actor, 0), arg);
}

void func_80800F04_chsabreman(s32 unk_0, f32 *pos, f32 unk_1, s32 unk_2)
{
    if (flag_getMultipleValue(FLAG_1CA_SABREMAN_STATE, 2) != 3) {
        _chbaddiesetup_entrypoint_6((void (*)()) _subaddietaxi_entrypoint_16, unk_0, *(s32 *) &pos[0], *(s32 *) &pos[1],
                                    *(s32 *) &pos[2], *(s32 *) &unk_1, unk_2);
    }
}

s32 func_80800F74_chsabreman(s32 unk_0, f32 *pos, f32 *target_pos)
{
    Prop *node;
    s32 cube;

    if (map_getCurrent() == MAP_127_HFP_LAVA_SIDE) {
        node = _gccubesearch_entrypoint_15(PROP_154_POINT_A_UNKNOWN, 0, pos);
        if (node != NULL) {
            ml_vec3s_to_vec3f(target_pos, node->position);
            cube = func_800CBC3C(target_pos);
            if (func_800CBC3C(pos) == cube) {
                return 2;
            }
        }
    }
    gcdialog_showDialog(ASSET_1276_DIALOG_SABREMAN_WRONG_PLACE, 1, 0, 0, 0, 0, 0);
    return 1;
}

void func_80801010_chsabreman(Actor *actor, s32 unk_0)
{
    SabremanMem *data;
    f32 anchor_pos[3];
    Prop *node;
    data = actor_getAdditionalMem(actor, 0);
    if (func_80800030_chsabreman(actor)) {
        switch (func_800CB3E0(unk_0)) {
            case 1:
                break;
            case 3:
                _subaddietaxi_entrypoint_10(actor, unk_0, 15);
                break;
            case 4:
                ml_vec3s_to_vec3f(anchor_pos, _gccubesearch_entrypoint_15(PROP_154_POINT_A_UNKNOWN, 0, actor->position)->position);
                node = _gccubesearch_entrypoint_15(PROP_347_SABREMAN_SLEEPING, 0, actor->position);
                ml_vec3s_copy(data->unk81A, node->position);
                data->unk818 = node->FlagOrRotation;
                actor_disableCollision(actor);
                _subaddietaxi_entrypoint_0(actor, unk_0, anchor_pos, 14);
                break;
            case 6:
                func_808011F8_chsabreman(actor, 16);
                actor_disableCollision(actor);
        }
    }
}

f32 func_8080112C_chsabreman(Actor *actor)
{
    f32 top[3];
    f32 bottom[3];
    f32 hit[3];

    ml_vec3f_copy(top, actor->position);
    ml_vec3f_copy(bottom, actor->position);
    top[1] += 100.0f;
    bottom[1] -= 400.0f;
    mapModel_intersectLine(top, bottom, hit, actor->unk14);
    return bottom[1];
}

void func_808011AC_chsabreman(Actor *actor)
{
    f32 target[3];

    func_8010D600(target);
    actor->unk54 = func_80102D78(actor, target);
    func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
}

void func_808011F8_chsabreman(Actor *actor, s32 state)
{
    func_80102424(actor, state);
}

void func_80801218_chsabreman(Actor *actor)
{
    Vec3f unk_0;
    f32 bone_pos[3];
    f32 spawn_pos[3];
    f32 bone_pos_b[3];

    switch (func_801022E4(actor)) {
        case 0x2F7:
            unk_0 = D_80801E18_chsabreman;
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801E30_chsabreman,
                                             unk_0.f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801E40_chsabreman,
                                             0.2f);
            return;
        case 0x2F9:
            if (func_80101E14(actor, 0.02f)) {
                if (_subaddieskeleton_entrypoint_2(actor->unk0, 5, bone_pos)) {
                    ml_vec3f_copy(spawn_pos, bone_pos);
                    ml_translateAngleDist(spawn_pos, actor->rotation[1], -50.0f);
                    spawn_pos[1] += 30.0f;
                    func_800BABB8(0, bone_pos, spawn_pos, 1.0f, D_80801E60_chsabreman);
                }
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80801E50_chsabreman);
            }
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801E8C_chsabreman,
                                             D_80801E9C_chsabreman);
            return;
        case 0x2FA:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801EC4_chsabreman,
                                             0.0f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801E30_chsabreman,
                                             0.75f);
            if (func_80101F24(actor) < 0.7f && globalTimer_getTimeMasked(1) &&
                _subaddieskeleton_entrypoint_2(actor->unk0, 4, bone_pos_b)) {
                func_800BBCB8(bone_pos_b, 0, 1.0f, 1, D_80801ED4_chsabreman);
            }
            return;
        case 0x2FB:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801EFC_chsabreman,
                                             0.6f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801F08_chsabreman,
                                             0.8f);
            return;
        case 0x2FC:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801F14_chsabreman,
                                             0.025f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801F2C_chsabreman,
                                             0.12f);
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801F44_chsabreman,
                                             D_80801F5C_chsabreman);
            return;
        case 0x2FD:
            { f32 unk_1[3] = {0.1f, 0.6f, -1.0f};
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801E30_chsabreman,
                                             unk_1);
            return; }
        case 0x2FE:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801F6C_chsabreman,
                                             0.8f);
            return;
        case 0x2FF:
            if (!actor->unk5F) {
                actor->unk5F = sfxsource_runCommandList(0, actor->position, D_80801F78_chsabreman);
            }
            if (actor->unk5F) {
                if (func_80101E14(actor, 0.0f)) {
                    sfxsource_runCommandList(actor->unk5F, actor->position, D_80801F88_chsabreman);
                }
                if (func_80101E14(actor, 0.65f)) {
                    sfxsource_runCommandList(actor->unk5F, actor->position, D_80801F98_chsabreman);
                }
            }
    }
}

s16 D_80801E30_chsabreman[8] = {19, SFX_404_BANJO_LANDING_04, 13, 243, 268, 22, 10000, 0};
s16 D_80801E40_chsabreman[8] = {19, SFX_3FF_CLAW_SWIPE, 13, 243, 268, 22, 18000, 0};
s16 D_80801E50_chsabreman[8] = {19, SFX_56B_COLD_IDLE, 13, 217, 243, 22, 18000, 0};
s16 D_80801E60_chsabreman[22] = {1040, 29, ASSET_9DD_SPRITE_SMOKE_1, 34, 51, 64, 76, 89, 21, 51, 179, 45, 30, 40, 42, 12, 51, 256, 384, 15, 0, 0};
s16 D_80801E8C_chsabreman[8] = {19, SFX_5CA_UNKNOWN, 13, 243, 268, 24, 0, 0};
f32 D_80801E9C_chsabreman[10] = {0.26f, 0.29f, 0.32f, 0.35f, 0.5f, 0.53f, 0.56f, 0.59f, 0.62f, -1.0f};
s16 D_80801EC4_chsabreman[8] = {19, SFX_5C5_SABREMAN_HIT, 24, 13, 243, 268, 0, 0};
s16 D_80801ED4_chsabreman[20] = {29, ASSET_9DD_SPRITE_SMOKE_1, 34, 76, 89, 102, 115, 21, 51, 179, 42, 12, 51, 256, 384, 14, 5, 15, 0, 0};
s16 D_80801EFC_chsabreman[6] = {19, SFX_4A2_SHWOOP, 22, 14000, 0, 0};
s16 D_80801F08_chsabreman[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 22, 14000, 0, 0};
s16 D_80801F14_chsabreman[12] = {19, SFX_5C8_SABREMAN_IDLE_1, 13, 243, 268, 22, 14000, 1, 60, 900, 0, 0};
s16 D_80801F2C_chsabreman[12] = {19, SFX_5C9_SABREMAN_IDLE_2, 13, 243, 268, 22, 14000, 1, 60, 900, 0, 0};
s16 D_80801F44_chsabreman[12] = {19, SFX_449_BANJO_HEADSCRATCH, 13, 217, 243, 22, 12000, 1, 60, 900, 0, 0};
f32 D_80801F5C_chsabreman[4] = {0.3f, 0.36f, 0.42f, -1.0f};
s16 D_80801F6C_chsabreman[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 22, 14000, 0, 0};
s16 D_80801F78_chsabreman[8] = {774, 1, 60, 900, 7, 22, 14000, 0};
s16 D_80801F88_chsabreman[8] = {19, SFX_5C6_SLEEP_1, 13, 243, 268, 17, 0, 0};
s16 D_80801F98_chsabreman[12] = {19, SFX_5C7_SLEEP_2, 13, 243, 268, 17, 0, 0, 0, 0, 0, 0};

void func_8080158C_chsabreman(Actor *actor)
{
    func_80102FDC(actor, 0.45f);
    if (flag_getMultipleValue(FLAG_1CA_SABREMAN_STATE, 2) != 3) {
        actor_mark_delete(actor);
    }
}

void func_808015D4_chsabreman(Actor *actor)
{
    f32 unk_0[3];

    if (_subaddieskeleton_entrypoint_0(actor, 1, unk_0) != 0) {
        _sudeflect_entrypoint_0(actor->position, 0.0f, 100.0f, 0xA);
    }
    func_80801218_chsabreman(actor);
}

void func_80801620_chsabreman(Actor *actor, GraphicsBuffers *unk_0)
{
    modelRender_setAppendageVisibility(5, 1);
    modelRender_setAppendageVisibility(3, 0);
    modelRender_setAppendageVisibility(6, 0);
    modelRender_setAppendageVisibility(4, 0);
    actor_draw(actor, unk_0);
}

s32 func_8080167C_chsabreman(Actor *actor, s32 unk_0, s32 unk_1)
{
    SabremanMem *data;

    if (_gcdialogcamera_entrypoint_0(unk_0, unk_1)) {
        data = actor_getAdditionalMem(actor, 0);
        if (data != NULL && data->unk820 != 2) {
            func_80801724_chsabreman(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_808016E4_chsabreman(Actor *actor)
{
    SabremanMem *data;

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk820 != 0) {
        _capod_entrypoint_3(0);
        data->unk820 = 0;
    }
}

void func_80801724_chsabreman(Actor *actor, s32 unk_0, s32 unk_1)
{
    SabremanMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (data->unk820) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 14, 0);
        case 1:
            _capod_entrypoint_8(1);
            data->unk820 = 2;
            _gcdialogcamera_entrypoint_3(D_80801BE8_chsabreman, actor->scale);
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_5(actor->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(unk_0, unk_1);
    }
}

void func_808017D8_chsabreman(Actor *actor, s32 unk_0, s32 unk_1)
{
    SabremanMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (data->unk820) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 14, unk_1);
        case 2:
            data->unk820 = 1;
        case 1:
            _capod_entrypoint_6(actor->unk0, unk_0, unk_1);
    }
}

void func_80801864_chsabreman(Actor *actor)
{
    if (flag_getMultipleValue(FLAG_1CA_SABREMAN_STATE, 2) > 0) {
        func_80102424(actor, 3);
        func_80103110(actor, 0);
    }
    if (flag_getMultipleValue(FLAG_1CA_SABREMAN_STATE, 2) >= 2) {
        actor->unk64_20 = 1;
    }
    func_8010A800(actor, 2);
}

void func_808018DC_chsabreman(Actor *actor)
{
    switch (actor->unk70_10) {
        case 2:
            if (func_80101DDC(actor)) {
                func_80102424(actor, 3);
                func_80103110(actor, 0);
            }
        case 3:
            break;
    }
}

void func_8080193C_chsabreman(Actor *actor, GraphicsBuffers *unk_0)
{
    modelRender_setAppendageVisibility(3, actor->unk64_20 ? 0 : 1);
    modelRender_setAppendageVisibility(4, 1);
    modelRender_setAppendageVisibility(5, 1);
    actor_draw(actor, unk_0);
}

s32 func_808019A4_chsabreman(Actor *actor, s32 msg, s32 payload)
{
    switch (msg) {
        case EVENT_0A_TRIGGER:
            func_80102424(actor, 2);
            break;
        case EVENT_48_SABREMAN_WARMED:
            actor->unk64_20 = 1;
            break;
        default:
            return 0;
    }
    return 1;
}
