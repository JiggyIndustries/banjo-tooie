#include "ch/gold/snakehead.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} GoldSnakeheadData;

#define GOLDSNAKEHEAD_DATA(a) ((GoldSnakeheadData *) (a)->actorData)

void func_80800324_chgoldsnakehead(Actor* arg0, s32 arg1);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_8080015C_chgoldsnakehead(Actor* arg0);
void func_808002B4_chgoldsnakehead(Actor* arg0, GraphicsBuffers* arg1);
void func_80800024_chgoldsnakehead(Actor* arg0);
s32 func_808003A8_chgoldsnakehead(Actor* arg0, s32 msg, s32 arg2);
void func_808003E0_chgoldsnakehead(Actor* arg0);
void func_80800440_chgoldsnakehead(Actor* arg0);

s16 D_808004F0_chgoldsnakehead[12] = {19, SFX_3F1_RUBBING, 13, 204, 256, 22, 28000, 1, 1250, 5000, 0, 0};
ActorData D_80800508_chgoldsnakehead = {MARKER_155_MT_GOLD_SNAKE_HEAD, PROP_10D_MT_GOLD_SNAKE_HEAD, ASSET_658_MODEL_MT_GOLD_SNAKE_HEAD, 1, NULL, func_8080015C_chgoldsnakehead, func_80105834, func_808002B4_chgoldsnakehead,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800024_chgoldsnakehead,
    actor_new, {{-32768, 11264}}, func_808003A8_chgoldsnakehead, NULL};
ActorData D_80800550_chgoldsnakehead = {MARKER_0AC_DOOR, PROP_10E_MT_TREASURE_CHAMBER_DOOR, ASSET_657_MODEL_MT_TREASURE_CHAMBER_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_808003E0_chgoldsnakehead,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};
ActorData D_80800598_chgoldsnakehead = {MARKER_0AC_DOOR, PROP_4C9_MT_TREASURE_CHAMBER_TOP_DOOR, ASSET_657_MODEL_MT_TREASURE_CHAMBER_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800440_chgoldsnakehead,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};

ActorData* chgoldsnakehead_entrypoint_0(void)
{
    return &D_80800508_chgoldsnakehead;
}
ActorData* chgoldsnakehead_entrypoint_1(void)
{
    return &D_80800550_chgoldsnakehead;
}
ActorData* chgoldsnakehead_entrypoint_2(void)
{
    return &D_80800598_chgoldsnakehead;
}
void func_80800024_chgoldsnakehead(Actor* arg0)
{
    Prop* prop;
    f32 pos[3];
    Actor* other;
    s32 iter;

    prop = _gccubesearch_entrypoint_1(PROP_1EA_MT_GOLD_SNAKE_HEAD_MIRROR, arg0->position);
    if (flag_getValue(FLAG_18B_MT_TREASURE_CHAMBER_DOOR_OPEN)) {
        actor_mark_delete(arg0);
        return;
    }
    _gspropctrl_entrypoint_11(prop, pos);
    if (pos[2] <= arg0->position[2]) {
        for (other = _subaddiefind_entrypoint_2(PROP_10D_MT_GOLD_SNAKE_HEAD, &iter); other != NULL; other = _subaddiefind_entrypoint_3(PROP_10D_MT_GOLD_SNAKE_HEAD, &iter)) {
            if (other->unk74_7 == arg0->unk74_7 && other != arg0) {
                break;
            }
        }
        arg0->position[0] = other->position[0];
        arg0->position[1] = other->position[1];
        arg0->position[2] = pos[2] + pos[2] - other->position[2];
    }
    if ((s32)arg0->unk74_7 > 50) {
        arg0->unk0->unk28_13 = TRUE;
    } else {
        arg0->unk0->unk28_13 = FALSE;
    }
    func_80103014(arg0);
    flag_setMultipleValue(MT_SPECIFIC_FLAG_6_SNAKE_HEADS_SHOT, 0, 3);
}

void func_8080015C_chgoldsnakehead(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            coMusicPlayer_playMusic(0xE, 0x7FBC);
            ml_vec3f_copy(GOLDSNAKEHEAD_DATA(arg0)->unk0, arg0->position);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004F0_chgoldsnakehead);
            func_80101FDC(arg0, 3);
        case 3:
            arg0->unk50 = rand_fBounded(-10.0f, 10.0f);
            arg0->unk54 = rand_fBounded(-15.0f, 15.0f);
            func_80102B2C(arg0, 5.0f);
            func_80102B6C(arg0, 5.0f);
            ml_translateAngleDist_3D(arg0->position, arg0->rotation[0], arg0->rotation[1] + 90.0f, rand_fBounded(50.0f, 250.0f) * time_getDelta());
            if (GOLDSNAKEHEAD_DATA(arg0)->unk0[0] + 125.0f < arg0->position[0]) {
                _subaddiefade_entrypoint_3(arg0);
            }
            break;
    }
}

void func_808002B4_chgoldsnakehead(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(1, arg0->unk0->unk28_13 ? FALSE : TRUE);
    modelRender_setAppendageVisibility(2, arg0->unk0->unk28_13);
    actor_draw(arg0, arg1);
}

void func_80800324_chgoldsnakehead(Actor* arg0, s32 arg1)
{
    s32 count;

    actor_disableCollision(arg0);
    func_80101FDC(arg0, 2);
    func_80102FE8(arg0, 0);
    func_80103110(arg0, 1);
    count = flag_getMultipleValue(MT_SPECIFIC_FLAG_6_SNAKE_HEADS_SHOT, 3) + 1;
    flag_setMultipleValue(MT_SPECIFIC_FLAG_6_SNAKE_HEADS_SHOT, count, 3);
    if (count == 6) {
        event_sendToActorsOfType(PROP_10E_MT_TREASURE_CHAMBER_DOOR, EVENT_07_ACTIVATE, 0);
    }
}

s32 func_808003A8_chgoldsnakehead(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_40_ACTOR_KILLED) {
        func_80800324_chgoldsnakehead(arg0, *(s32*)&arg2);
        return TRUE;
    }
    return FALSE;
}

void func_808003E0_chgoldsnakehead(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 0x41, FLAG_18B_MT_TREASURE_CHAMBER_DOOR_OPEN)) {
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_9(arg0, 0, 6, 0x10);
    }
}

void func_80800440_chgoldsnakehead(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 0x60, FLAG_59C_MT_TREASURE_CHAMBER_OPEN_TOP)) {
        _chdoormake_entrypoint_6(arg0, 3.0f);
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_12(arg0, 0, 0xD);
        _chdoormake_entrypoint_9(arg0, 0, 0x2B, 0x2900);
    }
    if (flag_getValue(FLAG_59C_MT_TREASURE_CHAMBER_OPEN_TOP) && !_glcutDll_entrypoint_19(0xD)) {
        actor_mark_delete(arg0);
    }
}
