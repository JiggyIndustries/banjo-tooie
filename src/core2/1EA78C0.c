#include "core2/1EA78C0.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/1E691A0.h"
#include "core2/1E96E60.h"
#include "core2/1E9A960.h"
#include "core2/1EABAC0.h"
#include "core2/1EAD6C0.h"
#include "core2/1EAEB40.h"
#include "core2/1EB45C0.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC4CC0.h"
#include "core2/1ECE0B0.h"

// The bit field of core2/1EB3750.c.
typedef struct {
    /* 0x00 */ s32 num_bits;
    /* 0x04 */ u32 unk4[];
} BitFieldBuffer;

extern BitFieldBuffer D_8012B020;
extern s32 func_800DAB54(BitFieldBuffer *, s32);
extern s32 _gspropctrl_entrypoint_0(Prop *);
extern s32 _gspropctrl_entrypoint_1(Prop *, s32 *);
extern void func_800DAA8C(BitFieldBuffer *, s32, s32);
extern void func_800DAAF8(BitFieldBuffer *, s32, s32);
extern void func_800DAB8C(BitFieldBuffer *, s32);
typedef struct {
    /* 0x00 */ f32 time;
    /* 0x04 */ f32 prev_time;
    /* 0x08 */ s16 prev_display;
    /* 0x0A */ s16 display;
    /* 0x0C */ f32 max_time;
    /* 0x10 */ s16 max_display;
    /* 0x12 */ s8 enable_count;
    /* 0x13 */ u8 paused;
    /* 0x14 */ u8 hold;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 sfx_active;
    /* 0x17 */ u8 pad17[0x1];
    /* 0x18 */ void (*callback)(s32, s32);
    /* 0x1C */ s32 callback_arg;
} Timer;

typedef struct {
    /* 0x000 */ Timer timers[9];
    /* 0x120 */ u8 sfx_handle;
    /* 0x121 */ u8 tick_sfx_on;
} TimerTable;

typedef struct {
    /* 0x00 */ s16 hud_id;
    /* 0x02 */ s16 has_tick_sfx;
    /* 0x04 */ u16 gate_flags;
} TimerConfig;

// What a water type does to the air meter.
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
} AirType;

typedef struct {
    /* 0x00 */ s16 water_stack[4];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 last_display;
    /* 0x0C */ u8 drowning;
    /* 0x0D */ u8 padD[0x3];
    /* 0x10 */ f32 saved_air;
    /* 0x14 */ f32 damage_interval;
    /* 0x18 */ f32 damage_timer;
    /* 0x1C */ s32 damage_arg;
} AirState;

extern TimerTable D_8012B030;
extern s32 func_800F6604(s32);
int func_800CE1A8();
int func_800CE21C();
void func_800CEC94();
// Returns 1 when the player-state conditions for the air meter hold.
s32 func_800CF580();
// Water type on top of the air stack, 0 if none.
s32 func_800CF640();
void func_800CF734();

Timer *func_800CE3E0();
void func_800CE3F4(Timer *timer, s32 slot);
void func_800CE438();
void func_800CE49C(Timer *timer, s32 slot, s32 update_hud);
s32 func_800CE59C(s32 slot, s32 cond_4, s32 cond_1, s32 cond_2, s32 cond_8);
void func_800CE83C(s32 slot, s32 paused);
int func_800CE980(s32 slot, f32 time, s32 skip_hud);
int func_800CE9E8(s32 slot, s32 display);
f32 func_800CEA60(s32 slot);
s32 func_800CEB08(Timer *timer, f32 threshold);
int func_800CEB54(s32 slot, f32 threshold);
int func_800CEB80(s32 slot, s32 value);
f32 func_800CEF00(s32 water_type);
f32 func_800CEF48(s32 water_type);
void func_800CF01C(void);
void func_800CF160(f32 interval, s32 damage_arg);
void func_800CF184();
void func_800CF190(void);
void func_800CF40C(s32 amount);

