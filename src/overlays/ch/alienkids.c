#include "ch/alienkids.h"
#include "ch/exploder.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/actorlist.h"
#include "su/expression.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "ba/activeplayer.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/model/modelRender.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorfloor.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/actormove.h"
#include "gc/dialogcamera.h"
#include "pl/su.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiemarker.h"
#include "su/baddieskeleton.h"
#include "ch/lifeforcespell.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ u8 pad14[8];
    /* 0x1C */ f32 unk1C;
} AlienkidsData;

#define ALIENKIDS_DATA(a) ((AlienkidsData *) (a)->actorData)

typedef struct {
    /* 0x00 */ MarkerRecord unk0;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ f32 angles[4];
    /* 0x2C */ Unk80132ED0 *unk2C;
    /* 0x30 */ Unk80132ED0 *unk30;
} AlienkidsMem;
extern Unk80132ED0 *_chlifeforcespell_entrypoint_1(Actor **, f32 *, s32, f32, s32);
void func_80800D58_chalienkids(Actor *actor, GraphicsBuffers *arg);
void func_80800FA4_chalienkids(Actor *actor, s32 marker_id, s32 saved_flag, s32 default_state);
void func_80801BC4_chalienkids(Actor *actor);
void func_80801628_chalienkids(Actor *actor);
void func_808019C8_chalienkids(Actor *actor);
void func_80801884_chalienkids(Actor *actor);
void func_8080184C_chalienkids(Actor *actor, subaddiedialog_UnkStruct1 *choices, s32 count);
void func_808016D4_chalienkids(Actor *actor);
void func_8080158C_chalienkids(Actor *actor);
void func_80801520_chalienkids(Actor *actor, s32 progress_flag);
void func_8080193C_chalienkids(Actor *actor);
void func_808014B0_chalienkids(Actor *actor, s32 progress_flag);
void func_80800DB8_chalienkids(Actor *actor, s32 dialog_id, s32 arg);

void func_80800058_chalienkids(Actor *actor);
void func_80801138_chalienkids(Actor* arg0);
void func_80800030_chalienkids(Actor *actor);
int func_80801158_chalienkids(Actor *actor, s32 arg);
s32 func_80800648_chalienkids(Actor *actor, s32 msg, s32 msg_arg);
void func_808001D0_chalienkids(Actor *actor);
void func_80800370_chalienkids(Actor *actor, GraphicsBuffers *arg);
void func_8080017C_chalienkids(Actor *actor);
void func_80800454_chalienkids(Actor *actor);
void func_80800408_chalienkids(Actor *actor);
void func_80801A88_chalienkids(Actor *actor);
void func_80801B08_chalienkids(Actor *actor, GraphicsBuffers *arg);
void func_80801A50_chalienkids(Actor *actor);
s32 func_80801B40_chalienkids(Actor *actor, s32 msg, s32 data);

