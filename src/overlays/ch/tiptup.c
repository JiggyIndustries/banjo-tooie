#include "ch/tiptup.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ u8 unk10;
    /* 0x14 */ s32 unk14;
} TiptupData;

#define TIPTUP_DATA(a) ((TiptupData*)(a)->actorData)

void func_808004C4_chtiptup(Actor* arg0);
void func_80800534_chtiptup(Actor* arg0, s32 arg1, s32 arg2);
void func_80800578_chtiptup(Actor* arg0, s32 arg1, s32 arg2);
void func_80800614_chtiptup(f32 *arg0, f32 *arg1, s32 arg2, f32 arg3, s16 *arg4);
void func_80800694_chtiptup(Actor* arg0);
s32 func_80800774_chtiptup(Actor* arg0, s32 arg1, s32 arg2);
void func_808007CC_chtiptup(Actor* arg0);
void func_80800808_chtiptup(Actor* arg0, s32 arg1, s32 arg2);
void func_808008B4_chtiptup(Actor* arg0, s32 arg1, s32 arg2);
void func_80800934_chtiptup(Actor* arg0, s32 arg1, s32 arg2);
void func_80800E2C_chtiptup(Actor* arg0);
void func_80800E9C_chtiptup(Actor* arg0);

void func_80800024_chtiptup(Actor* arg0);
void func_808002C8_chtiptup(Actor* arg0);
void func_80800200_chtiptup(Actor* arg0);
s32 func_808002F4_chtiptup(Actor* arg0, s32 arg1, s32 arg2);
void func_808009B4_chtiptup(Actor *actor);
void func_80800C70_chtiptup(Actor* arg0);
s32 func_80800D78_chtiptup(Actor* arg0, s32 arg1, s32 arg2);
void func_80800FE8_chtiptup(Actor* arg0);
void func_808010CC_chtiptup(Actor* arg0);
s32 func_80801180_chtiptup(Actor* arg0, s32 arg1, s32 arg2);