AirState D_8012B160;
// TU-NOTE: .rodata starts with these 16-byte constants (formerly asm/data/core2/1EA78C0.rodata.s);
// the zero words belong to the object, as the ROM alignment shows.
const struct {
    f32 x;
    f32 pad[3];
} D_801259B0 = {1.4142135f};
// TU-NOTE: .data is defined here in C, values taken from the ROM (formerly asm/data/core2/1EA78C0.data.s).
// Linker symbols inside these objects (undefined_syms.us.txt): D_8011AA12 = D_8011AA10 + 0x2,
// D_8011AA14 = +0x4, D_8011AA16 = +0x6, D_8011AA18 = +0x8, D_8011AA1A = +0xA,
// D_8011AA34 = D_8011AA30 + 0x4, D_8011AA8E = D_8011AA80 + 0xE.
u16 D_8011AA10[7][2] = {0x0, 0x0,   0x15D, 0x1,   0x26C, 0x2,   0x26D,
                        0x3, 0x26E, 0x4,   0x26F, 0x5,   0x270, 0x6};
static u32 D_8011AA10_rest[1] = {0x0};
TimerConfig D_8011AA30[9] = {0xCC,  0x0, 0xF, 0xCD,  0x0, 0xC, 0xCE, 0x0, 0xC,
                                      0xC9,  0x0, 0xC, 0xF4,  0x0, 0x4, 0xF6, 0x0, 0x4,
                                      0x104, 0x0, 0x4, 0x117, 0x0, 0x0, 0xCC, 0x0, 0x0};
s16 D_8011AA68[12] = {0x206, 0x13, 0x414, 0x1B, 0x2, 0x16, 0x7FFF, 0x0, 0x0, 0x0, 0x0, 0x0};
AirType D_8011AA80[8] = {
    {0.1f, 0x3E9, 0x4650, 1.2f, 0x0, 0x0, 0.0f},
    {10.0f, 0x46, 0x6D60, -1.0f, 0x11, 0x0, 2.0f},
    {6.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 2.0f},
    {3.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 2.0f},
    {0.5f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 1.0f},
    {15.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 3.0f},
    {12.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 3.0f},
    {2.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 2.0f},
};
// The ninth AirType; its unk10 is the first word of D_8011AB30 in core2/1EA9160.c.
static struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} D_8011AA80_rest = {6.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1};

// Group: actor-in-trigger-prop detection and per-map trigger-type presence bitset.
// Dispatches to func_800D5318 for each trigger prop whose area contains the actor.
void func_800CDFD0(Unk80132ED0* actor)
{
    s32 unused;
    s32 actor_pos[3];
    s32 prop_pos[3];
    s32 trigger_type;
    s32 radius;
    s16 pos_s16[3];
    Prop *prop;
    Prop *props_end;
    Cube **cube;
    trigger_type = func_800CE21C(actor->unk24_22);
    if (trigger_type == -1)
        return;
    if (func_800DAB54(&D_8012B020, trigger_type) != 1)
        return;
    func_800EC370(actor, pos_s16);
    actor_pos[0] = pos_s16[0];
    actor_pos[1] = pos_s16[1];
    actor_pos[2] = pos_s16[2];
    for (cube = func_800BDD24(actor_pos); *cube; cube++) {
        prop = func_800E9D68(*cube);
        props_end = func_800E9DD4(*cube) + prop;
        for (; prop < props_end; prop++) {
            if (_gspropctrl_entrypoint_0(prop) == trigger_type) {
                radius = _gspropctrl_entrypoint_1(prop, prop_pos);
                if (prop_pos[1] - radius < actor_pos[1] && actor_pos[1] < prop_pos[1] + radius) {
                    if (prop->unk12_7) {
                        if (func_800CE1A8(actor_pos, prop_pos, radius)) {
                            func_800D5318(prop, actor);
                        }
                    } else {
                        if (prop_pos[0] - radius < actor_pos[0] &&
                            actor_pos[0] < prop_pos[0] + radius &&
                            prop_pos[2] - radius < actor_pos[2] &&
                            actor_pos[2] < prop_pos[2] + radius) {
                            func_800D5318(prop, actor);
                        }
                    }
                }
            }
        }
    }
}

