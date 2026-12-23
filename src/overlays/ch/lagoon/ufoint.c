#include "common.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlmtxf.h"
#include "core2/musicplayer.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "ba/activeplayer.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/model/modelRender.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "gc/dialogcamera.h"
#include "gl/id.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"
#include "su/subgame.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} LagoonUfointData;

#define LAGOONUFOINT_DATA(a) ((LagoonUfointData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 unk14;
} LagoonUfointData2;

#define LAGOONUFOINT2_DATA(a) ((LagoonUfointData2 *) (a)->actorData)

typedef struct {
    /* 0x00 */ s32 unk0;
} LagoonUfointMem;

typedef struct {
    /* 0x00 */ s32 unk0;
} LagoonUfointMem2;

extern void _chlagoonufoint_entrypoint_6(s32, Vtx *, Vtx *, s32, Unk80132ED0 *);
extern void _chlagoonufoint_entrypoint_5(s32, Vtx *, Vtx *, s32, Unk80132ED0 *);

void func_80800294_chlagoonufoint(Actor *actor);
void func_80800240_chlagoonufoint(Actor *actor);
void func_808001A0_chlagoonufoint(Actor *actor);
s32 func_808005D0_chlagoonufoint(Actor *actor, s32 msg, s32 arg);
void func_808008C8_chlagoonufoint(Actor *actor);
void func_80800CD4_chlagoonufoint(Actor *actor, GraphicsBuffers *gfx);
void func_808007B4_chlagoonufoint(Actor *actor);
s32 func_80800E00_chlagoonufoint(Actor *actor, s32 msg, s32 arg);
void func_80800FD4_chlagoonufoint(Actor *actor);
void func_80800F48_chlagoonufoint(Actor *actor);
s32 func_8080135C_chlagoonufoint(Actor *actor, s32 msg, s32 arg);

s16 D_80801940_chlagoonufoint[4] = {0x1, 0x1, 0x1, 0x1};
ActorData D_80801948_chlagoonufoint = {MARKER_158_GENERIC, PROP_1C5_JRL_UFO_CONTROLLER, 0, 1, NULL, func_80800294_chlagoonufoint, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_80800240_chlagoonufoint, NULL, 0x18, 0, func_808001A0_chlagoonufoint,
    actor_new, {{-32768, 1026}}, func_808005D0_chlagoonufoint, NULL};
s16 D_80801990_chlagoonufoint[8] = {19, SFX_4A9_UNKNOWN, 30, 10, 256, 2, 0, 0};
ActorAnimation D_808019A0_chlagoonufoint[4] = {{0.0f, 0, 0}, {10.05f, ASSET_17C_ANIM_UFO_ALIEN_1_IDLE, 9}, {10.05f, ASSET_17C_ANIM_UFO_ALIEN_1_IDLE, 9}, {2.83f, ASSET_17B_ANIM_UFO_ALIEN_UNKNOWN_SHARED, 265}};
ActorData D_808019C0_chlagoonufoint = {MARKER_158_GENERIC, PROP_1C3_JRL_UFO_ALIEN_1, ASSET_6CD_MODEL_JRL_UFO_ALIEN, 1, D_808019A0_chlagoonufoint, func_808008C8_chlagoonufoint, func_80102EC0,
    func_80800CD4_chlagoonufoint, 0, 0, 1.5f, 0, 0, {{0, 256}}, NULL, NULL, 0, 0,
    func_808007B4_chlagoonufoint, actor_new, {{-31744, 1026}}, func_80800E00_chlagoonufoint,
    NULL};
ActorAnimation D_80801A08_chlagoonufoint[4] = {{0.0f, 0, 0}, {5.08f, ASSET_17A_ANIM_UFO_ALIEN_2_IDLE, 9}, {5.08f, ASSET_17A_ANIM_UFO_ALIEN_2_IDLE, 9}, {2.37f, ASSET_171_ANIM_UFO_ALIEN_UNKNOWN, 265}};
ActorData D_80801A28_chlagoonufoint = {MARKER_158_GENERIC, PROP_1C6_JRL_UFO_ALIEN_2, ASSET_6CD_MODEL_JRL_UFO_ALIEN, 1, D_80801A08_chlagoonufoint, func_808008C8_chlagoonufoint, func_80102EC0,
    func_80800CD4_chlagoonufoint, 0, 0, 1.5f, 0, 0, {{0, 256}}, NULL, NULL, 0, 0,
    func_808007B4_chlagoonufoint, actor_new, {{-31744, 1026}}, func_80800E00_chlagoonufoint,
    NULL};
