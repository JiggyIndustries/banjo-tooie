#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "ba/activeplayer.h"
#include "core2/gccube.h"
#include "core2/sfx/source.h"
#include "core2/huditem.h"
#include "core2/cheat.h"
#include "core2/map/warp_dispatch.h"
#include "core2/timescore.h"
#include "core2/cubeprop.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/character.h"

// The bit field of core2/flags_bitfield.c.
typedef struct {
    /* 0x00 */ s32 num_bits;
    /* 0x04 */ u32 data[1];
} BitFieldBuffer;

extern s32 bitfield_getBit(BitFieldBuffer *, s32);
extern s32 _gspropctrl_entrypoint_0(Prop *);
extern s32 _gspropctrl_entrypoint_1(Prop *, s32 *);
extern void bitfield_init(BitFieldBuffer *, s32, s32);
extern void bitfield_setBit(BitFieldBuffer *, s32, s32);
extern void bitfield_setAll(BitFieldBuffer *, s32);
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
    /* 0x18 */ void (*callback)(s32, Unk80132ED0 *);
    /* 0x1C */ Unk80132ED0 *callback_arg;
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

extern s32 func_800F6604(s32);
int func_800CE1A8(s32 *actor_pos, s32 *prop_pos, s32 radius);
int func_800CE21C(s32 marker_id);
void func_800CEC94(Timer *timer, s32 slot, s32 allowed);
// Returns 1 when the player-state conditions for the air meter hold.
s32 hudtimer_shouldDrainAir(void);
// Water type on top of the air stack, 0 if none.
s32 hudtimer_getWaterType(void);
void hudtimer_onAirRunOut(s32, Unk80132ED0 *);

Timer *func_800CE3E0(s32 slot);
void func_800CE3F4(Timer *timer, s32 slot);
void func_800CE438(Timer *timer, s32 slot);
void func_800CE49C(Timer *timer, s32 slot, s32 update_hud);
s32 func_800CE59C(s32 slot, s32 cond_4, s32 cond_1, s32 cond_2, s32 cond_8);
void func_800CE83C(s32 slot, s32 paused);
void func_800CE980(s32 slot, f32 time, s32 skip_hud);
void func_800CE9E8(s32 slot, s32 display);
f32 func_800CEA60(s32 slot);
s32 func_800CEB08(Timer *timer, f32 threshold);
int func_800CEB54(s32 slot, f32 threshold);
int func_800CEB80(s32 slot, s32 value);
f32 hudtimer_getMaxAir(s32 water_type);
f32 func_800CEF48(s32 water_type);
void hudtimer_updateAir(void);
void hudtimer_startDrowning(f32 interval, s32 damage_arg);
void hudtimer_stopDrowning(void);
void hudtimer_updateDrowning(void);
void hudtimer_addAir(s32 amount);

BitFieldBuffer D_8012B020;
u8 D_8012B028[0x8];
TimerTable D_8012B030;
u8 D_8012B154[0x4];
u8 D_8012B158[0x8];
// D_8012B160
AirState sAirState;
// TU-NOTE: .rodata starts with these 16-byte constants; the zero words belong to the object, as the ROM alignment
// shows.
const struct {
    f32 x;
    f32 pad[3];
} D_801259B0 = {1.4142135f};
u16 D_8011AA10[7][2] = {0x0, 0x0,   0x15D, 0x1,   0x26C, 0x2,   0x26D,
                        0x3, 0x26E, 0x4,   0x26F, 0x5,   0x270, 0x6};
static u32 D_8011AA10_rest[1] = {0x0};
TimerConfig D_8011AA30[9] = {0xCC,  0x0, 0xF, 0xCD,  0x0, 0xC, 0xCE, 0x0, 0xC,
                                      0xC9,  0x0, 0xC, 0xF4,  0x0, 0x4, 0xF6, 0x0, 0x4,
                                      0x104, 0x0, 0x4, 0x117, 0x0, 0x0, 0xCC, 0x0, 0x0};