subaddiedialog_UnkStruct1 D_80801E60_chalienkids[4] = {{513, ASSET_12AB_DIALOG_ALIEN_KID_1_RETURN, 2, 0}, {0x400, ASSET_12D6_DIALOG_ALIEN_KIDS_RETURN, 2, 0}, {0x1000, ASSET_12D7_DIALOG_ALIEN_KIDS_RETURN_AS_MUMBO, 2, 0}, {0xFFFEDFFF, ASSET_120F_DIALOG_NPC_REFUSE_STRANGER, 3, 0}};
subaddiedialog_UnkStruct1 D_80801E80_chalienkids[3] = {{0x601, ASSET_12D6_DIALOG_ALIEN_KIDS_RETURN, 2, 0}, {0x1000, ASSET_12AC_DIALOG_ALIEN_KID_2_RETURN_AS_MUMBO, 2, 0}, {0xFFFEDFFF, ASSET_120F_DIALOG_NPC_REFUSE_STRANGER, 3, 0}};
subaddiedialog_UnkStruct1 D_80801E98_chalienkids[2] = {{0x400, ASSET_1282_DIALOG_ALIEN_KID_3_MEET_AS_KAZOOIE, 1, 0}, {0x400, ASSET_1283_DIALOG_ALIEN_KID_3_RETURN_AS_KAZOOIE, 2, 0}};
subaddiedialog_UnkStruct1 D_80801EA8_chalienkids[3] = {{0x601, ASSET_12AD_DIALOG_ALIEN_KID_3_RETURN, 2, 0}, {0x1000, ASSET_12D7_DIALOG_ALIEN_KIDS_RETURN_AS_MUMBO, 2, 0}, {0xFFFEDFFF, ASSET_120F_DIALOG_NPC_REFUSE_STRANGER, 3, 0}};
f32 D_80801EC0_chalienkids[3] = {1.0f, 0.8f, 1.2f};
ActorAnimation D_80801ECC_chalienkids[22] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {7.29f, ASSET_32A_ANIM_ALIEN_KID_UNSAVED_IDLE, 1},
    {7.29f, ASSET_32A_ANIM_ALIEN_KID_UNSAVED_IDLE, 1},
    {1.75f, ASSET_32B_ANIM_ALIEN_KID_1_SAVED, 2},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {6.77f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 1},
    {6.77f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 1},
    {6.77f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 513},
    {0.5f, ASSET_329_ANIM_ALIEN_KID_RUN, 1},
    {6.77f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 0x401},
    {6.77f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 1},
    {6.77f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 1},
    {3.35f, ASSET_328_ANIM_ALIEN_KID_LEAVE, 66},
    {3.35f, ASSET_328_ANIM_ALIEN_KID_LEAVE, 132},
    {3.35f, ASSET_328_ANIM_ALIEN_KID_LEAVE, 132},
};
ActorAnimation D_80801F7C_chalienkids[22] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {10.0f, ASSET_323_ANIM_ALIEN_KID_DEAD, 68},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {10.0f, ASSET_323_ANIM_ALIEN_KID_DEAD, 68},
    {10.0f, ASSET_323_ANIM_ALIEN_KID_DEAD, 68},
    {10.0f, ASSET_324_ANIM_ALIEN_KID_2_SAVED, 2},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {6.77f, ASSET_325_ANIM_ALIEN_KID_IDLE, 1},
    {6.77f, ASSET_325_ANIM_ALIEN_KID_IDLE, 1},
    {6.77f, ASSET_325_ANIM_ALIEN_KID_IDLE, 513},
    {0.5f, ASSET_326_ANIM_ALIEN_KID_RUN, 1},
    {6.77f, ASSET_325_ANIM_ALIEN_KID_IDLE, 1},
    {6.77f, ASSET_325_ANIM_ALIEN_KID_IDLE, 1},
    {6.77f, ASSET_325_ANIM_ALIEN_KID_IDLE, 1},
    {3.35f, ASSET_327_ANIM_ALIEN_KID_LEAVE, 66},
    {3.35f, ASSET_327_ANIM_ALIEN_KID_LEAVE, 132},
    {3.35f, ASSET_327_ANIM_ALIEN_KID_LEAVE, 132},
};
ActorAnimation D_8080202C_chalienkids[22] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {6.0f, ASSET_32E_ANIM_ALIEN_KID_UNSAVED_IDLE, 1},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {6.0f, ASSET_32E_ANIM_ALIEN_KID_UNSAVED_IDLE, 1},
    {6.0f, ASSET_32E_ANIM_ALIEN_KID_UNSAVED_IDLE, 1},
    {2.39f, ASSET_32F_ANIM_ALIEN_KID_UNKNOWN, 1},
    {2.39f, ASSET_32F_ANIM_ALIEN_KID_UNKNOWN, 1},
    {5.33f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 1},
    {2.39f, ASSET_32F_ANIM_ALIEN_KID_UNKNOWN, 1},
    {0.0f, 0, 0},
    {5.33f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 0x401},
    {5.33f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 1},
    {5.33f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 1},
    {3.35f, ASSET_327_ANIM_ALIEN_KID_LEAVE, 66},
    {3.35f, ASSET_327_ANIM_ALIEN_KID_LEAVE, 132},
    {3.35f, ASSET_327_ANIM_ALIEN_KID_LEAVE, 132},
};
ActorData D_808020DC_chalienkids = {MARKER_158_GENERIC, PROP_456_ALIEN_KID_1, ASSET_7F6_MODEL_ALIEN_KID_1, 1, D_80801ECC_chalienkids, func_80800058_chalienkids, func_80105834,
    func_80800D58_chalienkids, 0x7D0, 0, 0.0f, 0, 0, {{16388, 352}}, func_80801138_chalienkids,
    NULL, 0x34, 0, func_80800030_chalienkids, actor_new, {{-32768, 29714}}, func_80800648_chalienkids,
    NULL};
ActorData D_80802124_chalienkids = {MARKER_158_GENERIC, PROP_457_ALIEN_KID_2, ASSET_7F5_MODEL_ALIEN_KID_2, 1, D_80801F7C_chalienkids, func_808001D0_chalienkids, func_80105834,
    func_80800370_chalienkids, 0x7D0, 0, 0.0f, 0, 0, {{16388, 352}}, func_80801138_chalienkids,
    NULL, 0x34, 0, func_8080017C_chalienkids, actor_new, {{-32768, 29714}}, func_80800648_chalienkids,
    NULL};
ActorData D_8080216C_chalienkids = {MARKER_158_GENERIC, PROP_458_ALIEN_KID_3, ASSET_7F7_MODEL_ALIEN_KID_3, 1, D_8080202C_chalienkids, func_80800454_chalienkids, func_80105834,
    func_80800D58_chalienkids, 0x7D0, 0, 1.4f, 0, 0, {{16388, 288}}, func_80801138_chalienkids,
    NULL, 0x34, 0, func_80800408_chalienkids, actor_new, {{-32768, 29714}}, func_80800648_chalienkids,
    NULL};
