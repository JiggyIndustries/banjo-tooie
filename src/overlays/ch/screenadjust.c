#include "ch/screenadjust.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
} ScreenadjustData;

#define SCREENADJUST_DATA(a) ((ScreenadjustData *) (a)->actorData)

void func_80800000_chscreenadjust(Actor* arg0);
void func_8080037C_chscreenadjust(Actor* arg0, GraphicsBuffers* gfx);
s32 func_8080016C_chscreenadjust(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800430_chscreenadjust = {MARKER_158_GENERIC, PROP_1E8_SCREEN_ADJUST, 0xFFFF, 1, NULL, func_80800000_chscreenadjust, func_80102EC0, func_8080037C_chscreenadjust,
    0, 0, 0.0f, 0, 0, {{64, 4}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    8194}}, func_8080016C_chscreenadjust, NULL};

/* actorData[0] and [1] hold the x and y offset */
void func_80800000_chscreenadjust(Actor* arg0)
{
    f32 stick[2];
    f32 dt;

    dt = time_getDelta();
    controller_copyJoystick(0, stick);
    if (0.05f < mlAbsF(stick[0])) {
        SCREENADJUST_DATA(arg0)->unk0 += stick[0] * dt * 64.0f;
    }
    if (SCREENADJUST_DATA(arg0)->unk0 < -32.0f) {
        SCREENADJUST_DATA(arg0)->unk0 = -32.0f;
    } else if (32.0f < SCREENADJUST_DATA(arg0)->unk0) {
        SCREENADJUST_DATA(arg0)->unk0 = 32.0f;
    }
    if (0.05f < mlAbsF(stick[1])) {
        SCREENADJUST_DATA(arg0)->unk4 += stick[1] * dt * -64.0f;
    }
    if (SCREENADJUST_DATA(arg0)->unk4 < -40.0f) {
        SCREENADJUST_DATA(arg0)->unk4 = -40.0f;
    } else if (24.0f < SCREENADJUST_DATA(arg0)->unk4) {
        SCREENADJUST_DATA(arg0)->unk4 = 24.0f;
    }
    _glglobalsettings_entrypoint_6(SCREENADJUST_DATA(arg0)->unk0, SCREENADJUST_DATA(arg0)->unk4);
}

s32 func_8080016C_chscreenadjust(Actor* arg0, s32 msg, s32 arg2)
{
    s32 x;
    s32 y;

    if (msg == EVENT_95_ACTOR_SPAWNED) {
        _glglobalsettings_entrypoint_5(&x, &y);
        SCREENADJUST_DATA(arg0)->unk0 = x;
        SCREENADJUST_DATA(arg0)->unk4 = y;
        return TRUE;
    }
    return FALSE;
}

void func_808001E0_chscreenadjust(Gfx** gfx, s32 x, s32 y, s32 right, s32 bottom, s32 len, s32 thick, s32 r, s32 g, s32 b)
{
    func_800BC474(gfx, x, y, len, thick, r, g, b);
    func_800BC474(gfx, x, y, thick, len, r, g, b);
    func_800BC474(gfx, right - len, y, len, thick, r, g, b);
    func_800BC474(gfx, right - thick, y, thick, len, r, g, b);
    func_800BC474(gfx, x, bottom - thick, len, thick, r, g, b);
    func_800BC474(gfx, x, bottom - len, thick, len, r, g, b);
    func_800BC474(gfx, right - len, bottom - thick, len, thick, r, g, b);
    func_800BC474(gfx, right - thick, bottom - len, thick, len, r, g, b);
}

void func_8080037C_chscreenadjust(Actor* arg0, GraphicsBuffers* gfx)
{
    func_808001E0_chscreenadjust(&gfx->gfx, 0, 0, 304, 228, 64, 10, 0xFF, 0, 0);
    func_808001E0_chscreenadjust(&gfx->gfx, 32, 32, 272, 196, 32, 5, 0xFF, 0, 0);
}

ActorData* chscreenadjust_entrypoint_0(void)
{
    return &D_80800430_chscreenadjust;
}
