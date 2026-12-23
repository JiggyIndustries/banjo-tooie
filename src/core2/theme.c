#include "core2/theme.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core1/audio_instruments.h"
#include "ba/activeplayer.h"
#include "core2/sfx/source.h"
#include "core2/map/cutscene_triggers.h"
#include "core2/map/gsworld.h"
#include "core2/musicplayer.h"


// Per-slot fade time recorded when the aux track started.
// Per-slot "in use this frame" marks for the aux tracks.
// Number of active aux tracks.
extern s32 _gcmapsects_entrypoint_7(f32 *);
typedef struct {
    s32 unk0;
    s32 unk4;
} E_FDBB8;
// Track-variation entry: channel mask and BPM for each of the two variants.
typedef struct {
    s32 local_0[2];
    s16 local_1[2];
} FDC58Entry;
extern void func_800FC97C(s32, f32, f32);
extern void func_800FC934(s32, f32, f32);
void _cothemedll_entrypoint_3(void *, s32);
s16 _cothemedll_entrypoint_1(s32);
extern s32 func_800FC4B0(s32, s32, s32, f32);
extern void func_800FC688(s32, s32);
extern void func_800FCB00(s32, s32, s32, s32);
extern u8 D_8012762C;
typedef struct {
    s16 field_0, field_2;
    f32 field_4;
} AudioRecord;
extern void func_800C3648(u8, s32);
void func_800FE914(s32 instant);

void func_800FED0C(u32 id, u32 delta);
void func_800FCFB0(s32 slot, s32 track_id, FDC58Entry *entry, s32 variant, f32 fade_time);
void func_800FD2A0(f32 *pos, s32 variant);
void func_800FDBB8(s32 variant);
void func_800FDC58(s32 variant);
void func_800FE614(void);
void func_800FE6F8(long enable);
s32 func_800FE7A8(s32 track_id);
void func_800FE820(f32 speed);
int func_800FEC28(s32 request);

static ThemeState D_801359C0;
// Entry selected this frame, and the entry last applied to the tracks.
FDC58Entry *D_80135A04;
FDC58Entry *D_80135A08;
f32 D_80135A0C[1];
// Volume-duck request counters, one per category.
u8 D_80135A10[14];
u8 D_80135A1E;
// Ids of the 3 aux music tracks (0 = free slot).
s32 D_80135A20[3];
f32 D_80135A30[3];
u8 D_80135A3C[3];
s32 D_80135A40;
f32 D_80135A44;
u32 D_80123E50[4] = {0x0, 0x0, 0x0, 0x0};
s32 D_80123E60 = 0x0;
AudioRecord D_80123E64[4] = {SFX_486_BOILING_AND_BUBBLING, 0x32C8, 0.6f, SFX_66A_KICKBALL_STADIUM_LOOP_2, 0x2710, 1.0f,
                             SFX_669_KICKBALL_STADIUM_LOOP_1, 0x2710, 1.0f, SFX_616_UNKNOWN, 0x61A8, 0.5f};
