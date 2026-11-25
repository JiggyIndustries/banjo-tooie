#include "core2/1ED4E30.h"
#include "core2/1EB3750.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core1/1E2E730.h"
#include "core1/1E2F380.h"
#include "core2/1E9A960.h"

s32 func_800174C0_raw();

#include "freelist.h"

// A volume request of a track.
typedef struct {
    /* 0x0 */ s32 volume;
    /* 0x4 */ s32 step;
} MusicRequest;

// A music track slot.
typedef struct {
    /* 0x00 */ f32 delay;
    /* 0x04 */ f32 elapsed;
    /* 0x08 */ f32 normal_0;
    /* 0x0C */ f32 normal_1;
    /* 0x10 */ f32 paused_0;
    /* 0x14 */ f32 paused_1;
    /* 0x18 */ f32 current_0;
    /* 0x1C */ f32 current_1;
    /* 0x20 */ s32 volume;
    /* 0x24 */ s32 target;
    /* 0x28 */ s16 track;
    /* 0x2A */ s16 step;
    /* 0x2C */ u32 mask;
    union {
        struct {
            /* 0x30 */ u8 unk30_4 : 4;
            /* 0x30 */ u8 unk30_0 : 4;
            /* 0x31 */ u8 stop_at_zero;
            /* 0x32 */ u8 unk32;
            /* 0x33 */ u8 heard;
        };
        struct {
            /* 0x30 */ u32 unk30_28 : 4;
            /* 0x30 */ u32 pad30_0 : 28;
        };
    };
    /* 0x34 */ u8 muted;
    /* 0x35 */ u8 pad35[3];
    /* 0x38 */ FreeList *requests; // of MusicRequest
    /* 0x3C */ s32 request_index[5];
} MusicTrack;

extern MusicTrack D_801357D0[6];
extern MusicTrack D_80135960; // D_801357D0[5], the dedicated track
extern f32 D_801359B4;
extern f32 D_801359B8;
void func_800172D4(u8, s32);
extern void func_800FE614(void);
extern u8 D_801359B1;
extern s32 func_800177C4(s32);
extern void func_80017534(u8, f32, f32);
extern void func_800175F0(void);
extern void func_800FDC58(s32);
extern u32 func_800170D4(u8);
extern u32 func_80017070(u8);
extern void func_80017404(u8, s32);
extern u8 D_801359B0[4];
extern s32 func_800FE7A8(s32);
extern s32 func_80017108(u8);
extern s32 func_80017210(s32);
void func_800FCB00(s32 track_id, s32 volume, s32 step, s32 request);
void func_800FCB9C(s32 param_0, s32 param_1, s32 param_2, f32 param_3, s32 *param_4);

void func_800FB774(MusicTrack *track);
void func_800FB540(MusicTrack *arg0);
void func_800FB5BC(MusicTrack *arg0);
void func_800FB6C0(MusicTrack *arg0, s32 arg1);
MusicTrack *func_800FB5F8(s32 track_id);
void func_800FB6E0(MusicTrack *track, s32 param_1);
void func_800FBEC8(MusicTrack *track, s32 *out_volume, s32 *out_step);
void func_800FBF9C(MusicTrack *track, s32 *out_volume, s32 *out_step, s32 *request);
int func_800FC3D8(s32 track_id, s32 current, s32 target, f32 seconds);
s32 func_800FC4B0(s32 track_id, s32 current, s32 target, f32 seconds);
void func_800FC508(s32 track_id, s32 volume, s32 force, s32 base_volume);
int func_800FC688(s32 track_id, s32 base_volume);
void func_800FC934(s32 track_id, f32 pair_0, f32 pair_1);
void func_800FC97C(s32 track_id, f32 pair_0, f32 pair_1);

s16 D_80123DE0[48] = {50, 51, 85, 57, 56, 62, 66, 72, 64, 73, 71, 76, 69, 75, 79, 80, 83, 59, 82, 78,
    63, 99, 65, 86, 87, 97, 118, 117, 126, 130, 122, 88, 89, 90, 91, 92, 93, 98,
    127, 94, 95, 31, 32, 101, 102, 100, 84, 154};