ActorAnimation D_80801A70_chlagoonufoint[4] = {{0.0f, 0, 0}, {7.5f, ASSET_179_ANIM_UFO_ALIEN_3_IDLE, 9}, {7.5f, ASSET_179_ANIM_UFO_ALIEN_3_IDLE, 9}, {7.5f, ASSET_173_ANIM_UFO_ALIEN_UNKNOWN, 265}};
ActorData D_80801A90_chlagoonufoint = {MARKER_158_GENERIC, PROP_1C7_JRL_UFO_ALIEN_3, ASSET_6CD_MODEL_JRL_UFO_ALIEN, 1, D_80801A70_chlagoonufoint, func_808008C8_chlagoonufoint, func_80102EC0,
    func_80800CD4_chlagoonufoint, 0, 0, 1.5f, 0, 0, {{0, 4416}}, NULL, NULL, 4, 0,
    func_808007B4_chlagoonufoint, actor_new, {{-31744, 1026}}, func_80800E00_chlagoonufoint,
    NULL};
subaddiedialog_UnkStruct0 D_80801AD8_chlagoonufoint = {FLAG3_9ED_DIALOG_JRL_UFO_FIRST_MEET, 300, ASSET_FF1_DIALOG_UFO_FIRST_MEET, ASSET_FF2_DIALOG_UFO_REMINDER, 1, ASSET_106A_DIALOG_ALIEN_DAD_JRL_REFUSE, 0, ZOOMBOX_SPRITE_62_ALPH, 0, 8, 6, 40, 2};
subaddiedialog_UnkStruct0 D_80801AF4_chlagoonufoint = {0, 300, 0, ASSET_1069_DIALOG_ALIEN_DAD_JRL_EXIT_SHIP, 0xFFFFFFFF, 0, 0, ZOOMBOX_SPRITE_62_ALPH, 0, 8, 6, 40, 2};
s16 D_80801B10_chlagoonufoint[6] = {0x206, 0x13, SFX_50C_ZAP_LOOP, 0xA, 0x14C, 0x0};
f32 D_80801B1C_chlagoonufoint[4] = {0.09f, 0.43f, 0.56f, -1.0f};
f32 D_80801B2C_chlagoonufoint[3] = {0.4f, 0.6f, -1.0f};
f32 D_80801B38_chlagoonufoint[3] = {0.08f, 0.45f, -1.0f};
s32 D_80801B44_chlagoonufoint[3] = {0, 255, 0};
f32 D_80801B50_chlagoonufoint[2] = {300.0f, 400.0f};
f32 D_80801B58_chlagoonufoint[4] = {270.0f, 150.0f, 180.0f, 180.0f};
ActorData D_80801B68_chlagoonufoint = {MARKER_1CB_JRL_UFO_CRYSTAL, PROP_1C4_JRL_UFO_CRYSTAL, ASSET_6FB_MODEL_UNKNOWN, 1, NULL, func_80800FD4_chlagoonufoint, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 4, 0, func_80800F48_chlagoonufoint,
    actor_new, {{-32768, 1024}}, func_8080135C_chlagoonufoint, NULL};
s32 D_80801BB0_chlagoonufoint[3] = {0x64, 0x64, 0x64};
s32 D_80801BBC_chlagoonufoint[3] = {0xFF, 0xFF, 0xFF};

