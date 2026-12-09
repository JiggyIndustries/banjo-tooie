#include "ch/bad/jinjo.h"
#include "ch/newfreezy.h"
#include "core2/actorrespawn.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} BadJinjoData;

typedef struct {
    /* 0x00 */ RouteResult unk0;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 home[3];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u8 unk24;
} BadJinjoMem;

#define BADJINJO_DATA(a) ((BadJinjoData*)(a)->actorData)

void func_80800E28_chbadjinjo(Actor* arg0, s32 state);
s32 func_80800F7C_chbadjinjo(Actor* arg0);
void func_80801054_chbadjinjo(Actor* arg0, s16* sfx, f32 frame);
void func_80801090_chbadjinjo(Actor* arg0, s16* sfx);
void func_80801118_chbadjinjo(Actor* arg0);

extern u8 D_8012762C;

typedef struct {
    f32 xyz[3];
} BadJinjoVector;

void func_808003EC_chbadjinjo(Actor *actor);
void chbadjinjo_update(Actor* arg0);
void func_80800DF0_chbadjinjo(Actor *arg0);
void func_80800358_chbadjinjo(Actor* arg0);
s32 chbadjinjo_eventHandler(Actor* arg0, s32 msg, s32 arg2);

Unk80107388Entry D_808011E0_chbadjinjo[5] = {{1, 0}, {8, 0}, {8, 0}, {9, 0}, {10, 0}};
ActorAnimation D_808011F4_chbadjinjo[11] = {
    {0.0f, 0, 0},
    {1.5f, ASSET_2D_ANIM_JINJO_IDLE, 68},
    {1.5f, ASSET_2D_ANIM_JINJO_IDLE, 66},
    {1.5f, ASSET_2F_ANIM_JINJO_HELP, 66},
    {0.75f, ASSET_31_ANIM_JINJO_JUMP, 66},
    {0.6f, ASSET_1AD_ANIM_MINJO_CHASE, 0x401},
    {0.6f, ASSET_1AD_ANIM_MINJO_CHASE, 1},
    {1.5f, ASSET_F7_ANIM_BADDY_DIE, 2},
    {1.5f, ASSET_F7_ANIM_BADDY_DIE, 132},
    {0.0f, 0, 0},
    {1.5f, ASSET_2D_ANIM_JINJO_IDLE, 1},
};
FreezyConfig D_8080124C_chbadjinjo[5] = {
    {42, 1.1f, 0, -3},
    {30, 0.75f, 2, 28},
    {16, 0.75f, 2, 14},
    {20, 0.75f, 2, 24},
    {6, 0.75f, 2, 10},
};
ActorData D_80801288_chbadjinjo = {
    MARKER_231_BAD_JINJO, PROP_19C_BAD_JINJO, ASSET_643_MODEL_JINJO, 1, D_808011F4_chbadjinjo, chbadjinjo_update, func_80105834,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 0.8f, 0, 0, {{644, 801}}, func_80800DF0_chbadjinjo, func_80108ED0, 40,
    0, func_80800358_chbadjinjo, actor_new, {{-32718, 20493}}, chbadjinjo_eventHandler,
    D_808011E0_chbadjinjo
};
s16 D_808012D0_chbadjinjo[6] = {19, SFX_4B0_XMAS_LIGHTS_FLICKERING, 22, 22000, 0, 0};
s16 D_808012DC_chbadjinjo[6] = {19, SFX_4AF_UNKNOWN, 22, 22000, 0, 0};
s16 D_808012E8_chbadjinjo[8] = {19, SFX_614_UNKNOWN, 10, 486, 22, 22000, 0, 0};
s16 D_808012F8_chbadjinjo[8] = {19, SFX_4B2_UNKNOWN, 10, 384, 22, 22000, 0, 0};
s16 D_80801308_chbadjinjo[14] = {19, SFX_40F_JINJO_WHISTLE, 22, 22000, 0, 0, 19, SFX_43A_BANJO_HUIII, 10, 384, 22, 32767, 0, 0};
s16 D_80801324_chbadjinjo[6] = {19, SFX_41A_JINJO_HI, 22, 22000, 0, 0};