subaddiedialog_UnkStruct1 D_80801360_chtiptup[7] = {{1, ASSET_FF6_DIALOG_TIPTUP_FIRST_MEET, 1, 0}, {1, -1, 2, 0}, {0x200, ASSET_104D_DIALOG_TIPTUP_MEET_AS_BANJO, 1, 0}, {0x200, -2, 2, 0}, {0x400,
    ASSET_104E_DIALOG_TIPTUP_MEET_AS_KAZOOIE, 1, 0}, {0x400, -3, 2, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
f32 D_80801398_chtiptup[4] = {2.2e+02f, 2e+02f, 1.4e+02f, 8e+01f};
ActorAnimation D_808013A8_chtiptup[7] = {
    {0.0f, 0, 0},
    {6.7f, ASSET_18A_ANIM_TIPTUP_IDLE, 1},
    {6.7f, ASSET_18A_ANIM_TIPTUP_IDLE, 1},
    {4.5f, ASSET_189_ANIM_TIPTUP_UNKNOWN_SHARED, 1},
    {1.25f, ASSET_188_ANIM_TIPTUP_UNKNOWN, 2},
    {1.0f, ASSET_187_ANIM_TIPTUP_WALK, 257},
    {4.5f, ASSET_189_ANIM_TIPTUP_UNKNOWN_SHARED, 1},
};
ActorAnimation D_808013E0_chtiptup[8] = {
    {0.0f, 0, 0},
    {7.18f, ASSET_184_ANIM_TIPTUP_BABY_HATCH, 68},
    {7.18f, ASSET_184_ANIM_TIPTUP_BABY_HATCH, 2},
    {2.0f, ASSET_185_ANIM_TIPTUP_BABY_UPSIDE_DOWN, 1},
    {0.8f, ASSET_186_ANIM_TIPTUP_BABY_FLIP_UPRIGHT, 2},
    {0.67f, ASSET_18B_ANIM_TIPTUP_BABY_WALK, 1},
    {7.18f, ASSET_184_ANIM_TIPTUP_BABY_HATCH, 2},
    {2.0f, ASSET_185_ANIM_TIPTUP_BABY_UPSIDE_DOWN, 1},
};
ActorAnimation D_80801420_chtiptup[5] = {{0.0f, 0, 0}, {7.18f, ASSET_183_ANIM_TIPTUP_EGG_HATCH, 68}, {7.18f, ASSET_183_ANIM_TIPTUP_EGG_HATCH, 2}, {7.18f, ASSET_183_ANIM_TIPTUP_EGG_HATCH, 132}, {7.18f, ASSET_183_ANIM_TIPTUP_EGG_HATCH, 2}};
ActorData D_80801448_chtiptup = {MARKER_2B9_TIPTUP, PROP_358_TIPTUP, ASSET_6C8_MODEL_TIPTUP, 1, D_808013A8_chtiptup, func_80102EC0, func_80800024_chtiptup,
    actor_draw, 0x5DC, 0, 1.6f, 0, 0, {{4, 256}}, func_808002C8_chtiptup, NULL,
    0, 0, func_80800200_chtiptup, actor_new, {{-31232, 17426}}, func_808002F4_chtiptup,
    NULL};
ActorData D_80801490_chtiptup = {MARKER_2BA_TIPTUP_BABY, PROP_359_TIPTUP_BABY, ASSET_6C7_MODEL_TIPTUP_BABY, 1, D_808013E0_chtiptup, func_80102EC0, func_808009B4_chtiptup,
    actor_draw, 0x5DC, 0, 0.0f, 0, 0, {{4, 320}}, NULL, func_80108ED0, 0, 0, func_80800C70_chtiptup,
    actor_new, {{-31744, 1042}}, func_80800D78_chtiptup, NULL};
ActorData D_808014D8_chtiptup = {MARKER_2BB_TIPTUP_EGG, PROP_35A_TIPTUP_EGG, ASSET_6C6_MODEL_TIPTUP_EGG, 1, D_80801420_chtiptup, func_80800FE8_chtiptup, func_80800FE8_chtiptup,
    actor_draw, 0x5DC, 0, 0.0f, 0, 0, {{4, 104}}, NULL, func_80108ED0, 0, 0, func_808010CC_chtiptup,
    actor_new, {{-32256, 9232}}, func_80801180_chtiptup, NULL};
s16 D_80801520_chtiptup[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 22, 16000, 0, 0};
s16 D_8080152C_chtiptup[16] = {11, 20, 20, 0, 0, 45, 200, 250, 30, -5, -5, 27, 200, 300, 0, 0};
s16 D_8080154C_chtiptup[6] = {19, SFX_410_BIGBUTT_SLIDE, 22, 28000, 0, 0};
s16 D_80801558_chtiptup[8] = {19, SFX_612_UNKNOWN, 13, 358, 384, 22, 28000, 0};
s16 D_80801568_chtiptup[4] = {32, -7968, -8000, 0};
subaddiedialog_UnkStruct2 D_80801570_chtiptup = {FLAG_0BC_DIALOG_JRL_TIPTUP, 0, 0x15E, ZOOMBOX_SPRITE_54_TIPTUP, 0, 0xC, 6, 0x32, 2};
s16 D_80801580_chtiptup[24] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 32, 24646, 7880, 22, 8, 34, 102, 128, 153, 204, 21, 51, 153, 43, 153, 204, 13, 20, 45,
    50, 100, 0
};
s16 D_808015B0_chtiptup[8] = {19, SFX_626_UNKNOWN, 13, 192, 217, 22, 18000, 0};
s16 D_808015C0_chtiptup[6] = {19, SFX_4D7_BOVINA_TALK_2, 13, 358, 384, 0};
s16 D_808015CC_chtiptup[8] = {19, SFX_449_BANJO_HEADSCRATCH, 22, 10000, 13, 243, 268, 0};
f32 D_808015DC_chtiptup[4] = {0.06f, 0.1f, 0.14f, -1.0f};
s16 D_808015EC_chtiptup[10] = {774, 19, SFX_62F_TIPTUP_UNKNOWN, 13, 243, 268, 24, 17, 0, 0};
f32 D_80801600_chtiptup[8] = {0.06f, 0.13f, 0.21f, 0.3f, 0.4f, 0.48f, 0.56f, -1.0f};
s16 D_80801620_chtiptup[6] = {19, SFX_532_PAWNO_SELL, 13, 371, 396, 0};
s16 D_8080162C_chtiptup[6] = {19, SFX_43A_BANJO_HUIII, 10, 381, 2, 0};
s16 D_80801638_chtiptup[6] = {19, SFX_61F_UNKNOWN, 10, 230, 0, 0};
Vec2f D_80801644_chtiptup[3] = {{0.0f, 0.0f}, {0.2f, 1.0f}, {0.45f, 0.0f}};
s16 D_8080165C_chtiptup[6] = {19, SFX_41D_PULLING_NOISE, 10, 307, 2, 0};
s16 D_80801668_chtiptup[6] = {19, SFX_561_EGG_HATCH, 24, 2, 0, 0};
s16 D_80801674_chtiptup[4] = {19, SFX_44A_WALKING_NOISE_1, 2, 0};
f32 D_8080167C_chtiptup[5] = {0.48f, 0.5f, 0.85f, 0.88f, -1.0f};
s16 D_80801690_chtiptup[8] = {19, SFX_41B_RUSTLING_NOISE, 13, 179, 204, 22, 16000, 0};
s16 D_808016A0_chtiptup[6] = {19, SFX_63B_TIPTUP_BABY_WALK, 13, 243, 268, 0};
s16 D_808016AC_chtiptup[10] = {12, 0, 45, 100, 150, 0, 0, 0, 0, 0};

ActorData* chtiptup_entrypoint_0(void)
{
    return &D_80801448_chtiptup;
}
ActorData* chtiptup_entrypoint_1(void)
{
    return &D_80801490_chtiptup;
}
ActorData* chtiptup_entrypoint_2(void)
{
    return &D_808014D8_chtiptup;
}
void func_80800024_chtiptup(Actor* arg0)
{
    s16 *particles;
    f32 pos[3];

    _sudeflect_entrypoint_1(arg0->position, 250.0f, 0.0f, 70.0f, 0xE);
    func_80800694_chtiptup(arg0);
    switch (arg0->unk70_10) {
        case 1:
            func_808004C4_chtiptup(arg0);
            break;
        case 4:
            if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801520_chtiptup, 0.7f)) {
                func_80800614_chtiptup(arg0->position, arg0->position, 8, 1.5f, D_8080152C_chtiptup);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 5);
                _subaddieDll_entrypoint_4(arg0, 1);
            }
            break;
        case 5:
            if (!func_80105A5C(arg0) && timer_reachedZeroRepeating(&arg0->unk58, 2.4f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801558_chtiptup);
            }
            if (!globalTimer_getTimeMasked(3)) {
                particles = (func_80105AE8(arg0) < 0.45f) ? NULL : D_80801568_chtiptup;
                ml_vec3f_copy(pos, arg0->position);
                ml_translateAngleDist(pos, arg0->rotation[1], 50.0f);
                pos[1] -= 40.0f;
                func_80800614_chtiptup(arg0->position, pos, 3, 1.0f, particles);
            }
            func_80105834(arg0);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, !func_80105A5C(arg0), D_8080154C_chtiptup);
            break;
    }
}

