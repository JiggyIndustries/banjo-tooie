#include "ch/floaty.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} FloatyData;

#define FLOATY_DATA(a) ((FloatyData*)(a)->actorData)

void func_808006AC_chfloaty(Actor*, s32);
f32 func_80800B68_chfloaty(Actor*);
void func_80800BD8_chfloaty(Actor*, s32);
void func_80800CA0_chfloaty(Actor*);

void func_8080007C_chfloaty(Actor* this, s32 arg1);
s32 func_8080090C_chfloaty(Actor *actor, s32 msg, s32 msg_arg);
s32 func_8080000C_chfloaty(s32 arg0, f32 *arg1, f32 *arg2);
void func_80800020_chfloaty(s32 arg0, f32 *arg1, f32 arg2, s32 arg3);
void func_80800118_chfloaty(Actor* this);
void func_80800C4C_chfloaty(Actor* this);
#ifdef AVOID_UB
#define func_801015D0_raw actor_predrawMethod
#else
// actor_predrawMethod, declared void for this file's calls.
void func_801015D0_raw(Actor *);
#endif

TaxiCallbacks D_80800E00_chfloaty = {func_8080000C_chfloaty, func_80800020_chfloaty};
ActorAnimation D_80800E08_chfloaty[7] = {
    {0.0f, 0, 0},
    {5.5f, ASSET_1D4_ANIM_EGG_IDLE, 9},
    {0.96f, ASSET_1D5_ANIM_EGG_HATCH, 74},
    {1.8f, ASSET_426_ANIM_FLOATUS_IDLE, 9},
    {1.8f, ASSET_426_ANIM_FLOATUS_IDLE, 9},
    {1.8f, ASSET_426_ANIM_FLOATUS_IDLE, 9},
    {1.8f, ASSET_426_ANIM_FLOATUS_IDLE, 9},
};
s16 D_80800E40_chfloaty[34] = {
    29, 2534, 27, 200, 350, 22, 4096, 44, 0, 0, 0, 0, 100, 0, 14, 0, 70, 39, 0, 100, 0, 200, 34, 128,
    25, 102, 153, 21, 15, 204, 43, 256, 256, 0
};
f32 D_80800E84_chfloaty[3][3] = {{4.5e+02f, 828.0f, -7.5e+02f}, {-4.75e+03f, 5538.0f, -3.23e+03f}, {3.8e+03f, 7e+03f, 2.24e+03f}};
s16 D_80800EA8_chfloaty[36] = {
    29, ASSET_9E6_SPRITE_BROWN_SPARKLE, 27, -700, 300, 45, 100, 200, 13, 30, 22, 4098, 39, 0, 100, 0, 200, 34, 0, 0, 76, 153,
    21, 51, 179, 43, 192, 256, 4, 153, 7, 3, 49, -10, -10, 0
};
ActorData D_80800EF0_chfloaty = {MARKER_158_GENERIC, PROP_486_FLOATY, ASSET_924_MODEL_FLOATUS, 1, D_80800E08_chfloaty, func_80800118_chfloaty, func_80105834,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 1.0f, 0, 0, {{128, 292}}, func_80800C4C_chfloaty, func_80108ED0,
    0, 0, NULL, actor_new, {{-31232, 16384}}, func_8080090C_chfloaty, NULL};

TaxiCallbacks *chfloaty_entrypoint_0(void)
{
    return &D_80800E00_chfloaty;
}

s32 func_8080000C_chfloaty(s32 arg0, f32 *arg1, f32 *arg2)
{
    return TRUE;
}

void func_80800020_chfloaty(s32 arg0, f32 *arg1, f32 arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_6((void (*)()) _subaddietaxi_entrypoint_16, *(s32*)&arg0, *(s32*)&arg1[0], *(s32*)&arg1[1], *(s32*)&arg1[2], *(s32*)&arg2, arg3);
}