ActorData* chbadjinjo_entrypoint_0(void)
{
    return &D_80801288_chbadjinjo;
}
void func_8080000C_chbadjinjo(Emitter *handle, f32* position, s32 arg2)
{
    func_800BA3FC(handle, ASSET_9EA_SPRITE_DARK_ORANGE_SPARKLE);
    func_800BA450(handle, 0, -250, 0, 0, -250, 0);
    func_800BA594(handle, 0.4f, 0.8f);
    func_800BA75C(handle, position);
    func_800BA7FC(handle, 0.03f, 0.03f);
    func_800BA834(handle, 0, 0, 200, 0, 0, 240);
    func_800BA8F8(handle, 0.7f, 0.7f);
    func_800BA5A8(handle, 0x1000);
    func_800BA7C4(handle, 0.5f, 0.5f);
}

void func_8080010C_chbadjinjo(f32* position, f32 yaw, s32 arg2)
{
    Emitter *handle;

    handle = func_800B53A4(10);
    func_8080000C_chbadjinjo(handle, position, arg2);
    func_800BA994(handle, -15, -60.0f + yaw, 350, -5, 60.0f + yaw, 450);
    func_800BA22C(handle, 10);
}

void func_808001B0_chbadjinjo(Actor* arg0, f32* position, f32 yaw, s32 arg3)
{
    Emitter *handle;

    handle = func_800B53A4(4);
    func_8080000C_chbadjinjo(handle, position, arg3);
    func_800BA994(handle, -15, -60.0f + yaw, 50, -5, 60.0f + yaw, 150);
    func_800BA22C(handle, 4);
    if (rand_percentChance(0.1f)) {
        func_80801090_chbadjinjo(arg0, D_808012D0_chbadjinjo);
    }
}

f32 func_80800278_chbadjinjo(void)
{
    switch (D_8012762C) {
        case LEVEL_13_SPIRAL_MOUNTAIN:
            return 420.0f;
        case LEVEL_10_MAYAHEM_TEMPLE:
            return 440.0f;
        case LEVEL_F_GLITTER_GULCH_MINE:
            return 460.0f;
        case LEVEL_12_WITCHYWORLD:
            return 450.0f;
        case LEVEL_14_JOLLY_ROGERS_LAGOON:
            return 500.0f;
        case LEVEL_15_TERRYDACTYLAND:
            return 550.0f;
        case LEVEL_16_GRUNTY_INDUSTRIES:
            return 600.0f;
        case LEVEL_17_HAILFIRE_PEAKS:
            return 650.0f;
        case LEVEL_18_CLOUD_CUCKOOLAND:
            return 700.0f;
        case LEVEL_19_CAULDRON_KEEP:
            return 630.0f;
        case LEVEL_1A_ISLE_O_HAGS:
            return 600.0f;
    }
    return 0.0f;
}

void func_80800358_chbadjinjo(Actor* arg0)
{
    BadJinjoMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (game_isReplayMinigame()) {
        actor_mark_delete(arg0);
        return;
    }
    _subaddierouteDll_entrypoint_3(arg0, &mem->unk0, arg0->position);
    BADJINJO_DATA(arg0)->unkC = 0.0f;
    BADJINJO_DATA(arg0)->unk14 = 0.0f;
    ml_vec3f_copy(mem->home, arg0->position);
    mem->unk24 = rand_iBounded(0, 9);
    BADJINJO_DATA(arg0)->unk18 = func_80800278_chbadjinjo();
}

