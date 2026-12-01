#include "ch/powerhutwitchy.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 fade;
} PowerHutWitchyData;

typedef struct {
    /* 0x00 */ PowerHutMem hut;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
} PowerHutWitchyMem;

#define WITCHY_DATA(a) ((PowerHutWitchyData*)(a)->actorData)
#define HUT_MEM(a) ((PowerHutWitchyMem*)actor_getAdditionalMem(a, 0))

void func_8080024C_chpowerhutwitchy(Actor* this);
void func_80800890_chpowerhutwitchy(Actor* this);
void func_808009FC_chpowerhutwitchy(Actor* this);

extern void _chpowerhut_entrypoint_2(Actor *, GraphicsBuffers *);
extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800068_chpowerhutwitchy(Actor* this);
void func_80800030_chpowerhutwitchy(Actor* this);
s32 func_80800168_chpowerhutwitchy(Actor* this, s32 msg, s32 arg2);
void func_80800610_chpowerhutwitchy(Actor* this);
void func_808005C8_chpowerhutwitchy(Actor* this);
s32 func_8080073C_chpowerhutwitchy(Actor* this, s32 msg, s32 arg2);
void func_80800A58_chpowerhutwitchy(Actor* this);

PowerHutConfig D_80800B00_chpowerhutwitchy = {FLAG_0EB_MUMBO_MAGIC_POWER_SAUCER_OF_PERIL, 0x26, 0x10, 0x258, 25.0f, 7.0f, 8.0f};
PowerHutConfig D_80800B14_chpowerhutwitchy = {FLAG_0EC_MUMBO_MAGIC_POWER_DODGEM_DOME, 0x31, 0x30, 0x1C2, 13.0f, 2.5f, 6.0f};
ActorData D_80800B28_chpowerhutwitchy = {MARKER_306_WW_SAUCER_OF_PERIL_POWER_HUT, PROP_39C_WW_SAUCER_OF_PERIL_POWER_HUT, 0xFFFF, 1, NULL, func_80800068_chpowerhutwitchy, func_80105834, _chpowerhut_entrypoint_2,
    0xBB8, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x1C, 0, func_80800030_chpowerhutwitchy,
    actor_new, {{-32768, 3074}}, func_80800168_chpowerhutwitchy, NULL};
ActorData D_80800B70_chpowerhutwitchy = {MARKER_307_WW_DODGEM_DOME_POWER_HUT, PROP_39D_WW_DODGEM_DOME_POWER_HUT, 0xFFFF, 1, NULL, func_80800610_chpowerhutwitchy, func_80105834, _chpowerhut_entrypoint_2,
    0xBB8, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x1C, 0, func_808005C8_chpowerhutwitchy,
    actor_new, {{-32768, 3074}}, func_8080073C_chpowerhutwitchy, NULL};
ActorData D_80800BB8_chpowerhutwitchy = {MARKER_0AC_DOOR, PROP_39E_WW_DODGEM_DOME_DOOR_1, ASSET_79B_MODEL_WW_DODGEM_DOME_DOOR_1, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800A58_chpowerhutwitchy,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};
ActorData D_80800C00_chpowerhutwitchy = {MARKER_0AC_DOOR, PROP_39F_WW_DODGEM_DOME_DOOR_2, ASSET_79C_MODEL_WW_DODGEM_DOME_DOOR_2, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800A58_chpowerhutwitchy,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};
u8 D_80800C48_chpowerhutwitchy[8] = {0x64, 0x64, 0x64, 0, 0, 0, 0, 0};

ActorData* chpowerhutwitchy_entrypoint_0(void)
{
    return &D_80800B28_chpowerhutwitchy;
}

ActorData* chpowerhutwitchy_entrypoint_1(void)
{
    return &D_80800B70_chpowerhutwitchy;
}

ActorData* chpowerhutwitchy_entrypoint_2(void)
{
    return &D_80800BB8_chpowerhutwitchy;
}

ActorData* chpowerhutwitchy_entrypoint_3(void)
{
    return &D_80800C00_chpowerhutwitchy;
}

