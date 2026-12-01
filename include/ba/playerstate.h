#ifndef __BANJOSTATE_H__
#define __BANJOSTATE_H__

#include "common.h"

#include "buttons.h"
#include "core1/mlmtx.h"
#include "physicstypes.h"
#include "transformations.h"
#include "core2/vtx/listutils.h"

struct View;
struct player_state_s;

typedef struct ba_unknown_c_s {
    Unk80132ED0* unk0;
	PropId unk4;
    s32 unk8;
	s32 unkC[3];
	s32 unk18;
} BaUnknownC;

typedef struct ba_unknown_2C_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC[3];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
} BaUnknown2C;

typedef struct UNKfunc_800DBEB0_ARG0 {
    s32 unk0;
    Vec3f unk4[0x17];
} UNKfunc_800DBEB0_ARG0;

typedef struct ba_unknown_38_s {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    f32 unk2C;
    f32 unk30;
    s16 unk34;
    s16 unk36;
    u8 pad38;
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
    struct View *unk3C;
} ba_unknown_38_s;

typedef struct ba_unknown_48_s {
    u8 unk0[3];
    u8 unk3;
} BaUnknown48;

typedef struct ba_unknown_4C_s {
    u8 unk0;
} BaUnknown4C;

// A model slot of the player model component.
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 pad2[0x2];
    /* 0x04 */ Mtx *unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16[6];
} BaUnknown50Sub;

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 pad5[0x3];
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 unk9;
    /* 0xA */ u8 padA[0x2];
    /* 0xC */ Unk80132ED0 *unkC;
} BaUnknown50Action;

// The player model component (size 0x118, see func_80092010).
typedef struct ba_unknown_50_s {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ UNKfunc_800DBEB0_ARG0 *unk4;
    /* 0x08 */ Mtx *unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 unk1A;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C[3];
    /* 0x38 */ f32 unk38[3];
    /* 0x44 */ f32 unk44[3];
    /* 0x50 */ f32 unk50[3];
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ f32 unk64[3];
    /* 0x70 */ f32 unk70;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ BaUnknown50Action unk78;
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
    /* 0x8A */ u8 unk8A;
    /* 0x8B */ u8 unk8B;
    /* 0x8C */ u8 unk8C;
    /* 0x90 */ BaUnknown50Sub unk90;
    /* 0xAC */ f32 unkAC[3];
    /* 0xB8 */ f32 unkB8[3];
    /* 0xC4 */ u8 unkC4;
    /* 0xC8 */ f32 unkC8;
    /* 0xCC */ MtxF unkCC;
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ s32 unk110;
    /* 0x114 */ f32 unk114;
} BaUnknown50;
typedef struct ba_unk54_s {
	u8 unk0;
	u8 unk1;
	u8 unk2;
	u8 unk3;
	u8 unk4;
	u8 unk5;
	u8 unk6;
	u8 unk7;
	f32 unk8;
	f32 unkC;
	f32 unk10[3];
	s32 (*unk1C)();
	Unk80132ED0 *unk20;
	f32 unk24[3];
    u8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
    f32 unk34[3];
	f32 unk40;
	f32 unk44;
	Unk80132ED0 *unk48;
} BaUnknown54;
typedef struct {
    struct ModelBin *unk0;
    CollisionTri unk4;
    CollisionTri unk10;
    f32 unk1C[3][3];
    u8 unk40[3][4]; //Player Lighting?
    f32 unk4C[3];
    f32 unk58[3];
    f32 unk64[3];
    f32 unk70;
    f32 unk74;
    f32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s16 unk8C;
    u8 unk8E;
    u8 unk8F;
    u8 unk90;
    u8 unk91;
    u8 unk92;
    u8 unk93;
    u8 unk94;
    u8 unk95;
    u8 unk96;
    u8 unk97;
    f32 unk98;
    u8 unk9C;
} UNKfunc_800C68A0_ARG0;
typedef struct ba_unknown_94_s {
    UNKfunc_800C68A0_ARG0* unk0;
    f32 unk4;
    f32 unk8;
    void (*unkC)(Unk80132ED0 *arg0, struct ba_unknown_94_s *arg1);
    void (*unk10)(struct ba_unknown_94_s *arg0);
    s32 unk14;
    u8 unk18[4];
    CollisionTri *unk1C; // the collision triangle last touched; func_80095C94 points it at unk6C
    f32 unk20[3][3];
    f32 unk44[3];
	Unk80132ED0* unk50; //Object being stood on
	u8 unk54;
	u8 unk55;
	u8 unk56;
	u8 unk57;
    f32 unk58[3]; // unk78 - unk84, the step func_800D4584 collides along
    f32 unk64;
    f32 unk68;
    CollisionTri unk6C; // a copy of *unk1C, kept when the collision it came from goes away
    f32 unk78[3];
    f32 unk84[3];
    f32 unk90[3];
    s32 unk9C;
    u8 touchingWater; //0xA0 Touching Water
	u8 atSurface; //0xA1 At surface of water e.g. can jump
    u8 unkA2;
    u8 unkA3;
    u8 unkA4;
    u8 padA5[3];
    s32 unkA8;
} ba_unknown_94_s;
typedef struct ba_unknown_98_s {
    f32 unk0[3];
    f32 unkC[3];      // was: u8 padC[0xC];
    f32 unk18[3];
    u8 unk24;
    u8 unk25;
    u8 unk26;
} ba_unknown_98_s;
typedef struct ba_duo_s {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    f32 unk4;
    f32 unk8[3];
    //Size 0x14
} BaDuo;