void func_8080007C_chfloaty(Actor* this, s32 arg1)
{
    func_80102FDC(this, 1.0f);
    switch (func_800CB3E0(arg1)) {
        case 1:
            func_808006AC_chfloaty(this, flag_getValue(this->unk74_7 - 0x32 + FLAG_352_CCL_FLOATUS_1_HATCHED) ? 4 : 1);
            break;
        case 3:
        case 4:
        case 6:
            func_808006AC_chfloaty(this, 6);
            break;
    }
}

void func_80800118_chfloaty(Actor* this)
{
    s32 temp;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    Unkfunc_800E0960_1 *model;
    f32 sp38;

    switch (this->unk70_10) {
        case 1:
            temp = _marker_getCharacterOnTop(this->unk0);
            if (temp != -1) {
                func_800F7BC8(temp, 0x53, this->unk0);
            }
            break;
        case 2:
            if (func_80101E14(this, 0.47f)) {
                actor_queueSpawnCall(this, 0);
                sfx_playFadeShorthand(0x7FFB5800 + SFX_561_EGG_HATCH, this->position, 0x4B000FA);
            }
            if (func_80101DDC(this)) {
                actorMarker_mark_delete(this->unk0);
            }
            break;
        case 3:
            if (timer_reachedZero_dupe(&this->unk50)) {
                if (!flag_getValue(FLAG_340_DIALOG_CCL_FLOATUS_FLOATIUM)) {
                    flag_setValueTrue(FLAG_340_DIALOG_CCL_FLOATUS_FLOATIUM);
                    _subaddiedialog_entrypoint_11(this->unk0, ASSET_1431_DIALOG_FLOATUS_FLOATIUM_MEET, 0xE, this->position, ZOOMBOX_SPRITE_6F_JAMJARS);
                }
                func_808006AC_chfloaty(this, 4);
            } else {
                sp48 = ml_map_f(this->unk50, 1.5f, 0.0f, 0.01f, 1.0f);
                sp44 = ml_map_f(this->unk50, 1.5f, 0.75f, 0.0f, 1.0f);
                sp40 = ml_map_f(this->unk50, 0.75f, 0.0f, 0.0f, 1.0f);
                sp48 = mlAbsF(ml_sin_deg(sp48 * 720.0f) * 0.25f) + sp48;
                sp38 = ml_sin_deg(sp44 * 180.0f);
                sp44 = mlAbsF(sp38 + sp38) + sp44;
                sp38 = ml_sin_deg(sp40 * 180.0f);
                sp40 = mlAbsF(sp38 + sp38) + sp40;
                model = func_8010262C(this->unk0, 8);
                if (model != NULL) {
                    func_800E0B8C(model, 0x2A, -1.0f, sp44, sp44, sp44);
                    func_800E0B8C(model, 0x2D, -1.0f, sp40, sp40, sp40);
                    func_800E0B8C(model, 0x30, -1.0f, sp44, sp44, sp44);
                    func_800E0B8C(model, 0x33, -1.0f, sp40, sp40, sp40);
                    func_800E0B8C(model, 0x39, -1.0f, sp44, sp44, sp44);
                    func_800E0B8C(model, 0x3C, -1.0f, sp40, sp40, sp40);
                    func_800E0B8C(model, 0x3F, -1.0f, sp44, sp44, sp44);
                    func_800E0B8C(model, 0x36, -1.0f, sp40, sp40, sp40);
                }
                this->scale = sp48;
            }
            func_80800BD8_chfloaty(this, 1);
            func_8010C964(this);
            break;
        case 4:
            if (character_includedInTransformMask(character_getActiveIndex(), 0xA)) {
                if (!flag_getValue(FLAG2_6DD_DIALOG_CCL_FLOATUS_FLOATIUM_TALK_1) && _subaddiedialog_entrypoint_4(this->position, 500, 0)) {
                    flag_setValueTrue(FLAG2_6DD_DIALOG_CCL_FLOATUS_FLOATIUM_TALK_1);
                    _subaddiedialog_entrypoint_11(this->unk0, ASSET_1432_DIALOG_FLOATUS_FLOATIUM_TALK_1, 0xE, this->position, ZOOMBOX_SPRITE_6F_JAMJARS);
                }
            } else {
                if (!flag_getValue(FLAG2_6DE_DIALOG_CCL_FLOATUS_FLOATIUM_TALK_2) && _subaddiedialog_entrypoint_4(this->position, 500, 0)) {
                    flag_setValueTrue(FLAG2_6DE_DIALOG_CCL_FLOATUS_FLOATIUM_TALK_2);
                    _subaddiedialog_entrypoint_11(this->unk0, ASSET_1433_DIALOG_FLOATUS_FLOATIUM_TALK_2, 0xE, this->position, ZOOMBOX_SPRITE_6F_JAMJARS);
                }
            }
            this->unk54 = func_8010CD28(this);
            func_80102BAC(this, 0.1f, 0.5f, 8.0f);
            func_8010C964(this);
            func_80800BD8_chfloaty(this, 1);
            break;
        case 6:
            if (timer_reachedZero_dupe(&FLOATY_DATA(this)->unkC)) {
                _subaddieDll_entrypoint_4(this, 0);
                _subaddietaxi_entrypoint_5(this, this->unk74_7 - 0x25);
                func_808006AC_chfloaty(this, 4);
            } else if (7.0f <= FLOATY_DATA(this)->unkC) {
                sp38 = func_800F12D4(FLOATY_DATA(this)->unkC, 8.0f, 7.0f, 0.0f, 1.0f);
                this->scale = sp38 / 2.0f + 0.5f;
                ml_vec3f_interpolate(this->position, FLOATY_DATA(this)->unk10, FLOATY_DATA(this)->unk0, sp38);
                this->position[1] += ml_sin_deg(sp38 * 180.0f) * 100.0f;
            }
            if (FLOATY_DATA(this)->unkC < 1.0f) {
                this->alpha = (s32)func_800F12D4(FLOATY_DATA(this)->unkC, 1.0f, 0.0f, 255.0f, 0.0f);
            }
            func_8010C964(this);
            func_80800BD8_chfloaty(this, 1);
            break;
    }
}

