#include "ch/stonedartgunhead.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} StoneDartGunHeadData;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} StoneDartData;

#define GUNHEAD_DATA(a) ((StoneDartGunHeadData*)(a)->actorData)
#define DART_DATA(a) ((StoneDartData*)(a)->actorData)

void func_80800224_chstonedartgunhead(Actor*, s32);

void func_80800364_chstonedartgunhead(Actor* this);
void func_80800B6C_chstonedartgunhead(Actor* this, GraphicsBuffers *arg1);
void func_80800000_chstonedartgunhead(Actor* this);
s32 func_80800AA4_chstonedartgunhead(Actor* this, s32 msg, s32 arg2);
void func_80800C28_chstonedartgunhead(Actor* this);
void func_80800BE8_chstonedartgunhead(Actor* this);
s32 func_80800D50_chstonedartgunhead(Actor* this, s32 msg, s32 arg2);

ActorAnimation D_80800E20_chstonedartgunhead[11] = {
    {0.0f, 0, 0},
    {0.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 132},
    {3.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 146},
    {0.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 12},
    {1.0f, ASSET_1A1_ANIM_SPUT_SPUT_ATTACK, 66},
    {3.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 2},
    {0.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 2},
    {0.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 2},
    {0.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 2},
    {0.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 74},
    {0.0f, ASSET_1A2_ANIM_SPUT_SPUT_HIDE, 4},
};
s16 D_80800E78_chstonedartgunhead[4] = {19, SFX_4AC_SHOOT, 0, 0};
s16 D_80800E80_chstonedartgunhead[6] = {19, SFX_4BA_UNKNOWN, 13, 179, 180, 0};
s16 D_80800E8C_chstonedartgunhead[8] = {19, SFX_4BA_UNKNOWN, 22, 20000, 13, 153, 154, 0};
s16 D_80800E9C_chstonedartgunhead[8] = {19, SFX_4BA_UNKNOWN, 22, 15000, 13, 128, 129, 0};
s16 D_80800EAC_chstonedartgunhead[8] = {19, SFX_4AD_MOVE_LOOP, 22, 25000, 1, 250, 2700, 0};
s16 D_80800EBC_chstonedartgunhead[18] = {2064, 29, ASSET_668_MODEL_UNKNOWN, 20, 45, 800, 1000, 27, -1000, -800, 34, 179, 204, 179, 179, 12, 100, 0};
s16 D_80800EE0_chstonedartgunhead[24] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 1536, 2048, 34, 768, 768, 1664, 2048, 21, 0, 38, 25, 0, 7, 45, 350, 450, 32,
    -21846, -21761, 0, 0
};
ActorData D_80800F10_chstonedartgunhead = {MARKER_15B_SPUT_SPUT, PROP_113_SPUT_SPUT, ASSET_663_MODEL_SPUT_SPUT, 1, D_80800E20_chstonedartgunhead, func_80800364_chstonedartgunhead,
    func_80105834, func_80800B6C_chstonedartgunhead, 0x9C4, 0, 0.0f, 0, 0, {{16384,
    2210}}, NULL, func_80108ED0, 0, 0, func_80800000_chstonedartgunhead, actor_new,
    {{-32768, 8209}}, func_80800AA4_chstonedartgunhead, NULL};
s16 D_80800F58_chstonedartgunhead[36] = {
    22, 4, 29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 32, -8996, -9056, 34, 51, 102, 153, 204, 43, 76, 128, 21, 25, 76, 44, -50, 60,
    -50, 50, 100, 50, 10, -10, 0, -10, 10, 0, 10, 27, -20, 30, 0
};
s16 D_80800FA0_chstonedartgunhead[8] = {19, SFX_407_EGGSHELL_BREAKING, 22, 13000, 13, 435, 460, 0};
ActorData D_80800FB0_chstonedartgunhead = {MARKER_161_DART, PROP_123_SPUT_SPUT_DART, ASSET_664_MODEL_MT_DART, 1, NULL, func_80800C28_chstonedartgunhead, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 0, 0, func_80800BE8_chstonedartgunhead,
    actor_new, {{-32704, 0}}, func_80800D50_chstonedartgunhead, NULL};

