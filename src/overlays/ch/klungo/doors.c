#include "ch/klungo/doors.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u32 unk10;
    /* 0x14 */ f32 unk14;
} KlungoDoorsData;

#define KLUNGODOORS_DATA(a) ((KlungoDoorsData *) (a)->actorData)

typedef struct {
    /* 0x0 */ s16 map;
    /* 0x2 */ s16 height;
    /* 0x4 */ f32 scale;
    /* 0x8 */ u16 sfx41F;    // msg 0x95 sound for prop 0x41F
    /* 0xA */ u16 sfx420;    // msg 0x95 sound for prop 0x420
    /* 0xC */ u16 unkC;      // passed to chdoormake for prop 0x420
    /* 0xE */ u8 isForcefield;
    /* 0xF */ u8 unkF;
} KlungoDoorInfo;

void func_80800234_chklungodoors(Actor* arg0);
void func_80800018_chklungodoors(Actor* arg0);
s32 func_80800300_chklungodoors(Actor* arg0, s32 msg, s32 arg2);

/* SM and IoH digger tunnels, CK gatehouse (force field) */
KlungoDoorInfo D_80800490_chklungodoors[3] = {{321, 500, 1.5f, ASSET_7AE_MODEL_KLUNGO_FIGHT_DOOR, ASSET_7AE_MODEL_KLUNGO_FIGHT_DOOR, 0x318, 0, 2}, {347, 500, 1.25f, ASSET_7AE_MODEL_KLUNGO_FIGHT_DOOR, ASSET_7AE_MODEL_KLUNGO_FIGHT_DOOR, 0x319,
    0, 2}, {350, 350, 1.0f, ASSET_94D_MODEL_CK_GATEHOUSE_FORCE_FIELD_2, ASSET_94C_MODEL_CK_GATEHOUSE_FORCE_FIELD_1, 0x31A, 1, 0xB}};
ActorData D_808004C0_chklungodoors = {MARKER_0AC_DOOR, PROP_41F_KLUNGO_FIGHT_DOOR_1, ASSET_7AE_MODEL_KLUNGO_FIGHT_DOOR, 4, NULL, func_80800234_chklungodoors, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800018_chklungodoors,
    actor_new, {{-32760, 11266}}, func_80800300_chklungodoors, NULL};
ActorData D_80800508_chklungodoors = {MARKER_0AC_DOOR, PROP_420_KLUNGO_FIGHT_DOOR_2, ASSET_7AE_MODEL_KLUNGO_FIGHT_DOOR, 1, NULL, func_80800234_chklungodoors, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800018_chklungodoors,
    actor_new, {{-32760, 11266}}, func_80800300_chklungodoors, NULL};
s16 D_80800550_chklungodoors[16] = {19, SFX_5B7_FORCE_FIELD_LOOP, 1, 200, 2000, 10, 358, 22, 32000, 0, 0, 0, 0, 0, 0, 0};

ActorData* chklungodoors_entrypoint_0(void)
{
    return &D_808004C0_chklungodoors;
}
ActorData* chklungodoors_entrypoint_1(void)
{
    return &D_80800508_chklungodoors;
}

void func_80800018_chklungodoors(Actor* arg0)
{
    s32 i;
    KlungoDoorInfo* info;
    s32 made;

    info = NULL;
    for (i = 0; i < 3; i++) {
        if (map_getCurrent() == D_80800490_chklungodoors[i].map) {
            info = &D_80800490_chklungodoors[i];
            KLUNGODOORS_DATA(arg0)->unk10 = i;
            break;
        }
    }
    func_80102FDC(arg0, info->scale);
    func_8010A800(arg0, 0);
    if (arg0->unk6C_9 == PROP_420_KLUNGO_FIGHT_DOOR_2) {
        if (info->isForcefield) {
            func_80103110(arg0, 1);
            made = _chdoormake_entrypoint_4(arg0, 0xA82A, info->unkC);
        } else {
            made = _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, info->height, 0x122, info->unkC);
        }
        if (made) {
            _chdoormake_entrypoint_5(arg0, 0.7f);
            _chdoormake_entrypoint_6(arg0, 2.0f);
            _chdoormake_entrypoint_8(arg0, info->unkF);
        }
    } else {
        if (info->isForcefield) {
            func_80103110(arg0, 1);
            made = _chdoormake_entrypoint_4(arg0, 0xA82A, -1);
        } else {
            made = _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, info->height, 0x122, -1);
        }
        if (made) {
            _chdoormake_entrypoint_5(arg0, 0.7f);
            _chdoormake_entrypoint_6(arg0, 0.25f);
            _chdoormake_entrypoint_8(arg0, info->unkF);
        }
    }
    if (info->isForcefield) {
        arg0->unk0->unk24_22 = MARKER_331_ELECTRIC_BARRIER;
        func_80103110(arg0, 1);
        actor_setCollision(arg0, made == 1);
    }
}

void func_80800234_chklungodoors(Actor* arg0)
{
    s32 alpha;

    _chdoor_update(arg0);
    if (D_80800490_chklungodoors[KLUNGODOORS_DATA(arg0)->unk10].isForcefield) {
        alpha = _subaddiefade_entrypoint_0(arg0);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, alpha > 0, D_80800550_chklungodoors);
        _subaddieaudioloop_entrypoint_0(arg0, ml_map_f(alpha, 0.0f, 255.0f, 0.7f, 1.4f));
        if (arg0->unk70_10 == 1 && timer_reachedZero(&KLUNGODOORS_DATA(arg0)->unk14)) {
            actor_enableCollision(arg0);
        }
    }
}

s32 func_80800300_chklungodoors(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];
    s32 sender[1];

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            switch (arg0->unk6C_9) {
                case PROP_41F_KLUNGO_FIGHT_DOOR_1:
                    func_80103140(arg0, D_80800490_chklungodoors[KLUNGODOORS_DATA(arg0)->unk10].sfx41F, arg0->unk0->unk16);
                    break;
                case PROP_420_KLUNGO_FIGHT_DOOR_2:
                    func_80103140(arg0, D_80800490_chklungodoors[KLUNGODOORS_DATA(arg0)->unk10].sfx420, arg0->unk0->unk16);
                    break;
            }
            break;

        case EVENT_07_ACTIVATE:
            if (D_80800490_chklungodoors[KLUNGODOORS_DATA(arg0)->unk10].isForcefield) {
                actor_disableCollision(arg0);
            }
            break;

        case EVENT_08_DEACTIVATE:
            if (D_80800490_chklungodoors[KLUNGODOORS_DATA(arg0)->unk10].isForcefield) {
                actor_disableCollision(arg0);
            }
            break;

        case EVENT_3F_ACTOR_HIT:
            sender[0] = arg2;
            func_800EC75C((Unk80132ED0 *) sender[0], pos);
            _chelectricfence_entrypoint_1(arg0, pos);
            KLUNGODOORS_DATA(arg0)->unk14 = 0.2f;
            actor_disableCollision(arg0);
            return TRUE;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}
