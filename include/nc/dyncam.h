#ifndef __NC_DYNCAM_H__
#define __NC_DYNCAM_H__

#include <ultra64.h>

struct ClipState;

// The header of the camera block; the components follow it.
typedef struct DynCam {
    union {
        /* 0x00 */ u8 *components[25];
        struct {
            /* 0x00 */ struct nc_ba_1p_s *firstperson; // ncba1p
            /* 0x04 */ struct nc_ba_unknown_4_s *ncUnk4; // camaim
            /* 0x08 */ struct nc_ba_unknown_8_s *ncUnk8; // cambutton
            /* 0x0C */ void *climb; // ncbaclimb
            /* 0x10 */ struct nc_ba_die_s *die; // ncbadie
            /* 0x14 */ struct nc_ba_unknown_14_s *ncUnk14; // camdistance
            /* 0x18 */ struct nc_ba_dive_s *dive; // ncbadive
            /* 0x1C */ struct nc_ba_dolly_s *dolly; // ncbadolly
            /* 0x20 */ struct nc_ba_fixpos_s *fixpos; // ncbafixpos
            /* 0x24 */ void *fly; // ncbafly
            /* 0x28 */ struct DynCamAvoid *avoid; // camavoid
            /* 0x2C */ struct nc_ba_jig_s *jig; // ncbajig
            /* 0x30 */ struct nc_ba_unknown_30_s *ncUnk30; // camlookat
            /* 0x34 */ struct DynCamSpring *spring; // dynamicCamera
            /* 0x38 */ struct nc_ba_pan_s *pan; // ncbapan
            /* 0x3C */ struct nc_ba_unknown_3C_s *ncUnk3C; // campitch
            /* 0x40 */ void *pivot; // ncbapivot
            /* 0x44 */ struct nc_ba_spline_s *spline; // ncbaspline
            /* 0x48 */ struct nc_ba_spiral_s *spiral; // ncbaspiral
            /* 0x4C */ struct nc_ba_unknown_4C_s *ncUnk4C; // camstick
            /* 0x50 */ struct nc_ba_string_s *string; // ncbastring
            /* 0x54 */ void *swim; // ncbaswim
            /* 0x58 */ struct nc_ba_target_s *target; // ncbatarget
            /* 0x5C */ struct nc_ba_waypoint_s *waypoint; // ncbawaypoint
            /* 0x60 */ struct DynCamYaw *yaw; // camyaw
        };
    };
    /* 0x64 */ struct Unk8010FB34 *camera;
    /* 0x68 */ s32 player;
    /* 0x6C */ s32 mode;
    /* 0x70 */ u8 active;
    /* 0x71 */ u8 first_person;
    /* 0x72 */ u8 frozen;
    /* 0x73 */ u8 pad73;
    /* 0x74 */ f32 position[3];
    /* 0x80 */ f32 rotation[3];
    /* 0x8C */ f32 velocity[3];
} DynCam;

// A character's camera.
typedef struct Unk8010FB34 {
    /* 0x00 */ struct View *unk0;
    /* 0x04 */ DynCam *unk4;
    /* 0x08 */ struct nc_fixposrot_s *unk8;
    /* 0x0C */ struct Unk80115118 *unkC;
    /* 0x10 */ struct ClipState *unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C;
} Unk8010FB34;

#endif