u8 D_80123E40 = 0x0;

void func_800FB540(MusicTrack *arg0) {
    s16* var_v1;
    s32 var_v0;

    if (arg0->heard == 0) {
        func_800FED70(arg0->track, arg0);
        arg0->heard = 1U;
        var_v1 = D_80123DE0;
        for (var_v0 = 0;var_v0 != 0x30;var_v0++)
        {
        if (arg0->track == D_80123DE0[var_v0])
        {
            flag_setValueTrue(var_v0 + 0x53E);
            return;
        }
        var_v1 ++;
        }
    }
}

void func_800FB5BC(MusicTrack *arg0) {
    if (arg0->heard != 0) {
        func_800FED90(arg0->track, arg0);
        arg0->heard = 0U;
    }
}

// Return the slot playing track_id, else a free slot (NULL if none).
MusicTrack *func_800FB5F8(s32 track_id)
{
    MusicTrack *slot;
    MusicTrack *free_slot;

    free_slot = NULL;

    for (slot = D_801357D0; slot < D_801357D0 + 6;
         slot++) {

if (track_id == slot->track) {
    return slot;
}

if (free_slot == NULL && (s32) slot->track < 0) {
    free_slot = slot;
}

}

return free_slot;
}

// Reset the volume-request list to a single request.
void func_800FB650_impl(MusicTrack *track, s32 volume, s32 step) {
    s32 index;
    MusicRequest *entry;
    s32 i;
    freelist_clear(track->requests);
    for (i = 0; i < 5; i++) {
        track->request_index[i] = 0;
    }
    entry = freelist_next(&track->requests, &index);
    entry->volume = volume;
    entry->step = step;
}

void func_800FB6C0(MusicTrack *arg0, s32 arg1) {
    func_800FB650(arg0, arg1, arg1);
}

// Reset a track slot to its defaults.
void func_800FB6E0(MusicTrack *track, s32 param_1)
{
    track->delay = 0.0f;
    track->elapsed = 0.0f;
    track->normal_0 = D_801359B4;
    track->normal_1 = D_801359B8;
    track->current_0 = D_801359B4;
    track->current_1 = D_801359B8;
    track->volume = 0;
    track->target = 0;
    track->track = (s16)-1;
    track->step = 0;
    track->mask = -1;
    track->unk30_0 = 0;
    track->stop_at_zero = 0;
    track->unk32 = 0;
    track->muted = 0;
    track->paused_0 = (f32)0;
    track->paused_1 = 1.0f;
    if (param_1 == 0) track->heard = 0;
}

// Stop the track and reset its slot.
void func_800FB774(MusicTrack *track)
{
    func_800FB6C0(track, func_80017764(track->track));
    func_800FB5BC(track);
    track->track = -1;
    track->unk30_4 = 0;
    func_80017404((u8)(track - D_801357D0), (s16) track->volume);
    func_800FB6E0(track, 0);
    func_800172D4((u8)(track - D_801357D0), -1);
}

// Initialise the track manager.
void func_800FB808(void) {
    MusicTrack *track;
    s32 i;
    if (D_80123E40) func_800FB908();
    D_80123E40 = 1;
    D_801359B4 = 0;
    D_801359B8 = 1.0f;
    for (track = D_801357D0; track < &D_801357D0[6]; track++) {
        track->track = -1;
        track->volume = 0;
        track->step = 0;
        track->target = 0;
        track->elapsed = 0.0f;
        track->unk30_28 = 0;
        track->requests = freelist_new(sizeof(MusicRequest), 4);
        func_800FB6E0(track, 0);
        for (i = 0; i < 5; i++) track->request_index[i] = 0;
    }
    func_800FE614();
    func_80017864();
}