// Attack/particle tick: cooldown, then burst attack if the player is near.
void func_808003EC_chbadjinjo(Actor *actor)
{
    BadJinjoMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk1C > 0.0f) {
        data->unk1C -= time_getDelta();
        return;
    } else {
        data->unk1C = 0.5f;
    }
    if (func_800F2094(actor->rotation[1], func_8010CD28(actor)) > 120.0f) {
        return;
    }
    // within 250 units: burst attack
    if (func_8010C9B0(actor->position, 250)) {
        BadJinjoMem *attack_data = actor_getAdditionalMem(actor, 0);
        BadJinjoVector emit_pos = {0.0f, 75.0f, 0.0f};
        ml_vec3f_add(emit_pos.xyz, actor->position);
        func_8080010C_chbadjinjo(emit_pos.xyz, func_8010CD28(actor), attack_data->unk24);
        func_80801090_chbadjinjo(actor, D_808012D0_chbadjinjo);
        actor->unk58 = 0.5f;
        attack_data->unk20 = 0.5f;
        func_80800E28_chbadjinjo(actor, 6);
    } else {
        BadJinjoMem *wander_data = actor_getAdditionalMem(actor, 0);
        BadJinjoVector emit_pos = {0.0f, 75.0f, 0.0f};
        ml_vec3f_add(emit_pos.xyz, actor->position);
        func_808001B0_chbadjinjo(actor, emit_pos.xyz, actor->rotation[1], wander_data->unk24);
        if (globalTimer_getTimeMasked(7)) {
            func_80801090_chbadjinjo(actor, D_808012DC_chbadjinjo);
        }
    }
}

Vec2f D_80801348_chbadjinjo[5] = {{0.0f, 0.85f}, {0.25f, 1.0f}, {0.5f, 0.85f}, {0.75f, 1.0f}, {1.0f, 0.85f}};
Vec3f D_80801370_chbadjinjo = {{0.9f, -0.002f, 0.3f}};
f32 D_8080137C_chbadjinjo[2] = {0.6f, -1.0f};
s16 D_80801384_chbadjinjo[14] = {ZOOMBOX_SPRITE_2B_WHITE_MINJO, ZOOMBOX_SPRITE_2C_ORANGE_MINJO, ZOOMBOX_SPRITE_2D_YELLOW_MINJO, ZOOMBOX_SPRITE_2E_BROWN_MINJO, ZOOMBOX_SPRITE_86_GREEN_MINJO, ZOOMBOX_SPRITE_87_RED_MINJO, ZOOMBOX_SPRITE_88_BLUE_MINJO, ZOOMBOX_SPRITE_89_PURPLE_MINJO, ZOOMBOX_SPRITE_8A_BLACK_MINJO, 0, 0, 0, 0, 0};

