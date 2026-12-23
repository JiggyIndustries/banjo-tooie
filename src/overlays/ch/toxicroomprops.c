#include "ch/toxicroomprops.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 timer;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ f32 homeY;
} ToxicRoomPropsData;

#define PROPS_DATA(a) ((ToxicRoomPropsData*)(a)->actorData)

void func_80800390_chtoxicroomprops(Actor* this, f32 accel);

void func_80800000_chtoxicroomprops(Actor* this);
s32 func_8080030C_chtoxicroomprops(Actor* this, s32 msg, s32 arg2);
void func_80800670_chtoxicroomprops(Actor* this);
void func_80800650_chtoxicroomprops(Actor* this);
void func_80800758_chtoxicroomprops(Actor* this);
void func_80800700_chtoxicroomprops(Actor* this);

Vec3f D_808009A0_chtoxicroomprops = {{1.22e+03f, 4e+02f, 0.0f}};
s16 D_808009AC_chtoxicroomprops[26] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 24, 0, 12, 0, 43, 14, 10, 100, 31, 255, 1024, 6402, 34, 256, 307, 0, 0, 21, 76, 76,
    43, 128, 128, 0
};
s16 D_808009E0_chtoxicroomprops[4] = {19, SFX_4B4_GENERATOR_RUNNING, 0, 0};
ActorData D_808009E8_chtoxicroomprops = {MARKER_158_GENERIC, PROP_3EC_GI_EXTRACTOR_FAN, ASSET_886_MODEL_GI_EXTRACTOR_FAN, 1, NULL, func_80800000_chtoxicroomprops, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{4224, 11264}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    9218}}, func_8080030C_chtoxicroomprops, NULL};
ActorData D_80800A30_chtoxicroomprops = {MARKER_158_GENERIC, PROP_47C_GI_EXTRACTOR_FAN_ECONOMY_DETOX, 0, 0, NULL, func_80800670_chtoxicroomprops, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_80800650_chtoxicroomprops,
    actor_new, {{-32768, 2}}, NULL, NULL};
s16 D_80800A78_chtoxicroomprops[6] = {19, SFX_4C7_HEAVYDOOR_SLAM, 24, 2, 0, 0};
ActorData D_80800A84_chtoxicroomprops = {MARKER_158_GENERIC, PROP_416_GI_QUALITY_CONTROL_DOOR, ASSET_830_MODEL_GI_QUALITY_CONTROL_DOOR, 1, NULL, func_80800758_chtoxicroomprops, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{2, 3072}}, NULL, NULL, 0, 0, func_80800700_chtoxicroomprops,
    actor_new, {{-32768, 1026}}, NULL, NULL};

void func_80800000_chtoxicroomprops(Actor* this)
{
    Actor* other;
    Vec3f pos;
    Emitter *particle;
    s32 rotZ;
    s32 rotX;

    switch (this->unk70_10) {
        case 1:
            func_80103110(this, 0);
            break;

        case 2:
            other = _subaddiefind_entrypoint_2(PROP_178_FOG, 0);
            if (!this->unk74_30 && this->rotation[1] == 193.0f) {
                this->unk74_30 = TRUE;
                _chmrtannoy_entrypoint_0();
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_133D_DIALOG_MR_TANNOY_DETOX_COUNTDOWN, 7, this->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
            }
            if (rand_f() < 0.1f && _subaddiefade_entrypoint_0(other) > 0x50) {
                pos = D_808009A0_chtoxicroomprops;
                particle = func_800B53A4(1);
                func_800BABB8(particle, pos.f, NULL, 10.0f, D_808009AC_chtoxicroomprops);
                if (this->rotation[1] == 193.0f) {
                    rotX = (s32)ml_mapNormal_f(PROPS_DATA(this)->speed, 0.0f, 450.0f) * 10;
                } else {
                    rotX = -((s32)ml_mapNormal_f(PROPS_DATA(this)->speed, 0.0f, 450.0f) * 10);
                }
                if (this->rotation[1] == 193.0f) {
                    rotZ = (s32)ml_mapNormal_f(PROPS_DATA(this)->speed, 0.0f, 450.0f) * 10;
                } else {
                    rotZ = -((s32)ml_mapNormal_f(PROPS_DATA(this)->speed, 0.0f, 450.0f) * 10);
                }
                func_800BA450(particle, 0, 0, (s16)rotX, 0, 0, rotZ);
                func_800BA22C(particle, 1);
            }
            if (!flag_getValue(FLAG_1BC_GI_QUALITY_CONTROL_FAN_CUTSCENE) && this->rotation[1] == 193.0f) {
                flag_setValueTrue(FLAG_1BC_GI_QUALITY_CONTROL_FAN_CUTSCENE);
                _capod_entrypoint_13(this->unk0, NULL, 0, 0x800);
            }
            func_80800390_chtoxicroomprops(this, 2.0f);
            if (PROPS_DATA(this)->speed >= 450.0f && _subaddiefade_entrypoint_0(other) && this->rotation[1] == 193.0f) {
                _subaddiefade_entrypoint_6(other, -1);
            }
            break;
    }
}