// Matching: the line breaks in this function are needed for the match.
// Shut down the sequence player and free every slot's request list.
void func_800FB908()
{
    MusicTrack *slot;
    func_80017244();
    func_80016E7C();
    slot = &D_801357D0[0]; while (1) {
        freelist_free(slot->requests);
        slot++;
        slot[-1].requests = NULL;

if (slot >= D_801357D0 + 6) {
    break;
}

}

D_80123E40 = 0;
}

// Per-frame update: blend pan/tempo pairs, drive the sequence player, run fades.
void func_800FB968(void)
{
    s32 index;
    MusicTrack *track;
    f32 local_2;
    s32 paused;
    u32 unk_0;
    u32 unk_1;
    s32 unk_2;
    u32 unk_3;

    local_2 = time_getDelta();
    paused = D_801359B1;
    if (func_80090200()) {
        paused = func_800A5490();
        D_801359B1 = paused;
    }
    for (track = D_801357D0; track < D_801357D0 + 6;
         track++) {
        if (track->track < 0)
            continue;
        track->elapsed = ml_min_f(track->elapsed + local_2, 600.0f);

if (track->elapsed > 1.0f && func_80017778(track - D_801357D0)) {
    func_800FB774(track);
    continue;
}

if (paused) {
    if (track->paused_0 != track->current_0 || track->paused_1 != track->current_1) {
        track->current_0 += (track->paused_0 - track->current_0) * 0.05f;
        track->current_1 += (track->paused_1 - track->current_1) * 0.05f;
        func_80017534(track - D_801357D0, track->current_0, track->current_1);
    }
} else {

if (track->normal_0 != track->current_0 || track->normal_1 != track->current_1) {
    track->current_0 += (track->normal_0 - track->current_0) * 0.05f;
    track->current_1 += (track->normal_1 - track->current_1) * 0.05f;
    func_80017534(track - D_801357D0, track->current_0, track->current_1);
}

}
}
func_800175F0();
func_800FDC58(paused);
for (track = D_801357D0; track < D_801357D0 + 6; track++) {
    if (track->track < 0)
        continue;
    index = track - D_801357D0;
    func_80017EC0(index);
    unk_0 = func_800170D4(index);
    unk_1 = func_80017070(index);
    unk_2 = func_800177C4(index);
    unk_0 &= unk_1;
    unk_3 = track->mask & unk_1;
    if ((unk_2 && unk_3) || (!unk_2 && !unk_0)) {
        if (unk_0 || unk_3) {
            func_80017404(index, (s16) track->volume);
            track->muted = 0;
        } else {

func_80017404(index, 0);
track->muted = 1;
}
}
}
if (!D_801359B0[0])
    return;
D_801359B0[0] = 0;
for (track = D_801357D0; track < D_801357D0 + 6; track++) {
    if (track->track < 0)
        continue;
    if (track->step) {
        if (track->delay > 0.0f) {
            track->delay -= time_getDelta();
            D_801359B0[0] = 1;
            continue;
        }
        if (track->step < 0) {
            track->volume += track->step;

if (track->stop_at_zero && !track->target && track->volume <= 0) {
    func_800FB774(track);
} else {

if (track->target >= track->volume) {
    track->volume = track->target;
    track->step = 0;
} else {

D_801359B0[0] = 1;
}
if (!track->muted) func_80017404(track - D_801357D0, (s16)track->volume);
}
continue;
}
if (track->volume < track->target) {
    if (!track->volume) track->elapsed = 0.0f;
    track->volume += track->step;
    if (track->volume >= track->target) {
        track->volume = track->target;
        track->step = 0;
    } else {
        D_801359B0[0] = 1;
    }
    if (!track->muted) func_80017404(track - D_801357D0, (s16)track->volume);
    continue;
}
track->step = 0;
}
}
}