ActorData* chlagoonufoint_entrypoint_0(void)
{
    return &D_80801948_chlagoonufoint;
}
// Controller state change: 1 idle, 2 timer running, 3 lights ramping down, 4 all powered.
void func_8080000C_chlagoonufoint(Actor *actor, s32 state)
{
    switch (state) {
        case 1:
            flag_setValueFalse(JRL_UFO_SPECIFIC_FLAG_0_CRYSTAL_POWER_UP_FAILED);
            break;
        case 2:
            func_800CE8D8(0, 20.0f, 0x14);
            func_800CE88C(0, 1);
            break;
        case 4:
            func_800CE88C(0, 0);
            coMusicPlayer_playMusic(0x10, 0x6D60);
            _susubgame_entrypoint_6(actor, actor_getAdditionalMem(actor, 0), 8, 0x30, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_FF5_DIALOG_UFO_COMPLETE, 8, actor->position, ZOOMBOX_SPRITE_62_ALPH);
            flag_setValueTrue(FLAG3_9F0_JRL_UFO_COMPLETE);
            break;
        case 3:
            actor->unk79_4 = 0;
            coMusicPlayer_playMusic(0x17, 0x6D60);
            flag_setValueTrue(JRL_UFO_SPECIFIC_FLAG_0_CRYSTAL_POWER_UP_FAILED);
            LAGOONUFOINT_DATA(actor)->unk10 = 0.0f;
            LAGOONUFOINT_DATA(actor)->unk14 = -0.33333334f;
            if (!flag_getValue(FLAG3_9EF_DIALOG_JRL_UFO_LOSE)) {
                _susubgame_entrypoint_6(actor, actor_getAdditionalMem(actor, 0), 4, 0x30, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_FF4_DIALOG_UFO_LOSE, 8, actor->position, ZOOMBOX_SPRITE_62_ALPH);
            }
            actor->unk58 = 3.0f;
    }
    actor->unk70_10 = state;
}

// Controller init.
void func_808001A0_chlagoonufoint(Actor *actor)
{
    f32 *vec;
    f32 zero;

    vec = &LAGOONUFOINT_DATA(actor)->unk10;
    zero = 0.0f;
    LAGOONUFOINT_DATA(actor)->unkC = zero;
    ml_vec3f_clear(vec);
    if ((flag_getValue(FLAG3_9F0_JRL_UFO_COMPLETE) != 0) || (_glcutDll_entrypoint_20() != 0)) {
        actor->unk79_4 = 4;
        LAGOONUFOINT_DATA(actor)->unkC = 1.0f;
    } else {
        func_8080000C_chlagoonufoint(actor, 1);
    }
    _susubgame_entrypoint_0(actor, actor_getAdditionalMem(actor, 0), 0);
    _susubgame_entrypoint_11(0);
}

void func_80800240_chlagoonufoint(Actor *actor)
{
    if (_susubgame_entrypoint_2(actor, actor_getAdditionalMem(actor, 0)) != 0) {
        _susubgame_entrypoint_4(actor, actor_getAdditionalMem(actor, 0));
    }
    _susubgame_entrypoint_11(0);
}

void func_80800294_chlagoonufoint(Actor *actor)
{
    f32 dt;
    dt = time_getDelta();
    if (LAGOONUFOINT_DATA(actor)->unk14 != 0.0f) {
        LAGOONUFOINT_DATA(actor)->unkC += LAGOONUFOINT_DATA(actor)->unk14 * dt;
        if ((LAGOONUFOINT_DATA(actor)->unk14 > 0.0f &&
             LAGOONUFOINT_DATA(actor)->unk10 < LAGOONUFOINT_DATA(actor)->unkC) ||
            (LAGOONUFOINT_DATA(actor)->unk14 < 0.0f &&
             LAGOONUFOINT_DATA(actor)->unkC < LAGOONUFOINT_DATA(actor)->unk10)) {
            LAGOONUFOINT_DATA(actor)->unkC = LAGOONUFOINT_DATA(actor)->unk10;
            LAGOONUFOINT_DATA(actor)->unk14 = 0.0f;
        }
    }
    if (LAGOONUFOINT_DATA(actor)->unkC != 0) {
        func_800C4B70(
            (s32) ml_map_f(LAGOONUFOINT_DATA(actor)->unk10, 0.0f, 1.0f, 12000.0f, 20000.0f));
        _subaddieaudioloop_entrypoint_4(actor, actor->position, 1, D_80801990_chlagoonufoint);
        if (LAGOONUFOINT_DATA(actor)->unk18 <= 0) {
            gcsfx_playWithPitch(SFX_67A_SHIPHORN,
                          ml_map_f(LAGOONUFOINT_DATA(actor)->unk10, 0.0f, 1.0f, 0.4f, 1.0f),
                          0x4650);
            LAGOONUFOINT_DATA(actor)->unk18 =
                ml_map_f(LAGOONUFOINT_DATA(actor)->unk10, 0.0f, 1.0f, 0.95f, 0.25f);
        } else
            LAGOONUFOINT_DATA(actor)->unk18 -= dt;
    }
    switch (actor->unk70_10) {
        case 2:
            if (actor->unk79_4 == 4)
                func_8080000C_chlagoonufoint(actor, 4);
            else if (func_800CEAD0(0))
                func_8080000C_chlagoonufoint(actor, 3);
            break;
        case 3:
            actor->unk58 -= time_getDelta();
            if (actor->unk58 < 0.0f)
                func_8080000C_chlagoonufoint(actor, 1);
    }
    _glid_entrypoint_0(func_800BEA88(0), 0x11, (GlIdRunFunc) _chlagoonufoint_entrypoint_5, actor->unk0);
}