typedef struct ba_dust_s {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
} BaDust;
typedef struct ba_cursor_s {
    f32 unk0;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    f32 unkC;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    s32 unk14;
    f32 unk18;
} BaCursor;
typedef struct ba_unknown_6C_s {
	f32 unk0;
	s32 unk4;
	s32 unk8;
	s32 unkC;
	u8 unk10;
	u8 unk11;
	u8 unk12;
	u8 unk13;
} BaUnknown6C;

typedef struct ba_unknown_74_s {
    u8 unk0[5];
    f32 unk8[5];
} BaUnknown74;

typedef struct ba_unknown_78_s {
    f32 unk0;
    u8 unk4;
} BaUnknown78;

typedef struct ba_unknown_7C_s {
    f32 start_position[3];
    u8 state;
    s32 damage;
    s32 damage_state;
} BaUnknown7C;

typedef struct ba_unknown_FC_s {
    s32 unk0;
    f32 unk4;
} BaUnknownFC;

typedef struct ba_unknown_8C_s {
    f32 unk0;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    s8 unkA;
    s8 unkB;
    s16 unkC;
    u8 unkE;
} BaUnknown8C;

typedef struct ba_hold_s {
    f32 unk0;
    f32 unk4;
    Unk80132ED0 *unk8;
    u8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    s32 unk14;
    f32 unk18;
} BaHold;

typedef struct ba_unkA0_s {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24;
    u8 unk28;
    u8 transformation;
    u8 unk2A;
    u8 unk2B;
    f32 unk2C[3];
    f32 unk38;
    u8 unk3C;
    u8 unk3D;
    u8 unk3E;
    u8 unk3F;
    f32 unk40;
    Unk80132ED0* unk44;
    f32 unk48;
    f32 unk4C;
    u8 unk50;
    u8 unk51;
    u8 unk52;
    u8 unk53;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
} ba_unkA0_s;
typedef struct ba_unknown_AC_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    f32 unk1C[3];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    s8 unk2B;
    f32 unk2C;
} ba_unknown_AC_s;
typedef struct ba_unknown_B8_s {
    void (*unk0)(s32);
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
} ba_unknown_B8_s;

typedef struct ba_unknown_BC_s {
    f32 unk0[3];
    f32 unkC[3];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
} ba_unknown_BC_s;