// Diamond-shaped (45 degree rotated square) area test.
int func_800CE1A8(actor_pos, prop_pos, radius)
int *actor_pos;
int *prop_pos;
int radius;
{
    int diag;
    int rot_u;
    int dz;
    int size;
    int rot_v;
    diag = radius * D_801259B0.x;
    rot_u = actor_pos[0] - prop_pos[0] + diag;
    dz = actor_pos[2] - prop_pos[2];
    rot_v = rot_u - dz;
    size = diag * 2;
    if (rot_u + dz < 0 || size < rot_u + dz)
        return 0;
    return rot_v > 0 && rot_v < size;
}

// Maps a marker id to a trigger type, -1 if none.
int func_800CE21C(marker_id)
s32 marker_id;
{
    s32 i;
    for (i = 0; i < 7; i++) {
        if (marker_id == D_8011AA10[i][0])
            return D_8011AA10[i][1];

}
return -1;
}

void func_800CE2DC(void)
{
    func_800DAA8C(&D_8012B020, 7, 2);
}

// Rebuilds the bitset of trigger types present in the current map.
void func_800CE308()
{
    Cube *cube;
    Cube *cubes_end;
    Prop *props_end;
    Prop *prop;

    func_800DAB8C(&D_8012B020, 0);
    func_800BE52C(&cube, &cubes_end);
    if (cube < cubes_end) {
        do {
            if (func_800E9DD4(cube) != 0) {
                prop = func_800E9D68(cube);
                props_end = func_800E9D90(cube);
                if (prop < props_end) {
                    do {
                        if (!prop->unk6_0) {
                            func_800DAAF8(&D_8012B020, prop->unkA_8, 1);
                        }
                        prop = (Prop *) ((u32) prop + 0x14);
                    } while (prop < props_end);
                }
            }
            cube++;
        } while (cube < cubes_end);

}
}

// Group: 9 countdown timer/meter slots with HUD display, expiry callbacks, gating and tick sfx.
// Timer table D_8012B030: 9 slots of 0x20 bytes. Slot 1 is the underwater air meter.
Timer *func_800CE3E0(slot)
s32 slot;
{
    return (Timer *) ((slot << 5) + (s32) D_8012B030.timers);
}

void func_800CE3F4(Timer *timer, s32 slot)
{
    func_800D2498(D_8011AA30[slot].hud_id, timer->display, 0);
}

void func_800CE438(timer, slot) Timer *timer;
s32 slot;
{
    timer->time =
        ml_map_f((f32) timer->display, 0.0f, (f32) timer->max_display, 0.0f, timer->max_time);
    func_800CE3F4(timer, slot);
}

void func_800CE49C(Timer *timer, s32 slot, s32 update_hud)
{
    timer->display =
        (s32) (ml_map_f(timer->time, 0.0f, timer->max_time, 1.0f,
                             (f32) timer->max_display + 1.0f) -
               0.0001f);
    if (update_hud)
        func_800CE3F4(timer, slot);
}

// Clears all timer slots.
void func_800CE524(void)
{
    s32 i;
    Timer *timer;
    for (i = 0; i < 9; i++) {
        timer = func_800CE3E0(i);
        timer->prev_display = 0;
        timer->display = timer->prev_display;
        timer->time = 0.0f;
        timer->prev_time = 0.0f;
        timer->sfx_active = 0;
        timer->unk15 = 0;
        timer->hold = 0;
        timer->enable_count = 0;
        timer->paused = 0;
        timer->callback = NULL;
        timer->callback_arg = 0;
    }
}

// Returns 0 if a gating flag of the slot matches an active condition.
s32 func_800CE59C(s32 slot, s32 cond_4, s32 cond_1, s32 cond_2, s32 cond_8)
{
    u16 gate_flags;
    gate_flags = D_8011AA30[slot].gate_flags;
    if ((cond_4 != 0) && (gate_flags & 4)) {
        return 0;
    }
    if ((cond_1 != 0) && (gate_flags & 1)) {
        return 0;
    }
    if ((cond_2 != 0) && (gate_flags & 2)) {
        return 0;
    }
    if ((cond_8 != 0) && (gate_flags & 8)) {
        return 0;
    }
    return 1;
}