s16 D_8011AA68[12] = {0x206, 0x13, 0x414, 0x1B, 0x2, 0x16, 0x7FFF, 0x0, 0x0, 0x0, 0x0, 0x0};
// D_8011AA80
AirType sAirTypes[9] = {
    {0.1f, 0x3E9, 0x4650, 1.2f, 0x0, 0x0, 0.0f},
    {10.0f, 0x46, 0x6D60, -1.0f, 0x11, 0x0, 2.0f},
    {6.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 2.0f},
    {3.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 2.0f},
    {0.5f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 1.0f},
    {15.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 3.0f},
    {12.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 3.0f},
    {2.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 2.0f},
    {6.0f, 0x46, 0x6D60, -1.0f, 0x45, 0x1, 3.0f}};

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
    if (bitfield_getBit(&D_8012B020, trigger_type) != 1)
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
int func_800CE1A8(s32 *actor_pos, s32 *prop_pos, s32 radius)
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
int func_800CE21C(s32 marker_id)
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
    bitfield_init(&D_8012B020, 7, 2);
}

// Rebuilds the bitset of trigger types present in the current map.
void func_800CE308(void)
{
    Cube *cube;
    Cube *cubes_end;
    Prop *props_end;
    Prop *prop;

    bitfield_setAll(&D_8012B020, 0);
    func_800BE52C(&cube, &cubes_end);
    for (; cube < cubes_end; cube++) {
        if (func_800E9DD4(cube) != 0) {
            prop = func_800E9D68(cube);
            props_end = func_800E9D90(cube);
            for (; prop < props_end; prop++) {
                if (!prop->unk6_0) {
                    bitfield_setBit(&D_8012B020, prop->unkA_8, 1);
                }
            }
        }
    }
}

// Group: 9 countdown timer/meter slots with HUD display, expiry callbacks, gating and tick sfx.
// Timer table D_8012B030: 9 slots of 0x20 bytes. Slot 1 is the underwater air meter.
Timer *func_800CE3E0(s32 slot)
{
    return &D_8012B030.timers[slot];
}

void func_800CE3F4(Timer *timer, s32 slot)
{
    func_800D2498(D_8011AA30[slot].hud_id, timer->display, 0);
}

void func_800CE438(Timer *timer, s32 slot)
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
        timer->callback_arg = NULL;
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
    void (*callback)(s32, Unk80132ED0 *);
    Unk80132ED0 *callback_arg;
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
                        timer->callback_arg = NULL;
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
        sfxsource_freeSfxsourceByIndex(D_8012B030.sfx_handle);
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

void func_800CE928(s32 slot, void (*callback)(s32, Unk80132ED0 *), Unk80132ED0 *callback_arg)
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

void func_800CE980(s32 slot, f32 time, s32 skip_hud)
{
    Timer *timer;
    timer = func_800CE3E0(slot);
    if (timer->max_time < time) {
        timer->max_time = time;
    }
    timer->prev_time = time;
    timer->time = time;
    func_800CE49C(timer, slot, !skip_hud);
}

void func_800CE9E8(s32 slot, s32 display)
{
    // Matching: the casts to the same type below are needed for the match.
    Timer *timer;
    timer = func_800CE3E0(slot);
    if (timer->max_display < display) {
        timer->max_display = (s16) display;
    }
    timer->prev_display = (s16) display;
    timer->display = (s16) display;
    func_800CE438(timer, slot);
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
    return func_800CEB08(func_800CE3E0(slot), threshold);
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
void func_800CEC94(Timer *timer, s32 slot, s32 allowed)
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
                comusic_playTrack(0x92);
                D_8012B030.tick_sfx_on = 1;
            }

            func_800FCD14(0x92, (s32) (((timer->time - 1.0f) * (200000.0f) / 4) + (200000.0f)));
        } else if (D_8012B030.tick_sfx_on) {
            func_800FC74C(0x92);
            D_8012B030.tick_sfx_on = 0;
        }
        if (alarm_sfx) {
            if (!D_8012B030.sfx_handle) {
                D_8012B030.sfx_handle = sfxsource_runCommandList(0, 0, D_8011AA68);
            }

            func_800C3BDC(D_8012B030.sfx_handle);
        } else {
            if (D_8012B030.sfx_handle) {
                sfxsource_freeSfxsourceByIndex(D_8012B030.sfx_handle);
                D_8012B030.sfx_handle = 0;
            }
        }
        timer->sfx_active = tick_sfx || alarm_sfx;
    }
}

// Group: air meter (capacity, water-type stack, drain/refill, drowning damage).
// Full air value for a water type.
// func_800CEF00
f32 hudtimer_getMaxAir(s32 water_type)
{
    return sAirTypes[water_type].unk0 * (f32) hudtimer_getAirMaxCount();
}

f32 func_800CEF48(s32 water_type)
{
    return (f32) sAirTypes[water_type].unkE;
}