ActorData D_808021B4_chalienkids = {MARKER_0A8_BREAKABLE_UNKNOWN, PROP_459_ALIEN_KID_BILL_DRILL_BOULDER, ASSET_7F8_MODEL_HFP_ALIEN_KID_BILL_DRILL_BOULDER, 1, NULL, func_80801A88_chalienkids, func_80105834, func_80801B08_chalienkids,
    0, 0, 0.0f, 0, 0, {{0, 2052}}, NULL, func_80108ED0, 0, 0, func_80801A50_chalienkids,
    actor_new, {{-32768, 10240}}, func_80801B40_chalienkids, NULL};
subaddiedialog_UnkStruct2 D_808021FC_chalienkids = {FLAG_371_DIALOG_HFP_ALIEN_KID_3, 0, 250, ZOOMBOX_SPRITE_B7_ALIEN_KID_1, 0, 12, 6, 60, 10};
Vec3f D_8080220C_chalienkids = {-6.3e+03f, -1.8e+02f, -4.8e+03f};
Vec3f D_80802218_chalienkids = {-3.35e+03f, -3.4e+02f, -1.5e+02f};
f32 D_80802224_chalienkids[4] = {115.0f, 115.0f, 115.0f, 57.5f};
s16 D_80802234_chalienkids[4] = {19, SFX_4EE_DISAPPEAR, 2, 0};
s16 D_8080223C_chalienkids[18] = {22, 4356, 34, 64, 89, 10, 15, 21, 0, 153, 43, 38, 51, 45, 50, 100, 282, 0};
s16 D_80802260_chalienkids[6] = {19, SFX_5F1_ALIEN_LEAVE, 13, 243, 268, 0};
subaddiedialog_UnkStruct2 D_8080226C_chalienkids = {0, 0, 350, ZOOMBOX_SPRITE_B7_ALIEN_KID_1, 0, 12, 6, 60, 17};
s16 D_8080227C_chalienkids[4] = {19, SFX_4ED_APPEAR, 2, 0};
s16 D_80802284_chalienkids[14] = {19, SFX_48D_GLASS_BREAKING_7, 24, 13, 307, 332, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chalienkids_entrypoint_0(void) {
    return &D_808020DC_chalienkids;
}

ActorData* chalienkids_entrypoint_1(void) {
    return &D_80802124_chalienkids;
}

ActorData* chalienkids_entrypoint_2(void) {
    return &D_8080216C_chalienkids;
}
ActorData* chalienkids_entrypoint_3(void) {
    return &D_808021B4_chalienkids;
}
void func_80800030_chalienkids(Actor *actor)
{
    func_80800FA4_chalienkids(actor, 0x32, FLAG_372_HFP_ALIEN_KID_1_SAVED, 4);
}

void func_80800058_chalienkids(Actor *actor)
{
    func_808019C8_chalienkids(actor);
    switch (actor->unk70_10) {
        case 2:
            func_80801884_chalienkids(actor);
            break;
        case 3:
            if (func_80801158_chalienkids(actor, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE)) {
                func_80102424(actor, 4);
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
        case 5:
            if (func_80101DDC(actor)) {
                _subaddieskeleton_entrypoint_2(actor->unk0, 4, actor->position);
                func_80102424(actor, 14);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1284_DIALOG_ALIEN_KID_1_SAVED, 6, actor->position, ZOOMBOX_SPRITE_B7_ALIEN_KID_1);
            }
            break;
        case 15:
            func_8010B990(actor, 0x1005);
            break;
        case 16:
            func_8080184C_chalienkids(actor, D_80801E60_chalienkids, 4);
    }
    func_808016D4_chalienkids(actor);
    func_8080158C_chalienkids(actor);
    func_80801628_chalienkids(actor);
}

void func_8080017C_chalienkids(Actor *actor)
{
    func_80800FA4_chalienkids(actor, 0x33, FLAG_373_HFP_ALIEN_KID_2_SAVED, 6);
    if (!flag_getValue(FLAG_373_HFP_ALIEN_KID_2_SAVED) && !_glcutDll_entrypoint_20()) {
        func_8010A85C(actor, 2);
    }
}

void func_808001D0_chalienkids(Actor *actor)
{
    s32 unk_0;

    func_808019C8_chalienkids(actor);
    switch (actor->unk70_10) {
        case 2:
            func_80801884_chalienkids(actor);
            break;
        case 3:
            if (func_80801158_chalienkids(actor, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE)) {
                func_80102424(actor, 6);
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
        case 7:
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 8);
                actor->unk74_5 = 0;
            }
            break;
        case 8:
            if (func_80101E14(actor, 0.4f)) {
                func_8010A85C(actor, 1);
            }
            if (func_80101DDC(actor)) {
                _subaddieskeleton_entrypoint_2(actor->unk0, 4, actor->position);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1285_DIALOG_ALIEN_KID_2_SAVED, 4, actor->position, ZOOMBOX_SPRITE_B7_ALIEN_KID_1);
                func_80102424(actor, 0xE);
            }
            break;
        case 15:
            unk_0 = 5;
            if (actor->unk6C_0) {
                actor->unk6C_0--;
            } else {
                unk_0 = 0x1005;
            }
            func_8010B990(actor, unk_0);
            break;
        case 16:
            func_8080184C_chalienkids(actor, D_80801E80_chalienkids, 3);
    }
    func_808016D4_chalienkids(actor);
    func_8080158C_chalienkids(actor);
    func_80801628_chalienkids(actor);
}