// Find the lowest-volume request (ties: lowest step).
void func_800FBEC8(MusicTrack *track, s32 *out_volume, s32 *out_step) {
    s32 capacity;
    s32 volume;
    s32 local_2;
    s32 min_volume;
    s32 min_step;
    MusicRequest *entry;

    capacity = freelist_capacity(track->requests);
    min_volume = 0x7FFF;
    min_step = 0x40000000;
    local_2 = 1;
    if (capacity >= 2) {
        do {
            if ((freelist_is_element_alive(track->requests, local_2) != 0) && ((entry = freelist_at(track->requests, local_2), volume = entry->volume, (volume < min_volume)) || ((min_volume == volume) && (entry->step < min_step)))) {
                min_volume = volume;
                min_step = entry->step;
            }
            local_2 += 1;
        } while (local_2 < capacity);
    }
    *out_volume = min_volume;
    *out_step = min_step;
}

// Add or update a volume request (index in *request); outputs the winning request.
void func_800FBF9C(MusicTrack *track, s32 *out_volume, s32 *out_step, s32 *request)
{
    s32 volume;
    MusicRequest *local_2;
    s32 step;
    MusicRequest *entry;
    volume = *out_volume;
    step = *out_step;
    if (*request != 0 && !freelist_is_element_alive(track->requests, *request)) {
        *request = 0;
    }
    if (volume < 0) {
        local_2 = freelist_at(track->requests, 1);
        volume = local_2->volume < func_80017764(track->track) ? func_80017764(track->track) : local_2->volume;
        if (*request != 0) {
            *out_step = ((MusicRequest *) freelist_at(track->requests, *request))->step;
            freelist_erase(track->requests, *request);
            *request = 0;
            func_800FBEC8(track, out_volume, &step);
            return;
        }
    }
    if (*request == 0) {
        entry = freelist_at(track->requests, 1);
        if (entry->volume < volume || (volume == entry->volume && step >= entry->step)) {
            func_800FB650(track, volume, step);
        } else {
            freelist_next(&track->requests, request);
        }
    }
    if (*request != 0) {
        entry = freelist_at(track->requests, *request);
        entry->volume = volume;
        entry->step = step;
    }
    func_800FBEC8(track, out_volume, out_step);
}

// Start the dedicated track (slot 5) unless it is already set.
void func_800FC124(u32 track_id)
{
    MusicTrack *slot = &D_801357D0[5];
    s32 volume;
    if (track_id != slot->track)
    {
        func_800FB6E0(slot, 0);
        func_800172D4(5, track_id);
        slot->track = (s16) track_id;
        volume = func_80017764(track_id);
        slot->volume = volume;
        slot->step = 0;
        slot->elapsed = 0.0f;
        func_800FB6C0(slot, volume);
    }
}

void func_800FC1A8()
{
    func_800FB774(&D_80135960);
}

// Fade every track except the dedicated one.
void func_800FC1CC(s32 volume, s32 step)
{
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_801357D0[i].track >= 0) {
            func_800FCB00(D_801357D0[i].track, volume, step, 1);
        }
    }
}

// Matching: the line breaks in this function are needed for the match.
void func_800FC240(s32 volume, s32 step)
{
    s16 *id_ptr;
    do { MusicTrack *slot = D_801357D0; do { s16 track_id = slot->track; if ((track_id >= 0) && (func_800FE7A8(track_id) == 0)) { id_ptr = &slot->track; func_800FCB00(*id_ptr, volume, step, 1); } slot++; } while (slot != &D_80135960); } while (0);
}

// Matching: the line breaks in this function are needed for the match.
void func_800FC2C4(s32 volume, s32 step)
{
    MusicTrack *end;
    MusicTrack *slot;
    do { end = &D_80135960; slot = D_801357D0; } while (0);
    do
    {
        s16 track_id;
        track_id = slot->track;
        if ((((short) track_id) >= 0) && (slot->unk30_28 == 0))
        {
            func_800FCB00(track_id, volume, step, 1);
        }
        slot++;
    }
    while (slot != end);
}

// Matching: the line breaks in this function are needed for the match.
void func_800FC348(u32 volume, u32 step, u32 request)
{
    MusicTrack *base;
    MusicTrack *slot;
    base = D_801357D0; slot = D_801357D0; do {
        if ((slot->track >= 0) && (!func_800FE7A8(slot->track)))
        {
            func_800FCB00(slot->track, volume, step, request);
        }
        slot++;
    }
    while (slot != &D_80135960);
}