typedef struct ba_unknown_C8_s {
    BaPhysicsType currentPhysicsType;
    f32 unk4[3];
    f32 unk10[3]; //Velocity
    f32 unk1C[3];
    f32 unk28[3];
    f32 unk34[3];
    f32 unk40[3];
    f32 unk4C[2];
    /* 0x54 */ u8 unk54;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 unk56;
    /* 0x58 */ f32 unk58[3];
    /* 0x64 */ f32 unk64[3];
    /* 0x70 */ f32 unk70;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ f32 unk78;
    /* 0x7C */ void (*unk7C)(struct player_state_s*, f32[3], f32);
    /* 0x80 */ f32 (*unk80)(struct player_state_s*, f32);
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    u8 unk90;
    u8 unk91;
    u8 unk92;
    s16 unk94;
    f32 unk98;
    f32 unk9C[3];
    f32 unkA8;
    f32 unkAC[3];
    f32 unkB8[3];
} ba_unknown_C8_s;

typedef struct ba_unknown_DC_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} ba_unknown_DC_s;
typedef struct ba_unknown_E0_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C[3];
    f32 unk28;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    f32 unk30;
} ba_unknown_E0_s;
typedef struct PositionInfo {
    f32 current[3];
    f32 oldPos[3];
    f32 olderPos[3];
    f32 unk24[3];
} PositionInfo;

typedef struct ba_unknown_E8_s {
	u8 unk0;
	u8 unk1;
	u8 unk2;
	u8 unk3;
	f32 unk4;
	f32 unk8;
} ba_unknown_E8_s;
typedef struct ba_unknown_F0_sUNK0
{
	u8 unk0;
	u8 unk1;
	u8 unk2;
	u8 unk3;
	f32 unk4[3];
}ba_unknown_F0_sUNK0;
typedef struct ba_unknown_F0_s {
	ba_unknown_F0_sUNK0 unk0[8];
	u8 unk80;
	u8 unk81;
	u8 unk82;
	u8 unk83;
} ba_unknown_F0_s;
typedef struct ba_shoes_s {
    f32 unk0;
    u8 unk4;
    u8 unk5;
    void (*unk8)(struct player_state_s *, s32, s32);
    void (*unkC)(struct player_state_s *, s32);
    u8 unk10;
    f32 unk14;
    //Size 0x18
} ba_shoes_s;
typedef struct ba_unknown_114_2_s {
    f32 unk0;
    s16 unk4;
    s16 unk6;
    void (*unk8)(struct player_state_s *, f32 *, s16);
	f32 unkC[3];
	f32 unk18;
	f32 unk1C;
	f32 unk20;
	f32 unk24;
    //Size 0x28
} BaUnknown114_2;
typedef struct ba_unknown_114_s {
    BaUnknown114_2 unk0[6];
	s8 unkF0;
	s8 unkF1;
	s8 unkF2;
	s8 unkF3;
} BaUnknown114;
typedef struct ba_unknown_134_s {
    f32 unk0;
    f32 unk4;
} BaUnknown134;

typedef struct ba_unknown_138_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
} BaUnknown138;

typedef struct BaUnknown150 {
    u8 unk0;
    u8 unk1;
    u8 grounded;
    u8 unk3;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} BaUnknown150;

typedef struct ba_deathmatch_s {
    s16 unk0[8];
    s16 unk10[8];
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
} BaDeathmatch;

typedef struct bs_kazfly_s {
    f32 unk0;
    f32 unk4[3];
    f32 unk10[3];
    u8 unk1C;
} BsKazFly;

// A stick or button axis.
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} FirstPersonTrend;