// The names below are entries of this table that the code refers to by address.
FDC58Entry D_80123E84[72] = {
    {{-0x1, -0x1}, {-0x1, -0x1}},
    {{0x63FF, 0x1C00}, {0x50, 0x50}},
    {{0x1FE0000, 0x1C00}, {0x50, 0x50}},
    {{0x73FF, 0xC00}, {0x78, 0x69}},
    {{0x41C00000, 0x0}, {0x78, 0x69}},
    {{0x41C00000, 0x0}, {0x78, 0x69}},
    {{-0x41E00000, 0x0}, {0x5F, 0x69}},
    {{0x401D0000, 0x0}, {0x78, 0x69}},
    {{0x401F0000, 0x0}, {0x78, 0x69}},
    {{0x73DF, 0x0}, {0x78, 0x69}},
    {{0xE108, 0x0}, {0x78, 0x69}},
    {{0x4FF, 0x300}, {0x82, 0x64}},
    {{0x7FF0000, 0x300}, {0x64, 0x64}},
    {{0x7C610000, 0x300}, {0x5A, 0x64}},
    {{0x7EF0000, 0x0}, {0x64, 0x64}},
    {{0x113800, 0x0}, {0x64, 0x64}},
    {{-0x7FA00000, 0x0}, {0x6E, 0x64}},
    {{0xC090, 0x0}, {0x75, 0x64}},
    {{0x0, 0x0}, {0x82, 0x64}},
    {{255, 0}, {180, 180}},
    {{7936, 0}, {165, 180}},
    {{0x1FF0000, 0x1FF0000}, {170, 170}},
    {{-0x1F80000, 0}, {180, 180}},
    {{24831, 0}, {180, 180}},
    {{0x13F0000, 0}, {170, 180}},
    {{114, 0}, {180, 180}},
    {{0x30098050, 0}, {180, 180}},
    {{0x0, 0x0}, {0xB4, 0xB4}},
    {{0xE00, 0x0}, {0xA5, 0xB4}},
    {{0xCFF, 0x3000}, {0x64, 0x5F}},
    {{0xFFF, 0x3000}, {0x64, 0x5F}},
    {{0x3F0000, 0x0}, {0x5C, 0x5C}},
    {{0x3F80000, 0x60000}, {100, 100}},
    {{0x0, 0x0}, {0x5F, 0x5F}},
    {{0, 254}, {95, 110}},
    {{0, 7936}, {95, 100}},
    {{0, 0xE001}, {95, 100}},
    {{-0x1FF0000, 0x70000}, {100, 100}},
    {{0xC1FF, 1536}, {150, 143}},
    {{0x7F0000, 1536}, {143, 143}},
    {{0xD000, 0x0}, {0x96, 0x8F}},
    {{0x3F, 0xF00000}, {0x8E, 0x8E}},
    {{0x1FD0, 0xF00000}, {0x89, 0x89}},
    {{0xFE040, 0xF00000}, {0x82, 0x82}},
    {{0xFFF, 0x40000}, {0x66, 0x5F}},
    {{0x2FE40, 0x40000}, {0x5F, 0x5F}},
    {{0x2FE40, 0x40000}, {0x5F, 0x5F}},
    {{0xFF90000, 0x40000}, {0x66, 0x5F}},
    {{-0x26E0000, 0x40000}, {0x5F, 0x5F}},
    {{-0x1, -0x1}, {0x50, 0x50}},
    {{0x7FE, 0x1800}, {0x7D, 0x74}},
    {{0xE001, 0x1800}, {0x74, 0x74}},
    {{0x3F0000, 0x1800}, {0x74, 0x74}},
    {{0x3C80000, 0x1800}, {0x74, 0x74}},
    {{0x1C080000, 0x1800}, {0x74, 0x74}},
    {{0x41FE, -0x1}, {0x69, 0x69}},
    {{0x601, -0x1}, {0x66, 0x66}},
    {{0x80FE, -0x1}, {0x73, 0x73}},
    {{0xF00, -0x1}, {0x73, 0x73}},
    {{0x7F, 0x80}, {0x66, 0x66}},
    {{0x1F00, 0x80}, {0x66, 0x66}},
    {{0xE000, 0x80}, {0x66, 0x66}},
    {{0x70000, 0x80}, {0x66, 0x66}},
    {{0x1C0000, 0x80}, {0x66, 0x66}},
    {{0xE00000, 0x80}, {0x66, 0x66}},
    {{0x3000A00, 0x80}, {0x66, 0x66}},
    {{0xC040000, 0x80}, {0x66, 0x66}},
    {{0x30800000, 0x80}, {0x66, 0x66}},
    {{-0x20000000, 0x80}, {0x66, 0x66}},
    {{-0x1, -0x1}, {0x7D, 0x7D}},
    {{0xB000, -0x1}, {0x4B, 0x69}},
    {{0xE060, -1}, {90, 105}},
};
#define D_80123F68 (&D_80123E84[19])
#define D_80123FC8 (&D_80123E84[27])
#define D_80124004 (D_80123E84[32])
#define D_80124010 (D_80123E84[33])
#define D_8012401C (D_80123E84[34])
#define D_80124028 (D_80123E84[35])
#define D_80124034 (D_80123E84[36])
#define D_80124040 (&D_80123E84[37])
#define D_80124064 (&D_80123E84[40])
#define D_80124124 (&D_80123E84[56])
#define D_8012419C (&D_80123E84[66])
#define D_801241CC (D_80123E84[70])
#define D_801241D8 (D_80123E84[71])
f32 D_801241E4[4] = {3.25e+03f, 6.75e+03f, 7e+02f, 9.3e+03f};
f32 D_801241F4[3] = {-6326.0f, 7e+02f, -6.1e+03f};
f32 D_80124200[3] = {0.0f, 5.3e+03f, 2.1e+03f};
f32 D_8012420C[3] = {5.98e+03f, 1.5e+03f, 1.53e+03f};
f32 D_80124218[3] = {0.0f, 0.0f, 0.0f};
E_FDBB8 D_80124224[23] = {-0x1, -0x1, 0x2, 0x54, 0x1, 0x38, 0x1, 0x48, 0x1, 0x4C, 0x1, 0x3B,
                          0x1,  0x4E, 0x1, 0x63, 0x1, 0x56, 0x1, 0x56, 0x1, 0x61, 0x1, 0x55,
                          0x1,  0x49, 0x1, 0x3D, 0x2, 0x43, 0x1, 0x84, 0x2, 0x43, 0x1, 0x49,
                          0x1,  0x5B, 0x1, 0x76, 0x1, 0x7A, 0x1, 0x42, 0x2, 0x7C};
s32 D_801242DC[14] = {0x2710, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3A98, 0x0, 0x0, 0x0, 0x0, 0xFA0, 0x0};
f32 D_80124314[15][2] = {0.5f,  0.5f,  1.75f, 1.75f, 1.75f, 1.75f, 1.75f, 1.75f, 0.0f, 0.25f,
                         1.75f, 1.75f, 0.5f,  0.5f,  0.5f,  0.5f,  0.5f,  0.5f,  0.5f, 0.5f,
                         0.5f,  0.5f,  1.75f, 1.75f, 0.0f,  0.05f, 0.0f,  0.05f, 0.0f, 0.0f};

