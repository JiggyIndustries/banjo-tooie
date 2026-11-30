#include "core2/anctrl.h"
#include "core1/heap.h"
#include "core2/time.h"
#include "core2/anim/animcache.h"
#include "core2/inflate.h"
#include "gl/introsyncDll.h"
#include "memory.h"

f32 func_8008B2AC(AnimCtrl *ctrl);

f32 func_8008A990(AnimCtrl *ctrl);
void func_8008AA0C(AnimCtrl *ctrl);
void func_8008AAC0(AnimCtrl *ctrl);
void func_8008AB84(AnimCtrl *ctrl);
void func_8008AC4C(AnimCtrl *ctrl);
void func_8008AEE4(AnimCtrl *ctrl, void (*matrices)(BoneTransformList *, s32));
void func_8008AF04(AnimCtrl *ctrl, s32 arg1);
void func_8008AFCC(AnimCtrl *ctrl);
void func_8008B238(AnimCtrl *ctrl, f32 *start, f32 *end);
u32 func_8008B29C(AnimCtrl *ctrl);
f32 func_8008B2D4(AnimCtrl *ctrl);
void func_8008B2DC(AnimCtrl *ctrl, f32 timer);
int func_8008B4C4(AnimCtrl *ctrl);

// Frame delta in seconds for the controller's timing mode (0 normal, 1 fixed 1/30, 2 intro sync).
f32 func_8008A990(AnimCtrl *ctrl)
{
    u32 timing_mode;

    timing_mode = ctrl->timing_mode;
    switch (timing_mode) {
        case 0:
            return time_getDelta();
        case 1:
            return 0.033333f;
        case 2:
            return _glintrosyncDll_entrypoint_5();
        default:
            return time_getDelta();
    }
}

// Advances the smooth-transition blend of the embedded animation.
void func_8008AA0C(AnimCtrl *ctrl)
{
    Animation *animation;
    f32 blend;
    if (ctrl->smooth) {
        animation = func_8008AEDC(ctrl);
        blend = func_8008C0D0(animation);
        if (blend < 1.0f) {
            blend += func_8008A990(ctrl) / ctrl->transition_duration;
            if (blend >= 1.0f) {
                func_8008C1F0(animation, 1);
                blend = 1.0f;
            }
            func_8008C1E4(animation, blend);
        }
    }
}

// Playback type 2: loops over the full range.
void func_8008AAC0(AnimCtrl *ctrl)
{
    Animation *animation;
    f32 step;
    f32 new_timer;
    animation = func_8008AEDC(ctrl);
    func_8008AA0C(ctrl);
    ctrl->timer = func_8008C0C8(animation);
    step = func_8008A990(ctrl) / func_8008B2AC(ctrl);
    if (!ctrl->direction)
        step = -step;
    new_timer = ctrl->timer + step;
    if (new_timer < 0.0f)
        new_timer += 1.0f;
    new_timer -= (s32) new_timer;
    func_8008C1C0(animation, new_timer);
}

// Playback type 4: loops over the subrange.
void func_8008AB84(AnimCtrl *ctrl)
{
    Animation *animation;
    AnimCtrl *state = ctrl;
    // Matching: stack padding needed for the match.
    s8 _sfpad[12];
    f32 delta;
    f32 step;
    f32 pos;
    f32 range;
    f32 phase;

    animation = func_8008AEDC(ctrl);
    func_8008AA0C(ctrl);
    state->timer = func_8008C0C8(animation);
    delta = func_8008A990(ctrl);
    step = delta / func_8008B2AC(ctrl);
    if (!state->direction) {
        step = -step;
    }
    pos = state->timer + step;
    if (state->subrange_end <= pos) {
        range = state->subrange_end - state->subrange_start;
        phase = (pos - state->subrange_start) / range;
        pos = state->subrange_start + (phase - (s32) phase) * range;
    }
    func_8008C1C0(animation, pos);
}

// Playback type 1: plays once, then switches to stopped (3).
void func_8008AC4C(AnimCtrl *ctrl)
{
    Animation *animation;
    f32 new_timer;
    f32 step;

    animation = func_8008AEDC(ctrl);
    func_8008AA0C(ctrl);
    ctrl->timer = func_8008C0C8(animation);
    step = func_8008A990(ctrl) / func_8008B2AC(ctrl);
    if (!ctrl->direction) {
        step = -step;
    }
    new_timer = ctrl->timer + step;
    if (new_timer < 0.0f) {
        new_timer = 0.0f;
        anctrl_setPlaybackType(ctrl, 3);
    } else if (new_timer > ctrl->subrange_end || new_timer > 0.999999f) {
        if (new_timer > ctrl->subrange_end)
            new_timer = ctrl->subrange_end;
        if (new_timer > 0.999999f)
            new_timer = 0.999999f;
        anctrl_setPlaybackType(ctrl, 3);
    } else {
        new_timer -= (f32) (s32) new_timer;
    }
    func_8008C1C0(animation, new_timer);
}