s32 func_8080030C_chtoxicroomprops(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            flag_setValueFalse(FLAG3_A04_GI_QUALITY_CONTROL_FAN_CUTSCENE_ACTIVE);
            flag_setValueFalse(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED);
            _subaddieaudioloop_entrypoint_2(this);
            _glcutDll_entrypoint_17();
            return 3;

        case EVENT_49_MAP_LOADED:
            if (arg2 == 0x41) {
                func_80101FDC(this, 2);
                return TRUE;
            }
            return FALSE;
    }
    return FALSE;
}

void func_80800390_chtoxicroomprops(Actor* this, f32 accel)
{
    PROPS_DATA(this)->speed += accel;
    if (PROPS_DATA(this)->speed > 450.0f) {
        PROPS_DATA(this)->speed = 450.0f;
    }
    this->unk54 = this->rotation[2];
    this->rotation[2] = ml_normalizeAngle_f(this->rotation[2] + time_getDelta() * PROPS_DATA(this)->speed);
    if (PROPS_DATA(this)->speed > 45.0f) {
        if (ml_remainder_f(this->unk54, 90.0f) > ml_remainder_f(this->rotation[2], 90.0f)) {
            sfx_playFadeShorthand(((((s32)((s32)ml_map_f(PROPS_DATA(this)->speed, 45.0f, 450.0f, 18000.0f, 24000.0f) * 0.5f) >> 5) & 0x3FF) << 11) + (((u16)(u32)((ml_map_f(PROPS_DATA(this)->speed, 45.0f, 450.0f, 0.3f, 0.6f) + rand_fBounded(-0.02f, 0.02f)) * 1023.0f)) << 21) + SFX_3FF_CLAW_SWIPE, this->position, 0xBB800C8);
        }
        _subaddieaudioloop_entrypoint_0(this, ml_map_f(PROPS_DATA(this)->speed, 45.0f, 450.0f, 0.2f, 0.5f));
        _subaddieaudioloop_entrypoint_1(this, ml_map_f(PROPS_DATA(this)->speed, 45.0f, 450.0f, 18000.0f, 24000.0f));
        _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_808009E0_chtoxicroomprops);
    }
}

ActorData* chtoxicroomprops_entrypoint_0(void)
{
    return &D_808009E8_chtoxicroomprops;
}
void func_80800650_chtoxicroomprops(Actor* this)
{
    PROPS_DATA(this)->speed = 0.0f;
    this->rotation[2] = 0.0f;
    this->unk54 = 0.0f;
    this->unk58 = 10.0f;
}

void func_80800670_chtoxicroomprops(Actor* this)
{
    if (timer_reachedZero_dupe(&this->unk58)) {
        func_80800390_chtoxicroomprops(this, -2.0f);
        if (PROPS_DATA(this)->speed < 45.0f) {
            _subaddieaudioloop_entrypoint_2(this);
            PROPS_DATA(this)->speed = 0.0f;
            actorMarker_mark_delete(this->unk0);
        }
    } else {
        func_80800390_chtoxicroomprops(this, 4.0f);
    }
}

ActorData* chtoxicroomprops_entrypoint_1(void)
{
    return &D_80800A30_chtoxicroomprops;
}
void func_80800700_chtoxicroomprops(Actor* this)
{
    PROPS_DATA(this)->homeY = this->position[1];
    if (!flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED)) {
        func_80101FDC(this, 3);
    } else {
        func_80101FDC(this, 1);
    }
}

void func_80800758_chtoxicroomprops(Actor* this)
{
    s32 pad;

    switch (this->unk70_10) {
        case 1:
            if (flag_getValue(FLAG3_A04_GI_QUALITY_CONTROL_FAN_CUTSCENE_ACTIVE) || !flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED)) {
                func_80101FDC(this, 2);
                PROPS_DATA(this)->timer = 8.0f;
            }
            this->position[1] = PROPS_DATA(this)->homeY;
            break;

        case 2:
            if (timer_reachedZero_dupe(&PROPS_DATA(this)->timer)) {
                func_80101FDC(this, 3);
            }
            this->position[1] = ml_map_f(PROPS_DATA(this)->timer, 8.0f, 0.0f, 0.0f, func_80103EF4(this) * 0.9f) + PROPS_DATA(this)->homeY;
            break;

        case 3:
            if (flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED) && !flag_getValue(FLAG3_A04_GI_QUALITY_CONTROL_FAN_CUTSCENE_ACTIVE)) {
                func_80101FDC(this, 4);
                PROPS_DATA(this)->timer = 0.5f;
                _subaddieaudioquick_entrypoint_2(this, this->position, D_80800A78_chtoxicroomprops);
            }
            this->position[1] = func_80103EF4(this) * 0.9f + PROPS_DATA(this)->homeY;
            break;

        case 4:
            if (timer_reachedZero_dupe(&PROPS_DATA(this)->timer)) {
                func_800E148C(func_800E1610(2, 200.0f, 0.85f, this->position), 1000.0f, 4000.0f);
                func_80101FDC(this, 1);
                _subaddieaudioquick_entrypoint_2(this, this->position, D_80800A78_chtoxicroomprops);
            }
            this->position[1] = ml_map_f(PROPS_DATA(this)->timer, 0.5f, 0.0f, func_80103EF4(this) * 0.9f, 0.0f) + PROPS_DATA(this)->homeY;
            break;
    }
}

ActorData* chtoxicroomprops_entrypoint_2(void)
{
    return &D_80800A84_chtoxicroomprops;
}