void func_80800030_chpowerhutwitchy(Actor* this)
{
    _chpowerhut_entrypoint_0(this, &D_80800B00_chpowerhutwitchy);
    HUT_MEM(this)->unk18 = FALSE;
}

void func_80800068_chpowerhutwitchy(Actor* this)
{
    _chpowerhut_entrypoint_1(this, &D_80800B00_chpowerhutwitchy);
    switch (this->unk70_10) {
        case 1:
        case 2:
            break;

        case 3:
            if (HUT_MEM(this)->hut.state == 2) {
                func_800BF744(1, 0);
                func_800BF744(2, 1);
                func_800BF744(3, 0);
                func_800BF744(4, 1);
                func_800BF744(7, 0);
                func_800BF744(8, 1);
                HUT_MEM(this)->unk18 = TRUE;
            }
            if (HUT_MEM(this)->hut.state == 3) {
                WITCHY_DATA(this)->fade = HUT_MEM(this)->hut.unk14;
                func_8080024C_chpowerhutwitchy(this);
            }
            break;
    }
}

s32 func_80800168_chpowerhutwitchy(Actor* this, s32 msg, s32 arg2)
{
    s32 done;

    if (msg == EVENT_95_ACTOR_SPAWNED) {
        done = flag_getValue(FLAG_0EB_MUMBO_MAGIC_POWER_SAUCER_OF_PERIL) || _glcutDll_entrypoint_20();
        func_800BF744(1, !done);
        func_800BF744(2, done);
        func_800BF744(3, !done);
        func_800BF744(4, done);
        func_800BF744(7, !done);
        func_800BF744(8, done);
        WITCHY_DATA(this)->fade = HUT_MEM(this)->hut.unk14;
        if (!done) {
            func_8080024C_chpowerhutwitchy(this);
        }
    }
    return _chpowerhut_entrypoint_3(this, msg, arg2, &D_80800B00_chpowerhutwitchy);
}

void func_8080024C_chpowerhutwitchy(Actor* this)
{
    GlIdMake *id;

    id = func_800BEA88(0);
    _glid_entrypoint_0(id, 1, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_4, this->unk0);
    _glid_entrypoint_0(id, 2, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_4, this->unk0);
    _glid_entrypoint_0(id, 3, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_4, this->unk0);
    _glid_entrypoint_0(id, 6, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_4, this->unk0);
    id = func_800BEA88(1);
    _glid_entrypoint_0(id, 1, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_4, this->unk0);
    _glid_entrypoint_0(id, 2, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_4, this->unk0);
    _glid_entrypoint_0(id, 6, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_4, this->unk0);
}

void chpowerhutwitchy_entrypoint_4(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    f32 fade;
    f32 alpha;

    fade = WITCHY_DATA(actorList_getFromMarker(arg4))->fade;
    switch (arg0) {
        case 1:
            for (; count > 0; count--, src++, dst++) {
                func_800F2FD0(dst->v.cn, src->v.cn, fade);
            }
            break;

        case 2:
            for (; count > 0; count--, src++, dst++) {
                func_800F3320(dst->v.cn, D_80800C48_chpowerhutwitchy, src->v.cn, fade);
            }
            break;

        case 3:
            alpha = ml_map_f(fade, 0.0f, 1.0f, 0.3f, 1.0f);
            for (; count > 0; src++, count--, dst++) {
                dst->v.cn[3] = src->v.cn[3] * alpha;
            }
            break;

        case 6:
            for (; count > 0; src++, count--, dst++) {
                dst->v.cn[3] = src->v.cn[3] * fade;
            }
            break;
    }
}

void func_808005C8_chpowerhutwitchy(Actor* this)
{
    _chpowerhut_entrypoint_0(this, &D_80800B14_chpowerhutwitchy);
    HUT_MEM(this)->unk18 = FALSE;
    HUT_MEM(this)->unk19 = FALSE;
}