// A generator was fully hit; counts it and starts the timer on the first.
void func_808004D8_chlagoonufoint(Unk80132ED0 *ref, Unk80132ED0 *handle)
{
    Actor *controller;
    f32 steps = 4.0f;

    controller = actorList_getFromMarker(ref);
    controller->unk79_4++;
    LAGOONUFOINT_DATA(controller)->unk10 = controller->unk79_4 / steps;
    LAGOONUFOINT_DATA(controller)->unk14 = 0.33333334f;
    if (controller->unk79_4 == 1) {
        if (!flag_getValue(FLAG3_9EE_DIALOG_JRL_UFO_FIRST_CRYSTAL_POWERED)) {
            _susubgame_entrypoint_6(controller, actor_getAdditionalMem(controller, 0), 0, 0x38, handle);
            _subaddiedialog_entrypoint_11(controller->unk0, ASSET_FF3_DIALOG_UFO_FIRST_CRYSTAL_POWERED, 0, controller->position, ZOOMBOX_SPRITE_62_ALPH);
        } else {
            func_8080000C_chlagoonufoint(controller, 2);
        }
    }
}

s32 func_808005D0_chlagoonufoint(Actor *actor, s32 msg, s32 arg)
{
    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg) {
                if (arg == 4)
                    flag_setValue(FLAG3_9EF_DIALOG_JRL_UFO_LOSE, 1);
                _susubgame_entrypoint_5(*(Actor **) &actor, actor_getAdditionalMem(actor, 0), 5, 1, 0);
                return 4;
            }
            return 3;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (*(s16 *) &arg) {
                case ASSET_FF4_DIALOG_UFO_LOSE:
                case ASSET_FF5_DIALOG_UFO_COMPLETE:
                    _susubgame_entrypoint_4(actor, actor_getAdditionalMem(actor, 0));
                    break;
                case ASSET_FF3_DIALOG_UFO_FIRST_CRYSTAL_POWERED:
                    flag_setValue(FLAG3_9EE_DIALOG_JRL_UFO_FIRST_CRYSTAL_POWERED, 1);
                    func_8080000C_chlagoonufoint(actor, 2);
                    _susubgame_entrypoint_4(actor, actor_getAdditionalMem(actor, 0));
            }
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(actor, actor_getAdditionalMem(actor, 0), arg & 0xFFFF,
                                           (arg & 0xFFFF0000) >> 16);
        default:
            return 0;
    }
    return 1;
}

ActorData* chlagoonufoint_entrypoint_1(void)
{
    return &D_808019C0_chlagoonufoint;
}
ActorData* chlagoonufoint_entrypoint_2(void)
{
    return &D_80801A28_chlagoonufoint;
}
ActorData* chlagoonufoint_entrypoint_3(void)
{
    return &D_80801A90_chlagoonufoint;
}
void func_80800744_chlagoonufoint(Actor *actor)
{
    subaddiedialog_UnkStruct0 *script;

    if (flag_getValue(FLAG3_9F0_JRL_UFO_COMPLETE) != 0) {
        script = &D_80801AF4_chlagoonufoint;
    } else {
        script = &D_80801AD8_chlagoonufoint;
    }
    _subaddiedialog_entrypoint_7(actor, actor->position, script);
}

Unk80132ED0 *func_8080078C_chlagoonufoint(void)
{
    Actor *controller = _subaddiefind_entrypoint_2(PROP_1C5_JRL_UFO_CONTROLLER, 0);
    return controller->unk0;
}

void func_808007B4_chlagoonufoint(Actor *actor)
{

    actor->unk3C = func_8080078C_chlagoonufoint();
    if (_glcutDll_entrypoint_20() != 0) {
        func_80102424(actor, 3);
    }
    if (actor->unk6C_9 == PROP_1C7_JRL_UFO_ALIEN_3) {
        func_80101EE4(actor, rand_f());
    }
}

