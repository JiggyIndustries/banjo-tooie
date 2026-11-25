#include "core2/anctrl.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "core2/1E64F00.h"
#include "core2/1EBE020.h"
#include "gl/introsyncDll.h"
#include "memory.h"

// What AnimCtrl really is.
typedef struct {
    /* 0x00 */ f32 timer;
    /* 0x04 */ f32 subrange_start;
    /* 0x08 */ f32 subrange_end;
    /* 0x0C */ f32 duration;
    /* 0x10 */ f32 transition_duration;
    /* 0x14 */ f32 start;
    /* 0x18 */ s16 index;
    /* 0x1A */ u32 playback_type : 8;
    /* 0x1B */ u32 direction : 1;
    /* 0x1B */ u32 smooth : 1;
    /* 0x1B */ u32 default_start : 1;
    /* 0x1B */ u32 timing_mode : 2;
    /* 0x1B */ u32 unk1B_2 : 1;
    /* 0x1B */ u32 unk1B_1 : 1;
    /* 0x1B */ u32 unk1B_0 : 1;
    /* 0x1C */ Animation animation;
} AnCtrl;

f32 func_8008B2AC(AnCtrl *ctrl);

f32 func_8008A990(AnimCtrl *ctrl);
void func_8008AA0C(AnimCtrl *ctrl);
void func_8008AAC0(AnimCtrl *ctrl);
void func_8008AB84(AnimCtrl *ctrl);
void func_8008AC4C(AnimCtrl *ctrl);
int func_8008AEE4(AnimCtrl *ctrl, void (*matrices)(BoneTransformList *, s32));
int func_8008AF04(AnimCtrl *ctrl, s32 arg1);
void func_8008AFCC(AnimCtrl *ctrl);
int func_8008B238(AnCtrl *ctrl, f32 *start, f32 *end);
u32 func_8008B29C(AnCtrl *ctrl);
f32 func_8008B2D4(AnCtrl *ctrl);
int func_8008B2DC(AnCtrl *ctrl, f32 timer);
int func_8008B4C4(AnCtrl *ctrl);

