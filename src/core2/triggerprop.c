#include "core2/triggerprop.h"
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

int func_800CE1A8(s32 *actor_pos, s32 *prop_pos, s32 radius);
int func_800CE21C(MarkerId marker_id);

BitFieldBuffer D_8012B020;
u8 D_8012B028[0x8];
// TU-NOTE: .rodata starts with these 16-byte constants; the zero words belong to the object, as the ROM alignment
// shows.
const struct {
    f32 x;
    f32 pad[3];
} D_801259B0 = {1.4142135f};
u16 D_8011AA10[7][2] = {0x0, 0x0,   0x15D, 0x1,   0x26C, 0x2,   0x26D,
                        0x3, 0x26E, 0x4,   0x26F, 0x5,   0x270, 0x6};
static u32 D_8011AA10_rest[1] = {0x0};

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
int func_800CE21C(MarkerId marker_id)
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