// Theme state: zone/section track variations, aux track slots, ambient loops, duck requests, fades.
// Applies the entry to track_id in aux slot, starting the track if the slot is empty.
void func_800FCFB0(s32 slot, s32 track_id, FDC58Entry *entry, s32 variant, f32 fade_time)
{
    if (track_id == D_80135A20[slot]) {
        if (variant != 0) {
            if (entry->local_1[1] != -1) {
                func_800FCED0(track_id, 0x03938700 / entry->local_1[1], fade_time);
            }
            func_800FCDE0(track_id, entry->local_0[1], fade_time);
        } else {
            if (entry->local_1[0] != -1) {
                func_800FCED0(track_id, 0x03938700 / entry->local_1[0], fade_time);
            }
            func_800FCDE0(track_id, entry->local_0[0], fade_time);
        }
        D_80135A3C[slot] = 1;
        return;
    }
    if (D_80135A20[slot] == 0) {
        D_80135A20[slot] = track_id;
        if (comusic_isTrackQueued(track_id) == 0) {
            func_800FC688(track_id, gcMusic_getDefaultVolumeForTrack(track_id));
            D_801359C0.unk15 = 1;
        }
        if (track_id == 0x4B) {
            func_800FC97C(track_id, 0.125f, 1.0f);
        } else {
            func_800FC97C(track_id, 0.25f, 1.0f);
        }
        if (variant != 0) {
            if (entry->local_1[1] != -1) {
                func_800FCED0(track_id, 0x03938700 / entry->local_1[1], fade_time);
            }
            func_800FCDE0(track_id, entry->local_0[1], fade_time);
        } else {
            if (entry->local_1[0] != -1) {
                func_800FCED0(track_id, 0x03938700 / entry->local_1[0], fade_time);
            }
            func_800FCDE0(track_id, entry->local_0[0], fade_time);
        }
        D_80135A3C[slot] = 1;
        D_80135A30[slot] = fade_time;
        if (D_80135A40 == -1) {
            D_80135A40 = 1;
            return;
        }
        D_80135A40 += 1;
    }
}