// Allocates and initializes a controller.
AnimCtrl *func_8008AD80(s32 unk_0)
{
    AnimCtrl *ctrl;

    ctrl = heap_alloc(func_8008C0B8() + offsetof(AnimCtrl, animation));
    func_8008B518(ctrl, unk_0);
    return ctrl;
}

void func_8008ADBC(AnimCtrl* arg0)
{
    func_8008B5E8(arg0);
    heap_free(arg0);
}

// Per-frame update: dispatches on the playback type.
void func_8008ADE4(AnimCtrl *ctrl)
{

    switch (ctrl->playback_type) {
        case 1:
            func_8008AC4C(ctrl);
            func_8008C1CC(&ctrl->animation, ctrl->unk1B_2);
            break;
        case 2:
            func_8008AAC0(ctrl);
            func_8008C1CC(&ctrl->animation, ctrl->unk1B_2);
            break;
        case 4:
            func_8008AB84(ctrl);
            func_8008C1CC(&ctrl->animation, ctrl->unk1B_2);
            break;
        case 3:
            func_8008AA0C(ctrl);
            func_8008C1CC(&ctrl->animation, ctrl->unk1B_2);
        case 0:
            break;
    }
}

AnimCtrl* func_8008AEB4(AnimCtrl* arg0)
{
    return defrag(arg0);
}

void anctrl_setIndex(AnimCtrl *ctrl, AssetId anim_id)
{
    ctrl->index = anim_id;
}

Animation *func_8008AEDC(AnimCtrl *ctrl)
{
    return &ctrl->animation;
}

void func_8008AEE4(AnimCtrl *ctrl, void (*matrices)(BoneTransformList *, s32))
{
    func_8008C1D4(&ctrl->animation, matrices);
}

void func_8008AF04(AnimCtrl *ctrl, s32 arg1)
{
    func_8008C1DC(&ctrl->animation, arg1);
}

void anctrl_reset(AnimCtrl *ctrl)
{
    ctrl->playback_type = 2;
    ctrl->default_start = 1;
    ctrl->timer = 0.0f;
    ctrl->start = 0.0f;
    anctrl_setSmoothTransition(ctrl, 1);
    anctrl_setSubrange(ctrl, 0, 1.0f);
    anctrl_setDuration(ctrl, 2.5678000450134277f);
    func_8008B1C8(ctrl, 0.2f);
    func_8008B188(ctrl, 1);
    func_8008B2E8(ctrl, func_800E6A00() ? 2 : 0);
}

// Puts the animation timer at the start position.
void func_8008AFCC(AnimCtrl *ctrl)
{
    if (ctrl->default_start) {
        if (ctrl->direction == 1) {
            func_8008C1C0(&ctrl->animation, 0.0f);
        } else {
            func_8008C1C0(&ctrl->animation, 0.999999f);
        }
    } else {
        func_8008C1C0(&ctrl->animation, ctrl->start);
    }

    ctrl->timer = func_8008C0C8(&ctrl->animation);
}

void anctrl_start(AnimCtrl *ctrl)
{
    if (ctrl->smooth && func_8008C0C0(&ctrl->animation)) {
        func_8008C0AC(&ctrl->animation);
        func_8008C1B8(&ctrl->animation, ctrl->index);
        func_8008AFCC(ctrl);
        func_8008C1E4(&ctrl->animation, 0.0f);
    } else {
        func_8008C270(&ctrl->animation);
        func_8008C1B8(&ctrl->animation, ctrl->index);
        func_8008AFCC(ctrl);
        func_8008C1E4(&ctrl->animation, 1.0f);
    }
}

void func_8008B10C(AnimCtrl *ctrl, f32 timer)
{
    func_8008C1C0(&ctrl->animation, timer);
}

void anctrl_setPlaybackType(AnimCtrl *ctrl, s32 type)
{
    ctrl->playback_type = type & 0xFFu;
    switch (type) {
        case 1:
        case 3:
            ctrl->unk1B_2 = 0;
            break;
        case 2:
        case 4:
            ctrl->unk1B_2 = 1;
    }
}

void func_8008B188(AnimCtrl *ctrl, s32 direction)
{
    ctrl->direction = direction;
}

void anctrl_setSmoothTransition(AnimCtrl *ctrl, s32 smooth)
{
    ctrl->smooth = smooth;
}

void anctrl_setDuration(AnimCtrl *ctrl, f32 duration)
{
    ctrl->duration = duration;
}

