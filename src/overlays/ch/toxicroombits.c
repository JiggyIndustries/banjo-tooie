#include "ch/toxicroombits.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
} ToxicRoomBitsEntry;

typedef struct {
    /* 0x00 */ f32 timer;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[0x14];
    /* 0x1C */ f32 unk1C;
} ToxicRoomBitsData;

#define TOXICROOMBITS_DATA(a) ((ToxicRoomBitsData*)(a)->actorData)

// Actor 0x178.
typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 unk1C;
} ToxicRoomBitsSpawnData;

#define TOXICROOMBITSSPAWN_DATA(a) ((ToxicRoomBitsSpawnData*)(a)->actorData)

void func_808004C8_chtoxicroombits(s32 arg0);
s32 func_808004F0_chtoxicroombits(void);
void func_80800960_chtoxicroombits(Actor* this, s32 arg1);
s32 func_80800BE4_chtoxicroombits(Actor* this);

int func_80800410_chtoxicroombits(void);
f32 func_80800458_chtoxicroombits(void);
void func_808001D4_chtoxicroombits(Actor* this, GraphicsBuffers* gfx);
s32 func_80800000_chtoxicroombits(Actor* this, s32 msg, s32 arg2);
void func_80800630_chtoxicroombits(Actor* this);
void func_80800A2C_chtoxicroombits(Actor* this, GraphicsBuffers* gfx);
void func_80800540_chtoxicroombits(Actor* this);
s32 func_80800CB0_chtoxicroombits(Actor* this, s32 msg, s32 arg2);

Vec3f D_80800F00_chtoxicroombits = {{-4e+02f, 4e+02f, 2e+03f}};
s16 D_80800F0C_chtoxicroombits[36] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 2048, 3072, 34, 512, 640, 2048, 2560, 21, 12, 153, 25, 0, 7, 44, 0, 0, -200, 0,
    100, -100, 32, -24416, -24448, 10, -20, -50, -20, 20, 50, 20, 22, 4, 0
};
s16 D_80800F54_chtoxicroombits[38] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 1280, 1792, 34, 512, 640, 5120, 7680, 21, 12, 153, 25, 0, 7, 44, 0, 0, -200, 0,
    100, -100, 31, 255, 2560, 20482, 10, -20, -50, -20, 20, 50, 20, 22, 4, 0, 0
};
s16 D_80800FA0_chtoxicroombits[8] = {19, SFX_4A0_METAL_BREAK, 22, 28000, 1, 200, 6000, 0};
ActorData D_80800FB0_chtoxicroombits = {MARKER_10E_GI_QUALITY_CONTROL_TARGET, PROP_3EA_GI_QUALITY_CONTROL_TARGET, ASSET_884_MODEL_GI_QUALITY_CONTROL_TOXIC_TARGET, 1, NULL, NULL, func_80105834, func_808001D4_chtoxicroombits, 0,
    0, 0.0f, 0, 0, {{8320, 68}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 2048}}, func_80800000_chtoxicroombits, NULL};
ToxicRoomBitsEntry D_80800FF8_chtoxicroombits[6] = {{4, 0x4B}, {3, 0x44}, {2, 0x3D}, {2, 0x36}, {1, 0x2F}, {1, 0x28}};
s16 D_80801004_chtoxicroombits[6] = {19, SFX_527_UNKNOWN, 1, 1000, 4000, 0};
extern Vec3f D_8080101C_chtoxicroombits;

s32 func_80800000_chtoxicroombits(Actor* this, s32 msg, s32 arg2)
{
    Vec3f pos;
    s32 pad;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            _subaddieaudioquick_entrypoint_2(this, this->position, D_80800FA0_chtoxicroombits);
            if (this->unk0->unk14 == ASSET_884_MODEL_GI_QUALITY_CONTROL_TOXIC_TARGET) {
                func_800BBCB8(this->position, NULL, 1.0f, 5, D_80800F54_chtoxicroombits);
                if (!flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED)) {
                    flag_setValueTrue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED);
                    actor_queueSpawnCall(this, 0);
                    event_sendToActorsOfType(PROP_3A7_GI_LIGHT, EVENT_0A_TRIGGER, 1);
                    event_sendToActorsOfType(PROP_3EB_GI_QUALITY_CONTROL_BELT, EVENT_34_TOXIC_ROOM_TARGET_HIT, 0);
                }
            } else {
                func_800BBCB8(this->position, NULL, 1.0f, 5, D_80800F0C_chtoxicroombits);
                if (!collectable_isSpawned(JIGGY_38_GI_QUALITY_CONTROL, TYPE_1_JIGGY)) {
                    func_808004C8_chtoxicroombits(func_808004F0_chtoxicroombits() - 1);
                    if (!func_808004F0_chtoxicroombits()) {
                        comusic_playTrack(0x10);
                        collectable_spawnItem(JIGGY_38_GI_QUALITY_CONTROL, TYPE_1_JIGGY, this->position, 5, NULL);
                        event_sendToActorsOfType(PROP_3EB_GI_QUALITY_CONTROL_BELT, EVENT_34_TOXIC_ROOM_TARGET_HIT, 1);
                    } else {
                        comusic_playTrack(0xE);
                    }
                }
            }
            _chskeletonexplode_entrypoint_7(this, this->position);
            return TRUE;

        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            actorMarker_mark_delete(this->unk0);
            return TRUE;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            pos = D_80800F00_chtoxicroombits;
            TOXICROOMBITSSPAWN_DATA(actor_spawnWithYaw_f32(PROP_178_FOG, pos.f, 0))->unk1C = 8.0f;
            return TRUE;
    }
    return FALSE;
}