// Chooses the track entry and ambient sounds for the current theme state; pos is the player position.
void func_800FD2A0(f32 *pos, s32 variant)
{
    f32 x;
    f32 volume;
    f32 z;
    s32 zone;
    s32 region;
    s32 side;
    s32 section_17;
    s32 section_18;
    s32 section_19;

    switch (D_801359C0.unk20) {
        case 1:
            zone = func_800CBBE0(D_801359C0.unk28);
            if (zone != 2) {
                if (zone == 3) {
                    if ((D_801241E4[2] > (x = pos[0])) ||
                        (z = pos[2],
                         (z < D_801241E4[1])) ||
                        (D_801241E4[0] < x) ||
                        (D_801241E4[3] < z)) {
                        region = 0;
                    } else {
                        if (D_801241E4[0] <
                            ((x + z) - D_801241E4[1])) {
                            side = 1;
                        } else {
                            side = 2;
                        }
                        region = side;
                    }
                    if (region == 2) {
                        D_80135A04 = D_80123F68;
                    }
                }
            } else {
                if (pos[1] > 2000.0f) {
                    func_800FCFB0(0, 0x4A, D_80123E84, variant, 1.75f);
                    D_80135A04 = D_80123FC8;
                }
            }
            break;
        case 7:
            func_800FEDC4(0, 1, 1.0f, 1.75f);
            return;
        case 12:
            func_800FEDC4(0, 2, 1.0f, 1.75f);
            func_800FEDC4(1, 3, 1.0f, 1.75f);
            return;
        case 13:
            func_800FEDC4(0, 2, 0.9f, 1.75f);
            func_800FEDC4(1, 3, 0.9f, 1.75f);
            return;
        // Ambient volume scales with the distance to a fixed point.
        case 14:
            volume =
                ml_map_f(ml_vec3f_distance(pos, D_801241F4), 2500.0f, 3500.0f, 0.8f, 0.0f);
            func_800FEDC4(0, 2, volume, 1.75f);
            func_800FEDC4(1, 3, volume, 1.75f);
            return;
        case 21:
            func_800FEDC4(
                0, 4,
                ml_map_f(ml_vec3f_distance(pos, D_80124200), 2500.0f, 5000.0f, 1.0f, 0.0f),
                1.75f);
            return;
        case 23:
            func_800FEDC4(0, 2, 0.7f, 1.75f);
            func_800FEDC4(1, 3, 0.7f, 1.75f);
            return;
        case 20:
            func_800FEDC4(
                0, 2,
                ml_map_f(ml_vec3f_distance(pos, D_8012420C), 2500.0f, 3500.0f, 0.5f, 0.0f),
                1.75f);
            return;
        // States 17-19 keep the previous map section when the query returns -1.
        // D_80135A1E remembers which of the two section transition paths ran.
        case 17:
            section_17 = _gcmapsects_entrypoint_7(pos);
            if (section_17 != -1) {
                D_801359C0.unk11 = section_17;
            }
            switch (D_801359C0.unk11) {
                case 2:
                case 3:
                case 4:

                    func_800FCFB0(0, 0x4B, &D_8012401C, variant, 1.75f);
                    D_80135A04 = &D_80124010;
            }
            break;
        case 18:
            section_18 = _gcmapsects_entrypoint_7(pos);
            if (section_18 != -1) {
                D_801359C0.unk11 = section_18;
            }
            switch (D_801359C0.unk11) {
                case 3:
                    if (variant != 0) {
                        func_800FCFB0(0, 0x4B, &D_8012401C, variant, 1.75f);
                    } else {
                        func_800FCFB0(0, 0x4B, &D_80124004, variant, 1.75f);
                    }
                    D_80135A04 = &D_80124010;
                    break;
                case 0:
                case 2:
                    func_800FCFB0(0, 0x4B, &D_8012401C, variant, 1.75f);
                    D_80135A04 = &D_80124010;
                    D_80135A1E = 0;
                    break;
                case 1:
                    if (D_80135A1E != 0) {
                        func_800FCFB0(0, 0x4B, &D_80124028, variant, 1.75f);
                    } else {
                        func_800FCFB0(0, 0x4B, &D_8012401C, variant, 1.75f);
                    }
                    D_80135A04 = &D_80124010;
            }
            break;
        case 19:
            section_19 = _gcmapsects_entrypoint_7(pos);
            if (section_19 != -1) {
                D_801359C0.unk11 = section_19;
            }
            switch (D_801359C0.unk11) {
                case 0:
                case 1:
                case 2:
                case 3:

                    if (variant != 0) {
                        func_800FCFB0(0, 0x4B, &D_80124028, variant, 1.75f);
                    } else {
                        func_800FCFB0(0, 0x4B, &D_80124004, variant, 1.75f);
                    }
                    D_80135A04 = &D_80124010;
                    D_80135A1E = 1;
            }
            break;
        case 22:
            if (variant != 0) {
                func_800FCFB0(0, 0x4B, &D_8012401C, variant, 1.75f);
            } else {
                func_800FCFB0(0, 0x4B, &D_80124004, variant, 1.75f);
            }
            D_80135A04 = &D_80124010;
            return;
        case 5:
            if (D_801359C0.unk40 == 0) {
                func_800FCFB0(0, 0x4B, &D_80124004, variant, 1.75f);
            }
            D_80135A04 = &D_80124010;
            return;
        case 6:
            func_800FCFB0(0, 0x4B, D_80124040, variant, 1.75f);
            D_80135A04 = &D_80124010;
            return;
        case 8:
            if (flag_getValue(FLAG3_9F0_JRL_UFO_COMPLETE) != 0) {
                func_800FCFB0(1, 0x50, D_80123E84, variant, 1.75f);
            } else {
                func_800FCFB0(0, 0x4F, D_80123E84, variant, 1.75f);
            }
            D_80135A04 = &D_80124010;
            return;
        case 9:
            func_800FCFB0(0, 0x4B, &D_80124034, variant, 1.75f);
            D_80135A04 = &D_80124010;
            return;
        case 10:
            func_800FCFB0(0, 0x4B, &D_8012401C, variant, 1.75f);
            D_80135A04 = &D_80124010;
            return;
        case 11:
            func_800FCFB0(0, 0x4B, &D_80124028, variant, 1.75f);
            D_80135A04 = &D_80124010;
            return;
        // Advances or retreats the blend by delta time inside or outside the test region.
        // This is threshold gating, not a clamp: one step may cross 0 or 0.5.
        case 15:
            if (flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED)) {
                if (position_isWithinRangeOf(pos, 1750.0f, D_80124218)) {
                    if (D_80135A44 < 0.5f) {
                        D_80135A44 += time_getDelta();
                    }
                } else {
                    if (D_80135A44 > 0.0f) {
                        D_80135A44 -= time_getDelta();
                    }
                }
                if (D_80135A44 > 0.0f) {
                    if (D_80135A44 >= 0.5f) {
                        D_80135A04 = &D_801241CC;
                    } else {
                        D_80135A04 = &D_801241D8;
                    }
                }
            }
            break;
        case 16:
            if (D_80135A44 >= 1.0f) {
                func_800FCFB0(0, 0x8D, D_80123E84, variant, 1.75f);
            }
            D_80135A44 = 1.0f;
    }
}

void func_800FDBB8(s32 variant)
{
    if (D_80124224[D_801359C0.unk40].unk0 != -1) {
        func_800FCFB0(D_80124224[D_801359C0.unk40].unk0, D_80124224[D_801359C0.unk40].unk4, D_80123E84,
                      variant, 0.0f);
        D_80135A04 = &D_80124010;
    }
}

void func_800FDC28(u32 param_0)
{
    if (param_0 != D_801359C0.unk40) {
        D_801359C0.unk40 = param_0;
        if ((param_0 & 0xFF) == 0) {
            D_801359C0.unk18 = 1;
        }
    }
}