// func_8080059C_chbadjinjo
void chbadjinjo_update(Actor* arg0)
{
    BadJinjoMem* mem;
    f32 speed;
    f32 targetYaw;
    f32 diff;
    f32 target[3];
    f32 dt;
    f32 joy;

    mem = actor_getAdditionalMem(arg0, 0);
    speed = 1.0f;
    dt = time_getDelta();
    if (arg0->unk78_2) {
        func_80801118_chbadjinjo(arg0);
        return;
    }
    if (mem->unk20 > 0.0f) {
        mem->unk20 -= dt;
        arg0->unk0->unk24_22 = MARKER_232_BAD_JINJO_ATTACK;
    } else {
        arg0->unk0->unk24_22 = MARKER_231_BAD_JINJO;
    }
    timer_reachedZero(&arg0->unk58);
    func_8010D254(target);
    func_800F1E6C(arg0->position, target, &targetYaw);
    diff = mlDiffDegF(arg0->rotation[1], targetYaw);
    if (arg0->unk8C != 0) {
        speed = func_800F3780(func_80101F24(arg0), D_80801348_chbadjinjo, 5);
    }
    switch (arg0->unk70_10) {
        case 1:
            if (rand_f() < 0.015f) {
                if (func_800901CC(arg0->position, 55.0f)) {
                    func_80102424(arg0, 3);
                } else {
                    func_80102424(arg0, 2);
                }
            }
            if (func_80800F7C_chbadjinjo(arg0)) {
                func_80800E28_chbadjinjo(arg0, 5);
            }
            break;

        case 2:
            func_80801054_chbadjinjo(arg0, D_80801308_chbadjinjo, 0.2f);
            if (func_80101E14(arg0, 0.999f)) {
                func_80800E28_chbadjinjo(arg0, 1);
            }
            break;

        case 3:
            func_80801054_chbadjinjo(arg0, D_80801324_chbadjinjo, 0.2f);
            if (func_80101E14(arg0, 0.999f)) {
                func_80800E28_chbadjinjo(arg0, 1);
            }
            break;

        case 4:
            func_80105230(arg0, D_8080137C_chbadjinjo);
            if (func_80101E14(arg0, 0.999f)) {
                func_80800E28_chbadjinjo(arg0, 1);
            } else if (diff >= 0.0f) {
                arg0->rotation[1] -= 80.0f * time_getDelta();
            } else {
                arg0->rotation[1] += 80.0f * time_getDelta();
            }
            break;

        case 5:
            func_8010D254(BADJINJO_DATA(arg0)->target);
            if (arg0->unk64_29) {
                joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                BADJINJO_DATA(arg0)->unkC = BADJINJO_DATA(arg0)->unk14;
                func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
                func_8010C3A8(arg0, 0x205015, joy * speed);
                if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) < 0.05f) {
                    func_80800E28_chbadjinjo(arg0, 1);
                }
                func_808003EC_chbadjinjo(arg0);
            } else {
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    arg0->unk54 = func_80102D78(arg0, BADJINJO_DATA(arg0)->target);
                    _subaddierouteDll_entrypoint_7(arg0, &mem->unk0, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                    mem->unkC = mem->unk0.flags;
                }
                _subaddierouteDll_entrypoint_5(arg0, &mem->unk0, mem->unkC, 0.15f, 8.0f, 200.0f);
                BADJINJO_DATA(arg0)->unkC = func_800F15F8(BADJINJO_DATA(arg0)->unkC, BADJINJO_DATA(arg0)->unk14, time_getDelta() * 400.0f);
                func_801026CC(arg0, D_80801370_chbadjinjo, BADJINJO_DATA(arg0)->unkC);
                func_8010C3A8(arg0, 0x305115, speed);
                func_808003EC_chbadjinjo(arg0);
                if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                    && (!func_8010C9B0(arg0->position, 1000) || !func_8010C500(arg0))) {
                    func_80800E28_chbadjinjo(arg0, 6);
                }
            }
            break;

        case 6:
            if (func_80800F7C_chbadjinjo(arg0)) {
                func_80800E28_chbadjinjo(arg0, 5);
            }
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_80102D78(arg0, BADJINJO_DATA(arg0)->target);
                _subaddierouteDll_entrypoint_7(arg0, &mem->unk0, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                mem->unkC = mem->unk0.flags;
            }
            _subaddierouteDll_entrypoint_5(arg0, &mem->unk0, mem->unkC, 0.15f, 8.0f, 200.0f);
            BADJINJO_DATA(arg0)->unkC = func_800F15F8(BADJINJO_DATA(arg0)->unkC, BADJINJO_DATA(arg0)->unk14, time_getDelta() * 400.0f);
            func_801026CC(arg0, D_80801370_chbadjinjo, BADJINJO_DATA(arg0)->unkC);
            func_8010C3A8(arg0, 0x305115, speed);
            if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                && position_isWithinRangeOf(arg0->position, 100.0f, mem->home)) {
                func_80800E28_chbadjinjo(arg0, 1);
            }
            break;

        case 7:
            if (func_80101DDC(arg0)) {
                _subaddieDll_entrypoint_4(arg0, 0);
                if (!func_80107070(arg0, 2)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            }
            break;
    }
    if (func_801022E4(arg0) == 0x1AD) {
        func_80105230(arg0, NULL);
    }
    if (!arg0->unk64_29 && (s32)arg0->unk70_10 < 4 && (diff > 45.0f || diff < -45.0f)) {
        func_80102424(arg0, 4);
    }
    if ((s32)arg0->unk70_10 < 8) {
        func_8010D690(arg0);
    }
    func_80801118_chbadjinjo(arg0);
}