// func_800CEF6C
void hudtimer_clearSavedAir(void)
{
    sAirState.saved_air = 0.0f;
}

// Initializes the air meter on timer slot 1.
// func_800CEF7C
void hudtimer_initAir(void)
{
    s32 capacity;
    s32 display;
    f32 full_air;
    s32 i;
    full_air = hudtimer_getMaxAir(0);
    capacity = hudtimer_getAirMaxCount();
    func_800CE8D8(1, full_air, capacity);
    if (sAirState.saved_air != 0.0f)
        func_800CE980(1, sAirState.saved_air, 1);
    for (i = 0; i < 4; i++) {
        sAirState.water_stack[i] = 9;
    }
    sAirState.unk8 = 0;
    display = func_800CEA84(1);
    sAirState.last_display = display;
    sAirState.drowning = 0;
}

// Per-frame air update: refills the air while it is not draining.
// func_800CF01C
void hudtimer_updateAir(void)
{
    s32 draining;
    s32 display;
    f32 air;
    f32 max_air;
    AirType *entry;
    f32 unk_0;
    s32 unk_1, unk_2;
    draining = func_800CEAA8(1) + sAirState.unk8;
    air = func_800CEA60(1);
    max_air = hudtimer_getMaxAir(0);
    if (!hudtimer_shouldDrainAir()) {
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
    if (display != sAirState.last_display) {
        entry = &sAirTypes[hudtimer_getWaterType()];
        unk_0 = entry->unk8;
        unk_1 = entry->unk4;
        unk_2 = entry->unk6;
        if (unk_0 >= 0.0f)
            func_800C3FF0(unk_1, unk_0, unk_2);
        else
            coMusicPlayer_playMusic(unk_1, unk_2);
        sAirState.last_display = display;
    }
}

// func_800CF160
void hudtimer_startDrowning(f32 interval, s32 damage_arg)
{
    sAirState.drowning = 1;
    sAirState.damage_interval = interval;
    sAirState.damage_timer = 0.0f;
    sAirState.damage_arg = damage_arg;
}

// func_800CF184
void hudtimer_stopDrowning(void)
{
    sAirState.drowning = 0;
}

// Periodic drowning damage once the air has run out.
// func_800CF190
void hudtimer_updateDrowning(void)
{
    f32 *interval;
    if (hudtimer_getAirFraction() != 0.0f) {
        hudtimer_stopDrowning();
        return;
    }
    interval = &sAirState.damage_interval;
    if (hudtimer_shouldDrainAir() != 0) {
        hudtimer_showAirMeter(1);
        func_8008FBE0(1);
        timer_reachedZero(&sAirState.damage_timer);
        if (sAirState.damage_timer <= 0.0f) {
            sAirState.damage_timer = *interval;

            activePlayer_decrementCurrentHealth();

            if (activePlayer_getCurrentHealth() == 0) {
                func_800F7B9C(character_getActiveIndex(), sAirState.damage_arg);
                hudtimer_stopDrowning();
            }
        }
    }
}

// func_800CF264
void hudtimer_updateAirMeter(void)
{
    if (func_800EA09C() == 2) {
        hudtimer_updateAir();
        if (sAirState.drowning != 0) {
            hudtimer_updateDrowning();
        }
    }
}

// func_800CF2B0
void hudtimer_saveAir(void)
{
    sAirState.saved_air = func_800CEA60(1);
}

// Pushes a water type onto the air stack (entering water).
// func_800CF2D4
void hudtimer_pushWaterType(s32 water_type)
{
    s32 _pad;
    f32 fraction;
    f32 max_air;

    if (cheat_isActive(9) == 0) {
        sAirState.water_stack[func_800CEAA8(1)] = water_type;
        fraction = hudtimer_getAirFraction();
        max_air = hudtimer_getMaxAir(water_type);
        func_800CE8D8(1, max_air, hudtimer_getAirMaxCount());
        func_800CE980(1, fraction * max_air, 0);
        func_800CE928(1, &hudtimer_onAirRunOut, NULL);
        func_800CE88C(1, 1);
        if (func_800F6604(character_getActiveIndex()) != 0) {
            if (func_800CEF48(water_type) == 0.0f) {
                func_800F7B9C(character_getActiveIndex(), 0x57);
            }
        } else if (func_800CEF48(water_type) != 0.0f) {
            func_800F7B9C(character_getActiveIndex(), 0x56);
        }
    }
}

// func_800CF40C
void hudtimer_addAir(s32 amount)
{
    f32 air;
    f32 max_air;
    air = func_800CEA60(1);
    max_air = hudtimer_getMaxAir(hudtimer_getWaterType());
    air += (f32) amount * max_air / (f32) hudtimer_getAirMaxCount();
    if (max_air < air)
        air = max_air;
    func_800CE980(1, air, 0);
}

// Pops a water type from the air stack (leaving water).
// func_800CF494
void hudtimer_popWaterType(void)
{
    s32 unused;
    f32 fraction;
    f32 max_air;
    s32 depth;
    s16 pending;

    if (cheat_isActive(9) == 0) {
        depth = func_800CEAA8(1);
        pending = sAirState.unk8;
        if (pending != 0) {
            sAirState.unk8 = pending - 1;
            return;
        }
        if (depth > 0) {
            sAirState.water_stack[depth] = 9;
            fraction = hudtimer_getAirFraction();
            func_800CE88C(1, 0);
            max_air = hudtimer_getMaxAir(hudtimer_getWaterType());
            func_800CE8D8(1, max_air, hudtimer_getAirMaxCount());

            func_800CE980(1, fraction * max_air, 0);

            if (func_800F6604(character_getActiveIndex()) != 0) {
                func_800F7B9C(character_getActiveIndex(), 0x57);
            }
        }
    }
}

// Whether the air runs down. It doesn't in demos, under HONEYKING, in the Talon Torpedo,
// or as Golden Goliath, the van or Clockwork Kazooie.
// func_800CF580
s32 hudtimer_shouldDrainAir(void)
{
    s32 player;
    if (demo_isActive()) {
        return 0;
    }
    if (cheat_isActive(9)) {
        return 0;
    }
    player = character_getActiveIndex();
    if (!character_existsAtIndex(player)) {
        return 0;
    }
    if (func_800F6D24(player) != 0) {
        return 0;
    }
    if (character_includedInTransformMask(player, ALLOW_GOLDENGOLIATH | ALLOW_VAN | ALLOW_CLOCKWORK) != 0) {
        return 0;
    }
    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
        return 0;
    }
    return 1;
}