void func_80800000_chstonedartgunhead(Actor* this)
{
    Prop* prop;
    f32 pos[3];

    _gccubesearch_entrypoint_13(pos, PROP_122_MT_POINT_UNKNOWN, this->position);
    GUNHEAD_DATA(this)->unk0 = ml_vec3f_horizontal_distance_zero_likely(this->position, pos);
    prop = _gccubesearch_entrypoint_1(PROP_122_MT_POINT_UNKNOWN, pos);
    GUNHEAD_DATA(this)->unk4 = _gspropctrl_entrypoint_12(prop) + 1.0f;
    GUNHEAD_DATA(this)->unk10 = _gspropctrl_entrypoint_13(prop);
    this->unk64_24 = TRUE;
    this->unk0->unk28_13 = TRUE;
}

void func_808000A8_chstonedartgunhead(Actor* this)
{
    f32 target[3];
    Actor* dart;

    dart = spawn_child_actor(PROP_123_SPUT_SPUT_DART, &this);
    dart->rotation[1] = this->rotation[1];
    DART_DATA(dart)->unkC = GUNHEAD_DATA(this)->unk10 * 0.125f * 30.0f;
    dart->position[1] += 104.0f * this->scale;
    func_8010D254(target);
    target[1] += 60.0f;
    dart->rotation[0] = ml_absNormalizeAngle_f(func_800F1828(dart->position, target));
    if (dart->rotation[0] > 10.0f) {
        dart->rotation[0] = 10.0f;
    } else if (dart->rotation[0] < -10.0f) {
        dart->rotation[0] = -10.0f;
    }
    _subaddieaudioquick_entrypoint_2(this, this->position, D_80800E78_chstonedartgunhead);
}

void func_808001B4_chstonedartgunhead(Actor* this)
{
    s32 yaw;

    yaw = this->rotation[1];
    this->rotation[1] = ml_normalizeAngle_f(GUNHEAD_DATA(this)->unk18 * GUNHEAD_DATA(this)->unk14 + ((Vec3f*)this->rotation)->pos.y);
    if (yaw != (s32)this->rotation[1]) {
        GUNHEAD_DATA(this)->unk1C = 0.2f;
    }
}

void func_80800224_chstonedartgunhead(Actor* this, s32 state)
{
    if (this->unk70_10 == 8) {
        _subaddieDll_entrypoint_4(this, 0);
    }
    func_80102424(this, state);
    switch (this->unk70_10) {
        case 4:
            this->unk58 = 0.75f;
            break;
        case 5:
            func_80101EE4(this, 0.856f);
            break;
        case 3:
            func_80101EE4(this, 0.856f);
            break;
        case 6:
            if (ml_getViewportYawWithOffset(this->rotation[1]) < 180.0f) {
                GUNHEAD_DATA(this)->unk14 = -1.0f;
            } else {
                GUNHEAD_DATA(this)->unk14 = 1.0f;
            }
            GUNHEAD_DATA(this)->unk18 = 20.0f;
            this->unk58 = 1.1599884f;
            _subaddieDll_entrypoint_4(this, 1);
            break;
        case 8:
            this->unk58 = 20.0f;
            break;
    }
}