void func_808001D4_chtoxicroombits(Actor* this, GraphicsBuffers* gfx)
{
    f32 t;
    f32 pos[3];
    f32 vec[3];
    f32 dist;

    t = ml_map_f(this->position[2], 2000.0f, -2000.0f, 0.0f, 1.0f);
    this->position[1] = ml_cos_deg(t * 360.0f * 18.0f) * 3.0f + 395.0f;
    this->rotation[0] = ml_cos_deg(t * 360.0f * 18.0f);
    actor_draw(this, gfx);
    if (this->unk7C_12 && this->unk0->unk14 == ASSET_885_MODEL_GI_QUALITY_CONTROL_TARGET) {
        viewport_getPosition_vec3f(vec);
        if (vec[0] < -400.0f) {
            _subaddieskeleton_entrypoint_2(this->unk0, 5, pos);
        } else {
            _subaddieskeleton_entrypoint_2(this->unk0, 4, pos);
        }
        if (pos[2] < 650.0f && 550.0f < pos[2]) {
            dist = mlAbsF(pos[2] - 600.0f) / 50.0f;
        } else if (pos[2] < -550.0f && -650.0f < pos[2]) {
            dist = mlAbsF(pos[2] + 600.0f) / 100.0f;
        } else {
            return;
        }
        ml_vec3f_assign_value(vec, 1.0f - dist, 1.0f - dist, 1.0f);
        func_800E2588(1);
        func_800E2AA4(gfx, asset_load(ASSET_9DE_SPRITE_WHITE_SPARKLE), 0, 0, pos, vec);
    }
}

ActorData* chtoxicroombits_entrypoint_0(void)
{
    return &D_80800FB0_chtoxicroombits;
}
int func_80800410_chtoxicroombits(void)
{
    s32 idx = func_808004F0_chtoxicroombits() ? func_808004F0_chtoxicroombits() : 6;
    return D_80800FF8_chtoxicroombits[6 - idx].unk0;
}

f32 func_80800458_chtoxicroombits(void)
{
    s32 idx;
    idx = func_808004F0_chtoxicroombits() ? func_808004F0_chtoxicroombits() : 6;
    return D_80800FF8_chtoxicroombits[6 - idx].unk1 / 10.0f;
}

void func_808004C8_chtoxicroombits(s32 arg0)
{
    flag_setMultipleValue(FLAG2_6DF_GI_QUALITY_CONTROL_TARGETS_LEFT, arg0, 3);
}

s32 func_808004F0_chtoxicroombits(void)
{
    if (!collectable_isSpawned(JIGGY_38_GI_QUALITY_CONTROL, TYPE_1_JIGGY) && !_glcutDll_entrypoint_19(0x41)) {
        return flag_getMultipleValue(FLAG2_6DF_GI_QUALITY_CONTROL_TARGETS_LEFT, 3);
    }
    return 6;
}

void func_80800540_chtoxicroombits(Actor* this)
{
    s32 i;

    if (!flag_getValue(FLAG2_6E2_GI_QUALITY_CONTROL_TARGETS_LEFT_SET)) {
        func_808004C8_chtoxicroombits(6);
        flag_setValueTrue(FLAG2_6E2_GI_QUALITY_CONTROL_TARGETS_LEFT_SET);
    }
    TOXICROOMBITS_DATA(this)->unk1C = func_80800458_chtoxicroombits();
    this->unk79_4 = func_80800410_chtoxicroombits();
    if (func_800DB9B0()) {
        this->unk6C_0 = 0;
    } else {
        this->unk6C_0 = 8;
    }
    this->unk58 = TOXICROOMBITS_DATA(this)->unk1C / 16;
    TOXICROOMBITS_DATA(this)->timer = 0.0f;
    for (i = 16; i != 0; i--) {
        if (--this->unk79_4 == 0) {
            func_80800960_chtoxicroombits(this, i);
        }
    }
}