// Frame delta in seconds for the controller's timing mode (0 normal, 1 fixed 1/30, 2 intro sync).
f32 func_8008A990(AnimCtrl *ctrl)
{
    u32 timing_mode;

    timing_mode = ((AnCtrl *) ctrl)->timing_mode;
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
    if (((AnCtrl *) ctrl)->smooth) {
        animation = func_8008AEDC(ctrl);
        blend = func_8008C0D0(animation);
        if (blend < 1.0f) {
            blend += func_8008A990(ctrl) / ((AnCtrl *) ctrl)->transition_duration;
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
    ((AnCtrl *) ctrl)->timer = func_8008C0C8(animation);
    step = func_8008A990(ctrl) / func_8008B2AC(ctrl);
    if (!((AnCtrl *) ctrl)->direction)
        step = -step;
    new_timer = ((AnCtrl *) ctrl)->timer + step;
    if (new_timer < 0.0f)
        new_timer += 1.0f;
    new_timer -= (s32) new_timer;
    func_8008C1C0(animation, new_timer);
}

// Playback type 4: loops over the subrange.
void func_8008AB84(AnimCtrl *ctrl)
{
    Animation *animation;
    AnCtrl *state = (AnCtrl *) ctrl;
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
    ((AnCtrl *) ctrl)->timer = func_8008C0C8(animation);
    step = func_8008A990(ctrl) / func_8008B2AC(ctrl);
    if (!((AnCtrl *) ctrl)->direction) {
        step = -step;
    }
    new_timer = ((AnCtrl *) ctrl)->timer + step;
    if (new_timer < 0.0f) {
        new_timer = 0.0f;
        anctrl_setPlaybackType(ctrl, 3);
    } else if (new_timer > ((AnCtrl *) ctrl)->subrange_end || new_timer > 0.999999f) {
        if (new_timer > ((AnCtrl *) ctrl)->subrange_end)
            new_timer = ((AnCtrl *) ctrl)->subrange_end;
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

    ctrl = heap_alloc(func_8008C0B8() + 0x1C);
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
    AnCtrl *bits = (AnCtrl *) ctrl;

    switch (((AnCtrl *) ctrl)->playback_type) {
        case 1:
            func_8008AC4C(ctrl);
            func_8008C1CC(ctrl->unk1C, bits->unk1B_2);
            break;
        case 2:
            func_8008AAC0(ctrl);
            func_8008C1CC(ctrl->unk1C, bits->unk1B_2);
            break;
        case 4:
            func_8008AB84(ctrl);
            func_8008C1CC(ctrl->unk1C, bits->unk1B_2);
            break;
        case 3:
            func_8008AA0C(ctrl);
            func_8008C1CC(ctrl->unk1C, bits->unk1B_2);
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
    ((AnCtrl *) ctrl)->index = anim_id;
}

s32 func_8008AEDC(AnimCtrl* ctrl)
{
    return ((s32)ctrl) + 0x1C;
}

int func_8008AEE4(AnimCtrl *ctrl, void (*matrices)(BoneTransformList *, s32))
{
    func_8008C1D4((s32) ctrl + 0x1C, matrices);
}

int func_8008AF04(AnimCtrl *ctrl, s32 arg1)
{
    func_8008C1DC((s32) ctrl + 0x1C, arg1);
}

void anctrl_reset(AnimCtrl *ctrl)
{
    ((AnCtrl *) ctrl)->playback_type = 2;
    ((AnCtrl *) ctrl)->default_start = 1;
    ((AnCtrl *) ctrl)->timer = 0.0f;
    ((AnCtrl *) ctrl)->start = 0.0f;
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
    AnCtrl *state = (AnCtrl *) ctrl;

if (state->default_start) {
    if (state->direction == 1) {
        func_8008C1C0(&state->animation, 0.0f);
    } else {
        func_8008C1C0(&state->animation, 0.999999f);
    }
} else {

func_8008C1C0(&state->animation, state->start);
}

state->timer = func_8008C0C8(&state->animation);
}

void anctrl_start(AnimCtrl *ctrl)
{
    if (((AnCtrl *) ctrl)->smooth && func_8008C0C0(ctrl->unk1C)) {
        func_8008C0AC(ctrl->unk1C);
        func_8008C1B8(ctrl->unk1C, ((AnCtrl *) ctrl)->index);
        func_8008AFCC(ctrl);
        func_8008C1E4(ctrl->unk1C, 0.0f);
    } else {
        func_8008C270(ctrl->unk1C);
        func_8008C1B8(ctrl->unk1C, ((AnCtrl *) ctrl)->index);
        func_8008AFCC(ctrl);
        func_8008C1E4(ctrl->unk1C, 1.0f);
    }
}

void func_8008B10C(AnimCtrl *ctrl, f32 timer)
{
    func_8008C1C0(ctrl->unk1C, timer);
}

void anctrl_setPlaybackType(ctrl, type) AnimCtrl *ctrl;
s32 type;
{
    AnCtrl *state = (AnCtrl *) ctrl;
    state->playback_type = type & 0xFFu;
    switch (type) {
        case 1:
        case 3:
            state->unk1B_2 = 0;
            break;
        case 2:
        case 4:
            state->unk1B_2 = 1;
    }
}

void func_8008B188(ctrl, direction) AnimCtrl *ctrl;
s32 direction;
{
    ((AnCtrl *) ctrl)->direction = direction;
}

void anctrl_setSmoothTransition(ctrl, smooth) AnimCtrl *ctrl;
s32 smooth;
{
    ((AnCtrl *) ctrl)->smooth = smooth;
}

void anctrl_setDuration(AnimCtrl *ctrl, f32 duration)
{
    ((AnCtrl *) ctrl)->duration = duration;
}

void func_8008B1C8(AnimCtrl *ctrl, f32 transition_duration)
{
    ((AnCtrl *) ctrl)->transition_duration = transition_duration;
}

void anctrl_setSubrange(AnimCtrl *ctrl, f32 start, f32 end)
{
    ((AnCtrl *) ctrl)->subrange_start = start - (s32) start;
    if (end != 1.0f) {
        ((AnCtrl *) ctrl)->subrange_end = end - (s32) end;
    } else {
        ((AnCtrl *) ctrl)->subrange_end = end;
    }
}

// Gets the subrange start and end.
func_8008B238(AnCtrl *ctrl, f32 *start, f32 *end)
{
    *start = ctrl->subrange_start;
    *end = ctrl->subrange_end;
}

void anctrl_setStart(AnimCtrl *ctrl, f32 start)
{
    // Clears the default-start flag.
    ((AnCtrl *) ctrl)->default_start = 0;
    ((AnCtrl *) ctrl)->start = start;
}

AssetId anctrl_getIndex(AnimCtrl *ctrl)
{
    return func_8008C0C0(ctrl->unk1C);
}

s32 anctrl_getPlaybackType(AnimCtrl *ctrl)
{
    return ((AnCtrl *) ctrl)->playback_type;
}

// Gets the direction flag.
s32 func_8008B28C(AnimCtrl *ctrl)
{
    return ((AnCtrl *) ctrl)->direction;
}

// Gets the smooth-transition flag.
u32 func_8008B29C(AnCtrl *ctrl)
{
    return ctrl->smooth;
}

// Gets the duration.
f32 func_8008B2AC(AnCtrl *ctrl)
{
    return ctrl->duration;
}

f32 anctrl_getAnimTimer(AnimCtrl *ctrl)
{
    return func_8008C0C8(ctrl->unk1C);
}

// Gets the controller's own timer.
f32 func_8008B2D4(AnCtrl *ctrl)
{
    return ctrl->timer;
}

// Sets the controller's own timer.
func_8008B2DC(AnCtrl *ctrl, f32 timer)
{
    ctrl->timer = timer;
}

// Sets the timing mode read by func_8008A990.
void func_8008B2E8(ctrl, timing_mode) AnimCtrl *ctrl;
s32 timing_mode;
{
    ((AnCtrl *) ctrl)->timing_mode = timing_mode;
}

void func_8008B304(AnimCtrl *ctrl)
{
    func_8008C038(ctrl->unk1C);
}

s32 anctrl_isStopped(AnimCtrl *ctrl)
{
    return anctrl_getPlaybackType(ctrl) == 3;
}

// True if `target` was crossed between the controller timer and the animation timer.
int anctrl_isAt(AnimCtrl *ctrl, f32 target)
{
    f32 anim_timer;
    anim_timer = func_8008C0C8(ctrl->unk1C);
    if (anim_timer == ((AnCtrl *) ctrl)->timer)
        return 0;
    if (((AnCtrl *) ctrl)->direction == 1) {
        if (((AnCtrl *) ctrl)->timer < anim_timer) {
            return ((AnCtrl *) ctrl)->timer <= target && target < anim_timer;
        } else {

return ((AnCtrl *) ctrl)->timer <= target || target < anim_timer;
}
}

else
{
    if (anim_timer < ((AnCtrl *) ctrl)->timer) {
        return target <= ((AnCtrl *) ctrl)->timer && anim_timer < target;
    } else {
        return target <= ((AnCtrl *) ctrl)->timer || anim_timer < target;
    }
}
}

// Sets the flag at bit 2 of byte 0x1B.
void func_8008B4A8(AnimCtrl * ctrl, s32 value)
{
    ((AnCtrl *) ctrl)->unk1B_2 = value;
}

// Gets the flag at bit 2 of byte 0x1B.
int func_8008B4C4(AnCtrl *ctrl)
{
    return ctrl->unk1B_2;
}

s32 func_8008B4D4(AnimCtrl *ctrl)
{
    func_8008C27C(ctrl->unk1C);
}

s32 func_8008B4F4(void)
{
    return func_8008C0B8() + 0x1C;
}

// Initializes a controller with default settings.
void func_8008B518(ctrl, unk_0) AnimCtrl *ctrl;
s32 unk_0;
{
    func_8008C124(ctrl->unk1C, 1);
    ((AnCtrl *) ctrl)->playback_type = 0;
    ((AnCtrl *) ctrl)->index = 0;
    ((AnCtrl *) ctrl)->default_start = 1;
    ((AnCtrl *) ctrl)->timer = 0.0f;
    ((AnCtrl *) ctrl)->start = 0.0f;
    if (func_800E6A00() != 0) {
        ((AnCtrl *) ctrl)->timing_mode = 2;
    } else {
        ((AnCtrl *) ctrl)->timing_mode = 0;
    }
    ((AnCtrl *) ctrl)->unk1B_2 = 1;
    anctrl_setSubrange(ctrl, 0.0f, 1.0f);
    anctrl_setDuration(ctrl, 2.1234f);
    func_8008B1C8(ctrl, 0.2f);
    anctrl_setSmoothTransition(ctrl, 1);
    func_8008B188(ctrl, 1);
}

void func_8008B5E8(AnimCtrl *ctrl)
{
    func_8008C0D8(ctrl->unk1C);
}