void func_80800200_chtiptup(Actor* arg0)
{
    Actor* found;

    if (collectable_isSpawned(JIGGY_20_JRL_TIPTUP, TYPE_1_JIGGY) && !_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
        return;
    }
    arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
    _subaddiesect_entrypoint_2(arg0, arg0->unk6C_0, 0);
    found = _subaddiefind_entrypoint_2(PROP_359_TIPTUP_BABY, NULL);
    if (found != NULL) {
        arg0->unk3C = found->unk0;
    }
    func_80105A9C(arg0, 400.0f);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 6);
    }
}

void func_808002C8_chtiptup(Actor* arg0)
{
    TIPTUP_DATA(arg0)->unk10 = _subaddieaudioloop_entrypoint_3(TIPTUP_DATA(arg0)->unk10);
}

s32 func_808002F4_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 id;
    s32 flag;
    s16* temp = (s16*)&arg2;

    switch (arg1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800578_chtiptup(arg0, temp[0], temp[1]);
            break;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_80800534_chtiptup(arg0, temp[0], temp[1]);
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80801398_chtiptup, arg0->scale);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80800774_chtiptup(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 4) {
                func_808007CC_chtiptup(arg0);
                actorMarker_mark_delete(arg0->unk3C);
                actor_mark_delete(arg0);
                return 4;
            }
            return 3;
        case EVENT_95_ACTOR_SPAWNED:
            TIPTUP_DATA(arg0)->unk10 = 0;
            break;
        case EVENT_B8_GET_DIALOG_ID:
            id = arg2 & 0xFFFF;
            flag = flag_getValue(FLAG_0BD_JRL_TIPTUPS_EGG_HATCHED);
            switch (id) {
                case 1:
                    return flag ? 0xFF8 : 0xFF7;
                case 2:
                    return flag ? 0xFF8 : 0x104F;
                case 3:
                    return flag ? 0xFF8 : 0xFF7;
            }
        default:
            return 0;
        case EVENT_29_MODEL_LOADED:
        case EVENT_2A_MODEL_UNLOADED:
            break;
    }
    return 1;
}