void func_80800630_chtoxicroombits(Actor* this)
{
    Actor* found[20];
    f32 step;
    f32 pos[3];
    s32 inRange;
    s32 i;
    s32 count;

    count = _subaddiefind_entrypoint_4(PROP_3EA_GI_QUALITY_CONTROL_TARGET, found, 20);
    if (TOXICROOMBITS_DATA(this)->unk1C + 0.05f < func_80800458_chtoxicroombits()) {
        TOXICROOMBITS_DATA(this)->unk1C = TOXICROOMBITS_DATA(this)->unk1C + 0.05f;
    } else if (func_80800458_chtoxicroombits() < TOXICROOMBITS_DATA(this)->unk1C - 0.05f) {
        TOXICROOMBITS_DATA(this)->unk1C = TOXICROOMBITS_DATA(this)->unk1C - 0.05f;
    } else {
        TOXICROOMBITS_DATA(this)->unk1C = func_80800458_chtoxicroombits();
    }
    _subaddieaudioloop_entrypoint_0(this, ml_map_f(func_808004F0_chtoxicroombits(), 6.0f, 1.0f, 0.45f, 0.7f));
    viewport_getPosition_vec3f(pos);
    if (pos[0] > -200.0f && !flag_getValue(FLAG3_A04_GI_QUALITY_CONTROL_FAN_CUTSCENE_ACTIVE) && flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED)) {
        _subaddieaudioloop_entrypoint_1(this, 8000);
    } else {
        _subaddieaudioloop_entrypoint_1(this, 22000);
    }
    _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80801004_chtoxicroombits);
    if (TOXICROOMBITS_DATA(this)->unk1C / 16 <= timer_countUp(&this->unk58)) {
        this->unk58 -= TOXICROOMBITS_DATA(this)->unk1C / 16;
        if (--this->unk79_4 == 0) {
            func_80800960_chtoxicroombits(this, 0);
        }
    }
    inRange = func_80800BE4_chtoxicroombits(this);
    step = time_getDelta() / (TOXICROOMBITS_DATA(this)->unk1C / 16) * 250.0f;
    for (i = 0; i < count; i++) {
        found[i]->position[2] -= step;
        if (found[i]->position[2] < -2000.0f) {
            actor_mark_delete(found[i]);
        } else if (inRange) {
            _sudeflect_entrypoint_1(found[i]->position, func_80103EF4(found[i]), 0.0f, func_80103EAC(found[i]), 30);
        }
    }
    if (TOXICROOMBITS_DATA(this)->timer != 0.0f && timer_reachedZero_dupe(&TOXICROOMBITS_DATA(this)->timer)) {
        if (this->unk64_19) {
            _capod_entrypoint_13(this->unk0, NULL, 5, 0x90);
            TOXICROOMBITS_DATA(this)->unk4 = actorList_getFromMarker(collectable_getMarkerForJiggy(JIGGY_38_GI_QUALITY_CONTROL, TYPE_1_JIGGY))->position[1];
        } else if (!flag_getValue(FLAG_1BE_GI_QUALITY_CONTROL_GAS_CUTSCENE)) {
            flag_setValueTrue(FLAG_1BE_GI_QUALITY_CONTROL_GAS_CUTSCENE);
            _capod_entrypoint_13(this->unk0, NULL, 3, 0x10);
        }
    }
}

void func_80800960_chtoxicroombits(Actor* this, s32 arg1)
{
    if (_glcutDll_entrypoint_19(0x41)) {
        if ((1 << this->unk6C_0) & 0x410) {
            arg1 += 100;
        }
        this->unk6C_0++;
    } else if (--this->unk6C_0 == 0) {
        arg1 += 100;
        this->unk6C_0 = 8;
    }
    actor_queueSpawnCall(this, arg1);
    this->unk79_4 = func_80800410_chtoxicroombits();
}

