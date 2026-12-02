#include "ch/weldarboss/fusebox.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ u32 unk10;
} WeldarbossFuseboxData;

#define WELDARBOSSFUSEBOX_DATA(a) ((WeldarbossFuseboxData *) (a)->actorData)

void func_80800140_chweldarbossfusebox(Actor* this);
void func_8080032C_chweldarbossfusebox(Actor* this);
void func_80800384_chweldarbossfusebox(Actor* this);
void func_808005F8_chweldarbossfusebox(Actor* this);

void func_80800024_chweldarbossfusebox(Actor* this);
s32 func_80800098_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2);
void func_808001BC_chweldarbossfusebox(Actor* this);
s32 func_80800268_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2);
void func_8080049C_chweldarbossfusebox(Actor* this);
void func_808003F8_chweldarbossfusebox(Actor* this);
s32 func_808005C0_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2);

s16 D_80800660_chweldarbossfusebox[8] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 2, 0};
ActorData D_80800670_chweldarbossfusebox = {MARKER_158_GENERIC, PROP_345_GI_FUSE_BOX_1, ASSET_86C_MODEL_GI_FUSE_BOX_1, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 1028}}, NULL, NULL, 0, 0, func_80800024_chweldarbossfusebox, actor_new,
    {{-32760, 11282}}, func_80800098_chweldarbossfusebox, NULL};
ActorData D_808006B8_chweldarbossfusebox = {MARKER_158_GENERIC, PROP_3AE_GI_FUSE_BOX_2, ASSET_871_MODEL_GI_FUSE_BOX_2, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 1028}}, NULL, NULL, 0, 0, func_808001BC_chweldarbossfusebox, actor_new,
    {{-32760, 11282}}, func_80800268_chweldarbossfusebox, NULL};
ActorData D_80800700_chweldarbossfusebox = {MARKER_158_GENERIC, PROP_46A_GI_FUSE_BOX_SPARK, 0, 1, NULL, func_80102EC0, func_8080049C_chweldarbossfusebox, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_808003F8_chweldarbossfusebox,
    actor_new, {{-32768, 3586}}, func_808005C0_chweldarbossfusebox, NULL};
s16 D_80800748_chweldarbossfusebox[36] = {
    2064, 22, 512, 29, ASSET_9DD_SPRITE_SMOKE_1, 45, 250, 300, 27, 60, 80, 10, -250, 0, 0, 250, 10, 10, 24578, 34, 384,
    512, 1024, 1408, 21, 0, 153, 42, 25, 38, 409, 512, 40, 1536, 0, 0
};
extern s32 D_80800798_chweldarbossfusebox[2][3];
extern s16 D_808007B0_chweldarbossfusebox[6];

ActorData* chweldarbossfusebox_entrypoint_0(void)
{
    return &D_80800670_chweldarbossfusebox;
}
ActorData* chweldarbossfusebox_entrypoint_1(void)
{
    return &D_808006B8_chweldarbossfusebox;
}
ActorData* chweldarbossfusebox_entrypoint_2(void)
{
    return &D_80800700_chweldarbossfusebox;
}
void func_80800024_chweldarbossfusebox(Actor* this)
{
    func_800BF744(2, flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED));
    ml_vec3f_assign_value(this->position, -1800.0f, 1200.0f, -2200.0f);
    func_80103014(this);
    _subaddiefade_entrypoint_14(this);
    if (flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED)) {
        actor_mark_delete(this);
    }
}

s32 func_80800098_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case EVENT_05_EXPLODE:
            ml_vec3f_copy(pos, this->position);
            ml_translateAngleDist(pos, this->rotation[1], -400.0f);
            _chexploder_entrypoint_3(this, pos, 0xB);
            event_sendToActorsOfType(PROP_33D_CABLE_SPARK, EVENT_0A_TRIGGER, 0);
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_80800140_chweldarbossfusebox(this);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800140_chweldarbossfusebox(Actor* this)
{
    Actor* exploder;

    exploder = actorList_getFromMarker(event_getPointer());
    _chexploder_entrypoint_6(exploder, 1800.0f, 2000.0f);
    _chexploder_entrypoint_7(exploder, -1400.0f, -1200.0f);
    _chexploder_entrypoint_15(exploder, 2, 1.5f);
    _subaddieaudioquick_entrypoint_2(this, this->position, D_80800660_chweldarbossfusebox);
    func_800BF744(2, 1);
}