// func_80800C90_chbadjinjo
s32 chbadjinjo_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    BadJinjoMem* mem;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            mem = actor_getAdditionalMem(arg0, 0);
            _subaddierouteDll_entrypoint_1(arg0);
            func_80103140(arg0, ASSET_643_MODEL_JINJO, mem->unk24 + 0xC31);
            break;

        case EVENT_40_ACTOR_KILLED:
            func_80801090_chbadjinjo(arg0, D_808012E8_chbadjinjo);
            func_80800E28_chbadjinjo(arg0, 7);
            break;

        case EVENT_01_EVIL_SPIRIT_POSSESS:
            func_80800E28_chbadjinjo(arg0, 5);
            break;

        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                if (!func_80107070(arg0, 1)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            } else {
                func_80800E28_chbadjinjo(arg0, 6);
            }
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(3, 2);
            break;

        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_8080124C_chbadjinjo);
            return 5;

        case EVENT_4D_FELL_OUT_OF_MAP:
            if (!func_80107070(arg0, 3)) {
                return FALSE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800DF0_chbadjinjo(Actor *arg0) 
{
}
s32 func_80800DF8_chbadjinjo(Actor* arg0)
{
    BadJinjoMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    return D_80801384_chbadjinjo[mem->unk24];
}

void func_80800E28_chbadjinjo(Actor* arg0, s32 state)
{
    BadJinjoMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            break;

        case 5:
            if (!flag_getAndSetValue(FLAG_057_DIALOG_MINJO, 1)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_CE8_DIALOG_MINJO_MEET, 3, arg0->position, func_80800DF8_chbadjinjo(arg0));
            }
            func_80801090_chbadjinjo(arg0, D_808012F8_chbadjinjo);
            BADJINJO_DATA(arg0)->unk14 = BADJINJO_DATA(arg0)->unk18;
            break;

        case 6:
            ml_vec3f_copy(BADJINJO_DATA(arg0)->target, mem->home);
            BADJINJO_DATA(arg0)->unk14 *= 0.5f;
            break;

        case 7:
            arg0->unk70_4 = 0;
            arg0->unk70_25 = arg0->unk70_4;
            arg0->unk64_30 = FALSE;
            arg0->unk64_31 = arg0->unk64_30;
            actor_disableCollision(arg0);
            _subaddieDll_entrypoint_4(arg0, 1);
            break;
    }
}

s32 func_80800F7C_chbadjinjo(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    if (arg0->unk64_29) {
        if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) > 0.1f) {
            return TRUE;
        }
        return FALSE;
    }
    if (_subaddierouteDll_entrypoint_4(arg0)) {
        if (func_8010C9B0(arg0->position, 1000) && _suchase_entrypoint_1(arg0) && func_8010C500(arg0)) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_80801054_chbadjinjo(Actor* arg0, s16* sfx, f32 frame)
{
    if (func_80101E14(arg0, frame)) {
        func_80801090_chbadjinjo(arg0, sfx);
    }
}

void func_80801090_chbadjinjo(Actor* arg0, s16* sfx)
{
    if (arg0->unk5F == 0) {
        arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        sfxSource_setunk43_7ByIndex(arg0->unk5F, 3);
    }
    sfxsource_setVolume(arg0->unk5F, 22000);
    sfxsource_setPitch(arg0->unk5F, 1.0f);
    sfxsource_runCommandList(arg0->unk5F, arg0->position, sfx);
    func_800C3BDC(arg0->unk5F);
}

void func_80801118_chbadjinjo(Actor* arg0)
{
    if (arg0->unk5F != 0) {
        if (!func_800C3D78(arg0->unk5F)) {
            sfxsource_freeSfxsourceByIndex(arg0->unk5F);
            arg0->unk5F = 0;
        }
    }
}