void func_80800364_chstonedartgunhead(Actor* this)
{
    s32 yaw;
    f32 stick[2];
    f32 stick2[2];
    s32 yaw2;
    f32 volume;

    func_8010C820(this, 0x154, 100);
    this->unk0->unk28_13 = TRUE;
    switch (this->unk70_10) {
        case 1:
            if (func_8010CB0C(this->position, GUNHEAD_DATA(this)->unk0, 400, -400)) {
                func_80800224_chstonedartgunhead(this, 2);
            }
            break;
        case 2:
            if (func_80101E14(this, 0.856f)) {
                func_80800224_chstonedartgunhead(this, 3);
            }
            break;
        case 3:
            if (!func_8010CB0C(this->position, GUNHEAD_DATA(this)->unk0, 400, -400)) {
                func_80800224_chstonedartgunhead(this, 5);
                break;
            }
            yaw = this->rotation[1];
            if (this->unk64_29) {
                controller_copyJoystick(this->unk64_27, stick);
                this->unk54 = stick[0] * 4.0f + ((Vec3f*)this->rotation)->pos.y;
            } else {
                this->unk54 = func_8010CD28(this);
            }
            func_80102B2C(this, 4.0f);
            if (yaw != (s32)this->rotation[1]) {
                GUNHEAD_DATA(this)->unk1C = 0.2f;
            }
            if (this->unk64_29) {
                if (_subaddiejoy_entrypoint_6(this, 1) && this->unk58 <= 0.0f) {
                    func_80800224_chstonedartgunhead(this, 4);
                }
            } else if (this->unk58 <= 0.0f && func_80102CF4(this, 15.0f) && func_8010D248()) {
                GUNHEAD_DATA(this)->unk8 += 1.0f;
                if (GUNHEAD_DATA(this)->unk4 <= GUNHEAD_DATA(this)->unk8) {
                    GUNHEAD_DATA(this)->unk8 = 0.0f;
                    func_80800224_chstonedartgunhead(this, 4);
                }
            }
            break;
        case 4:
            _subaddieaudioquick_entrypoint_3(this, this->position, D_80800E80_chstonedartgunhead, 0.45f);
            _subaddieaudioquick_entrypoint_3(this, this->position, D_80800E8C_chstonedartgunhead, 0.7f);
            _subaddieaudioquick_entrypoint_3(this, this->position, D_80800E9C_chstonedartgunhead, 0.989f);
            if (this->unk64_29) {
                yaw2 = this->rotation[1];
                if (0.2f <= func_80101F24(this) && this->unk58 <= 0.0f && _subaddiejoy_entrypoint_6(this, 1)) {
                    func_80800224_chstonedartgunhead(this, 4);
                }
                controller_copyJoystick(this->unk64_27, stick2);
                this->unk54 = stick2[0] * 4.0f + ((Vec3f*)this->rotation)->pos.y;
                func_80102B2C(this, 4.0f);
                if (yaw2 != (s32)this->rotation[1]) {
                    GUNHEAD_DATA(this)->unk1C = 0.2f;
                }
            }
            if (func_80101E14(this, 0.999f)) {
                func_80800224_chstonedartgunhead(this, 3);
            } else if (func_80101E14(this, 0.052f)) {
                actor_queueSpawnCall(this, 0);
            }
            break;
        case 5:
            if (func_80101E14(this, 0.999f)) {
                func_80800224_chstonedartgunhead(this, 1);
            }
            break;
        case 6:
            this->unk0->unk28_13 = FALSE;
            func_808001B4_chstonedartgunhead(this);
            GUNHEAD_DATA(this)->unk18 += 7.4444447f;
            if (87.0f < GUNHEAD_DATA(this)->unk18) {
                GUNHEAD_DATA(this)->unk18 = 87.0f;
                func_80800224_chstonedartgunhead(this, 7);
            }
            break;
        case 7:
            this->unk0->unk28_13 = FALSE;
            func_808001B4_chstonedartgunhead(this);
            if (this->unk58 <= 0.0f) {
                GUNHEAD_DATA(this)->unk18 -= 1.74f;
                if (GUNHEAD_DATA(this)->unk18 < 0.0f) {
                    func_80800224_chstonedartgunhead(this, 8);
                }
            }
            break;
        case 8:
            this->unk0->unk28_13 = FALSE;
            if (this->unk58 <= 0.0f) {
                func_80800224_chstonedartgunhead(this, 1);
            }
            break;
    }
    if (0 < GUNHEAD_DATA(this)->unk1C) {
        volume = ml_mapRangeUnsafe_f(GUNHEAD_DATA(this)->unk18, 0, 87.0f, 0.7f, 1.0f);
        _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800EAC_chstonedartgunhead);
        _subaddieaudioloop_entrypoint_0(this, volume);
        GUNHEAD_DATA(this)->unk1C -= time_getDelta();
    }
    timer_reachedZero(&this->unk58);
}