void func_80800370_chalienkids(Actor *actor, GraphicsBuffers *arg)
{
    AlienkidsMem *data;
    s32 unk_1[3];
    s32 unk_0[3];
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk2C != NULL) {
        _subaddiefade_entrypoint_9(actor, unk_0);
        _chlifeforcespell_entrypoint_2(actor, data->unk2C, unk_1);
        _subaddiefade_entrypoint_11(actor, unk_1);
        func_80800D58_chalienkids(actor, arg);
        _subaddiefade_entrypoint_11(actor, unk_0);
    } else {
        func_80800D58_chalienkids(actor, arg);
    }
}

void func_80800408_chalienkids(Actor *actor)
{
    func_80800FA4_chalienkids(actor, 0x34, FLAG_374_HFP_ALIEN_KID_3_SAVED, 9);
    if (actor->unk70_10 == 9) {
        func_8010A63C(actor);
    }
}

void func_80800454_chalienkids(Actor *actor)
{
    s32 index;

    func_808019C8_chalienkids(actor);
    switch (actor->unk70_10) {
        case 2:
            func_80801884_chalienkids(actor);
            break;
        case 3:
            if (func_80801158_chalienkids(actor, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE)) {
                func_80102424(actor, 9);
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
        case 9:
            if (!_subaddiedialog_entrypoint_8(actor, actor->position, &D_808021FC_chalienkids,
                                              D_80801E98_chalienkids, 2)) {
                index = _marker_getCharacterOnTop(actor->unk0);
                if (index != -1 && flag_getValue(FLAG_371_DIALOG_HFP_ALIEN_KID_3)) {
                    func_800F7BC8(index, 0x53, actor->unk0);
                }
            }
            break;
        case 0xB:
            if (timer_reachedZero(&actor->unk58)) {
                func_800F82D4(character_getActiveIndex(), 0);
                func_80102424(actor, 0xE);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1286_DIALOG_ALIEN_KID_3_SAVED, 6, actor->position, ZOOMBOX_SPRITE_B7_ALIEN_KID_1);
                func_8010A624(actor);
            }
            break;
        case 0xC:
            if (func_80801158_chalienkids(actor, ASSET_9E6_SPRITE_BROWN_SPARKLE)) {
                func_80801520_chalienkids(actor, FLAG_374_HFP_ALIEN_KID_3_SAVED);
            }
            break;
        case 0xD:
            if (func_80801158_chalienkids(actor, ASSET_9E6_SPRITE_BROWN_SPARKLE)) {
                _capod_entrypoint_14();
                _subaddieDll_entrypoint_4(actor, 0);
                func_80102424(actor, 0x10);
                event_sendToActorsOfType(PROP_45A_ALIEN_DAD, EVENT_31_RETURNED, actor->unk6C_9);
            }
            break;
        case 0x10:
            func_8080184C_chalienkids(actor, D_80801EA8_chalienkids, 3);
    }
    func_808016D4_chalienkids(actor);
    func_8080158C_chalienkids(actor);
}