void func_808006AC_chfloaty(Actor* this, s32 state)
{
    switch (state) {
        case 1:
            func_8010A63C(this);
            func_80103140(this, ASSET_923_MODEL_FLOATUS_EGG, this->unk0->unk16);
            func_80102FDC(this, 1.0f);
            func_8010A63C(this);
            break;
        case 2:
            flag_setValueTrue(this->unk74_7 - 0x32 + FLAG_352_CCL_FLOATUS_1_HATCHED);
            func_8010A624(this);
            actor_disableCollision(this);
            func_800F77E8(character_getActiveIndex(), D_80800E84_chfloaty[this->unk74_7 - 0x32]);
            break;
        case 3:
            func_80104580(this);
            this->unk50 = 1.5f;
            func_80103140(this, ASSET_924_MODEL_FLOATUS, this->unk0->unk16);
            this->rotation[1] = func_8010CD28(this);
            func_80800BD8_chfloaty(this, 0xA);
            this->position[1] = func_800C6920(this->position, 1000.0f, -1000.0f, 0) + 100.0f;
            break;
        case 4:
            func_80104580(this);
            func_8010A624(this);
            func_80103140(this, ASSET_924_MODEL_FLOATUS, this->unk0->unk16);
            func_80102FDC(this, 1.0f);
            this->position[1] = func_800C6920(this->position, 1000.0f, -1000.0f, 0) + 100.0f;
            break;
        case 5:
            func_800F7C0C(character_getActiveIndex(), 0x6E, func_80800B68_chfloaty(this));
            break;
        case 6:
            func_800CB698(this->unk74_7 - 0x25, 5);
            ml_vec3f_getVecFromYaw(FLOATY_DATA(this)->unk0, this->rotation[1], 300.0f);
            ml_vec3f_add(FLOATY_DATA(this)->unk0, this->position);
            FLOATY_DATA(this)->unk0[1] = func_800C6920(FLOATY_DATA(this)->unk0, 1000.0f, -1000.0f, 0) + 100.0f;
            ml_vec3f_copy(FLOATY_DATA(this)->unk10, this->position);
            FLOATY_DATA(this)->unkC = 8.0f;
            _subaddieDll_entrypoint_4(this, 1);
            break;
    }
    func_80102424(this, state);
}