void func_808004C4_chtiptup(Actor* arg0)
{
    s32 dialog;

    if ((dialog = _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80801570_chtiptup, D_80801360_chtiptup, 7))) {
        if (_subaddiedialog_entrypoint_9(arg0, dialog, D_80801360_chtiptup, 7) != 3) {
            func_80800808_chtiptup(arg0, 2, 0);
        }
    }
}

void func_80800534_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    func_80800934_chtiptup(arg0, 0x40, 0);
    collectable_spawnItem(JIGGY_20_JRL_TIPTUP, TYPE_1_JIGGY, NULL, 0, NULL);
}

void func_80800578_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == ASSET_FFA_DIALOG_TIPTUP_BABY_RIGHTED) {
        func_800F82D4(character_getActiveIndex(), 0);
        func_80102424(arg0, 4);
        func_808008B4_chtiptup(arg0, 4, 0x30);
        return;
    }
    if (TIPTUP_DATA(arg0)->unk14 != 0) {
        func_808007CC_chtiptup(arg0);
    }
    func_80102424(arg0, flag_getValue(FLAG_0BE_JRL_TIPTUPS_BABY_RIGHTED) ? 3 : 1);
}

void func_80800614_chtiptup(f32 *arg0, f32 *arg1, s32 arg2, f32 arg3, s16 *arg4)
{
    Emitter *id;

    id = func_800B53A4(arg2);
    func_800BABB8(id, arg0, arg1, arg3, D_80801580_chtiptup);
    if (arg4 != NULL) {
        func_800BABB8(id, arg0, arg1, arg3, arg4);
    }
    func_800BA22C(id, arg2);
}

void func_80800694_chtiptup(Actor* arg0)
{
    switch (func_801022E4(arg0)) {
        case 0x18A:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808015B0_chtiptup, 0.7f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808015C0_chtiptup, 0.35f);
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808015CC_chtiptup, D_808015DC_chtiptup);
            break;
        case 0x189:
            if (func_80101E4C(arg0, D_80801600_chtiptup)) {
                if (TIPTUP_DATA(arg0)->unk10 == 0) {
                    TIPTUP_DATA(arg0)->unk10 = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
                }
                sfxsource_runCommandList(TIPTUP_DATA(arg0)->unk10, arg0->position, D_808015EC_chtiptup);
            }
            break;
    }
}

s32 func_80800774_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0) {
        if (TIPTUP_DATA(arg0)->unk14 != 2) {
            func_80800808_chtiptup(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_808007CC_chtiptup(Actor* arg0)
{
    if (TIPTUP_DATA(arg0)->unk14 != 0) {
        _capod_entrypoint_3(0);
        TIPTUP_DATA(arg0)->unk14 = 0;
    }
}

void func_80800808_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (TIPTUP_DATA(arg0)->unk14) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x16, 0);
        case 1:
        case 3:
            _capod_entrypoint_8(1);
            TIPTUP_DATA(arg0)->unk14 = 2;
            _gcdialogcamera_entrypoint_3(D_80801398_chtiptup, arg0->scale);
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_5(arg0->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            return;
    }
}

void func_808008B4_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (TIPTUP_DATA(arg0)->unk14) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x16, arg2);
        case 2:
        case 3:
            TIPTUP_DATA(arg0)->unk14 = 1;
        case 1:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            return;
    }
}

void func_80800934_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (TIPTUP_DATA(arg0)->unk14) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x16, arg2);
        case 1:
        case 2:
            TIPTUP_DATA(arg0)->unk14 = 3;
        case 3:
            _capod_entrypoint_20(arg0->unk0, arg1, arg2);
            return;
    }
}