s32 func_80800648_chalienkids(Actor *actor, s32 msg, s32 msg_arg)
{
    extern Vec3f D_8080220C_chalienkids;
    extern Vec3f D_80802218_chalienkids;
    extern f32 D_80802224_chalienkids[];
    AlienkidsMem *info;
    Actor *helper;
    f32 spell_pos[3];
    Actor *spawned;
    Vec3f pos_a;
    Vec3f pos_b;
    f32 cam_pos[3];
    s16 *halves;
    s32 actor_id;
    AlienkidsMem *info2;

    info = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (msg_arg) {
                case 0:
                case 1:
                    helper = spawn_child_actor(PROP_459_ALIEN_KID_BILL_DRILL_BOULDER, &actor);
                    info->unk30 = helper->unk0;
                    helper->unk3C = actor->unk0;
                    helper->rotation[1] = 0.0f;
                    helper->unk50s = msg_arg == 1 ? FLAG2_6B4_HFP_ALIEN_KID_2_BOULDER_BROKEN : 0;
                    if (!flag_getValue(FLAG_376_MUMBO_MAGIC_LIFE_FORCE_ALIEN_ALIVE)) {
                        actor_disableCollision(helper);
                    } else {
                        helper->unk64_16 = 0;
                    }
                    break;
                case 2:
                    ml_vec3f_copy(spell_pos, actor->position);
                    spell_pos[1] -= 120.0f;
                    info->unk2C =
                        _chlifeforcespell_entrypoint_1(&actor, spell_pos, 100, 4.0f, 0x12);
                    break;
                case 3:
                    spawned = func_80108528(PROP_466_ALIEN_BEAM, actor->position, 0, &actor);
                    actor->unk3C = spawned->unk0;
            }
            break;
        case EVENT_0A_TRIGGER:
            actor_id = actor->unk6C_9;
            if (actor_id == PROP_456_ALIEN_KID_1) {
                pos_a = D_8080220C_chalienkids;
                func_800F77E8(character_getActiveIndex(), pos_a.f);
                func_80102424(actor, 5);
                actor->unk74_5 = 0;
                _capod_entrypoint_13(actor->unk0, 0, 0x60, 0x30);
            } else if (actor_id == PROP_457_ALIEN_KID_2) {
                pos_b = D_80802218_chalienkids;
                func_800F77E8(character_getActiveIndex(), pos_b.f);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_12CE_DIALOG_ALIEN_KID_2_FOUND_DEAD, 6, actor->position, ZOOMBOX_SPRITE_B7_ALIEN_KID_1);
                _capod_entrypoint_13(actor->unk0, 0, 0x5D, 0x30);
            }
            info->unk30 = NULL;
            break;
        case EVENT_18_HATCH:
            ml_vec3f_copy(cam_pos, actor->position);
            ml_translateAngleDist(cam_pos, actor->rotation[1] + 40.0f, 150.0f);
            func_800F77E8(character_getActiveIndex(), cam_pos);
            func_800F8300(character_getActiveIndex(), 2, actor->position);
            _capod_entrypoint_13(actor->unk0, 0, 0x65, 0x30);
            func_80102424(actor, 0xB);
            actor->unk58 = 2.0f;
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            halves = (s16 *) &msg_arg;
            func_80800DB8_chalienkids(actor, halves[0], halves[1]);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (msg_arg) {
                case 0xC:
                    event_sendToActorsOfType(PROP_457_ALIEN_KID_2, EVENT_4A_ALIEN_KID_APPEAR, 0);
                    return 4;
                case 0xF:
                    event_sendToActorsOfType(PROP_458_ALIEN_KID_3, EVENT_4A_ALIEN_KID_APPEAR, 0);
                    return 4;
                case 0x13:
                    func_808014B0_chalienkids(actor, FLAG_372_HFP_ALIEN_KID_1_SAVED);
                    _subaddieDll_entrypoint_4(actor, 0);
                    func_80102424(actor, 0x10);
                    _capod_entrypoint_14();
                    event_sendToActorsOfType(PROP_45A_ALIEN_DAD, EVENT_31_RETURNED, actor->unk6C_9);
                    return 4;
                case 0x16:
                    func_808014B0_chalienkids(actor, FLAG_373_HFP_ALIEN_KID_2_SAVED);
                    _subaddieDll_entrypoint_4(actor, 0);
                    func_80102424(actor, 0x10);
                    _capod_entrypoint_14();
                    event_sendToActorsOfType(PROP_45A_ALIEN_DAD, EVENT_31_RETURNED, actor->unk6C_9);
                    return 4;
            }
            return 2;
        case EVENT_4A_ALIEN_KID_APPEAR:
            func_80102424(actor, 2);
            func_80103110(actor, 1);
            _subaddieDll_entrypoint_4(actor, 1);
            switch (actor->unk6C_9) {
                case PROP_456_ALIEN_KID_1:
                    actor->unk58 = 4.0f;
                    _capod_entrypoint_13(actor->unk0, 0, 0xC, 0x2030);
                    break;
                case PROP_457_ALIEN_KID_2:
                    actor->unk58 = 2.5f;
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(actor->unk0, 0, 0xF, 0x2030);
                    break;
                case PROP_458_ALIEN_KID_3:
                    actor->unk58 = 2.0f;
                    func_8010A63C(actor);
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(actor->unk0, 0, 0x12, 0x2010);
            }
            break;
        case EVENT_4B_MUMBO_MAGIC:
            actor_queueSpawnCall(actor, 2);
            _capod_entrypoint_13(actor->unk0, 0, 0x31, 0x30);
            _subaddieDll_entrypoint_4(actor, 1);
            actor->unk58 = 6.0f;
            func_80102424(actor, 7);
            break;
        case EVENT_4C_SPELL_EFFECT_ENDED:
            info2 = actor_getAdditionalMem(actor, 0);
            info2->unk2C = NULL;
            break;
        case EVENT_4E_ALIEN_KID_BEAM_UP:
            if (actor->unk70_10 == 0x10) {
                _subaddieDll_entrypoint_4(actor, 1);
                func_80102424(actor, 0x12);
                actor_queueSpawnCall(actor, 3);
                actor->unk58 = 1.2f;
            }
            break;
        case EVENT_29_MODEL_LOADED:
            func_8080193C_chalienkids(actor);
            break;
        case EVENT_2A_MODEL_UNLOADED:
            func_80801994_chalienkids(actor);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            info2 = actor_getAdditionalMem(actor, 0);
            info2->unk30 = NULL;
            switch (actor->unk6C_9) {
                case PROP_456_ALIEN_KID_1:
                    if (!flag_getValue(FLAG_372_HFP_ALIEN_KID_1_SAVED) && !_glcutDll_entrypoint_20()) {
                        actor_queueSpawnCall(actor, 0);
                    }
                    break;
                case PROP_457_ALIEN_KID_2:
                    if (!flag_getValue(FLAG_373_HFP_ALIEN_KID_2_SAVED) && !flag_getValue(FLAG2_6B4_HFP_ALIEN_KID_2_BOULDER_BROKEN) &&
                        !_glcutDll_entrypoint_20()) {
                        actor_queueSpawnCall(actor, 1);
                    }
            }
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80802224_chalienkids, actor->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800D58_chalienkids(Actor *actor, GraphicsBuffers *arg)
{
    AlienkidsMem *info;

    actor_draw(actor, arg);
    if (actor->unk7C_12) {
        info = actor_getAdditionalMem(actor, 0);
        if (info->unk30) {
            func_8010A764(actorList_getFromMarker(info->unk30), arg);
        }
    }
}