void func_80800610_chpowerhutwitchy(Actor* this)
{
    f32 fade;

    _chpowerhut_entrypoint_1(this, &D_80800B14_chpowerhutwitchy);
    if (this->unk70_10 == 3 || this->unk70_10 == 4) {
        if (HUT_MEM(this)->hut.state == 2) {
            func_800BF744(5, 0);
            func_800BF744(6, 1);
            HUT_MEM(this)->unk18 = TRUE;
        }
        if (!HUT_MEM(this)->unk19) {
            fade = HUT_MEM(this)->hut.unk14;
            if (HUT_MEM(this)->hut.state == 4) {
                func_808009FC_chpowerhutwitchy(this);
            }
            if (HUT_MEM(this)->hut.state == 3) {
                WITCHY_DATA(this)->fade = ml_map_f(fade, 0.0f, 1.0f, 0.3f, 1.0f);
                func_80800890_chpowerhutwitchy(this);
            }
        }
    }
}

s32 func_8080073C_chpowerhutwitchy(Actor* this, s32 msg, s32 arg2)
{
    s32 done;

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x31) {
                _capod_entrypoint_14();
                _capod_entrypoint_13(this->unk0, NULL, 0x35, 0x2010);
                event_sendToActorsOfType(PROP_39E_WW_DODGEM_DOME_DOOR_1, EVENT_07_ACTIVATE, 0);
                event_sendToActorsOfType(PROP_39F_WW_DODGEM_DOME_DOOR_2, EVENT_07_ACTIVATE, 0);
                return 4;
            }
            return 3;

        case EVENT_95_ACTOR_SPAWNED:
            done = flag_getValue(FLAG_0EC_MUMBO_MAGIC_POWER_DODGEM_DOME) || _glcutDll_entrypoint_20();
            func_800BF744(5, !done);
            func_800BF744(6, done);
            WITCHY_DATA(this)->fade = ml_map_f(HUT_MEM(this)->hut.unk14, 0.0f, 1.0f, 0.3f, 1.0f);
            if (!done) {
                func_80800890_chpowerhutwitchy(this);
            } else {
                func_808009FC_chpowerhutwitchy(this);
            }
            break;
    }
    return _chpowerhut_entrypoint_3(this, msg, arg2, &D_80800B14_chpowerhutwitchy);
}

void func_80800890_chpowerhutwitchy(Actor* this)
{
    GlIdMake *id;

    id = func_800BEA88(0);
    _glid_entrypoint_0(id, 4, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_5, this->unk0);
    _glid_entrypoint_0(id, 5, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_5, this->unk0);
    id = func_800BEA88(1);
    _glid_entrypoint_0(id, 4, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_5, this->unk0);
    _glid_entrypoint_0(id, 5, (GlIdRunFunc) _chpowerhutwitchy_entrypoint_5, this->unk0);
}

void chpowerhutwitchy_entrypoint_5(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    f32 fade;

    fade = WITCHY_DATA(actorList_getFromMarker(arg4))->fade;
    switch (arg0) {
        case 4:
            for (; count > 0; count--, src++, dst++) {
                func_800F2FD0(dst->v.cn, src->v.cn, fade);
            }
            break;

        case 5:
            for (; count > 0; count--, src++, dst++) {
                func_800F2FD0(dst->v.cn, src->v.cn, fade);
            }
            break;
    }
}

void func_808009FC_chpowerhutwitchy(Actor* this)
{
    if (map_getCurrent() == MAP_D6_WW_WITCHYWORLD) {
        _idworldmake_entrypoint_1(func_800BEA88(0), 0x89D, 4, 1);
    }
    HUT_MEM(this)->unk19 = TRUE;
}

void func_80800A58_chpowerhutwitchy(Actor* this)
{
    f32 x;
    s32 isFirst;

    x = -90.0f;
    isFirst = FALSE;
    if (this->unk6C_9 == PROP_39E_WW_DODGEM_DOME_DOOR_1) {
        x = 90.0f;
        isFirst = TRUE;
    }
    if (_chdoormake_entrypoint_3(this, x, 0.0f, 100.0f, 1, FLAG_0EC_MUMBO_MAGIC_POWER_DODGEM_DOME)) {
        _chdoormake_entrypoint_6(this, 0.75f);
        if (isFirst) {
            _chdoormake_entrypoint_8(this, 0x10);
        }
    }
}