void func_808009B4_chtiptup(Actor *actor)
{
    Actor *partner;
    Actor *partner_b;

    if (_subaddieskeleton_entrypoint_3(actor->unk0, 4, TIPTUP_DATA(actor)->unk0)) {
        _chbadshad_entrypoint_1(actor, TIPTUP_DATA(actor)->unk0, 0.8f);
    }

    switch (actor->unk70_10) {
        case 1:
            return;
        case 2:
            func_80800E2C_chtiptup(actor);
            if (func_80101DDC(actor)) {
                func_80102424(actor, 3);
                actor_enableCollision(actor);
                partner = actorList_getFromMarker(actor->unk3C);
                func_800F82D4(character_getActiveIndex(), 0);
                _subaddiedialog_entrypoint_11(partner->unk0, ASSET_FF9_DIALOG_TIPTUP_EGG_HATCHED, 0xC, partner->position, ZOOMBOX_SPRITE_54_TIPTUP);
            }
            break;
        case 3:
        case 7:
            if (func_80101E14(actor, 0.2f)) {
                actor->unk64_19 = (actor->unk64_19 ^ 1) & 1;
                if (actor->unk64_19) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80801620_chtiptup);
                }
            }
            break;
        case 4:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_8080162C_chtiptup, 0.4f);
            if (func_80101DDC(actor)) {
                func_80102424(actor, 5);
                _subaddieDll_entrypoint_4(actor, 1);
                flag_setValueTrue(FLAG_0BE_JRL_TIPTUPS_BABY_RIGHTED);
                partner_b = actorList_getFromMarker(actor->unk3C);
                func_80102424(partner_b, 3);
                _subaddieaudioquick_entrypoint_2(partner_b, partner_b->position, D_80801638_chtiptup);
                func_80800808_chtiptup(partner_b, 3, 1);
                _subaddiedialog_entrypoint_11(partner_b->unk0, ASSET_FFA_DIALOG_TIPTUP_BABY_RIGHTED, 0x46, partner_b->position, ZOOMBOX_SPRITE_54_TIPTUP);
                _subaddieDll_entrypoint_4(partner_b, 1);
            }
            break;
        case 5:
            func_80800E9C_chtiptup(actor);
            func_80105A9C(actor,
                          func_800F3780(func_80101F24(actor), D_80801644_chtiptup, 3) * 200.0f);
            func_80105854(actor);
            break;
        case 6:
            func_80800E2C_chtiptup(actor);
            if (func_80101DDC(actor)) {
                func_80102424(actor, 7);
            }
    }

    if (func_800F52B8(character_getActiveIndex(), actor->unk0) != 1) {
        func_800F4F34(character_getActiveIndex(), TIPTUP_DATA(actor)->unk0, 0.0f, 30.0f);
    }
}

void func_80800C70_chtiptup(Actor* arg0)
{
    if (flag_getValue(FLAG_0BE_JRL_TIPTUPS_BABY_RIGHTED) && !_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
        return;
    }
    arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
    _subaddiesect_entrypoint_2(arg0, arg0->unk6C_0, 0);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 6);
    } else if (flag_getValue(FLAG_0BD_JRL_TIPTUPS_EGG_HATCHED)) {
        func_80102424(arg0, 3);
        actor_enableCollision(arg0);
    } else {
        func_80102424(arg0, 1);
        func_80103110(arg0, 0);
        arg0->unk64_16 = FALSE;
    }
    func_80105BAC(arg0);
    arg0->unk94_16 = TRUE;
}