// Per-frame volume step for fading from current to target over seconds.
int func_800FC3D8(s32 track_id, s32 current, s32 target, f32 seconds)
{
    int zero;
    s32 steps;
    if (seconds == 0.0f)
    {
        return 0x7FFF;
    }
    if (target == (-1))
    {
        // Matching: the extra zero temporary is needed for the match.
        zero = 0;
        target = func_80017764(track_id) | zero;
    }
    if (current == target)
    {
        return 1;
    }
    if (seconds == 0.0f)
    {
        steps = current - target;
    }
    else
    {
        steps = ((current - target) / (seconds * 30.0f)) + 1.0f;
        if (steps < 0)
        {
            steps = -steps;
        }
        else
            if (steps == 0)
        {
            steps = 1;
        }
    }
    return steps;
}

s32 func_800FC4B0(s32 track_id, s32 current, s32 target, f32 seconds) {
    MusicTrack *slot;

    if (current == -1) {
        slot = func_800FB5F8(track_id);
        if (slot == NULL) {
            return 0;
        }
        current = slot->volume;
    }
    return func_800FC3D8(track_id, current, target, seconds);
}

void func_800FC508(s32 track_id, s32 volume, s32 force, s32 base_volume) {
    MusicTrack *slot;
    if (volume == -1) volume = func_80017764(track_id);
    if (base_volume == -1) base_volume = volume;
    slot = func_800FB5F8(track_id);
    if (slot) {
        if (slot->track < 0 || force != 0) {
            func_800FB6E0(slot, force);
            slot->track = track_id;
            slot->step = 0;
            slot->stop_at_zero = 0;
            slot->elapsed = 0.0f;
            func_800FB6C0(slot, base_volume);
            func_800172D4((u8)(slot - D_801357D0), track_id);
        }
        if (!slot->muted) func_80017404((u8)(slot - D_801357D0), (s16)volume);
        slot->volume = volume;
        func_800FB540(slot);
    }
}

int func_800FC618_impl(s32 track_id, s32 volume)
{
    func_800FC508(track_id, volume, 0, -1);
}

void func_800FC63C(u32 track_id, u32 volume) {
    func_800FC508(track_id, volume, 1, -1);
}

void func_800FC660(s32 track_id) {
    func_800FC508(((u32)track_id), -1, 1, -1);
}

int func_800FC688(s32 track_id, s32 base_volume)
{
    // Matching: `| 0` is needed for the match.
    func_800FC508(track_id, 1, 1, base_volume | 0);
}

// Start the track in a free slot (if idle) at its default volume.
void func_800FC6B0(s32 track_id)
{
    u32 volume;
    MusicTrack *slot;
    slot = func_800FB5F8(track_id);
    if (slot != 0)
    {
        if (slot->track < 0)
        {
            func_800FB6E0(slot, 0);
            slot->step = 0;
            slot->track = (s16) ((u32)track_id);
        // Matching: `if (1)` is needed for the match.
            if (1)
            {
                slot->elapsed = 0.0f;
                func_800172D4((((s32) ((u32) slot - (u32) D_801357D0)) / 80), ((u32)track_id));
                volume = func_80017764(((u32)track_id));
            }
            slot->volume = volume;
            func_800FB6C0(slot, volume);
        }
        func_800FB540(slot);
    }
}

// Stop the track if it is playing.
void func_800FC74C(u32 track_id)
{
    MusicTrack *slot;
    slot = func_800FB5F8(track_id);
    if (slot != 0)
    {
        if (slot->track >= 0)
        {
            func_800FB774(slot);
        }
    }
}

void func_800FC788(s32 track_id, s32 value)
{
    MusicTrack *slot;
    slot = func_800FB5F8(track_id);
    if (slot != 0)
    {
        slot->unk30_4 = value;
    }
}