void func_80800820_chlagoonufoint(Actor *actor, f32 *pos)
{
    if (actor->unk5F == 0) {
        actor->unk5F = sfxsource_runCommandList(0, pos, D_80801B10_chlagoonufoint);
    }
    sfxsource_runCommandList(actor->unk5F, pos, NULL);
}

void func_80800878_chlagoonufoint(Actor *actor, SfxId sfx_id)
{
    func_800C4104(sfx_id, 1.0f, 0x55F0, actor->position, 500.0f, 1000.0f);
}

void func_808008C8_chlagoonufoint(Actor *actor)
{
    f32 phase;
    LagoonUfointMem *light;
    f32 bone_b[3];
    f32 bone_a[3];
    f32 mid[3];

    func_8008FB10(actor->position, 240.0f, 0.0f, 100.0f);
    switch (actor->unk70_10) {
        case 1:
            func_80800744_chlagoonufoint(actor);
        case 2:
            switch (actor->unk6C_9) {
                case PROP_1C6_JRL_UFO_ALIEN_2:
                    if (func_80101E4C(actor, D_80801B1C_chlagoonufoint)) {
                        func_80800878_chlagoonufoint(actor, SFX_5C1_METAL_CLANK_1);
                    }
                    break;
                case PROP_1C7_JRL_UFO_ALIEN_3:
                    if (func_80101E4C(actor, D_80801B2C_chlagoonufoint)) {
                        func_80800878_chlagoonufoint(actor, SFX_5BF_UFO_ALIEN_TALK);
                    }
                    break;
                default:
                    if (func_80101E4C(actor, D_80801B38_chlagoonufoint)) {
                        func_80800878_chlagoonufoint(actor, SFX_5C0_UFO_ALIEN_TALK_2);
                    }
            }
            if (flag_getValue(FLAG3_9F0_JRL_UFO_COMPLETE)) {
                func_80102424(actor, 3);
                if (actor->unk6C_9 == PROP_1C7_JRL_UFO_ALIEN_3) {
                    func_80101EE4(actor, rand_f());
                }
            }
            return;
        case 3:
            if (actor->unk6C_9 == PROP_1C7_JRL_UFO_ALIEN_3) {
                phase = func_80101F24(actor);
                actor->unk79_4 = 0;
                actor->unk6C_0 = 0;
                if (phase > 0.05f && phase < 0.120000005f) {
                    actor->unk79_4 = 1;
                } else if (phase > 0.23f && phase < 0.3f) {
                    actor->unk6C_0 = 1;
                } else if ((phase > 0.39f && phase < 0.45000002f) ||
                           (phase > 0.48f && phase < 0.53999996f) ||
                           (phase > 0.58000004f && phase < 0.64f)) {
                    actor->unk6C_0 = 1;
                    actor->unk79_4 = actor->unk6C_0;
                }
                light = actor_getAdditionalMem(actor, 0);
                if (!light->unk0) {
                    light->unk0 = light_createNew();
                    light_setColors(light->unk0, D_80801B44_chlagoonufoint);
                    func_800C8D4C(light->unk0, D_80801B50_chlagoonufoint);
                    func_800C8F64(light->unk0, 1);
                }
                _subaddieskeleton_entrypoint_3(actor->unk0, 4, bone_a);
                _subaddieskeleton_entrypoint_3(actor->unk0, 5, bone_b);
                if (actor->unk79_4 && actor->unk6C_0) {
                    ml_vec3f_interpolate(mid, bone_b, bone_a, 0.5f);
                } else if (actor->unk79_4) {
                    ml_vec3f_copy(mid, bone_b);
                } else {
                    ml_vec3f_copy(mid, bone_a);
                }
                light_setPosition(light->unk0, mid);
                func_800C8FE0(light->unk0, (actor->unk79_4 || actor->unk6C_0) ? 1 : 0);
                if (actor->unk79_4 || actor->unk6C_0) {
                    func_80800820_chlagoonufoint(actor, mid);
                }
            }
            func_80800744_chlagoonufoint(actor);
    }
}