void func_80800DB8_chalienkids(Actor *actor, s32 dialog_id, s32 arg)
{
    s32 in_table_a;
    s32 in_table_b;
    switch (dialog_id) {
        case ASSET_1284_DIALOG_ALIEN_KID_1_SAVED:
            ALIENKIDS_DATA(actor)->unkC = 200.0f;
            func_80102424(actor, 15);
            _subaddieDll_entrypoint_4(actor, 1);
            _capod_entrypoint_14();
            _capod_entrypoint_13(actor->unk0, 0, 0x13, 0x2010);
            break;
        case ASSET_1285_DIALOG_ALIEN_KID_2_SAVED:
            actor->unk6C_0 = 5;
            ALIENKIDS_DATA(actor)->unkC = 200.0f;
            func_80102424(actor, 15);
            _subaddieDll_entrypoint_4(actor, 1);
            _capod_entrypoint_14();
            _capod_entrypoint_13(actor->unk0, 0, 0x16, 0x2010);
            break;
        case ASSET_1286_DIALOG_ALIEN_KID_3_SAVED:
            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802234_chalienkids);
            func_80102424(actor, 12);
            _subaddiefade_entrypoint_5(actor);
            actor->unk58 = 2.0f;
            break;
        case ASSET_12CE_DIALOG_ALIEN_KID_2_FOUND_DEAD:
            _capod_entrypoint_14();
            break;
        default:
            in_table_a =
                _subaddiedialog_entrypoint_9(actor, dialog_id, D_80801E60_chalienkids, 4) != 0;
            in_table_b =
                _subaddiedialog_entrypoint_9(actor, dialog_id, D_80801E80_chalienkids, 3) != 0;
            if (in_table_a || in_table_b) {
                func_80102424(actor, 16);
            } else if (_subaddiedialog_entrypoint_9(actor, dialog_id, D_80801EA8_chalienkids, 3)) {
                func_80102424(actor, 16);
            } else if (_subaddiedialog_entrypoint_9(actor, dialog_id, D_80801E98_chalienkids, 2)) {
                func_80102424(actor, 9);
            }
    }
}

void func_80800FA4_chalienkids(Actor *actor, s32 marker_id, s32 saved_flag, s32 default_state)
{
    AlienkidsMem *info;
    s32 all_saved;
    info = actor_getAdditionalMem(actor, 0);
    all_saved = flag_getValue(FLAG_372_HFP_ALIEN_KID_1_SAVED) != 0;
    if (all_saved) {
        all_saved = flag_getValue(FLAG_373_HFP_ALIEN_KID_2_SAVED) != 0;
        if (all_saved) {
            all_saved = flag_getValue(FLAG_374_HFP_ALIEN_KID_3_SAVED) != 0;
        }
    }
    if (all_saved && !_glcutDll_entrypoint_20()) {
        actor_mark_delete(actor);
        return;
    }
    actor->unk94_16 = 1;
    _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, marker_id, &info->unk0, 1);
    if (_glcutDll_entrypoint_20()) {
        func_8010A85C(actor, 1);
        ml_vec3f_copy(actor->position, info->unk0.position);
        actor->rotation[1] = info->unk0.rotation;
        func_80102424(actor, 0x10);
        func_80103014(actor);
        return;
    }
    if (!flag_getValue(FLAG_376_MUMBO_MAGIC_LIFE_FORCE_ALIEN_ALIVE)) {
        actor->unk64_16 = 0;
        func_80103110(actor, 0);
        return;
    }
    if (flag_getValue(saved_flag)) {
        func_8010A85C(actor, 1);
        ml_vec3f_copy(actor->position, info->unk0.position);
        actor->rotation[1] = info->unk0.rotation;
        func_80102424(actor, 0x10);
        func_80103014(actor);
        return;
    }
    func_80102424(actor, default_state);
}