// Matching: the line breaks in this function are needed for the match.
// Stop all tracks.
void func_800FC7C4()
{
    MusicTrack *slot;
    MusicTrack *end;
    slot = D_801357D0; end = D_801357D0 + 6;
    do
    {
        if (slot->track >= 0)
        {
            func_800FB774(slot);
        }
        slot++;
    }
    while (slot < end);
}

// Matching: the line breaks in this function are needed for the match.
// Stop all tracks for which func_800FE7A8 is 0.
void func_800FC81C()
{
    MusicTrack *slot;
    slot = D_801357D0; do {
        if ((slot->track >= 0) && (func_800FE7A8(slot->track) == 0))
        {
            func_800FB774(slot);
        }
        slot++;
    }
    while (((u32) slot) < ((u32) (D_801357D0 + 6)));
}

// Matching: the line breaks in this function are needed for the match.
// Stop all tracks whose high flag nibble (byte 0x30) is 0.
void func_800FC884(void)
{
    MusicTrack *slot;
    slot = D_801357D0; do {
        if ((slot->track >= 0) && (slot->unk30_28 == 0))
        {
            func_800FB774(slot);
        }
        slot++;
    }
    while (((u32) slot) < ((u32) (D_801357D0 + 6)));
}

// Set the default normal and paused pairs.
int func_800FC8EC(s32 track_id)
{
    MusicTrack *slot = func_800FB5F8(track_id);
    if (slot != NULL)
    {
        slot->normal_1 = 1.0f;
        slot->paused_1 = 1.0f;
        slot->normal_0 = 0.0f;
        slot->paused_0 = 0.25f;
    }
}

// Set the track's normal pair and flag it in byte 0x30.
void func_800FC934(s32 track_id, f32 pair_0, f32 pair_1)
{
    MusicTrack *slot;
    MusicTrack *found;
    // Matching: the extra temporaries are needed for the match.
    found = func_800FB5F8(track_id);
    slot = found;
    if (slot != 0)
    {
        slot->normal_0 = pair_0;
        slot->normal_1 = pair_1;
        slot->unk30_0 = 1;
    }
}

// Set the track's paused pair.
void func_800FC97C(s32 track_id, f32 pair_0, f32 pair_1) {
    MusicTrack *slot = func_800FB5F8(track_id);
    if (slot) {
        slot->paused_0 = pair_0;
        slot->paused_1 = pair_1;
    }
}

// Set the default pair and apply it to tracks whose low flag nibble is clear.
void func_800FC9B4(s32 enable, f32 value) {
    s32 i;

    if (enable != 0) {
        D_801359B4 = value;
        D_801359B8 = 1.0f;
    } else {
        D_801359B4 = 0.0f;
        D_801359B8 = 1.0f;
    }
    for (i = 0; i < 5; i++) {
        if (D_801357D0[i].track >= 0 && func_800FE7A8(D_801357D0[i].track) == 0 && !D_801357D0[i].unk30_0) {
            D_801357D0[i].normal_0 = D_801359B4;
            D_801357D0[i].normal_1 = D_801359B8;
        }
    }
}

// Stop the track once its volume reaches zero (now, if already silent or muted).
void func_800FCA90(u32 track_id) {
    MusicTrack *slot = func_800FB5F8(track_id);
    if (slot != 0) {
        slot->stop_at_zero = 1;
        if ((slot->volume == 0) || (slot->muted != 0)) { func_800FB774(slot); }
    }
}

void func_800FCAE0(u32 track_id, u32 volume, u32 step)
{
    func_800FCB54(track_id, volume, step, 0.0f);
}

void func_800FCB00(s32 track_id, s32 volume, s32 step, s32 request) {
    func_800FCB9C(track_id, volume, step, 0, &func_800FB5F8(track_id)->request_index[request]);
}

s32 func_800FCB54(s32 track_id, s32 volume, s32 step, f32 delay)
{
    MusicTrack *slot = func_800FB5F8(track_id);
    func_800FCB9C(track_id, volume, step, 0, slot->request_index);
}

