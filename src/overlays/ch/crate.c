#include "ch/crate.h"

typedef struct {
    /* 0x00 */ f32 pos[3];
} CrateData;

#define CRATE_DATA(a) ((CrateData*)(a)->actorData)

void func_80800104_chcrate(Actor* arg0);
s32 func_808003AC_chcrate(s32 variant);

extern void _bsbtrot_entrypoint_10(PlayerState *);

s32 func_80800380_chcrate(Actor *actor);
void func_80800024_chcrate(Actor* arg0);
s32 func_80800064_chcrate(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800410_chcrate = {
    MARKER_02A_CRATE, PROP_1F0_CRATE_1, ASSET_6A2_MODEL_CRATE_1, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0, {{16384,
    2064}}, NULL, func_80108ED0, 0, 0, func_80800024_chcrate, actor_new, {{-32760, 11280}},
    func_80800064_chcrate, NULL
};
ActorData D_80800458_chcrate = {
    MARKER_33F_CRATE_2, PROP_3BC_CRATE_2, ASSET_6FE_MODEL_CRATE_2, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0,
    {{16384, 2064}}, NULL, func_80108ED0, 0, 0, func_80800024_chcrate, actor_new, {{-32760,
    11280}}, func_80800064_chcrate, NULL
};
ActorData D_808004A0_chcrate = {
    MARKER_02A_CRATE, PROP_3C2_CRATE_3, ASSET_700_MODEL_CRATE_3, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0, {{16384,
    2064}}, NULL, func_80108ED0, 0, 0, func_80800024_chcrate, actor_new, {{-32760, 11280}},
    func_80800064_chcrate, NULL
};
s16 D_808004E8_chcrate[8] = {19, SFX_407_EGGSHELL_BREAKING, 22, 32000, 13, 192, 217, 0};
s16 D_808004F8_chcrate[8] = {19, SFX_40B_WOOD_BREAKING_1, 22, 28000, 13, 217, 243, 0};
s16 D_80800508_chcrate[26] = {
    29, ASSET_6A3_MODEL_CRATE_PIECE, 20, 6, 0, 45, 450, 550, 27, -600, -400, 34, 128, 153, 76, 102, 30, 20, 20, 31,
    -32640, -32768, 13, 100, 0, 0
};
s16 D_8080053C_chcrate[10] = {0, PROP_21A_TURBO_TRAINERS, PROP_22E_WADING_BOOTS, PROP_3DB_SPRINGY_STEP_SHOES, PROP_16A_CLAW_CLAMBER_BOOTS, PROP_210_SHOCK_SPRING_PAD, PROP_211_BEEHIVE, 0, PROP_4A6_FEATHER_NEST, PROP_1E9_EGG_NEST};

ActorData* chcrate_entrypoint_0(void)
{
    return &D_80800410_chcrate;
}
ActorData* chcrate_entrypoint_1(void)
{
    return &D_80800458_chcrate;
}
ActorData* chcrate_entrypoint_2(void)
{
    return &D_808004A0_chcrate;
}

void func_80800024_chcrate(Actor* arg0)
{
    s32 flag;

    flag = func_80800380_chcrate(arg0);
    if (flag && flag_getValue(flag)) {
        actor_mark_delete(arg0);
    }
}

s32 func_80800064_chcrate(Actor* arg0, s32 msg, s32 arg2)
{
    ActorMarker* model;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            model = *(ActorMarker**)&arg2;
            func_800EC398(model, CRATE_DATA(arg0)->pos);
            CRATE_DATA(arg0)->pos[1] += func_800EC708(model);
            _chexploder_entrypoint_4(arg0, &model->unk0->unk4, 4);
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_80800104_chcrate(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800104_chcrate(Actor* arg0)
{
    Actor* exploder;
    s32 flag;

    exploder = actorList_getFromMarker(event_getPointer());
    flag = func_80800380_chcrate(arg0);
    _chexploder_entrypoint_12(exploder, 0x32);
    func_800BBCB8(arg0->position, CRATE_DATA(arg0)->pos, arg0->scale, 10, D_80800508_chcrate);
    func_801096C8(arg0, 0);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004E8_chcrate);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004F8_chcrate);
    if ((s32)arg0->unk74_7 >= 0x33) {
        s32 x[1];
        s32 y[1];
        s32 z[1];
        s32 rotation[1];
        s32 variant[1];

        x[0] = arg0->position[0];
        y[0] = arg0->position[1];
        z[0] = arg0->position[2];
        rotation[0] = arg0->rotation[1];
        variant[0] = arg0->unk74_7;
        _chbaddiesetup_entrypoint_5(_chcrate_entrypoint_3, x[0], y[0], z[0], rotation[0], variant[0]);
    } else if (flag) {
        flag_setValueTrue(flag);
    }
    if (flag) {
        actor_mark_delete(arg0);
    } else {
        func_80101FDC(arg0, 2);
        func_80103110(arg0, 0);
        actor_disableCollision(arg0);
        func_8010A624(arg0);
        arg0->unk64_16 = 0;
    }
}

void chcrate_entrypoint_3(s32 x, s32 y, s32 z, s32 rotation, s32 variant)
{
    f32 pos[3];
    Actor* spawned;

    spawned = NULL;
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    switch (variant) {
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x3A:
        case 0x3B:
            spawned = actor_spawnWithYaw_f32(func_808003AC_chcrate(variant), pos, rotation);
            spawned->unk74_7 = 0x32;
            break;

        case 0x39:
            if (!collectable_isCollected(EMPTY_HONEYCOMB_6_GGM_TRAIN_STATION, TYPE_2_EMPTY_HONEYCOMB)) {
                collectable_spawnItem(EMPTY_HONEYCOMB_6_GGM_TRAIN_STATION, TYPE_2_EMPTY_HONEYCOMB, pos, 3, NULL);
            }
            break;
    }
    if (spawned != NULL) {
        spawned->unk70_17 = 1;
    }
}

// 'Crate opened' flag: 0xA40 + 0x31 - placement parameter; 0 if parameter >= 0x32
s32 func_80800380_chcrate(Actor *actor)
{
    u32 placement_param;
    int flag_offset;
    placement_param = actor->unk74_7;
    if ((s32) placement_param < 0x32) {
        return (flag_offset = 0x31 - actor->unk74_7) + FLAG3_A40_GI_FLOOR_2_CRATE_OPENED;
    }
    return 0;
}

s32 func_808003AC_chcrate(s32 variant)
{
    s32 i;

    i = variant - 0x32;
    if (i > 0) {
        return D_8080053C_chcrate[i];
    }
    return 0;
}