void func_808001BC_chweldarbossfusebox(Actor* this)
{
    MarkerRecord record;

    func_800BF744(4, flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED));
    ml_vec3f_assign_value(this->position, 0.0f, 4900.0f, -2300.0f);
    func_80103014(this);
    _subaddiefade_entrypoint_14(this);
    if (flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED)) {
        actor_mark_delete(this);
        return;
    }
    if (_subaddiemarker_entrypoint_1(this, PROP_320_POINT_B_UNKNOWN, 0x35, &record, 1)) {
        ml_vec3f_copy(WELDARBOSSFUSEBOX_DATA(this)->unk0, record.position);
    }
}

s32 func_80800268_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_05_EXPLODE:
            if (++this->unk6C_0 == 2) {
                _chexploder_entrypoint_3(this, this->position, 0xB);
                event_sendToActorsOfType(PROP_465_WELDAR, EVENT_07_ACTIVATE, 0);
                event_sendToActorsOfType(PROP_3B3_GI_FAN_2, EVENT_4F_FINISHED, 0);
                func_80800384_chweldarbossfusebox(this);
            }
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_8080032C_chweldarbossfusebox(this);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080032C_chweldarbossfusebox(Actor* this)
{
    _chexploder_entrypoint_15(actorList_getFromMarker(event_getPointer()), 2, 1.5f);
    _subaddieaudioquick_entrypoint_2(this, this->position, D_80800660_chweldarbossfusebox);
    func_800BF744(4, 1);
}

void func_80800384_chweldarbossfusebox(Actor* this)
{
    f32 pos[3];

    ml_vec3f_copy(pos, WELDARBOSSFUSEBOX_DATA(this)->unk0);
    pos[1] += 400.0f;
    pos[2] -= 100.0f;
    func_800BABB8(0, WELDARBOSSFUSEBOX_DATA(this)->unk0, pos, 1.0f, D_80800748_chweldarbossfusebox);
}

void func_808003F8_chweldarbossfusebox(Actor* this)
{
    if (flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED)) {
        actor_mark_delete(this);
        return;
    }
    this->unk58 = (this->unk74_7 == 0x32) ? 0.0f : 0.5f;
    func_80105A9C(this, (this->unk74_7 == 0x32) ? 750.0f : 700.0f);
}

void func_8080049C_chweldarbossfusebox(Actor* this)
{
    f32 pos[3];

    if (!timer_reachedZero_dupe(&this->unk58)) {
        return;
    }
    if (WELDARBOSSFUSEBOX_DATA(this)->unk10 == 0) {
        f32 range[2] = {3e+02f, 6e+02f};

        WELDARBOSSFUSEBOX_DATA(this)->unk10 = light_createNew();
        func_800C8D4C(WELDARBOSSFUSEBOX_DATA(this)->unk10, range);
    }
    ml_vec3f_copy(pos, this->position);
    pos[2] += 200.0f;
    light_setPosition(WELDARBOSSFUSEBOX_DATA(this)->unk10, pos);
    light_setColors(WELDARBOSSFUSEBOX_DATA(this)->unk10, D_80800798_chweldarbossfusebox[globalTimer_getTimeMasked(1)]);
    func_80105834(this);
    func_808005F8_chweldarbossfusebox(this);
    _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_808007B0_chweldarbossfusebox);
    if (func_80105A5C(this)) {
        func_800C8B84(WELDARBOSSFUSEBOX_DATA(this)->unk10);
        WELDARBOSSFUSEBOX_DATA(this)->unk10 = 0;
        event_sendToActorsOfType(PROP_3AE_GI_FUSE_BOX_2, EVENT_05_EXPLODE, 0);
        actor_mark_delete(this);
    }
}

s32 D_80800798_chweldarbossfusebox[2][3] = {{0xC0, 0xC0, 0xFF}, {0x80, 0x80, 0xA0}};
s16 D_808007B0_chweldarbossfusebox[6] = {19, SFX_52E_SPARK_LOOP, 22, 28000, 2, 0};
s16 D_808007BC_chweldarbossfusebox[26] = {
    29, ASSET_9CD_SPRITE_ELECTRICITY, 27, -150, -100, 14, 80, 100, 35, 102, 43, 128, 153, 21, 0, 128, 22, 4608, 0, 0, 0, 0,
    0, 0, 0, 0
};

s32 func_808005C0_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2)
{
    if (msg == EVENT_0A_TRIGGER) {
        func_80103110(this, 1);
        return TRUE;
    }
    return FALSE;
}

void func_808005F8_chweldarbossfusebox(Actor* this)
{
    if (globalTimer_getTimeMasked(3)) {
        func_800BBCB8(this->position, NULL, 1.0f, 2, D_808007BC_chweldarbossfusebox);
    }
}