// Per-frame theme update: selects the entry and applies it to the main and aux tracks.
void func_800FDC58(s32 variant)
{
    f32 pos[3];
    s32 retry_count;
    s32 i;
    s32 temp;
    // Matching: the unused locals and the double cast are needed for the match.
    s32 *unused;
    f32 unk_0;
    ThemeState *state = (ThemeState *) (uintptr_t) &D_801359C0;

    // Keep the retry counter from before this frame's update for func_800FE914.
    retry_count = D_801359C0.unkF;
    if (D_801359C0.unk41 != 0)
        return;
    if (D_801359C0.unk16 == 0)
        return;
    if (D_801359C0.unk3C > 0.0f) {
        D_801359C0.unk3C -= time_getDelta();
    }
    if (func_80090200() == 0)
        return;
    if (func_8008FF94() == 2)
        variant = 1;
    else
        variant = 0;

    if (D_801359C0.unk17 == 0) {
        if (D_801359C0.unk22 != -1) {
            D_80135A04 = &D_80123E84[D_801359C0.unk22];
        } else
            D_80135A04 = 0;
        activePlayer_getCoords(pos);
        // Clear the in-use marks; func_800FCFB0 re-marks the slots still wanted this frame.
        for (i = 0; i < 3; i++)
            D_80135A3C[i] = 0;
        if (func_800CCEF4(pos, &D_801359C0.unk28, &D_801359C0.unk2C, 0, 0)) {
            temp = func_800CBBE0(D_801359C0.unk28);
            if (!func_800CBC00(D_801359C0.unk28)) {
                D_80135A04 = &D_80123E84[temp];
            } else {
                switch (func_800CBBE0(D_801359C0.unk28)) {
                    case 0:
                        func_800FCFB0(0, 0x47, D_80123E84, variant, 1.75f);
                        D_80135A04 = D_80123FC8;
                        break;
                    case 1:
                        func_800FCFB0(0, 0x4A, D_80123E84, variant, 1.75f);
                        D_80135A04 = D_80123FC8;
                        break;
                    case 7:
                        D_80135A1E = 1;
                        break;
                    case 8:
                        D_80135A1E = 0;
                        break;
                    case 9:
                        func_800FCFB0(0, 0x4A, D_80123E84, variant, 1.75f);
                        D_80135A04 = D_80124064;
                        break;
                    case 12:
                        if (flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED))
                            D_80135A04 = &D_801241CC;
                        break;
                    case 13:
                        D_80135A44 = 0.0f;
                        break;
                    case 14:
                        func_800FCFB0(0, 0x4A, D_80123E84, variant, 1.75f);
                        break;
                    case 15:
                        func_800FCFB0(0, 0x8D, D_80123E84, variant, 1.75f);
                        D_80135A04 = D_8012419C;
                        break;
                    case 16:
                        if (flag_getValue(FLAG_03B_KING_JINGALING_REVIVED) && !flag_getValue(FLAG_043_CK_HAG_1_DEFEATED)) {
                            func_800FCFB0(0, 0x9A, D_80123E84, variant, 1.75f);
                            D_80135A04 = &D_80124010;
                        } else
                            D_80135A04 = D_80124124;
                        break;
                    case 17:
                        if (flag_getValue(FLAG_03B_KING_JINGALING_REVIVED) && !flag_getValue(FLAG_043_CK_HAG_1_DEFEATED)) {
                            func_800FCFB0(0, 0x9A, D_80123E84, variant, 1.75f);
                            D_80135A04 = &D_80124010;
                        }
                }
            }
        }
        if (D_801359C0.unk20)
            func_800FD2A0(pos, variant);
        func_800FDBB8(variant);
        // Stop aux tracks that were not re-marked this frame or have finished.
        if (D_80135A40 > 0) {
            for (i = 0; i != 3; i++) {
                if (D_80135A20[i]) {
                    if (!D_80135A3C[i] || !comusic_isTrackQueued(D_80135A20[i])) {
                        unk_0 = 666.0f;
                        func_800FCAE0(D_80135A20[i], 0, (s32) unk_0);
                        func_800FCA90(D_80135A20[i]);
                        D_80135A20[i] = 0;
                        D_80135A3C[i] = 0;
                        D_80135A30[i] = 0.0f;
                        D_80135A40--;
                    }
                }
            }
        }
    }
    func_800FE914(retry_count);
    if (D_801359C0.unk17 == 0) {
        // Reapply the entry after an entry or variant change, or a pending retry.
        if (D_80135A04 != D_80135A08 || variant != D_801359C0.unk10 ||
            D_801359C0.unkF || D_801359C0.unk18) {
            if (!D_801359C0.unkF)
                temp = 1;
            else {
                D_801359C0.unkF--;
                temp = 0;
                if (D_801359C0.unk8 != -1)
                    func_800FC97C(D_801359C0.unk8, 0.25f, 1.0f);
            }
            D_80135A08 = D_80135A04;
            D_801359C0.unk10 = variant;
            // A failed call sets value_0F so the next frame retries.
            // Tempo is 60000000 / BPM in integer division, then scaled by value_04.
            if (D_80135A04 && D_801359C0.unk8 != -1) {
                if (variant) {
                    if (!func_800FCDE0(D_801359C0.unk8, D_80135A04->local_0[1],
                                       (f32) temp))
                        D_801359C0.unkF = 1;
                    if (D_80135A04->local_1[1] != -1) {
                        if (!func_800FCED0(D_801359C0.unk8,
                                           (s32) ((60000000 / D_80135A04->local_1[1]) *
                                                  D_801359C0.unk4),
                                           (f32) temp))
                            D_801359C0.unkF = 1;
                    }
                } else {
                    if (!func_800FCDE0(D_801359C0.unk8, D_80135A04->local_0[0],
                                       (f32) temp))
                        D_801359C0.unkF = 1;
                    if (D_80135A04->local_1[0] != -1) {
                        if (!func_800FCED0(D_801359C0.unk8,
                                           (s32) ((60000000 / D_80135A04->local_1[0]) *
                                                  D_801359C0.unk4),
                                           (f32) temp))
                            D_801359C0.unkF = 1;
                    }
                }
            }
            D_801359C0.unk18 = D_801359C0.unkF;
        }
        // Refresh main and aux volumes once, then clear the dirty flag.
        if (D_801359C0.unk14) {
            if (D_801359C0.unk13) {
                if (D_801359C0.unk8 != -1)
                    func_800FC934(D_801359C0.unk8, D_801359C0.unk0,
                                  1.0f);
                for (temp = 0; temp < 3; temp++) {
                    if (D_80135A20[temp])
                        func_800FC934(D_80135A20[temp], D_801359C0.unk0, 1.0f);
                }
            } else {
                if (D_801359C0.unk8 != -1)
                    func_800FC934(D_801359C0.unk8, 0, 1.0f);
                for (temp = 0; temp < 3; temp++) {
                    if (D_80135A20[temp])
                        func_800FC934(D_80135A20[temp], 0, 1.0f);
                }
            }
            D_801359C0.unk14 = 0;
        }
    }
}

