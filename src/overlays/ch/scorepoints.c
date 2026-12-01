#include "ch/scorepoints.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 value;
    /* 0x14 */ s32 flags;
    /* 0x18 */ f32 offsetY;
} ScorePointsData;

#define SCOREPOINTS_DATA(a) ((ScorePointsData*)(a)->actorData)

void func_808000BC_chscorepoints(Actor* arg0);
void func_8080019C_chscorepoints(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chscorepoints(Actor* arg0);

ActorData D_808003C0_chscorepoints = {MARKER_33D_SCORE_POINTS, PROP_14E_SCORE_POINTS, 0xFFFF, 1, NULL, func_808000BC_chscorepoints, func_80105834, func_8080019C_chscorepoints,
    0, 0, 0.0f, 0, 0, {{2, 4}}, NULL, NULL, 0, 0, func_8080000C_chscorepoints, actor_new,
    {{-32768, 2}}, NULL, NULL};

ActorData* chscorepoints_entrypoint_0(void)
{
    return &D_808003C0_chscorepoints;
}

void func_8080000C_chscorepoints(Actor* arg0)
{
    char str[0x20];
    s32 len;

    string_setNull(str);
    string_IToA(str, SCOREPOINTS_DATA(arg0)->value);
    len = string_length(str);
    actor_reallocAdditionalMem(arg0, 0, len + 1);
    rare_memcpy(actor_getAdditionalMem(arg0, 0), str, len + 1);
    arg0->unk58 = 0.8f;
    if (SCOREPOINTS_DATA(arg0)->flags & 1) {
        if (SCOREPOINTS_DATA(arg0)->value < 0) {
            func_800FC660(0xF);
        } else {
            func_800FC660(0xE);
        }
    }
}

void func_808000BC_chscorepoints(Actor* arg0)
{
    s32 done;

    switch (arg0->unk70_10) {
        case 1:
            done = timer_reachedZero(&arg0->unk58);
            SCOREPOINTS_DATA(arg0)->offsetY = ml_sin_deg(func_800F12D4(arg0->unk58, 0.0f, 0.8f, 0.0f, 720.0f)) * 50.0f;
            if (done) {
                _subaddiefade_entrypoint_3(arg0);
                func_80101FDC(arg0, 2);
            }
            break;

        case 2:
            SCOREPOINTS_DATA(arg0)->offsetY = 0.0f;
            arg0->position[1] += time_getDelta() * 120.0f;
            break;
    }
}

void func_8080019C_chscorepoints(Actor* arg0, GraphicsBuffers* arg1)
{
    s32 id;
    s32 cam;
    f32 screen[2];
    f32 pos[3];
    s32 visible;
    s32 sp2C;
    char* str;

    id = arg0->unk54s;
    cam = func_800A89F8();
    graphics_resetTextParams();
    graphics_setTextAlpha(_subaddiefade_entrypoint_0(arg0));
    graphics_setTextFont(1);
    graphics_setTextPattern(arg0->unk50s);
    func_800B7F14(arg1);
    if (id == -1 || func_800A940C(id) == cam) {
        ml_vec3f_copy(pos, arg0->position);
        pos[1] += SCOREPOINTS_DATA(arg0)->offsetY;
        visible = func_800C4C34(cam, pos, screen, &sp2C);
        if (sp2C && visible) {
            str = actor_getAdditionalMem(arg0, 0);
            graphics_drawString(arg1, (s32)screen[0], (s32)screen[1], str);
        }
    }
    func_800B811C(arg1);
}

void chscorepoints_entrypoint_1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    f32 pos[3];
    Actor* actor;

    ml_vec3f_assign_value(pos, arg2, arg3, arg4);
    actor = actor_spawnWithYaw_f32(PROP_14E_SCORE_POINTS, pos, 0);
    SCOREPOINTS_DATA(actor)->value = arg0;
    SCOREPOINTS_DATA(actor)->flags = arg5;
    actor->unk54s = arg1;
    actor->unk50s = func_800D3DA4(arg1) + 0xC29;
}

void chscorepoints_entrypoint_2(s32 arg0, s32 arg1, f32* arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_6(&_chscorepoints_entrypoint_1, arg0, arg1, (s32)arg2[0], (s32)arg2[1], (s32)arg2[2], arg3);
}