// Per-frame update of all timer slots: countdown, expiry callback, HUD and sfx.
void func_800CE628(void)
{
    Timer *timer;
    f32 delta;
    s32 player;
    s32 cond_4;
    s32 cond_1;
    s32 cond_2;
    s32 cond_8;
    s32 slot;
    s32 allowed;
    void (*callback)(s32, s32);
    s32 callback_arg;
    if (func_800EA09C() == 2) {
        player = character_getActiveIndex();
        delta = func_800D9004();
        cond_4 = func_800DB9B0();
        cond_1 = func_800F6D24(player);
        cond_2 = func_800F8004(player);
        cond_8 = func_800F68B8(player);
        for (slot = 0; slot != 9; slot++) {
            timer = func_800CE3E0(slot);
            allowed = func_800CE59C(slot, cond_4, cond_1, cond_2, cond_8);

if (timer->enable_count > 0 && !timer->paused && !timer->hold && allowed) {
    timer->prev_time = timer->time;
    timer->prev_display = timer->display;
    timer->time -= delta;
    if (timer->time < 0.0f) {
        timer->time = 0.0f;
        if (timer->callback) {
            callback = timer->callback;
            callback_arg = timer->callback_arg;
            timer->callback = NULL;
            timer->callback_arg = 0;
            callback(slot, callback_arg);
        }
        timer->enable_count = 0;
    }
    func_800CE49C(timer, slot, 1);
}

if (D_8011AA30[slot].has_tick_sfx)
    func_800CEC94(timer, slot, allowed);
timer->hold = 0;

}
}
}

// Stops the timer sounds.
void func_800CE7DC(void)
{
    if (D_8012B030.sfx_handle != 0) {
        func_800C2FDC(D_8012B030.sfx_handle);
        D_8012B030.sfx_handle = 0;
    }
    if (D_8012B030.tick_sfx_on) {
        func_800FC74C(0x92);
        D_8012B030.tick_sfx_on = 0;
    }
}

void func_800CE83C(s32 slot, s32 paused)
{
    func_800CE3E0(slot)->paused = paused;
}

void func_800CE864(s32 slot)
{
    Timer *timer = func_800CE3E0(slot);
    timer->hold = 1;
}

void func_800CE88C(s32 slot, s32 enable)
{
    Timer *timer;

    timer = func_800CE3E0(slot);
    if (enable != 0) {
        timer->enable_count++;
        return;
    }
    if (timer->enable_count != 0) {
        timer->enable_count--;
    }
}

void func_800CE8D8(s32 slot, f32 time, s32 display)
{
    Timer *timer = func_800CE3E0(slot);
    timer->unk15 = 0;
    timer->callback = NULL;
    timer->max_display = timer->display = timer->prev_display = display;
    timer->time = timer->prev_time = timer->max_time = time;
}

void func_800CE928(s32 slot, void *callback, s32 callback_arg)
{
    Timer *timer;
    timer = func_800CE3E0(slot);
    timer->callback = callback;
    timer->callback_arg = callback_arg;
}

void *func_800CE95C(s32 slot)
{
    return func_800CE3E0(slot)->callback;
}

int func_800CE980(s32 slot, f32 time, s32 skip_hud)
{
    f32 value;
    Timer *timer;
    timer = func_800CE3E0(slot);
    value = time;
    if (timer->max_time < value) {
        timer->max_time = value;
    }
    timer->prev_time = value;
    timer->time = value;
    func_800CE49C(timer, slot, !skip_hud);
}

int func_800CE9E8(s32 slot, s32 display)
{
    // Matching: the casts to the same type below are needed for the match.
    Timer *timer;
    timer = func_800CE3E0(slot);
    if ((s16) timer->max_display < display) {
        timer->max_display = (s16) display;
    }
    timer->prev_display = (s16) display;
    timer->display = (s16) display;
    func_800CE438(timer, slot, display);
}