// Stops the main track and the marked aux tracks.
void func_800FE3EC(void)
{
    if (D_801359C0.unk8 != -1) {
        func_800FCA90(D_801359C0.unk8);
    }
    if (D_80135A40 <= 0) {
        return;
    }
    {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (D_80135A20[i] != 0) {
                if (D_80135A3C[i] != 0) {
                    func_800FCA90(D_80135A20[i]);
                    D_80135A20[i] = 0;
                    D_80135A3C[i] = 0;
                    D_80135A30[i] = 0.0f;
                    D_80135A40 -= 1;
                }
            }
        }
    }
}

// Stops the main and aux tracks.
int func_800FE4E4(void)
{
    s32 i;
    if (D_801359C0.unk17 != 0)
        return 0;
    func_800C77DC(1);
    func_800FDC28(0);
    if (D_801359C0.unk8 != -1) {
        func_800FC74C(D_801359C0.unk8);
    }
    if (D_80135A40 > 0) {
        for (i = 0; i < 3; i++) {
            if (D_80135A20[i] && D_80135A3C[i]) {
                func_800FC74C(D_80135A20[i]);
                D_80135A20[i] = 0;
                D_80135A3C[i] = 0;
                D_80135A30[i] = 0.0f;
                D_80135A40--;
            }
        }
    }
    D_801359C0.unk41 = 1;
    return 1;
}