// func_800CF640
s32 hudtimer_getWaterType(void)
{
    int water_type;
    int depth;
    depth = func_800CEAA8(1);
    if (depth) {
        water_type = sAirState.water_stack[depth - 1];
    } else {
        water_type = 0;
    }
    return water_type;
}

// Air left as a fraction of the current maximum.
// func_800CF67C
f32 hudtimer_getAirFraction(void)
{
    return func_800CEA60(1) / hudtimer_getMaxAir(hudtimer_getWaterType());
}

s32 func_800CF6B0(void)
{
    return func_800CEA84(0x1);
}

// The air meter's segments: 6, or 10 once Roysten is rescued.
// func_800CF6D0
s32 hudtimer_getAirMaxCount(void)
{
    s32 capacity;
    capacity = flag_getValue(FLAG_1BF_ROYSTEN_RESCUED) ? 0xA : 0x6;
    return capacity;
}

// func_800CF700
void hudtimer_increaseAirMaxCount(void)
{
    s32 capacity;
    flag_setValueTrue(FLAG_1BF_ROYSTEN_RESCUED);
    capacity = hudtimer_getAirMaxCount();
    func_800CE9E8(1, capacity);
}

// Air expiry callback: starts drowning damage, pops all water types and re-arms itself.
// func_800CF734
void hudtimer_onAirRunOut(s32 slot, Unk80132ED0 *arg)
{
    s32 water_type;
    s32 count;
    s32 i;
    water_type = hudtimer_getWaterType();
    if (sAirTypes[water_type].unk10 > 0.0f)
        hudtimer_startDrowning(sAirTypes[water_type].unk10, sAirTypes[water_type].unkC);
    count = func_800CEAA8(1);
    for (i = 0; i < count; i++)
        hudtimer_popWaterType();
    sAirState.unk8 = count;
    func_800CE928(1, hudtimer_onAirRunOut, NULL);
}

// func_800CF7F4
void hudtimer_showAirMeter(u32 show)
{
    if (((hudtimer_shouldDrainAir() != 0) && (func_800A16A4() == 0)) || (show == 0)) {
        func_800CEBD8(1, show);
    }
}

// func_800CF840
void hudtimer_pauseAirMeter(s32 paused)
{
    func_800CE83C(1, paused);
}