void func_800CEA38(s32 slot, s32 flag)
{
    Timer *timer;
    timer = func_800CE3E0(slot);
    timer->unk15 = flag;
}

f32 func_800CEA60(s32 slot)
{
    Timer *timer = func_800CE3E0(slot);
    return timer->time;
}

s32 func_800CEA84(s32 slot)
{
    Timer *timer;
    timer = func_800CE3E0(slot);
    return timer->display;
}

s32 func_800CEAA8(s32 slot)
{
    return func_800CE3E0(slot)->enable_count > 0;
}

s32 func_800CEAD0(s32 slot)
{
    f32 time;
    time = func_800CEA60(slot);
    return time == 0.0f;
}

// True when the time dropped past threshold this frame.
s32 func_800CEB08(Timer *timer, f32 threshold)
{
    if (timer->enable_count != 0) {
        if (threshold <= timer->prev_time) {
            if (timer->time < threshold) {
                return 1;
            }

}
}
return 0;
}

int func_800CEB54(s32 slot, f32 threshold)
{
    func_800CEB08(func_800CE3E0(slot), threshold);
}

// True when the displayed value dropped past value this frame.
int func_800CEB80(s32 slot, s32 value)
{
    Timer *timer;
    timer = func_800CE3E0(slot);
    if (timer->enable_count != 0 &&
        value < timer->prev_display &&
        value >= timer->display) {
        return 1;
    }
    return 0;
}

// Shows the slot's HUD item, or hides it when gated off.
void func_800CEBD8(s32 slot, s32 show)
{
    s32 player;
    short hud_id;
    s32 cond_2;
    s32 cond_1;
    s32 cond_4;
    player = character_getActiveIndex();
    if (show != 0) {
        cond_4 = func_800DB9B0();
        cond_1 = func_800F6D24(player);
        cond_2 = func_800F8004(player);
        if (func_800CE59C(slot, cond_4, cond_1, cond_2, func_800F68B8(player)) != 0) {
            func_800CE3F4(func_800CE3E0(slot), slot);
            return;

}
}
hud_id = D_8011AA30[slot].hud_id;
func_800D284C(hud_id);
}

// Low-timer sounds: sfx 0x92 while time is between 1 and 5, a looping sound below 1.
void func_800CEC94(timer, slot, allowed) Timer *timer;
s32 slot;
s32 allowed;
{
    s32 tick_sfx;
    s32 alarm_sfx;
    s32 tmp;
    tick_sfx = (timer->time > 1.0f) && (timer->time < 5.0f);
    alarm_sfx = (timer->time > 0.0f) && (timer->time < 1.0f);
    tmp =
        (timer->enable_count > 0) && !timer->paused && !timer->hold && (!allowed || timer->unk15);
    if (!tmp) {
        alarm_sfx = 0;
        tick_sfx = 0;
    }
    if (tick_sfx || alarm_sfx || timer->sfx_active) {
        if (tick_sfx) {
            if (!D_8012B030.tick_sfx_on) {
                func_800FC6B0(0x92);
                D_8012B030.tick_sfx_on = 1;
            }

func_800FCD14(0x92, (s32) (((timer->time - 1.0f) * (200000.0f) / 4) + (200000.0f)));
}
else if (D_8012B030.tick_sfx_on)
{
    func_800FC74C(0x92);
    D_8012B030.tick_sfx_on = 0;
}
if (alarm_sfx) {
    if (!D_8012B030.sfx_handle) {
    D_8012B030.sfx_handle = func_800C4350(0, 0, D_8011AA68);
}

func_800C3BDC(D_8012B030.sfx_handle);
}
else
{
    if (D_8012B030.sfx_handle) {
    func_800C2FDC(D_8012B030.sfx_handle);
    D_8012B030.sfx_handle = 0;
}

}
timer->sfx_active = tick_sfx || alarm_sfx;
}
}

// Group: air meter (capacity, water-type stack, drain/refill, drowning damage).
// Full air value for a water type.
f32 func_800CEF00(s32 water_type)
{
    return D_8011AA80[water_type].unk0 * (f32) func_800CF6D0();
}