// Resets the aux track slots, the ambient sound slots and the duck counters.
void func_800FE614(void)
{
    s32 i;
    D_801359C0.unk16 = 1;
    D_801359C0.unk17 = 0;
    D_80135A40 = -1;
    for (i = 0; i < 2; i++) {
        D_801359C0.unk34[i] = 0;
        D_801359C0.unk36[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        D_80135A20[i] = 0;
        D_80135A30[i] = 0.0f;
        D_80135A3C[i] = 0;
    }
    for (i = 0; i < 14; i++) {
        D_80135A10[i] = 0;
    }
    func_800FDC28(0);
}

void func_800FE6F8(long enable)
{
    if ((enable == 0) && (D_801359C0.unk16 != 0)) {
        func_800FE4E4();
    }
    D_801359C0.unk16 = enable;
}

void func_800FE734(u32 param_0)
{
    D_801359C0.unk17 = param_0;
}

void func_800FE740(void)
{
    s32 unk_0;

    unk_0 = map_getCurrent();
    if (D_80135A10[6] != 0) {
        D_80135A10[6] = 0;
    }
    D_80135A08 = 0;
    D_80135A0C[0] = 0.0f;
    _cothemedll_entrypoint_3(&D_801359C0, unk_0);
    D_801359C0.unk22 = _cothemedll_entrypoint_1(unk_0);
}

// Returns 1 if track_id is the main track or a marked aux track.
s32 func_800FE7A8(s32 track_id)
{
    s32 i;
    u8 *mark;
    if (track_id == D_801359C0.unk8) {
        i = 1;
        return i;
    }
    if (D_80135A40 > 0) {
        mark = D_80135A3C;
        for (i = 0; i < 3; i++) {
            if (*mark) {
                if (track_id == D_80135A20[i]) {
                    return 1;
                }
            }
            mark++;
        }
    }
    return 0;
}

void func_800FE820(f32 speed)
{
    D_801359C0.unk4 = 1.0f / speed;
    D_801359C0.unk10 = 0xFF;
}

void func_800FE844(u32 param_0)
{
    D_801359C0.unkE = param_0;
}

void func_800FE850(void)
{
    flag_setValueTrue(FLAG2_674_THEME_KEEP_MUSIC_OVERRIDE);
}

void func_800FE870(void)
{
    flag_setValueTrue(FLAG2_675_THEME_KEEP_AMBIENT_SOUNDS);
}

u8 func_800FE890(void)
{
    return D_801359C0.unkE;
}

void func_800FE89C(void)
{
    D_801359C0.unkF = 1;
}

void func_800FE8AC(void)
{
    D_801359C0.unk18 = 1;
}

void func_800FE8BC(s32 param_0, s32 param_1)
{
    _cothemedll_entrypoint_5(&D_801359C0, param_0, param_1);
}

void func_800FE8EC(s32 param_0)
{
    _cothemedll_entrypoint_4(&D_801359C0, param_0);
}

// Applies the lowest volume limit among the active duck requests to the main and aux tracks.
// instant skips the fade.
void func_800FE914(s32 instant)
{
    s32 volume;
    f32 fade_time;
    s32 i;
    f32 temp;
    s32 result;
    s32 j;

    volume = D_801359C0.unkA;
    fade_time = 1.75f;
    for (i = 0; i != 14; i++) {
        if (D_80135A10[i]) {
            switch (i) {
                case 3:
                    temp = D_801359C0.unkA * D_801359C0.unk30;
                    if (temp < volume)
                        volume = temp;
                    break;
                default:
                    if (D_801242DC[i] < volume)
                        volume = D_801242DC[i];
                    break;
            }
            if (D_80124314[i][0] < fade_time)
                fade_time = D_80124314[i][0];
            if (D_80135A0C[0] < D_80124314[i][1])
                D_80135A0C[0] = D_80124314[i][1];
        }
    }
    if (D_801359C0.unk24 < volume)
        fade_time = D_80135A0C[0];
    if (volume != D_801359C0.unk24 || D_80123E60) {
        s16 *main_track = &D_801359C0.unk8;
        if (*main_track != -1) {
            if (!comusic_isTrackQueued(D_801359C0.unk8)) {
                func_800FC688(*main_track, gcMusic_getDefaultVolumeForTrack(*main_track));
            }
            result = func_800FC4B0(*main_track, -1, volume, instant ? 0.0f : fade_time);
            if (result)
                func_800FCB00(*main_track, volume, result, 0);
        }
        D_80123E60 = 0;
    }
    if (volume != D_801359C0.unk24 || D_801359C0.unk15 || D_80123E60) {
        if (D_80135A40 > 0) {
            for (j = 0; j != 3; j++) {
                if (D_80135A20[j] && D_80135A3C[j] &&
                    comusic_isTrackQueued(D_80135A20[j])) {
                    if (instant)
                        fade_time = 0.0f;
                    else
                        fade_time = (temp = fade_time < D_80135A30[j] ? fade_time
                                                                      : D_80135A30[j]);
                    result = func_800FC4B0(D_80135A20[j], -1, volume, fade_time);
                    if (result)
                        func_800FCB00(D_80135A20[j], volume, result, 0);
                }
            }
        } else {
            D_80135A0C[0] = 0.0f;
        }
        D_801359C0.unk15 = 0;
    }
    D_801359C0.unk24 = volume;
}

void func_800FEC1C(f32 scale)
{
    D_801359C0.unk30 = scale;
}

int func_800FEC28(s32 request)
{
    if (request == 0) {
        return D_8012762C == LEVEL_D_CUTSCENE ? 7 : 0;
    }
    return request;
}

// Adds a duck request.
void func_800FEC60(u32 request)
{
    s32 index = func_800FEC28(request);
    D_80135A10[index] += 1;
    if (index == 3) {
        D_801359C0.unk30 = 1.0f;
    }
    D_80123E60 = 1;
}

// Removes a duck request.
void func_800FECB8(u32 request)
{
    s32 i;
    D_80135A10[func_800FEC28(request)]--;
    // Matching: the empty loop is needed for the match.
    for (i = 0; i < 14; i++) {
    }
    D_80123E60 = 1;
}

void func_800FED0C(u32 id, u32 delta)
{
    u32 idx;
    switch (id - 1) {
        case 0:
        default:
            return;
        case 1:
            idx = 0xC;
            break;
        case 4:
        case 9:
        case 10:
        case 11:
        case 12:
        case 17:
        case 21:
        case 22:
        case 23:
        case 26:
        case 45:
        case 48:
        case 57:
        case 67:
        case 82:
        case 95:
        case 118:
        case 130:
            idx = 0xD;
            break;
        case 42:
        case 103:
            idx = 0xD;
    }
    D_80135A10[idx] += delta;
    D_80123E60 = 1;
}

void func_800FED70(s32 arg0)
{
    func_800FED0C(arg0,1);
}

void func_800FED90(s32 id)
{
    int i;
    func_800FED0C(id, -1);
    // Matching: the empty loop is needed for the match.
    for (i = 2; i < 0xE; i += 4) {
    }
}

// Starts, updates or stops the looping ambient sound source in slot.
void func_800FEDC4(s32 slot, s32 sound_id, f32 volume, f32 fade_time)
{
    if (sound_id == D_801359C0.unk36[slot] && sound_id != 0) {
        func_800C3648(D_801359C0.unk34[slot], map_getCurrent());
        sfxsource_setVolume(D_801359C0.unk34[slot],
                      (s32) (D_80123E64[sound_id - 1].field_2 * volume));
        return;
    }
    if (D_801359C0.unk34[slot]) {
        if (fade_time != 0.0f)
            func_800C3A40(D_801359C0.unk34[slot], 0.0f, 0.0f, fade_time);
        else
            sfxsource_freeSfxsourceByIndex(D_801359C0.unk34[slot]);
        D_801359C0.unk34[slot] = 0;
    }
    if (sound_id) {
        D_801359C0.unk34[slot] = sfxsource_createSfxsourceAndReturnIndex();
        sfxSource_setunk43_7ByIndex(D_801359C0.unk34[slot], 3);
        sfxsource_setSfxId(D_801359C0.unk34[slot], D_80123E64[sound_id - 1].field_0);
        sfxsource_setVolume(D_801359C0.unk34[slot],
                      (s32) (D_80123E64[sound_id - 1].field_2 * volume));
        sfxsource_setPitch(D_801359C0.unk34[slot], D_80123E64[sound_id - 1].field_4);
        func_800C36F4(D_801359C0.unk34[slot], 255);
        func_800C368C(D_801359C0.unk34[slot], 0);
        func_800C33DC(D_801359C0.unk34[slot], 0);
        func_800C3BDC(D_801359C0.unk34[slot]);
    }
    D_801359C0.unk36[slot] = sound_id;
}

// Reads the channel mask and BPM of entry index for the given variant.
void func_800FEF94(s32 unused, s32 index, s32 variant, s32 *mask, s16 *bpm)
{
    FDC58Entry *entry;

    if (variant != 0) {
        entry = &D_80123E84[index];
        *mask = entry->local_0[1];
        *bpm = entry->local_1[1];
        return;
    }
    entry = &D_80123E84[index];
    *mask = entry->local_0[0];
    *bpm = entry->local_1[0];
}

void func_800FF000(s32 enable)
{
    D_801359C0.unk13 = enable;
    D_801359C0.unk0 = 0.2f;
}

void func_800FF01C(f32 volume)
{
    D_801359C0.unk13 = 1;
    D_801359C0.unk14 = 1;
    D_801359C0.unk0 = volume;
}

void func_800FF038(s32 param_0)
{
    _cothemedll_entrypoint_2(&D_801359C0, param_0);
}

// 1D trapezoidal motion profile (accel, max speed, decel limits).
// Steps an accel/cruise/decel motion profile by dt; returns the distance moved and updates *velocity.
f32 func_800FF060(f32 distance, f32 *velocity, f32 accel, f32 decel, f32 max_speed, f32 dt)
{
    f32 brake_time;
    // Matching: the constant held in a temporary is needed for the match.
    f32 two;
    f32 brake_dist;
    f32 accel_dist;
    f32 cruise_dist;
    f32 temp;
    f32 speed;
    f32 cruise_time;
    f32 accel_time;
    f32 decel_dir;
    // Matching: volatile is needed for the match.
    volatile f32 accel_span;
    f32 decel_time;
    f32 decel_dist;
    f32 scratch;
    f32 new_speed;
    s32 dir;
    decel_dir = decel;
    if (distance < 0.0f) {
        dir = -1;
    } else {
        dir = 1;
    }
    distance *= (f32) dir;
    speed = *velocity * (f32) dir;
    if (speed < 0.0f) {
        decel_dir = -decel_dir;
        if (decel_dir < accel) {
            scratch = accel;
        } else {
            scratch = decel_dir;
        }
        brake_time = 0.0f - (speed / scratch);
        if (dt < brake_time) {
            brake_time = dt;
        }
        temp = (scratch * brake_time) + speed;
        brake_dist = ((speed + temp) * brake_time) * 0.5f;
    } else {
        brake_time = 0;
        temp = speed;
        brake_dist = brake_time;
    }

    speed = temp;
    temp *= temp;
    scratch = temp;
    two = 2.0f;
    distance -= brake_dist;
    dt -= brake_time;
    accel_time = ((scratch * .5f) + (decel * distance)) / (decel - accel);
    accel_span = accel_time;
    if (accel_time > 0.0f) {
        temp = two * accel;
        scratch += temp * accel_span;
        temp = sqrtf(scratch);
        if (max_speed <= temp) {
            temp = max_speed;
        }
        accel_time = (temp - speed) / accel;
        if (dt < accel_time) {
            accel_time = dt;
        }
        new_speed = (accel * accel_time) + speed;
        accel_dist = ((speed + new_speed) * 0.5f) * accel_time;
    } else {
        new_speed = speed;
        accel_time = 0.0f;
        accel_dist = 0.0f;
    }

    if (new_speed == 0.0f) {
        *velocity = 0.0f;
        return (f32) dir * brake_dist;
    }
    dt -= accel_time;
    speed = new_speed;
    distance -= accel_dist;
    if (dt > 0.0f) {
        scratch = (0.0f - (new_speed * new_speed)) / (two * decel);
        if (scratch < distance) {
            cruise_time = (distance - scratch) / new_speed;
            if (dt < cruise_time) {
                cruise_time = dt;
            }
            cruise_dist = cruise_time * new_speed;
        } else {
            cruise_dist = 0.0f;
            cruise_time = 0.0f;
        }
    } else {
        cruise_dist = 0.0f;
        cruise_time = 0.0f;
    }
    distance -= cruise_dist;
    dt -= cruise_time;
    if (dt > 0.0f) {
        decel_time = dt;
        new_speed = (decel * dt) + speed;
        if (new_speed < 0.0f) {
            new_speed = 0.0f;
            cruise_time = -speed / decel;
            decel_time = cruise_time;
        }
        decel_dist = ((speed + new_speed) * 0.5f) * decel_time;
    } else {
        decel_dist = 0.0f;
    }
    distance -= decel_dist;
    *velocity = (f32) dir * new_speed;
    return (((brake_dist + accel_dist) + cruise_dist) + decel_dist) * (f32) dir;
}