void func_80800908_chstonedartgunhead(Actor* this, Unk80132ED0* arg1)
{
    f32 pos[3];
    f32 sp70[3];
    s32 i;
    f32 scale;
    Emitter *id;

    scale = this->scale;
    func_800EC398(arg1, sp70);
    ml_vec3f_copy(pos, this->position);
    pos[1] += 70.0f * scale;
    for (i = 0; i < 4; i++) {
        id = func_800BABB8(0, pos, sp70, scale, D_80800EBC_chstonedartgunhead);
        func_800BA4D0(id, this->position[1] - 5.0f);
        func_800BA22C(id, 8);
        func_800BBCB8(pos, sp70, scale, 1, D_80800EE0_chstonedartgunhead);
        pos[1] += 115.0f;
        scale -= 0.19f;
    }
    func_800C4104(SFX_413_EXPLOSION_1, 0.7f, 0x7D00, this->position, 1250.0f, 2500.0f);
    actor_mark_delete(this);
}

s32 func_80800AA4_chstonedartgunhead(Actor* this, s32 msg, s32 arg2)
{
    s32 state;

    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_808000A8_chstonedartgunhead(this);
            break;
        case EVENT_3F_ACTOR_HIT:
            state = this->unk70_10;
            if ((state < 6 || state >= 10) && this->unk0->unk18_17 == 1 && state != 6 && state != 7) {
                func_80800224_chstonedartgunhead(this, 6);
            }
            break;
        case EVENT_40_ACTOR_KILLED:
            func_80800908_chstonedartgunhead(this, *(Unk80132ED0**)&arg2);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800B6C_chstonedartgunhead(Actor* this, GraphicsBuffers *arg1)
{
    modelRender_setAppendageVisibility(2, 1);
    modelRender_setAppendageVisibility(3, 0);
    modelRender_setAppendageVisibility(4, this->unk0->unk28_13 ? 1 : 2);
    actor_draw(this, arg1);
}

ActorData* chstonedartgunhead_entrypoint_0(void)
{
    return &D_80800F10_chstonedartgunhead;
}
void func_80800BE8_chstonedartgunhead(Actor* this)
{
    ml_vec3f_copy(DART_DATA(this)->unk0, this->position);
    this->unk58 = 4.0f;
}

void func_80800C28_chstonedartgunhead(Actor* this)
{
    switch (this->unk70_10) {
        case 1:
            ml_translateAngleDist_3D(this->position, this->rotation[0], this->rotation[1], time_getDelta() * DART_DATA(this)->unkC);
            if (ml_vec3f_distance_sq(DART_DATA(this)->unk0, this->position) > 22500.0f) {
                func_80101FDC(this, 0xA);
            }
            break;
        case 10:
            if (timer_reachedZero(&this->unk58) || func_8010B990(this, 0x100006)) {
                func_80102424(this, 9);
            }
            break;
        case 9:
            func_800BBCB8(this->position, NULL, this->scale, 2, D_80800F58_chstonedartgunhead);
            _subaddieaudioquick_entrypoint_2(this, this->position, D_80800FA0_chstonedartgunhead);
            actor_mark_delete(this);
            break;
    }
}

s32 func_80800D50_chstonedartgunhead(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            if ((*(Unk80132ED0**)&arg2)->unk24_22 == 0) {
                func_80102424(this, 9);
            }
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chstonedartgunhead_entrypoint_1(void)
{
    return &D_80800FB0_chstonedartgunhead;
}