f32 func_800CEF48(s32 water_type)
{
    return (f32) D_8011AA80[water_type].unkE;
}

void func_800CEF6C()
{
    D_8012B160.saved_air = 0.0f;
}

// Initializes the air meter on timer slot 1.
void func_800CEF7C(void)
{
    s32 capacity;
    s32 display;
    f32 full_air;
    s32 i;
    full_air = func_800CEF00(0);
    capacity = func_800CF6D0();
    func_800CE8D8(1, full_air, capacity);
    if (D_8012B160.saved_air != 0.0f)
        func_800CE980(1, D_8012B160.saved_air, 1);
    for (i = 0; i < 4; i++) {
        D_8012B160.water_stack[i] = 9;
    }
    D_8012B160.unk8 = 0;
    display = func_800CEA84(1);
    D_8012B160.last_display = display;
    D_8012B160.drowning = 0;
}

// Per-frame air update: refills the air while it is not draining.
void func_800CF01C(void)
{
    s32 draining;
    s32 display;
    f32 air;
    f32 max_air;
    AirType *entry;
    f32 unk_0;
    s32 unk_1, unk_2;
    draining = func_800CEAA8(1) + D_8012B160.unk8;
    air = func_800CEA60(1);
    max_air = func_800CEF00(0);
    if (!func_800CF580()) {
        func_800CE864(1);
        return;
    }
    if (draining == 0 && air < max_air) {
        air += time_getDelta();
        if (max_air < air)
            air = max_air;
        func_800CE980(1, air, 0);
    }
    display = func_800CEA84(1);
    if (display != D_8012B160.last_display) {
        entry = &D_8011AA80[func_800CF640()];
        unk_0 = entry->unk8;
        unk_1 = entry->unk4;
        unk_2 = entry->unk6;
        if (unk_0 >= 0.0f)
            func_800C3FF0(unk_1, unk_0, unk_2);
        else
            func_800FC63C(unk_1, unk_2);
        D_8012B160.last_display = display;
    }
}

void func_800CF160(f32 interval, s32 damage_arg)
{
    D_8012B160.drowning = 1;
    D_8012B160.damage_interval = interval;
    D_8012B160.damage_timer = 0.0f;
    D_8012B160.damage_arg = damage_arg;
}

void func_800CF184()
{
    D_8012B160.drowning = 0;
}

// Periodic drowning damage once the air has run out.
void func_800CF190(void)
{
    f32 *interval;
    if (func_800CF67C() != 0.0f) {
        func_800CF184();
        return;
    }
    interval = &D_8012B160.damage_interval;
    if (func_800CF580() != 0) {
        func_800CF7F4(1);
        func_8008FBE0(1);
        timer_reachedZero(&D_8012B160.damage_timer);
        if (D_8012B160.damage_timer <= 0.0f) {
            // Matching: the extra block is needed for the match.
            {
                D_8012B160.damage_timer = *interval;
            }

func_8008FBC0();

if (activePlayer_getCurrentHealth() == 0) {
    func_800F7B9C(character_getActiveIndex(), D_8012B160.damage_arg);
    func_800CF184();
}

}
}
}

void func_800CF264(void)
{
    if (func_800EA09C() == 2) {
        func_800CF01C();
        if (D_8012B160.drowning != 0) {
            func_800CF190();

}
}
}

void func_800CF2B0()
{
    D_8012B160.saved_air = func_800CEA60(1);
}

// Pushes a water type onto the air stack (entering water).
void func_800CF2D4(s32 water_type)
{
    s32 _pad;
    f32 fraction;
    f32 max_air;

    if (cheat_isActive(9) == 0) {
        D_8012B160.water_stack[func_800CEAA8(1)] = water_type;
        fraction = func_800CF67C();
        max_air = func_800CEF00(water_type);
        func_800CE8D8(1, max_air, func_800CF6D0());
        func_800CE980(1, fraction * max_air, 0);
        func_800CE928(1, &func_800CF734, 0);
        func_800CE88C(1, 1);
        if (func_800F6604(character_getActiveIndex()) != 0) {
            if (func_800CEF48(water_type) == 0.0f) {
                func_800F7B9C(character_getActiveIndex(), 0x57);
            }

}
else if (func_800CEF48(water_type) != 0.0f)
{
    func_800F7B9C(character_getActiveIndex(), 0x56);
}
}
}