typedef struct {
    /* 0x00 */ FirstPersonTrend x;
    /* 0x1C */ FirstPersonTrend y;
} FirstPersonStick;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} FirstPersonDirection;

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
} FirstPersonMovementStep;

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
} FirstPersonSpring;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} FirstPersonPitchConfig;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} FirstPersonYawConfig;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20[3];
    /* 0x2C */ f32 unk2C[3];
    /* 0x38 */ f32 unk38[3];
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ s32 unk50;
} FirstPersonSlope;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ u8 pad14[4];
    /* 0x018 */ f32 unk18;
    /* 0x01C */ f32 unk1C;
    /* 0x020 */ f32 unk20;
    /* 0x024 */ f32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ f32 unk2C[3];
    /* 0x038 */ f32 unk38[3];
    /* 0x044 */ f32 unk44[3];
    /* 0x050 */ f32 unk50;
    /* 0x054 */ f32 unk54;
    /* 0x058 */ f32 unk58;
    /* 0x05C */ f32 unk5C;
    /* 0x060 */ f32 unk60;
    /* 0x064 */ s32 unk64;
    /* 0x068 */ s32 unk68;
    /* 0x06C */ s16 unk6C[3];
    /* 0x072 */ u8 unk72;
    /* 0x073 */ u8 pad73[0x19];
    /* 0x08C */ s32 unk8C;
    /* 0x090 */ f32 unk90;
    /* 0x094 */ u8 pad94[4];
    /* 0x098 */ f32 unk98;
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ s32 unkA0;
    /* 0x0A4 */ s32 unkA4;
    /* 0x0A8 */ s32 unkA8;
    /* 0x0AC */ s32 unkAC;
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ f32 unkB8[2];
    /* 0x0C0 */ f32 unkC0[2];
    /* 0x0C8 */ f32 unkC8;
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ u8 padD0[4];
    /* 0x0D4 */ s16 unkD4;
    /* 0x0D6 */ s16 unkD6;
    /* 0x0D8 */ f32 unkD8;
    /* 0x0DC */ f32 unkDC;
    /* 0x0E0 */ s16 unkE0;
    /* 0x0E2 */ s16 unkE2;
    /* 0x0E4 */ s16 unkE4;
    /* 0x0E6 */ s16 unkE6;
    /* 0x0E8 */ s16 unkE8;
    /* 0x0EA */ s16 unkEA;
    /* 0x0EC */ s32 unkEC;
    /* 0x0F0 */ s32 unkF0;
    /* 0x0F4 */ s32 unkF4;
    /* 0x0F8 */ f32 unkF8[3];
    /* 0x104 */ s32 unk104;
    /* 0x108 */ s32 unk108;
    /* 0x10C */ f32 unk10C;
    /* 0x110 */ f32 unk110;
    /* 0x114 */ Unk80132ED0 *unk114;
    /* 0x118 */ s32 unk118;
    /* 0x11C */ f32 unk11C[2];
    /* 0x124 */ f32 unk124[2];
    /* 0x12C */ FirstPersonStick unk12C;
    /* 0x164 */ FirstPersonStick unk164;
    /* 0x19C */ s32 unk19C;
    /* 0x1A0 */ f32 unk1A0[3];
    /* 0x1AC */ f32 unk1AC[3];
    /* 0x1B8 */ FirstPersonDirection unk1B8;
    /* 0x1CC */ FirstPersonMovementStep unk1CC;
    /* 0x1DC */ FirstPersonSpring unk1DC;
    /* 0x1E8 */ FirstPersonPitchConfig unk1E8;
    /* 0x208 */ f32 unk208;
    /* 0x20C */ f32 unk20C;
    /* 0x210 */ f32 unk210;
    /* 0x214 */ f32 unk214;
    /* 0x218 */ u8 unk218;
    /* 0x219 */ u8 unk219;
    /* 0x21A */ u8 pad21A[2];
    /* 0x21C */ f32 unk21C;
    /* 0x220 */ f32 unk220;
    /* 0x224 */ f32 unk224;
    /* 0x228 */ f32 unk228;
    /* 0x22C */ u8 pad22C[4];
    /* 0x230 */ FirstPersonYawConfig unk230;
    /* 0x248 */ s16 unk248;
    /* 0x24A */ u8 pad24A[2];
    /* 0x24C */ f32 unk24C;
    /* 0x250 */ f32 unk250;
    /* 0x254 */ FirstPersonSlope unk254;
} BsFirstP;
typedef struct bs_van_s {
    Unk80132ED0* unk0;
    f32 unk4[3];
    s32 unk10;
} BsVan;
typedef struct bs_drone_vanish_s {
    /* 0x00 */ struct Emitter *unk0;
    /* 0x04 */ struct Emitter *unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    u8 pad14[0x4];
    /* 0x18 */ u8 state;
} BsDroneVanish;
typedef struct bs_drone_xform_s {
    /* 0x00 */ struct Emitter *unk0;
    /* 0x04 */ struct Emitter *unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ u8 unk1C;
    u8 pad1D[0x3];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 state;
} BsDroneXform;
typedef struct player_state_s {
    /* 0x00 */ struct ba_alarm_s *alarm;
    /* 0x04 */ struct ba_anim_s *anim;
    /* 0x08 */ struct ba_attach_s *attach;
    /* 0x0C */ struct ba_unknown_c_s *unkC; // baavatar? from BK XBox debug strings?
    /* 0x10 */ struct ba_babykaz_s *babykaz;
    /* 0x14 */ struct ba_backpack_s *backpack;
    /* 0x18 */ u8 *unk18;
    /* 0x1C */ struct ba_bee_s *bee;
    /* 0x20 */ struct ba_unknown_20_s *unk20;
    /* 0x24 */ struct ba_boost_s *boost;
    /* 0x28 */ struct ba_bounce_s *bounce;
    /* 0x2C */ struct ba_unknown_2C_s *unk2C; //something with camera
    /* 0x30 */ struct ba_unknown_30_s *unk30;
    /* 0x34 */ struct ba_buzz_s *buzz;
    /* 0x38 */ struct ba_unknown_38_s *unk38;
    /* 0x3C */ struct ba_state_timer_list_s *state_timer; // clock?
    /* 0x40 */ struct ba_key_s *key; // controller?
    /* 0x44 */ struct ba_cough_s *cough;
    /* 0x48 */ BaUnknown48* unk48;
    /* 0x4C */ BaUnknown4C* unk4C;
    struct ba_unknown_50_s* unk50;
    /* 0x54 */  BaUnknown54* unk54;
    /* 0x58 */ BaDuo* duo;
    /* 0x5C */ BaDust* dust;
    void *pad60; // one of the block pointers func_800F43A8 sets
    u8* unk64;
    /* 0x68 */ BaCursor* cursor;
	struct ba_unknown_6C_s* unk6C;
    /* 0x70 */ struct ba_egg_setup_s *eggsetup;
    /* 0x74 */ BaUnknown74* unk74;
    /* 0x78 */ BaUnknown78* unk78;
    /* 0x7C */ struct ba_unknown_7C_s* unk7C;
    /* 0x80 */ struct ba_flag_s *flag;
    /* 0x84 */ struct ba_flameline_s *flameline;
    /* 0x88 */ struct ba_flamethrower_s *flamethrower;
    /* 0x8C */ struct ba_unknown_8C_s* unk8C;
    /* 0x90 */ struct ba_fpctrl_s *fpctrl;
    /* 0x94 */ struct ba_unknown_94_s* unk94; //Player mesh collisions?
    /* 0x98 */ struct ba_unknown_98_s* unk98;
    /* 0x9C */ BaHold* hold;
    /* 0xA0 */ ba_unkA0_s* unkA0;
    /* 0xA4 */ struct ba_input_s *input;
    /* 0xA8 */ struct ba_invisible_s *invisible;
    /* 0xAC */ ba_unknown_AC_s* unkAC;
    /* 0xB0 */ struct ba_kaztorpedo_s *kaztorpedo;
    /* 0xB4 */ struct ba_unknown_B4_s *unkB4; // ba/light
    /* 0xB8 */ struct ba_unknown_B8_s* unkB8;
    /* 0xBC */ struct ba_unknown_BC_s* unkBC;
    /* 0xC0 */ struct ba_unknown_C0_s *unkC0; // ba/interrupt
    /* 0xC4 */ u8 *unkC4;
    /* 0xC8 */ struct ba_unknown_C8_s *unkC8;
    void *padCC; // one of the block pointers func_800F43A8 sets
    /* 0xD0 */ struct ba_mum_s *mum;
    /* 0xD4 */ u8 *unkD4;
    /* 0xD8 */ struct ba_packctrl_s *packctrl;
    /* 0xDC */ ba_unknown_DC_s* unkDC;
    /* 0xE0 */ ba_unknown_E0_s* unkE0;
    /* 0xE4 */ PositionInfo* posInfo;
	/* 0xE8 */ ba_unknown_E8_s* unkE8;
    /* 0xEC */ struct ba_react_s *react;
	/* 0xF0 */ ba_unknown_F0_s* unkF0;
    /* 0xF4 */ struct ba_roll_s *roll;
    /* 0xF8 */ struct ba_yaw_s *yaw;
    /* 0xFC */ struct ba_unknown_FC_s* unkFC;
    /* 0x100 */ struct ba_setup_s *setup;
    /* 0x104 */ struct ba_unknown_104_s *unk104; // ba/sfx
    /* 0x108 */ struct ba_unknown_108_s *unk108; // ba/tint
    /* 0x10C */ ba_shoes_s* shoes;
    /* 0x110 */ struct ba_snowball_s *snowball;
    /* 0x114 */ BaUnknown114* unk114;
    /* 0x118 */ struct ba_spin_s *spin;
    /* 0x11C */ struct ba_squash_s *squash;
    /* 0x120 */ struct bs_state_s *state;
    /* 0x124 */ struct ba_unknown_124_s *unk124;
    /* 0x128 */ struct ba_stick_s *stick;
    /* 0x12C */ s32 *unk12C;
    /* 0x130 */ struct ba_sub_s *sub;
    /* 0x134 */ BaUnknown134* swim;
    /* 0x138 */ BaUnknown138* unk138;
    /* 0x13C */ struct ba_timer_s *timer;
    /* 0x140 */ struct ba_translate_s *translate;
    /* 0x144 */ struct ba_van_s *van;
    /* 0x148 */ struct ba_wandglow_s *wandglow;
    /* 0x14C */ struct ba_washer_s *washer;
    /* 0x150 */ BaUnknown150* unk150;
    /* 0x154 */ struct ba_wobble_s *wobble;
    /* 0x158 */ BaDeathmatch* deathmatch;
    union {
        Unk80132ED0* object;
        s32 word;
        u8 bytes[4];
    } unk15C; // Some sort of state
    union {
        Unk80132ED0* object; //Unk80132ED0 is an object reference of some kind
        s32 word;
        u8 bytes[4];
    } unk160;
    union {
        Unk80132ED0* object;
        s32 word;
        u8 bytes[4];
    } unk164;
    union {
        s32 word;
        u8 bytes[4];
    } unk168;
    f32 unk16C;
    f32 unk170;
    f32 unk174;
    f32 unk178;
    s32 unk17C;
    s32 unk180;
    s32 unk184;
    union {
        /* 0x188 */ void* stateMem; // bastatemem: per-state allocation
        /* 0x188 */ BsKazFly* kazfly;
        /* 0x188 */ BsFirstP* firstp;
        /* 0x188 */ BsVan* bsvan;
        /* 0x188 */ BsDroneVanish* dronevanish;
    };
    union {
        /* 0x18C */ void* droneMem; // badronemem
        /* 0x18C */ BsDroneXform* dronexform;
    };
	union {
		f32 word;
		s32 state;
		u8 bytes[4];
	} unk190;
	union {
		f32 word;
		s32 count;
		u8 bytes[4];
	} unk194;
	/* 0x198 */ s32 unk198;
} PlayerState;
#endif