void func_80800A2C_chtoxicroombits(Actor* this, GraphicsBuffers* gfx)
{
    f32 pos[3] = {-4e+02f, 395.0f, -2e+03f};
    s32 i;
    f32 t;
    Vec3f rot;

    pos[2] += ml_map_f(this->unk58, 0.0f, TOXICROOMBITS_DATA(this)->unk1C / 16, 250.0f, 0.0f);
    for (i = 0; i < 16; i++) {
        t = ml_map_f(pos[2], -2000.0f, 2000.0f, 0.0f, 1.0f);
        rot = D_8080101C_chtoxicroombits;
        pos[1] = ml_cos_deg(t * 360.0f * 18.0f) * 3.0f + 395.0f;
        rot.f[0] = ml_cos_deg(t * 360.0f * 18.0f);
        modelRender_setDepthMode(1);
        modelRender_draw(gfx, pos, rot.f, 1.0f, NULL, asset_load(ASSET_882_MODEL_GI_QUALITY_CONTROL_BELT));
        pos[2] += 250.0f;
    }
}

Vec3f D_8080101C_chtoxicroombits = {{0.0f, 0.0f, 0.0f}};
f32 D_80801028_chtoxicroombits[3] = {-4e+02f, 397.0f, 2e+03f};
ActorData D_80801034_chtoxicroombits = {MARKER_158_GENERIC, PROP_3EB_GI_QUALITY_CONTROL_BELT, 0xFFFF, 1, NULL, func_80800630_chtoxicroombits, func_80105834, func_80800A2C_chtoxicroombits,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800540_chtoxicroombits,
    actor_new, {{-32768, 1026}}, func_80800CB0_chtoxicroombits, NULL};

s32 func_80800BE4_chtoxicroombits(Actor* this)
{
    f32 pos[3];

    character_getCoords(character_getActiveIndex(), pos);
    if (pos[0] >= -600.0f && pos[0] <= -200.0f) {
        if (character_isStable(character_getActiveIndex())) {
            ml_vec3f_assign_value(pos, 0.0f, 0.0f, -(4000.0f / TOXICROOMBITS_DATA(this)->unk1C));
            func_800F48BC(character_getActiveIndex(), pos);
        }
        return TRUE;
    }
    return FALSE;
}

s32 func_80800CB0_chtoxicroombits(Actor* this, s32 msg, s32 arg2)
{
    f32 pos[3];
    Actor* actor;

    switch (msg) {
        case EVENT_34_TOXIC_ROOM_TARGET_HIT:
            if (arg2) {
                this->unk64_19 = TRUE;
                TOXICROOMBITS_DATA(this)->timer = 0.25f;
            } else {
                if (!flag_getValue(FLAG2_6AB_DIALOG_GI_MR_TANNOY_TOXIC_GAS_ALERT)) {
                    _chmrtannoy_entrypoint_0();
                    _subaddiedialog_entrypoint_11(this->unk0, ASSET_133E_DIALOG_MR_TANNOY_TOXIC_GAS_ALERT, 7, this->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                    flag_setValueTrue(FLAG2_6AB_DIALOG_GI_MR_TANNOY_TOXIC_GAS_ALERT);
                } else {
                    hudtimer_pushWaterType(4);
                }
                TOXICROOMBITS_DATA(this)->timer = 1.5f;
                this->unk64_19 = FALSE;
            }
            return TRUE;

        case EVENT_0E_CAMERA_UPDATE:
            if (arg2 == 5) {
                ml_vec3f_copy(pos, actorList_getFromMarker(collectable_getMarkerForJiggy(JIGGY_38_GI_QUALITY_CONTROL, TYPE_1_JIGGY))->position);
                if (TOXICROOMBITS_DATA(this)->unk4 < pos[1]) {
                    pos[1] = TOXICROOMBITS_DATA(this)->unk4;
                } else {
                    TOXICROOMBITS_DATA(this)->unk4 = pos[1];
                }
                _capod_entrypoint_19(pos);
            }
            return 3;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            if (*(s16*)&arg2 == ASSET_133E_DIALOG_MR_TANNOY_TOXIC_GAS_ALERT) {
                hudtimer_pushWaterType(4);
            }
            return TRUE;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            actor = actor_spawnWithYaw_f32(PROP_3EA_GI_QUALITY_CONTROL_TARGET, D_80801028_chtoxicroombits, 0xB4);
            func_80109F08(actor, 0x40);
            if (arg2 >= 100) {
                func_80103140(actor, ASSET_885_MODEL_GI_QUALITY_CONTROL_TARGET, actor->unk0->unk16);
                arg2 -= 100;
            } else {
                func_80103140(actor, ASSET_884_MODEL_GI_QUALITY_CONTROL_TOXIC_TARGET, actor->unk0->unk16);
            }
            actor->position[2] -= ml_map_f(arg2, 0.0f, 16.0f, 0.0f, 4000.0f);
            return TRUE;
    }
    return FALSE;
}

ActorData* chtoxicroombits_entrypoint_1(void)
{
    return &D_80801034_chtoxicroombits;
}