void func_800CF40C(s32 amount)
{
    f32 air;
    f32 max_air;
    air = func_800CEA60(1);
    max_air = func_800CEF00(func_800CF640());
    air += (f32) amount * max_air / (f32) func_800CF6D0();
    if (max_air < air)
        air = max_air;
    func_800CE980(1, air, 0);
}

// Pops a water type from the air stack (leaving water).
void func_800CF494(void)
{
    s32 unused;
    f32 fraction;
    f32 max_air;
    s32 depth;
    s16 pending;

    if (cheat_isActive(9) == 0) {
        depth = func_800CEAA8(1);
        pending = D_8012B160.unk8;
        if (pending != 0) {
            D_8012B160.unk8 = pending - 1;
            return;
        }
        if (depth > 0) {
            D_8012B160.water_stack[depth] = 9;
            fraction = func_800CF67C(depth, &D_8012B160);
            func_800CE88C(1, 0);
            max_air = func_800CEF00(func_800CF640());
            func_800CE8D8(1, max_air, func_800CF6D0());

            func_800CE980(1, fraction * max_air, 0);

if (func_800F6604(character_getActiveIndex()) != 0) {
    func_800F7B9C(character_getActiveIndex(), 0x57);
}

}
}
}

s32 func_800CF580()
{
    s32 player;
    if (func_800A9C98()) {
        return 0;
    }
    if (cheat_isActive(9)) {
        return 0;
    }
    player = character_getActiveIndex();
    // Matching: "| 0" below is needed for the match.
    if (!character_existsAtIndex(player | 0)) {
        return 0;
    }
    if (func_800F6D24(player) != 0) {
        return 0;
    }
    if (character_includedInTransformMask(player, 0x1A000) != 0) {
        return 0;
    }
    if (bs_getSplitStatus() == 3) {
        return 0;
    }
    return 1;
}

s32 func_800CF640()
{
    int water_type;
    int depth;
    depth = func_800CEAA8(1);
    if (depth) {
        water_type = D_8012B160.water_stack[depth - 1];
    } else {
        water_type = 0;
    }
    return water_type;
}

// Air left as a fraction of the current maximum.
f32 func_800CF67C(void)
{
    return func_800CEA60(1) / func_800CEF00(func_800CF640());
}

s32 func_800CF6B0(void)
{
    return func_800CEA84(0x1);
}

s32 func_800CF6D0(void)
{
    s32 capacity;
    capacity = flag_getValue(0x1BF) ? 0xA : 0x6;
    return capacity | 0;
}

void func_800CF700(void)
{
    s32 capacity;
    flag_setValueTrue(0x1BF);
    capacity = func_800CF6D0();
    // Matching: "| 0" is needed for the match.
    func_800CE9E8(1, capacity | 0);
}

// Air expiry callback: starts drowning damage, pops all water types and re-arms itself.
void func_800CF734(slot, arg) s32 slot;
s32 arg;
{
    s32 water_type;
    s32 count;
    s32 i;
    water_type = func_800CF640();
    if (D_8011AA80[water_type].unk10 > 0.0f)
        func_800CF160(D_8011AA80[water_type].unk10, D_8011AA80[water_type].unkC);
    count = func_800CEAA8(1);
    for (i = 0; i < count; i++)
        func_800CF494();
    D_8012B160.unk8 = count;
    func_800CE928(1, func_800CF734, 0);
}

void func_800CF7F4(show) u32 show;
{
    if (((func_800CF580() != 0) && (func_800A16A4() == 0)) || (show == 0)) {
        func_800CEBD8(1, show);
    }
}

void func_800CF840(s32 paused)
{
    // Matching: "| 0" is needed for the match.
    func_800CE83C(1, paused | 0);
}