s32 func_80800D78_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* tiptup;

    switch (arg1) {
        case EVENT_40_ACTOR_KILLED:
            func_800F8300(character_getActiveIndex(), 2, arg0->position);
            actor_disableCollision(arg0);
            func_80102424(arg0, 4);
            _subaddieDll_entrypoint_4(arg0, 1);
            func_800FC660(0xE);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            tiptup = _subaddiefind_entrypoint_2(PROP_358_TIPTUP, NULL);
            if (tiptup != NULL) {
                arg0->unk3C = tiptup->unk0;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800E2C_chtiptup(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, TIPTUP_DATA(arg0)->unk0, D_8080165C_chtiptup, 0.02f);
    _subaddieaudioquick_entrypoint_3(arg0, TIPTUP_DATA(arg0)->unk0, D_80801668_chtiptup, 0.14f);
    _subaddieaudioquick_entrypoint_4(arg0, TIPTUP_DATA(arg0)->unk0, D_80801674_chtiptup, D_8080167C_chtiptup);
}

void func_80800E9C_chtiptup(Actor* arg0)
{
    f32 pos[3];
    f32 left[3];
    f32 right[3];

    if (timer_reachedZeroRepeating(&arg0->unk58, 2.2f)) {
        _subaddieaudioquick_entrypoint_2(arg0, TIPTUP_DATA(arg0)->unk0, D_808016A0_chtiptup);
    }
    if (_subaddieaudioquick_entrypoint_3(arg0, TIPTUP_DATA(arg0)->unk0, D_80801690_chtiptup, 0.1f)) {
        ml_vec3f_assign_value(pos, TIPTUP_DATA(arg0)->unk0[0], arg0->position[1], TIPTUP_DATA(arg0)->unk0[2]);
        ml_vec3f_assign_value(left, TIPTUP_DATA(arg0)->unk0[0], arg0->position[1], TIPTUP_DATA(arg0)->unk0[2]);
        ml_vec3f_assign_value(right, TIPTUP_DATA(arg0)->unk0[0], arg0->position[1], TIPTUP_DATA(arg0)->unk0[2]);
        ml_translateAngleDist(pos, arg0->rotation[1], 20.0f);
        ml_translateAngleDist(left, arg0->rotation[1] + 70.0f, 10.0f);
        ml_translateAngleDist(right, arg0->rotation[1] - 70.0f, 10.0f);
        pos[1] -= 10.0f;
        func_80800614_chtiptup(left, pos, 1, 0.5f, D_808016AC_chtiptup);
        func_80800614_chtiptup(right, pos, 1, 0.5f, D_808016AC_chtiptup);
    }
}

void func_80800FE8_chtiptup(Actor* arg0)
{
    s32 id;

    if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, TIPTUP_DATA(arg0)->unk0)) {
        _chbadshad_entrypoint_1(arg0, TIPTUP_DATA(arg0)->unk0, 1.0f);
    }
    switch (arg0->unk70_10) {
        case 1:
            if ((id = _marker_getCharacterOnTop(arg0->unk0)) != -1) {
                func_800F7BC8(id, 0x53, arg0->unk0);
            }
            break;
        case 2:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 3);
                flag_setValueTrue(FLAG_0BD_JRL_TIPTUPS_EGG_HATCHED);
            }
            break;
        case 3:
            func_800F4F34(character_getActiveIndex(), TIPTUP_DATA(arg0)->unk0, 30.0f, 80.0f);
            break;
    }
}

void func_808010CC_chtiptup(Actor* arg0)
{
    arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
    _subaddiesect_entrypoint_2(arg0, arg0->unk6C_0, 0);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 4);
    } else if (flag_getValue(FLAG_0BD_JRL_TIPTUPS_EGG_HATCHED)) {
        actor_disableCollision(arg0);
        func_80102424(arg0, 3);
    } else {
        func_8010A63C(arg0);
        func_80102424(arg0, 1);
    }
}

s32 func_80801180_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* linked;
    Actor* tiptup;
    f32 pos[3];
    Actor* found;
    Actor* actor;

    switch (arg1) {
        case EVENT_18_HATCH:
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1] + 40.0f, 150.0f);
            func_800F77E8(character_getActiveIndex(), pos);
            func_800F8300(character_getActiveIndex(), 2, arg0->position);
            func_80102424(arg0, 2);
            actor_disableCollision(arg0);
            linked = actorList_getFromMarker(arg0->unk3C);
            tiptup = actorList_getFromMarker(linked->unk3C);
            func_8010A624(arg0);
            func_80102424(linked, 2);
            func_80103110(linked, 1);
            linked->unk64_16 = TRUE;
            flag_setValueTrue(FLAG_0BC_DIALOG_JRL_TIPTUP);
            func_808008B4_chtiptup(tiptup, 0xB, 0x820);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            found = _subaddiefind_entrypoint_2(PROP_359_TIPTUP_BABY, NULL);
            if (found != NULL) {
                arg0->unk3C = found->unk0;
            } else {
                arg0->unk3C = NULL;
            }
            break;
        case EVENT_40_ACTOR_KILLED:
            actor = _subaddiefind_entrypoint_2(PROP_358_TIPTUP, NULL);
            if (actor != NULL && actor->unk70_10 == 1) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1045_DIALOG_TIPTUP_EGG_ATTACKED, 0xE, actor->position, ZOOMBOX_SPRITE_54_TIPTUP);
                func_80102424(actor, 2);
            }
            break;
        default:
            return 0;
    }
    return 1;
}