void func_80801138_chalienkids(Actor* arg0)
{
    func_80801994_chalienkids(arg0);
}

// Spawns the rotating ring of particles around the kid during beam-up; returns the timer-done flag.
int func_80801158_chalienkids(Actor *actor, s32 arg)
{
    f32 height;
    s32 done;
    f32 center[3];
    f32 ring_pos[3];
    f32 offset[3];
    f32 radius;
    f32 y_a;
    f32 y_b;
    f32 dt;
    f32 target[3];
    f32 angle;
    Emitter *emitter;
    s32 i;
    AlienkidsMem *ring;

    ring = actor_getAdditionalMem(actor, 0);
    done = timer_reachedZero(&actor->unk58);
    if (!_subaddieskeleton_entrypoint_0(actor, 3, center)) {
        ml_vec3f_copy(center, actor->position);
    }
    dt = time_getDelta();
    emitter = func_800B53A4(8);
    height = func_80103EF4(actor);
    radius = func_80103EAC(actor) * 1.25f;
    ml_vec3f_copy(target, center);
    target[1] += 0.5f * height;
    y_a = func_800F12D4(actor->unk58, 0.0f, 2.0f, height, 0.5f * height);
    y_b = func_800F12D4(actor->unk58, 0.0f, 2.0f, 0.5f * height, height);
    radius = func_800F12D4(actor->unk58, 0.0f, 2.0f, 0.25f * radius, radius);
    func_800BA3FC(emitter, arg);
    for (i = 0, angle = 0.0f; i != 4; i++, angle += 90.0f) {
        ml_vec3f_getVecFromYaw(offset, ring->angles[0] + angle, radius);
        ml_vec3f_sum(ring_pos, center, offset);
        ring_pos[1] += y_a + 10.0f * ml_sin_deg(ring->angles[2] + angle);
        func_800BABB8(emitter, ring_pos, target, 1.0f, D_8080223C_chalienkids);
        ml_vec3f_getVecFromYaw(offset, ring->angles[1] + angle, radius);
        ml_vec3f_sum(ring_pos, center, offset);
        ring_pos[1] += y_b + 10.0f * ml_sin_deg(ring->angles[3] + angle);
        func_800BABB8(emitter, ring_pos, target, 1.0f, D_8080223C_chalienkids);
    }
    ring->angles[0] = ml_normalizeAngle_f(ring->angles[0] - dt * 380.0f);
    ring->angles[1] = ml_normalizeAngle_f(ring->angles[1] + dt * 380.0f);
    ring->angles[2] += dt * 100.0f;
    ring->angles[3] += dt * 150.0f;
    if (done) {
        func_800FCAE0(0x1C, 0, 500);
    } else {
        func_800FCAE0(0x1C, -1, 500);
    }
    return done;
}

void func_808014B0_chalienkids(Actor *actor, s32 progress_flag)
{
    AlienkidsMem *info;
    info = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(actor->position, info->unk0.position);
    actor->rotation[1] = info->unk0.rotation;
    actor->unk74_5 = 1;
    func_80103014(actor);
    func_80104E78(actor);
    flag_setValueTrue(progress_flag);
}

void func_80801520_chalienkids(Actor *actor, s32 progress_flag)
{
    f32 timer_value;

    timer_value = 2.0f;
    actor->unk58 = timer_value;
    _subaddiefade_entrypoint_2(actor);
    _subaddieDll_entrypoint_4(actor, 1);
    func_8010A3E8(actor, 0.6f);
    func_80102424(actor, 0xD);
    func_808014B0_chalienkids(actor, progress_flag);
}

void func_8080158C_chalienkids(Actor *actor)
{
    f32 pos[3];
    f32 size;
    f32 base_scale;

    base_scale = func_80103EAC(actor);
    size = func_8010A40C(actor) * base_scale;
    if (actor->unk64_16 && !func_8010A698(actor)) {
        if (_subaddieskeleton_entrypoint_0(actor, 3, pos)) {
            func_8008FB58(pos, 0.5f * size, size);
        }
    }
}

void func_80801628_chalienkids(Actor *actor)
{
    s32 pad0;
    s32 saved;
    AlienkidsMem *link;
    Actor *marker_actor;
    if (actor->unk7C_12) {
        link = actor_getAdditionalMem(actor, 0);
        saved = 0;
        if (link->unk30) {
            marker_actor = actorList_getFromMarker(link->unk30);
        } else {
            marker_actor = 0;
        }
        if (marker_actor) {
            saved = func_8010A654(marker_actor, 0);
        }
        _chbadshad_entrypoint_2(actor, 3, actor->scale * 1.4f, 0);
        if (marker_actor) {
            func_8010A654(marker_actor, saved);
        }
    }
}