// Start the track if idle (volume != 0), then fade toward volume.
void func_800FCB9C(s32 track_id, s32 volume, s32 step, f32 delay, s32 *request)
{
    u8 index;
    MusicTrack *slot;
    slot = func_800FB5F8(track_id);
    if (slot != 0)
    {
        if (slot->track < 0)
        {
            if (volume != 0)
            {
                func_800FB6E0(slot, 0);
                index = slot - D_801357D0;
                func_800172D4(index, track_id);
                slot->track = (s16) track_id;
                slot->volume = 0;
                slot->elapsed = 0.0f;
                func_800FB6C0(slot, 0);
                if (slot->muted == 0)
                {
                    func_80017404((u8) index, 0);
                }
                goto block_5;
            }
        }
        else
        {
            block_5:
            func_800FBF9C(slot, &volume, &step, request);

            slot->delay = delay;
            if (slot->volume < volume)
            {
                slot->step = (s16) step;
            }
            else
            {
                slot->step = (s16) (-step);
            }
            slot->target = volume;
            if (volume != 0)
            {
                func_800FB540(slot);
            }
            else
            {
                func_800FB5BC(slot);
            }
            (D_801359B0[0]) = 1;
        }
    }
}

// Return 1 if the track is playing.
s32 func_800FCCD4(s32 track_id)
{
    MusicTrack *slot;
    s32 playing;
    slot = func_800FB5F8(track_id);
    if (slot == NULL || slot->track == -1) {
        playing = 0;
    } else {
        playing = 1;
    }
    return playing;
}

void func_800FCD14(s32 track_id, s32 param_1)
{
    s32 slot;
    slot = func_800FB5F8(track_id);
    if (slot != 0)
    {
        slot -= (s32)&D_801357D0[0];
        slot /= 0x50;
        slot &= 0xFF;
        func_800174C0_raw(slot, param_1);
    }
}

// Defragment every slot's request list.
void func_800FCD5C(void)
{
    MusicTrack *slot;
    FreeList *list;
    if (D_80123E40 != 0) { slot = D_801357D0; do {
            list = freelist_defrag(slot->requests);
            slot++;
            slot[-1].requests = list;
        }
        while (((u32) slot) < ((u32) (D_801357D0 + 6)));
    }
}

int func_800FCDB4_impl(s32 track_id)
{
    MusicTrack *slot;
    slot = func_800FB5F8(track_id);
    if (slot != NULL)
    {
        return slot->mask;
    }
    return 0;
}

s32 func_800FCDE0_impl(s32 param_0, s32 param_1, f32 param_2)
{
    s32 index;
    MusicTrack *slot;
    slot = func_800FB5F8(param_0);
    if (!slot) { return 0; }
    if (slot->unk32 != 0 && slot->mask == param_1)
    {
        return 1;
    }
    index = (((s32) slot) - ((s32) D_801357D0)) / 0x50;
    if (func_80017108((u8)index) == param_0)
    {
        if (func_80017210((u8)index) == 1 || func_800177C4(index))
        {
            if (func_800178C4(index, param_1, param_2))
            {
                slot->mask = param_1;
                slot->unk32 = 1;
                return 1;
            }
        }
    }
    slot->mask = param_1;
    slot->unk32 = 0;
    return 0;
}

s32 func_800FCED0(s32 param_0, s32 param_1, f32 param_2)
{
    MusicTrack *slot;
    slot = func_800FB5F8(param_0);
    if (slot != NULL) {
        if (func_80017108(slot - D_801357D0) != param_0) return 0;
        return func_80017D74(slot - D_801357D0, param_1, param_2);
    }
    return 0;
}

// Return the track's progress flag; 1 if it has none.
s32 func_800FCF50(s32 track_id)
{
    s32 i;
    for (i = 0; i < 0x30; i++)
    {
        if (((int)track_id) == D_80123DE0[i])
        {
            return flag_getValue(i + 0x53E);
        }
    }

    return 1;
}