void func_8008B1C8(AnimCtrl *ctrl, f32 transition_duration)
{
    ctrl->transition_duration = transition_duration;
}

void anctrl_setSubrange(AnimCtrl *ctrl, f32 start, f32 end)
{
    ctrl->subrange_start = start - (s32) start;
    if (end != 1.0f) {
        ctrl->subrange_end = end - (s32) end;
    } else {
        ctrl->subrange_end = end;
    }
}

// Gets the subrange start and end.
void func_8008B238(AnimCtrl *ctrl, f32 *start, f32 *end)
{
    *start = ctrl->subrange_start;
    *end = ctrl->subrange_end;
}

void anctrl_setStart(AnimCtrl *ctrl, f32 start)
{
    // Clears the default-start flag.
    ctrl->default_start = 0;
    ctrl->start = start;
}

AssetId anctrl_getIndex(AnimCtrl *ctrl)
{
    return func_8008C0C0(&ctrl->animation);
}

s32 anctrl_getPlaybackType(AnimCtrl *ctrl)
{
    return ctrl->playback_type;
}

// Gets the direction flag.
s32 func_8008B28C(AnimCtrl *ctrl)
{
    return ctrl->direction;
}

// Gets the smooth-transition flag.
u32 func_8008B29C(AnimCtrl *ctrl)
{
    return ctrl->smooth;
}

// Gets the duration.
f32 func_8008B2AC(AnimCtrl *ctrl)
{
    return ctrl->duration;
}

f32 anctrl_getAnimTimer(AnimCtrl *ctrl)
{
    return func_8008C0C8(&ctrl->animation);
}

// Gets the controller's own timer.
f32 func_8008B2D4(AnimCtrl *ctrl)
{
    return ctrl->timer;
}

// Sets the controller's own timer.
void func_8008B2DC(AnimCtrl *ctrl, f32 timer)
{
    ctrl->timer = timer;
}

// Sets the timing mode read by func_8008A990.
void func_8008B2E8(AnimCtrl *ctrl, s32 timing_mode)
{
    ctrl->timing_mode = timing_mode;
}

void func_8008B304(AnimCtrl *ctrl)
{
    func_8008C038(&ctrl->animation);
}

s32 anctrl_isStopped(AnimCtrl *ctrl)
{
    return anctrl_getPlaybackType(ctrl) == 3;
}

// True if `target` was crossed between the controller timer and the animation timer.
int anctrl_isAt(AnimCtrl *ctrl, f32 target)
{
    f32 anim_timer;
    anim_timer = func_8008C0C8(&ctrl->animation);
    if (anim_timer == ctrl->timer)
        return 0;
    if (ctrl->direction == 1) {
        if (ctrl->timer < anim_timer) {
            return ctrl->timer <= target && target < anim_timer;
        } else {
            return ctrl->timer <= target || target < anim_timer;
        }
    }

    else {
        if (anim_timer < ctrl->timer) {
            return target <= ctrl->timer && anim_timer < target;
        } else {
            return target <= ctrl->timer || anim_timer < target;
        }
    }
}

// Sets the flag at bit 2 of byte 0x1B.
void func_8008B4A8(AnimCtrl * ctrl, s32 value)
{
    ctrl->unk1B_2 = value;
}

// Gets the flag at bit 2 of byte 0x1B.
int func_8008B4C4(AnimCtrl *ctrl)
{
    return ctrl->unk1B_2;
}

BoneTransformList *func_8008B4D4(AnimCtrl *ctrl)
{
    return func_8008C27C(&ctrl->animation);
}

s32 func_8008B4F4(void)
{
    return func_8008C0B8() + offsetof(AnimCtrl, animation);
}

// Initializes a controller with default settings.
void func_8008B518(AnimCtrl *ctrl, s32 unk_0)
{
    func_8008C124(&ctrl->animation, 1);
    ctrl->playback_type = 0;
    ctrl->index = 0;
    ctrl->default_start = 1;
    ctrl->timer = 0.0f;
    ctrl->start = 0.0f;
    if (func_800E6A00() != 0) {
        ctrl->timing_mode = 2;
    } else {
        ctrl->timing_mode = 0;
    }
    ctrl->unk1B_2 = 1;
    anctrl_setSubrange(ctrl, 0.0f, 1.0f);
    anctrl_setDuration(ctrl, 2.1234f);
    func_8008B1C8(ctrl, 0.2f);
    anctrl_setSmoothTransition(ctrl, 1);
    func_8008B188(ctrl, 1);
}

void func_8008B5E8(AnimCtrl *ctrl)
{
    func_8008C0D8(&ctrl->animation);
}