void func_808016D4_chalienkids(Actor *actor)
{
    f32 dy;
    switch (actor->unk70_10) {
        case 0x12:
            if (timer_reachedZero(&actor->unk58))
                func_80102424(actor, 0x13);
            return;
        case 0x13:
            if (func_80101DDC(actor)) {
                func_80102424(actor, 0x14);
                actor->unk58 = D_80801EC0_chalienkids[actor->unk6C_9 - 1110];
            }
            break;
        case 0x14:
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 0x15);
                ALIENKIDS_DATA(actor)->unk1C = 50.0f;
                actor->unk58 = 4.0f;
                ALIENKIDS_DATA(actor)->unk10 = 0.5f;
            }
            break;
        case 0x15: {
            s32 done = timer_reachedZero(&actor->unk58);
            ALIENKIDS_DATA(actor)->unk1C += time_getDelta() * 100.0f;
            dy = time_getDelta();
            dy *= ALIENKIDS_DATA(actor)->unk1C;
            actor->position[1] += dy;
            if (timer_reachedZero(&ALIENKIDS_DATA(actor)->unk10))
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80802260_chalienkids);
            if (done) {
                event_sendToActorByMarker(actor->unk3C, EVENT_4F_FINISHED, 0);
                actor_mark_delete(actor);
            }
        }
    }
}

void func_8080184C_chalienkids(Actor *actor, subaddiedialog_UnkStruct1 *choices, s32 count)
{
    _subaddiedialog_entrypoint_8(actor, actor->position, &D_8080226C_chalienkids, choices, count);
}

void func_80801884_chalienkids(Actor *actor)
{
    AlienkidsMem *link;
    Actor *marker_actor;

    if (timer_reachedZero(&actor->unk58)) {
        link = actor_getAdditionalMem(actor, 0);
        func_80102424(actor, 3);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_8080227C_chalienkids);
        actor->unk64_16 = 1;
        actor->unk58 = 2.0f;
        _subaddiefade_entrypoint_2(actor);
        func_8010A800(actor, 0);
        if (link->unk30) {
            marker_actor = actorList_getFromMarker(link->unk30);
            marker_actor->unk64_16 = 0;
            actor_enableCollision(marker_actor);
        }
    }
}

void func_8080193C_chalienkids(Actor *actor)
{
    ExpressionState *expr;

    if (!actor_getAdditionalMem(actor, 1)) {
        expr = _suexpression_entrypoint_7(actor, 1, 0xB7);
        _suexpression_entrypoint_12(expr, 60.0f, 15.0f);
        _suexpression_entrypoint_17(expr, 0x3E8);
    }
}

void func_80801994_chalienkids(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_808019C8_chalienkids(Actor *actor)
{
    ExpressionState *found;
    s32 anim_id;

    if (actor->unk64_16) {
        found = actor_getAdditionalMem(actor, 1);
        if (found != NULL) {
            anim_id = func_801022E4(actor);
            switch (anim_id) {
                case 0x325:
                case 0x326:
                case 0x329:
                case 0x32C:
                case 0x32E:
                    break;
                default:
                    _suexpression_entrypoint_18(found, 1);
            }
            _suexpression_entrypoint_10(found, actor->unk0, 0);
        }
    }
}

void func_80801A50_chalienkids(Actor *actor)
{
    func_80109F08(actor, 0x44);
    actor->unk7A_14 = 2;
}

void func_80801A88_chalienkids(Actor *actor)
{
    f32 pos[3];

    if (actor->unk70_10 == 2) {
        if (_subaddieDll_entrypoint_6(actor, 10)) {
            actor_disableCollision(actor);
            ml_vec3f_copy(pos, actor->position);
            pos[1] -= 100.0f;
            _chexploder_entrypoint_3(actor, pos, 0);
        }
    }
}

void func_80801B08_chalienkids(Actor *actor, GraphicsBuffers *arg)
{
    modelRender_setAppendageVisibility(3, 1);
    actor_draw(actor, arg);

}

s32 func_80801B40_chalienkids(Actor *actor, s32 msg, s32 data)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            if (_subaddieDll_entrypoint_5(actor, *(Unk80132ED0 **) &data)) {
                func_80103110(actor, 1);
                func_80101FDC(actor, 2);
            }
            break;
        case EVENT_90_EXPLODER_CREATED:
            func_80801BC4_chalienkids(actor);
            return 0;
        default:
            return 0;
    }

    return 0;
}

void func_80801BC4_chalienkids(Actor *actor)
{
    s32 flag;
    _chexploder_entrypoint_9(actorList_getFromMarker(event_getPointer()), 3, 2);
    event_sendToActorByMarker(actor->unk3C, EVENT_0A_TRIGGER, 0);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802284_chalienkids);
    flag = actor->unk50s;

    if (flag) {
        flag_setValueTrue(flag);
    }

    actor_mark_delete(actor);
}