// Draw: picks alien variant parts and brightness from the controller.
void func_80800CD4_chlagoonufoint(Actor *actor, GraphicsBuffers *gfx)
{
    Unk80132ED0 *controller;
    s32 brightness;
    func_800DF3E0();
    switch (actor->unk6C_9) {
        case PROP_1C6_JRL_UFO_ALIEN_2:
            modelRender_setAppendageVisibility(3, 1U);
            modelRender_setAppendageVisibility(4, 1U);
            break;

        case PROP_1C7_JRL_UFO_ALIEN_3:
            modelRender_setAppendageVisibility(6, 1U);
            modelRender_setAppendageVisibility(7, 1U);
            modelRender_setAppendageVisibility(8, actor->unk79_4);
            modelRender_setAppendageVisibility(9, actor->unk6C_0);
            break;

        default:
            modelRender_setAppendageVisibility(5, 1U);
    }

    controller = actor->unk3C;
    if (controller != NULL) {
        brightness =
            (s32) (((LAGOONUFOINT_DATA(actorList_getFromMarker(controller))->unkC * 0.8f) + 0.2f) * 255.0f);
        modelRender_setEnvColor(brightness, brightness, brightness, 0xFF);
    }
    actor_draw(actor, gfx);
}

s32 func_80800E00_chlagoonufoint(Actor *actor, s32 msg, s32 arg)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80102424(actor, 1);
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80801B58_chlagoonufoint, actor->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chlagoonufoint_entrypoint_4(void)
{
    return &D_80801B68_chlagoonufoint;
}
// Generator state change.
void func_80800E80_chlagoonufoint(Actor *actor, s32 state)
{
    switch (state) {
        case 2:
            actor->unk6C_0 = 3;
            break;
        case 3:
            func_808004D8_chlagoonufoint(actor->unk3C, actor->unk0);
            LAGOONUFOINT2_DATA(actor)->unk14 = 0.3333333433f;
            break;
        case 4:
            LAGOONUFOINT2_DATA(actor)->unkC = 1.0f;
            break;
        case 5:
            LAGOONUFOINT2_DATA(actor)->unk14 = -0.3333333433f;
            actor->unk79_4 = 0;
    }
    actor->unk70_10 = state;
}

void func_80800F48_chlagoonufoint(Actor *actor)
{
    LagoonUfointMem2 *light_slot;
    s32 light;

    light_slot = actor_getAdditionalMem(actor, 0);
    actor->unk3C = func_8080078C_chlagoonufoint();
    LAGOONUFOINT2_DATA(actor)->unkC = 0.0f;
    ml_vec3f_clear(LAGOONUFOINT2_DATA(actor)->unk0);
    light = light_createNew();
    light_slot->unk0 = light;
    light_setPosition(light, actor->position);
    if ((flag_getValue(FLAG3_9F0_JRL_UFO_COMPLETE) != 0) || (_glcutDll_entrypoint_20() != 0)) {
        func_80800E80_chlagoonufoint(actor, 4);
    }
}