s32 func_8080090C_chfloaty(Actor *actor, s32 msg, s32 msg_arg)
{
    Actor *spawned;
    switch (msg) {
        case EVENT_18_HATCH:
            if (actor->unk70_10 != 2)
                func_808006AC_chfloaty(actor, 2);
            return 1;
        case EVENT_44_TAXI_PASSENGER_SPAWNED:
            func_8080007C_chfloaty(actor, msg_arg);
            return 1;
        case EVENT_3E_ACTOR_TOUCHED:
            if (flag_getValue(actor->unk74_7 - 0x32 + FLAG_352_CCL_FLOATUS_1_HATCHED) &&
                _subaddietaxi_entrypoint_2(actor, actor->unk74_7 - 0x25))
                func_808006AC_chfloaty(actor, 5);
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_801015D0_raw(actor);
            switch (actor->unk70_10) {
                case 1:
                    modelRender_setAppendageVisibility(3, 1);
                    break;
                case 2:
                    modelRender_setAppendageVisibility(3, 2);
                    break;
            }
            return 1;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            spawned = func_80108528(PROP_486_FLOATY, actor->position, (s32) actor->rotation[1], &actor);
            func_808006AC_chfloaty(spawned, 3);
            spawned->unk74_7 = actor->unk74_7;
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            if (_subaddietaxi_entrypoint_13(actor, actor->unk74_7 - 0x25,
                                            _chfloaty_entrypoint_0, 1)) {
                func_80102FDC(actor, 1.0f);
                if (!flag_getValue(actor->unk74_7 - 0x32 + FLAG_352_CCL_FLOATUS_1_HATCHED))
                    func_808006AC_chfloaty(actor, 1);
                else
                    func_808006AC_chfloaty(actor, 4);
            } else if (actor->unk7A_5) {
                actorMarker_mark_delete(actor->unk0);
                return 1;
            }
            if (actor->unk0->unk14 == ASSET_924_MODEL_FLOATUS) {
                func_8010A3E8(actor, 0.5f);
                actor->unk0->unk20s = -80;
            }
            return 1;
        default:
            return 0;
    }
}

f32 func_80800B68_chfloaty(Actor* this)
{
    switch (this->unk74_7 - 0x32) {
        case 0:
            return 15.0f;
        case 1:
            return 15.0f;
        case 2:
            return 15.0f;
    }
    return 1000.0f;
}

void func_80800BD8_chfloaty(Actor* this, s32 arg1)
{
    Emitter *id;

    if (globalTimer_getTimeMasked(1)) {
        id = func_800B5BE4(0x1C);
        func_800BABB8(id, this->position, this->position, 1.0f, D_80800EA8_chfloaty);
        func_800BA22C(id, arg1);
    }
    func_80800CA0_chfloaty(this);
}

void func_80800C4C_chfloaty(Actor* this)
{
    if (this->unk64_19) {
        func_800FCAE0(0x1C, 0, 2000);
        func_800FCA90(0x1C);
        this->unk64_19 = FALSE;
    }
}

void func_80800CA0_chfloaty(Actor* this)
{
    f32 dist;

    dist = func_8010C710(this);
    if (250000.0f < dist) {
        if (this->unk64_19) {
            func_800FCAE0(0x1C, 0, 2000);
            func_800FCA90(0x1C);
            this->unk64_19 = FALSE;
        }
    } else if (this->unk64_19) {
        func_800FCAE0(0x1C, (s32)ml_map_f(dist, 0, 250000.0f, 22000.0f, 0.0f), 2000);
    } else if (!this->unk64_19) {
        coMusicPlayer_playMusicWeak(0x1C, (s32)ml_map_f(dist, 0.0f, 250000.0f, 22000.0f, 0.0f));
        this->unk64_19 = TRUE;
    }
}

ActorData* chfloaty_entrypoint_1(void)
{
    return &D_80800EF0_chfloaty;
}
