#include "ch/quizremotectrl.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 distance;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 timer;
} QuizRemoteCtrlData;

#define REMOTECTRL_DATA(a) ((QuizRemoteCtrlData*)(a)->actorData)

void func_808002C8_chquizremotectrl(Actor* arg0);
void func_80800410_chquizremotectrl(Actor* arg0, GraphicsBuffers* arg1);
void func_808003A0_chquizremotectrl(Actor *arg0);
void func_808003A8_chquizremotectrl(Actor* arg0);
s32 func_808005E4_chquizremotectrl(Actor* arg0, s32 arg1, s32 arg2);

f32 D_80800650_chquizremotectrl[3] = {0.0f, 562.5f, -1125.0f};
// BUG: the sign's rotation is read as three angles, the third being D_80800664_chquizremotectrl after it.
#ifdef AVOID_UB
f32 D_8080065C_chquizremotectrl[3] = {0.0f, 0.0f, 0.0f};
#define D_80800664_chquizremotectrl D_8080065C_chquizremotectrl[2]
#else
f32 D_8080065C_chquizremotectrl[2] = {0.0f, 0.0f};
f32 D_80800664_chquizremotectrl = 0.0f;
#endif
ActorData D_80800668_chquizremotectrl = {MARKER_158_GENERIC, PROP_217_QUIZ_REMOTE_CTRL, ASSET_9A0_MODEL_TOWER_OF_TRAGEDY_UNKNOWN, 1, NULL, func_808002C8_chquizremotectrl, func_80105834, func_80800410_chquizremotectrl,
    0, 0, 0.0f, 0, 0, {{64, 1028}}, func_808003A0_chquizremotectrl, NULL, 0, 0, func_808003A8_chquizremotectrl,
    actor_new, {{-32768, 2}}, func_808005E4_chquizremotectrl, NULL};

void func_80800000_chquizremotectrl(Actor* arg0, s32 arg1)
{
    switch (arg1) {
        case 0:
            arg0->unk54 = 0.0f;
            arg0->unk50 = 0.5f;
            break;

        case 1:
            break;

        case 2:
            arg0->unk54 = 1.0f;
            break;

        case 3:
            break;
    }
    arg0->unk79_4 = arg1;
}

void func_80800068_chquizremotectrl(Actor* arg0)
{
    switch (arg0->unk79_4) {
        case 1:
            if (timer_reachedZero_dupe(&arg0->unk50)) {
                func_80800000_chquizremotectrl(arg0, 2);
            }
            arg0->unk54 = ml_map_f(arg0->unk50, 0.5f, 0.0f, 0.0f, 1.0f);
            break;

        case 3:
            if (timer_reachedValueInc(&arg0->unk50, 0.5f)) {
                func_80800000_chquizremotectrl(arg0, 0);
            }
            arg0->unk54 = ml_map_f(arg0->unk50, 0.0f, 0.5f, 1.0f, 0.0f);
            break;
    }
}

void func_8080012C_chquizremotectrl(Actor* arg0)
{
    s32 player;

    player = _suquiz_entrypoint_26();
    switch (func_800A5854(player)) {
        case 5:
        case 6:
        case 8:
            _capod_entrypoint_13(arg0->unk0, NULL, player, 0x834);
            break;

        case 2:
            _capod_entrypoint_21(arg0->unk0, NULL, player, 0x814);
            break;
    }
    func_80800000_chquizremotectrl(arg0, 0);
}

void func_808001BC_chquizremotectrl(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 1:
            if (_settings_isWideScreenEnabled()) {
                REMOTECTRL_DATA(arg0)->distance = -300.0f;
            } else {
                REMOTECTRL_DATA(arg0)->distance = -500.0f;
            }
            func_800FC660(0x1E);
            REMOTECTRL_DATA(arg0)->timer = 1.0f;
            func_8080012C_chquizremotectrl(arg0);
            break;

        case 2:
            func_800FC74C(0x1E);
            arg0->unk58 = _suquiz_entrypoint_8(0);
            func_80800000_chquizremotectrl(arg0, 1);
            break;

        case 3:
            func_800FC660(0x1D);
            REMOTECTRL_DATA(arg0)->timer = 1.0f;
            func_80800000_chquizremotectrl(arg0, 3);
            break;

        case 5:
            func_800FC74C(0x1D);
            _suquiz_entrypoint_25();
            break;
    }
}

void func_808002C8_chquizremotectrl(Actor* arg0)
{
    _suquiz_entrypoint_1();
    switch (arg0->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe(&REMOTECTRL_DATA(arg0)->timer)) {
                func_808001BC_chquizremotectrl(arg0, 2);
            }
            break;

        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58) || _suquiz_entrypoint_5()) {
                func_808001BC_chquizremotectrl(arg0, 3);
            }
            break;

        case 3:
            if (timer_reachedZero_dupe(&REMOTECTRL_DATA(arg0)->timer)) {
                func_808001BC_chquizremotectrl(arg0, 4);
            }
            break;

        case 4:
            func_808001BC_chquizremotectrl(arg0, 5);
            break;

        case 5:
            break;
    }
    func_80800068_chquizremotectrl(arg0);
}

void func_808003A0_chquizremotectrl(Actor *arg0)
{
}
void func_808003A8_chquizremotectrl(Actor* arg0)
{
    func_800CEA38(0, 1);
    ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
    arg0->rotation[2] = 0.0f;
    arg0->rotation[0] = 0.0f;
    arg0->rotation[1] = 0.0f;
    func_808001BC_chquizremotectrl(arg0, 1);
}

void func_80800410_chquizremotectrl(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 scale;
    f32 position[3];
    f32 rotation[3];

    _suquiz_entrypoint_13(position);
    _suquiz_entrypoint_14(rotation);
    ml_translateAngleDist_3D(position, -rotation[0], rotation[1], arg0->unk54 * REMOTECTRL_DATA(arg0)->distance);
    switch (arg0->unk70_10) {
        case 1:
            scale = ml_map_f(REMOTECTRL_DATA(arg0)->timer, 1.0f, 0.0f, 1.0f, 0.0f);
            D_80800664_chquizremotectrl = scale * 360.0f;
            break;

        case 2:
            scale = 0.0f;
            break;

        case 3:
            scale = ml_map_f(REMOTECTRL_DATA(arg0)->timer, 1.0f, 0.0f, 0.0f, 1.0f);
            D_80800664_chquizremotectrl = scale * 360.0f;
            break;

        case 4:
        case 5:
            scale = 1.0f;
            D_80800664_chquizremotectrl = 0.0f;
            break;
    }
    viewport_backupState();
    viewport_setNearAndFar(50.0f, 2000.0f);
    viewport_setPositionAndRotation(position, rotation);
    viewport_update();
    viewport_setRenderPerspectiveMatrix(arg1);
    depthbuffer_clear(&arg1->gfx);
    gfx_setColorImageToTarget(&arg1->gfx);
    if (scale > 0.0f) {
        modelRender_draw(arg1, D_80800650_chquizremotectrl, D_8080065C_chquizremotectrl, scale, NULL, asset_load(ASSET_9A1_MODEL_TOWER_OF_TRAGEDY_SIGN));
    }
    actor_draw(arg0, arg1);
    viewport_restoreState();
    viewport_setRenderPerspectiveMatrix(arg1);
}

s32 func_808005E4_chquizremotectrl(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_0B_CAMERA_PATH_ENDED) {
        return 3;
    }
    return FALSE;
}

ActorData* chquizremotectrl_entrypoint_0(void)
{
    return &D_80800668_chquizremotectrl;
}