void func_80800FD4_chlagoonufoint(Actor *actor)
{
    f32 dt;
    f32 scaled_dt;
    s32 i;
    LagoonUfointMem2 *light;
    f32 radii[2];
    s32 color[3];
    GlIdMake *mesh;
    s32 base_id;

    dt = time_getDelta();
    scaled_dt = LAGOONUFOINT2_DATA(actor)->unkC * dt;
    LAGOONUFOINT2_DATA(actor)->unk0[0] += 640.0f * scaled_dt;
    LAGOONUFOINT2_DATA(actor)->unk0[1] += 3200.0f * scaled_dt;
    LAGOONUFOINT2_DATA(actor)->unk0[2] += 2560.0f * scaled_dt;
    for (i = 0; i < 3; i++) {
        if (LAGOONUFOINT2_DATA(actor)->unk0[i] > 16384.0f) {
            LAGOONUFOINT2_DATA(actor)->unk0[i] -= 16384.0f;
        }
    }
    light = actor_getAdditionalMem(actor, 0);
    radii[0] = LAGOONUFOINT2_DATA(actor)->unkC * 350.0f + 150.0f;
    radii[1] = LAGOONUFOINT2_DATA(actor)->unkC * 350.0f + 250.0f;
    func_800F3214(color, D_80801BB0_chlagoonufoint, D_80801BBC_chlagoonufoint,
                  LAGOONUFOINT2_DATA(actor)->unkC);
    func_800C8D4C(light->unk0, radii);
    light_setColors(light->unk0, color);
    switch (actor->unk70_10) {
        case 2:
            if (!--actor->unk6C_0) {
                func_80800E80_chlagoonufoint(actor, 1);
            }
            break;
        case 3:
            LAGOONUFOINT2_DATA(actor)->unkC += dt * LAGOONUFOINT2_DATA(actor)->unk14;
            if (LAGOONUFOINT2_DATA(actor)->unkC > 1.0f) {
                func_80800E80_chlagoonufoint(actor, 4);
            }
            break;
        case 4:
            if (flag_getValue(JRL_UFO_SPECIFIC_FLAG_0_CRYSTAL_POWER_UP_FAILED)) {
                func_80800E80_chlagoonufoint(actor, 5);
            }
            break;
        case 5:
            LAGOONUFOINT2_DATA(actor)->unkC += dt * LAGOONUFOINT2_DATA(actor)->unk14;
            if (LAGOONUFOINT2_DATA(actor)->unkC < 0.0f) {
                func_80800E80_chlagoonufoint(actor, 1);
            }
    }
    mesh = func_800BEA88(0);
    base_id = actor->unk74_7 * 4 - 4;
    _glid_entrypoint_0(mesh, base_id + 1, (GlIdRunFunc) _chlagoonufoint_entrypoint_5, actor->unk0);

    _glid_entrypoint_0(mesh, base_id + 2, (GlIdRunFunc) _chlagoonufoint_entrypoint_6, actor->unk0);
    _glid_entrypoint_0(mesh, base_id + 3, (GlIdRunFunc) _chlagoonufoint_entrypoint_6, actor->unk0);
    _glid_entrypoint_0(mesh, base_id + 4, (GlIdRunFunc) _chlagoonufoint_entrypoint_6, actor->unk0);
}

// Generator hit (message 0x40); powers up once hit the required number of times.
void func_808012A4_chlagoonufoint(Actor *actor)
{
    if (actor->unk70_10 == 1 && !flag_getValue(JRL_UFO_SPECIFIC_FLAG_0_CRYSTAL_POWER_UP_FAILED)) {
        actor->unk79_4++;
        coMusicPlayer_playMusic(0xE, 0x6D60);
        if (actor->unk79_4 == D_80801940_chlagoonufoint[actor->unk74_7 - 1]) {
            func_80800E80_chlagoonufoint(actor, 3);
        } else {
            func_80800E80_chlagoonufoint(actor, 2);
        }
    }
}

s32 func_8080135C_chlagoonufoint(Actor *actor, s32 msg, s32 arg)
{
    if (msg == EVENT_40_ACTOR_KILLED) {
        func_808012A4_chlagoonufoint(actor);
    } else {
        return 0;
    }
    return 1;
}

void chlagoonufoint_entrypoint_5(s32 unk_0, Vtx *src, Vtx *dst, s32 count, Unk80132ED0 *ref)
{
    Vtx *end;
    f32 scale;
    scale = LAGOONUFOINT_DATA(actorList_getFromMarker(ref))->unkC * 0.8f + 0.2f;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = (u32) ((u32) src->v.cn[0] * scale);
        dst->v.cn[1] = (u32) ((u32) src->v.cn[1] * scale);
        dst->v.cn[2] = (u32) ((u32) src->v.cn[2] * scale);
    }
}

void chlagoonufoint_entrypoint_6(s32 index, Vtx *src, Vtx *dst, s32 count,
                                 Unk80132ED0 *ref)
{
    Vtx *end;
    Actor *generator;
    f32 scale;
    s16 v_offset;

    generator = actorList_getFromMarker(ref);
    scale = LAGOONUFOINT2_DATA(generator)->unkC * 0.8f + 0.2f;
    v_offset = (s32) LAGOONUFOINT2_DATA(generator)->unk0[(index - 1) % 4 - 1];
    end = src + count;
    for (; src < end; src++, dst++) {
        dst->v.cn[0] = (u32) ((u32) src->v.cn[0] * scale);
        dst->v.cn[1] = (u32) ((u32) src->v.cn[1] * scale);
        dst->v.cn[2] = (u32) ((u32) src->v.cn[2] * scale);
        dst->v.tc[1] = src->v.tc[1] + v_offset;
    }
}
