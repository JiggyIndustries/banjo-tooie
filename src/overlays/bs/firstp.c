#include "bs/firstp.h"
#include "core2/theme.h"
#include "ba/babykaz.h"
#include "ch/1pfreeze.h"
#include "core2/multichar.h"
#include "core2/collision.h"
#include "ba/playerstate.h"

// Per-character camera and arms model.
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
} FirstPersonView;
// Per-character movement.
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ FirstPersonPitchConfig unk54;
    /* 0x74 */ FirstPersonYawConfig unk74;
} FirstPersonConfig;
typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
} FirstPersonEgg;
typedef struct {
    u16 unk0_12 : 4;
    u16 unk0_8 : 4;
    u16 unk0_4 : 4;
    u16 unk0_0 : 4;
} Mass43EggAimEntry;
typedef struct Mass43EggAimRecord {
    Mass43EggAimEntry local_0[7];
} Mass43EggAimRecord;
typedef struct {
    s16 sfx;
    s16 volume;
    f32 pitch;
} FirstPersonSfx;
// In a script, flags holds the step's flags, and in the end marker (anim 0) the next step.
typedef struct {
    /* 0x0 */ s16 anim;
    /* 0x2 */ s16 flags;
    /* 0x4 */ f32 duration;
} FirstPersonAnim;
typedef struct {
    /* 0x0 */ s16 anim;
    /* 0x2 */ u8 pad2[2];
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
} FirstPersonWalkAnim;
void func_80800858_bsfirstp(PlayerState*, s32);
s32 func_80800864_bsfirstp(PlayerState*);
s32 func_80800900_bsfirstp(PlayerState*,f32);

s32 func_80802C90_bsfirstp(PlayerState*);
s32 func_80802D14_bsfirstp(PlayerState*);
s32 func_80802D50_bsfirstp(PlayerState*, BanjoStateId*);
BanjoStateId func_80808B24_bsfirstp(PlayerState*);

void func_808015C0_bsfirstp(PlayerState *param_0, f32 *param_1, f32 *param_2);
void func_80801668_bsfirstp(PlayerState *param_0, f32 param_1);
void func_808016A0_bsfirstp(PlayerState *param_0);
s32 func_80802444_bsfirstp(PlayerState *param_0);
FirstPersonConfig *func_80802458_bsfirstp(PlayerState *param_0);
f32 *func_808024B0_bsfirstp(PlayerState *param_0);
FirstPersonAnim *func_808024DC_bsfirstp(PlayerState *param_0);
FirstPersonAnim *func_80802508_bsfirstp(PlayerState *param_0);
int func_80802534_bsfirstp(PlayerState *param_0);
FirstPersonWalkAnim *func_80802560_bsfirstp(PlayerState *param_0);
FirstPersonWalkAnim *func_80802594_bsfirstp(PlayerState *param_0);
void func_808025C8_bsfirstp(PlayerState *param_0, FirstPersonAnim **param_1, FirstPersonAnim **param_2);
void func_8080261C_bsfirstp(PlayerState *param_0, FirstPersonAnim **param_1, FirstPersonAnim **param_2);
void func_80802670_bsfirstp(PlayerState *param_0, FirstPersonAnim **param_1);
void func_808026AC_bsfirstp(PlayerState *param_0, FirstPersonAnim **param_1, FirstPersonAnim **param_2);
void func_80802700_bsfirstp(PlayerState *param_0, FirstPersonAnim **param_1, FirstPersonAnim **param_2);
void func_80802754_bsfirstp(PlayerState *param_0, FirstPersonAnim **param_1, FirstPersonAnim **param_2);
FirstPersonEgg *func_808027A8_bsfirstp(s32 param_0);
u32 bsfirstp_entrypoint_3(s32 param_0, s32 param_1, s32 param_2);
void bsfirstp_entrypoint_4(PlayerState *param_0, s32 param_1);
void bsfirstp_entrypoint_5(PlayerState *param_0, s32 param_1, s32 param_2);
s32 func_80802A40_bsfirstp(PlayerState *param_0, s32 param_1);
void func_80802AA8_bsfirstp(PlayerState *param_0, s16 param_1, s16 *param_2, s16 *param_3);
void bsfirstp_entrypoint_6(PlayerState *param_0, f32 *param_1, f32 *param_2, f32 *param_3);
void bsfirstp_entrypoint_7(PlayerState *param_0, f32 *param_1, f32 *param_2);
void func_80802BE8_bsfirstp(PlayerState *param_0, f32 param_1);
s32 func_80802C30_bsfirstp(PlayerState *param_0);
void func_80802CD8_bsfirstp(PlayerState *param_0, s32 param_1);
void func_808047EC_bsfirstp(PlayerState *param_0);
void func_8080483C_bsfirstp(PlayerState *param_0, s32 param_1);
void bsfirstp_entrypoint_18(PlayerState *param_0, s32 param_1);
void __bsfirstp_notifyEntered(PlayerState *param_0);
void func_80804A64_bsfirstp(PlayerState *param_0);
extern void _bsfirstp_entrypoint_10(s32);
extern void func_800A34A0(PlayerState *, s32);
extern void _bainvisible_entrypoint_7(PlayerState *, s32, f32, f32, f32);
extern void func_800C5148(s32, f32);
extern f32 func_800C517C(s32);
extern void func_800936D8(PlayerState *, f32);
extern void func_80094430(PlayerState *, f32);
extern void _badeathmatch_entrypoint_8(PlayerState *, f32);
extern void _bsfirstp_entrypoint_12(s32);
extern void _bsfirstp_entrypoint_13(PlayerState *, f32 *, s16);
extern Unkfunc_800E0960_1 *func_8009370C(PlayerState *);
extern s32 _baeggcursor_entrypoint_9(PlayerState *);
extern f32 ml_asinf(f32);
extern f32 ml_cosf_rad(f32);
extern f32 ml_acosf(f32);
#ifdef AVOID_UB
#define func_800137C4(angle) ml_cachedSinf()
#define func_80013788(angle) ml_cachedCos2f()
#else
// ml_cachedSinf and ml_cachedCos2f, called here with an angle they ignore.
extern f32 func_800137C4(f32);
extern f32 func_80013788(f32);
#endif
extern f32 ml_vec2f_magnitude_sq(f32 *);
void func_808019B0_bsfirstp(PlayerState *player);
void func_80801C74_bsfirstp(PlayerState *player);
void func_80801FD0_bsfirstp(PlayerState *player, s32 preset);
void func_808023A0_bsfirstp(PlayerState *player);
void func_80802438_bsfirstp(PlayerState *player, s32 value);
void func_808030E0_bsfirstp(PlayerState *player, long value);
void func_80804848_bsfirstp(PlayerState *player, s32 mode);
void func_80806000_bsfirstp(PlayerState *player);
void func_8080682C_bsfirstp(PlayerState *player);
f32 func_808068E8_bsfirstp(PlayerState *player);
f32 func_80806928_bsfirstp(PlayerState *player);
f32 func_808069FC_bsfirstp(PlayerState *player);
void func_80807BB8_bsfirstp(PlayerState *player);
void func_80807D70_bsfirstp(PlayerState *player);
void func_80807EEC_bsfirstp(PlayerState *player);
void func_80807F24_bsfirstp(PlayerState *player);
void func_808080A4_bsfirstp(PlayerState *player, u8 value);
void func_80808CAC_bsfirstp(PlayerState *player, s32 mode);
void func_80808D80_bsfirstp(PlayerState *player);
void func_80808DB0_bsfirstp(PlayerState *player);
void __bsfirstp_sendAPressed(PlayerState *player);
void func_80808F38_bsfirstp(PlayerState *player);
void func_8080911C_bsfirstp(PlayerState *player, s32 mode);
void func_80809198_bsfirstp(PlayerState *player);
void func_80809250_bsfirstp(PlayerState *player);
int func_808094F4_bsfirstp(PlayerState *player);
void func_80809684_bsfirstp(PlayerState *player, s32 zone);
void func_80809740_bsfirstp(PlayerState *player);
void func_808099A8_bsfirstp(PlayerState *player, s32 mode);
void func_808099B4_bsfirstp(PlayerState *player);
void func_80809A10_bsfirstp(PlayerState *player);
void func_80809C30_bsfirstp(PlayerState *player);
f32 func_80809D94_bsfirstp(PlayerState *player);
void func_80809F74_bsfirstp(PlayerState *player);
void func_8080A194_bsfirstp(PlayerState *player);
void func_8080A250_bsfirstp(PlayerState *player);
void func_80801E18_bsfirstp(PlayerState *player);
void bsfirstp_entrypoint_26(PlayerState *player);
void func_8080649C_bsfirstp(PlayerState *player);
void func_80806588_bsfirstp(PlayerState *player);
void func_80808148_bsfirstp(PlayerState *player, f32 *color);
void func_80809DD0_bsfirstp(PlayerState *player);
void func_8080A03C_bsfirstp(PlayerState *player);
void func_80801BDC_bsfirstp(PlayerState *player);
void func_80801C18_bsfirstp(PlayerState *player);
void func_80801D30_bsfirstp(PlayerState *player);
void func_80801D70_bsfirstp(PlayerState *player);
f32 func_8080222C_bsfirstp(f32 param_0, f32 param_1, f32 param_2);
f32 func_80802304_bsfirstp(f32 param_0, f32 param_1, f32 param_2);
void func_80803124_bsfirstp(PlayerState *player, s32 unused);
void func_808035EC_bsfirstp(PlayerState *param_0, f32 *param_1, f32 *param_2);
void func_80803B58_bsfirstp(PlayerState *param_0, f32 param_1);
f32 func_80803B68_bsfirstp(PlayerState *player);
void func_80805380_bsfirstp(f32 *param_0, f32 param_1, f32 param_2, f32 param_3);
f32 func_80806130_bsfirstp(PlayerState *param_0);
f32 func_8080613C_bsfirstp(PlayerState *param_0);
void func_80806774_bsfirstp(PlayerState *player);
f32 func_808069BC_bsfirstp(PlayerState *player);
f32 func_80806AD0_bsfirstp(PlayerState *param_0, f32 param_1, f32 param_2);
void func_80807DD4_bsfirstp(PlayerState *player);
void func_80807F5C_bsfirstp(PlayerState *player);
void func_80808100_bsfirstp(PlayerState *player, s16 *color);
void func_808084AC_bsfirstp(f32 *param_0, f32 param_1);
void func_8080853C_bsfirstp(f32 *param_0, f32 param_1);
void func_80808678_bsfirstp(PlayerState *param_0, Unk80132ED0 *param_1);
void func_80809900_bsfirstp(PlayerState *player);
void func_8080995C_bsfirstp(PlayerState *player);
void func_80809A7C_bsfirstp(PlayerState *player);
void func_80809AF8_bsfirstp(PlayerState *param_0, f32 param_1, f32 param_2, f32 param_3);
void func_80809CB4_bsfirstp(PlayerState *player);
s32 func_80809D6C_bsfirstp(PlayerState *player);
void func_80809DA0_bsfirstp(PlayerState *player, s32 value);

void func_80800F14_bsfirstp(PlayerState *player);
void func_80801000_bsfirstp(PlayerState *player);
void bsfirstp_entrypoint_2(PlayerState *player);
void func_8080187C_bsfirstp(PlayerState *actor);
void func_808019EC_bsfirstp(PlayerState *actor);
void func_80801A5C_bsfirstp(PlayerState *actor);
void func_80801B64_bsfirstp(PlayerState *player, s32 mode);
int func_80802E7C_bsfirstp(BsFirstP *state);
void func_80802ED4_bsfirstp(PlayerState *player);
void func_80803760_bsfirstp(PlayerState *player);
s32 func_80803CD4_bsfirstp(PlayerState *player, s32 unk_0, s32 unk_1, s32 damage, f32 *direction);
f32 func_80806170_bsfirstp(PlayerState *player, f32 value);
void func_808061AC_bsfirstp(PlayerState *player, s32 mode);
void func_8080633C_bsfirstp(PlayerState *player, f32 scale);
void func_80807C8C_bsfirstp(PlayerState *player);
void func_80807FBC_bsfirstp(PlayerState *player);
int func_80808630_bsfirstp(PlayerState *player);
void func_808086B0_bsfirstp(PlayerState *player, s32 phase);
void func_80808B8C_bsfirstp(PlayerState *player);
void func_80808C48_bsfirstp(PlayerState *player);
void func_80808E78_bsfirstp(PlayerState *player);
void func_808090D8_bsfirstp(PlayerState *player);
int func_80809540_bsfirstp(PlayerState *player, s32 zone);
f32 func_80809938_bsfirstp(PlayerState *player);
void func_80809CF8_bsfirstp(PlayerState *player);
void func_80809D24_bsfirstp(PlayerState *player);
BsFirstP* func_80800000_bsfirstp(PlayerState* arg0);
void func_80800040_bsfirstp(PlayerState* self);
void func_80800190_bsfirstp(PlayerState* self);
void func_808001D0_bsfirstp(PlayerState* self);
void func_808001FC_bsfirstp(PlayerState* arg0);
s32 func_80800228_bsfirstp(PlayerState* arg0);
void func_8080053C_bsfirstp(PlayerState* arg0);
void func_80800888_bsfirstp(PlayerState* arg0, s32 arg1);
void func_80801A34_bsfirstp(PlayerState* self);
void func_80801AEC_bsfirstp(PlayerState* self);
FirstPersonView *func_80802484_bsfirstp(PlayerState *player);
void func_80802BD8_bsfirstp(PlayerState* self);
void func_80802F00_bsfirstp(PlayerState* self);
void func_80804A34_bsfirstp(s32 arg0);
void func_80805F48_bsfirstp(PlayerState* self);
void func_80805F68_bsfirstp(PlayerState* self);
void func_80807F9C_bsfirstp(PlayerState* self);
void func_80808084_bsfirstp(PlayerState* self);
void func_80809CD8_bsfirstp(PlayerState* self);
void bsfirstp_entrypoint_0(PlayerState *player, f32 *out_pos, f32 *out_vec);
void func_808006DC_bsfirstp(PlayerState *player);
void func_80800978_bsfirstp(PlayerState *player, FirstPersonView *data, f32 *out_x, f32 *out_y);
void func_80800A18_bsfirstp(PlayerState *player, Unkfunc_800E0960_1 *pose);
void func_80800B44_bsfirstp(PlayerState *player, Unkfunc_800E0960_1 *pose);
void func_80800C88_bsfirstp(PlayerState *player, Unkfunc_800E0960_1 *pose);
void func_80800D18_bsfirstp(PlayerState *player, Unkfunc_800E0960_1 *pose);
void func_8080175C_bsfirstp(PlayerState *player);
void func_808018E0_bsfirstp(PlayerState *actor);
void func_80801928_bsfirstp(PlayerState *actor);
int func_80801A98_bsfirstp(PlayerState *actor);
void func_80801AC4_bsfirstp(PlayerState *player);
void func_80801B0C_bsfirstp(PlayerState *player, s32 *out_a, s32 *out_b);
void func_80801DC0_bsfirstp(PlayerState *player);
void func_80802F20_bsfirstp(PlayerState *player);
void func_80803134_bsfirstp(PlayerState *player);
void func_808031D0_bsfirstp(PlayerState *player);
void func_80803204_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_8(s32 index);
void func_808032C0_bsfirstp(PlayerState *player);
void func_80803340_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_9(s32 index);
void bsfirstp_entrypoint_10(s32 egg);
void func_808036F0_bsfirstp(PlayerState *player);
void func_80803784_bsfirstp(PlayerState *player);
void func_808037E4_bsfirstp(PlayerState *player);
void func_80803828_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_11(s32 index);
void bsfirstp_entrypoint_12(s32 unk_0);
void bsfirstp_entrypoint_13(PlayerState *player, f32 *out_vec, s16 mode);
void func_80803A84_bsfirstp(PlayerState *player);
void func_80803B04_bsfirstp(PlayerState *player);
void bsfirstp_entrypoint_14(PlayerState *player);
void func_80803E84_bsfirstp(PlayerState *player);
void func_80803F94_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_15(s32 index);
void func_80804104_bsfirstp(PlayerState *player, FirstPersonAnim *first_anim, FirstPersonAnim *second_anim);
void func_808041D0_bsfirstp(PlayerState *player);
void func_80804238_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_16(s32 index);
void func_8080432C_bsfirstp(PlayerState *player);
void func_80804394_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_17(s32 index);
void func_80804488_bsfirstp(PlayerState *player, s32 key_neg, s32 key_pos, f32 *axis);
void func_808045FC_bsfirstp(FirstPersonTrend *trend, f32 value);
void func_80804B10_bsfirstp(PlayerState *player);
void func_80804BA4_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_19(s32 index);
void func_80804D18_bsfirstp(PlayerState *player);
void func_80804DA0_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_20(s32 index);
void func_80804E1C_bsfirstp(PlayerState *player);
void func_80804ED4_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_21(s32 index);
void func_80804F28_bsfirstp(PlayerState *player);
void func_80804FD4_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_22(s32 index);
void func_80805058_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_23(s32 index);
void func_8080511C_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_24(s32 index);
void bsfirstp_entrypoint_25(PlayerState *player, f32 speed);
void func_808052A4_bsfirstp(f32 *param_0, f32 *param_1);
f32 func_808052C8_bsfirstp(f32 *value, f32 target, f32 rate, f32 time);
f32 func_8080549C_bsfirstp(f32 *pos, f32 vel, f32 dist, f32 *time, f32 dt);
f32 func_80805644_bsfirstp(f32 *pos, f32 vel, f32 dist, f32 *time, f32 dt);
f32 func_808057C8_bsfirstp(f32 *pos, f32 vel, f32 dist, f32 time, f32 dt);
void func_808058F0_bsfirstp(PlayerState *player);
void bsfirstp_entrypoint_27(PlayerState *player);
void func_80806148_bsfirstp(PlayerState *player, f32 *param_1);
void func_808067B0_bsfirstp(PlayerState *player);
void func_808067E8_bsfirstp(PlayerState *player);
void bsfirstp_entrypoint_28(PlayerState *player, PlayerState *other);
void func_80806BA0_bsfirstp(PlayerState *player);
void func_80806C58_bsfirstp(PlayerState *player);
void func_80806CC0_bsfirstp(PlayerState *player);
void func_80806D64_bsfirstp(PlayerState *player);
void func_80806D90_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_29(s32 index);
void func_80806E0C_bsfirstp(PlayerState *player);
void func_80806EC4_bsfirstp(PlayerState *player);
void func_80807024_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_30(s32 index);
void func_80807208_bsfirstp(PlayerState *player);
void func_80807264_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_31(s32 index);
void func_808072C8_bsfirstp(PlayerState *player);
void func_80807328_bsfirstp(PlayerState *player);
void func_80807394_bsfirstp(PlayerState *player);
void func_808074D0_bsfirstp(PlayerState *player);
void func_80807504_bsfirstp(PlayerState *player);
void func_8080762C_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_32(s32 index);
void func_808077AC_bsfirstp(PlayerState *player);
void func_808077E0_bsfirstp(PlayerState *player);
void func_80807864_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_33(s32 index);
void func_808078F4_bsfirstp(PlayerState *player);
void func_80807A70_bsfirstp(PlayerState *player);
void func_80807AF8_bsfirstp(PlayerState *player);
void func_808080B4_bsfirstp(PlayerState *player, s16 *color, u8 unk_0);
void func_808085A8_bsfirstp(f32 color[3], s16 *out);
void func_80808848_bsfirstp(PlayerState *player);
void func_808088D0_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_34(s32 index);
void func_80808A24_bsfirstp(PlayerState *player);
void func_80809334_bsfirstp(PlayerState *player);
void func_808093A4_bsfirstp(PlayerState *player);
BsScript bsfirstp_entrypoint_36(s32 index);
int func_808094A4_bsfirstp(PlayerState *player);
void bsfirstp_entrypoint_37(PlayerState *player);
void func_80809C90_bsfirstp(PlayerState *player);
CollisionTri *func_80809EF8_bsfirstp(f32 *pos, f32 *end, f32 *unk_0);
void func_80800830_bsfirstp(PlayerState* self);
void func_80803320_bsfirstp(PlayerState* self);
void func_80803F6C_bsfirstp(PlayerState* self);
void func_80804210_bsfirstp(PlayerState* self);
void func_8080436C_bsfirstp(PlayerState* self);
void func_80804B84_bsfirstp(PlayerState* self);
void func_80804D80_bsfirstp(PlayerState* self);
void func_80804EB4_bsfirstp(PlayerState* self);
void func_80804FB4_bsfirstp(PlayerState* self);
void func_808050B0_bsfirstp(PlayerState* self);
void func_808050D8_bsfirstp(PlayerState* self);
void func_8080519C_bsfirstp(PlayerState* self);
void func_808051C4_bsfirstp(PlayerState* self);
void func_80806E9C_bsfirstp(PlayerState* self);
void func_808071D8_bsfirstp(PlayerState* self);
void func_808088A4_bsfirstp(PlayerState* self);
void func_80808A8C_bsfirstp(PlayerState* self);
void func_80808AAC_bsfirstp(PlayerState* arg0);
void func_80809384_bsfirstp(PlayerState* self);

f32 D_8080A5B0_bsfirstp[2][4] = {{0.0f, -0.1f, -0.1f, 0.0f}, {0.0f, -0.2f, -0.15f, 3e+01f}};
f32 D_8080A5D0_bsfirstp[2][12] = {
    38.0f, 14.25f, 38.0f, 14.25f, 8.0f, 7.0f, 114.0f, 85.5f, 37.620003f, 28.215002f, 8.0f, 7.0f,
    76.0f, 14.25f, 76.0f, 14.25f, 8.0f, 7.0f, 114.0f, 85.5f, 37.620003f, 28.215002f, 8.0f, 7.0f};
s16 D_8080A630_bsfirstp[8] = {19, SFX_46B_PAUSE_MENU_HOIP, 10, 358, 22, 10000, 0, 0};
s16 D_8080A640_bsfirstp[8] = {19, SFX_46C_PAUSE_MENU_SHWOOP, 10, 358, 22, 10000, 0, 0};
f32 D_8080A650_bsfirstp[6][5] = {
    2e+02f, 1e+02f, -1.2e+03f, 0.125f, 1.0f, 2e+02f, 1e+02f,   -1.2e+03f, 0.1f, 0.5f,
    0.0f,   1e+02f, -1.2e+03f, 0.0f,   0.0f, 2e+02f, 3e+02f,   -1.2e+03f, 0.1f, 0.5f,
    3e+02f, 3e+02f, -1.2e+03f, 0.2f,   0.5f, 5e+02f, 5.1e+02f, -1.2e+03f, 0.3f, 0.5f};
FirstPersonView D_8080A6C8_bsfirstp = {
    6.667f, 30.0f, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f};
FirstPersonView D_8080A714_bsfirstp = {
    10.0f, 60.0f, 80.0f, 0.009f, -0.105f, -0.5f, -1.333f, 22.5f, 0.0f, 0.0f, 1, 0x2C,
    0.33f, -30.0f, 40.0f, -50.0f, 50.0f, 0.9f, 60.0f};
FirstPersonView D_8080A760_bsfirstp = {
    10.0f, 60.0f, 80.0f, 0.01f, -0.08f, -0.59f, -1.4f, 20.0f, 6.0f, 0.0f, 1, 0x3A,
    0.25f, -30.0f, 25.0f, -50.0f, 60.0f, 0.9f, 60.0f};
FirstPersonView D_8080A7AC_bsfirstp = {
    10.0f, 60.0f, 45.0f, 0.008f, -0.08f, -0.59f, -1.4f, 20.0f, 6.0f, 0.0f, 1, 0x3A,
    0.25f, -30.0f, 25.0f, -50.0f, 60.0f, 0.7f, 35.0f};
FirstPersonView D_8080A7F8_bsfirstp = {
    10.0f, 60.0f, 90.0f, 0.0067f, 0.07f, -0.53f, -1.333f, 17.5f, 6.0f, 0.0f, 1, 0x6A,
    0.33f, -30.0f, 45.0f, -60.0f, 60.0f, 1.0f, 70.0f};
FirstPersonView D_8080A844_bsfirstp = {
    10.0f, 40.0f, 105.0f, 0.01f, -0.11f, -0.5f, -1.6f, 17.5f, 6.0f, 0.0f, 1, 0x2C,
    0.25f, -45.0f, 30.0f, -60.0f, 63.0f, 0.8f, 80.0f};
FirstPersonView *D_8080A890_bsfirstp[6] = {&D_8080A6C8_bsfirstp, &D_8080A714_bsfirstp, &D_8080A760_bsfirstp, &D_8080A7AC_bsfirstp,
    &D_8080A7F8_bsfirstp, &D_8080A844_bsfirstp};
FirstPersonConfig D_8080A8A8_bsfirstp = {
    20.0f, 0.0f, 20.0f, 40.0f, 80.0f, 25.0f, 60.0f, 30.0f, -2700.0f, -5400.0f, 25.0f,
    800.0f, 0.25f, 800.0f, 1250.0f, 5000.0f, 0.4f, 0.0f, 0.0f, 0.0f, 0.0f,
    {70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f},
    {180.0f, 90.0f, 0.4f, 0.225f, 0.05f, 0.225f}};
FirstPersonConfig D_8080A934_bsfirstp = {
    32.0f, 28.0f, 30.0f, 55.0f, 100.0f, 70.0f, 150.0f, 75.0f, -2700.0f, -5400.0f, 25.0f,
    600.0f, 0.25f, 600.0f, 1000.0f, 3000.0f, 0.4f, 150.0f, 3000.0f, 5000.0f, -5000.0f,
    {70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f},
    {180.0f, 90.0f, 0.4f, 0.225f, 0.05f, 0.225f}};
FirstPersonConfig D_8080A9C0_bsfirstp = {
    38.0f, 32.0f, 30.0f, 55.0f, 100.0f, 60.0f, 150.0f, 75.0f, -2700.0f, -5400.0f, 25.0f,
    600.0f, 0.25f, 600.0f, 1000.0f, 3000.0f, 0.4f, 150.0f, 3000.0f, 5000.0f, -5000.0f,
    {70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f},
    {180.0f, 90.0f, 0.4f, 0.225f, 0.05f, 0.225f}};
FirstPersonConfig D_8080AA4C_bsfirstp = {
    20.0f, 20.0f, 20.0f, 40.0f, 60.0f, 50.0f, 120.0f, 60.0f, -2700.0f, -5400.0f, 25.0f,
    800.0f, 0.25f, 800.0f, 1000.0f, 4000.0f, 0.4f, 150.0f, 3000.0f, 5000.0f, -5000.0f,
    {70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f},
    {240.0f, 120.0f, 0.4f, 0.225f, 0.05f, 0.225f}};
FirstPersonConfig D_8080AAD8_bsfirstp = {
    44.0f, 36.0f, 30.0f, 55.0f, 120.0f, 60.0f, 150.0f, 75.0f, -2700.0f, -5400.0f, 25.0f,
    600.0f, 0.25f, 600.0f, 1000.0f, 3000.0f, 0.4f, 150.0f, 3000.0f, 5000.0f, -5000.0f,
    {70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f},
    {180.0f, 90.0f, 0.4f, 0.225f, 0.05f, 0.225f}};
FirstPersonConfig D_8080AB64_bsfirstp = {
    65.0f, 55.0f, 40.0f, 80.0f, 150.0f, 100.0f, 140.0f, 70.0f, -2700.0f, -5400.0f, 25.0f,
    400.0f, 0.25f, 400.0f, 1000.0f, 2000.0f, 0.4f, 150.0f, 300.0f, 5000.0f, -5000.0f,
    {70.0f, -45.0f, 60.0f, 60.0f, 0.25f, 0.25f, 0.15f, 0.15f},
    {120.0f, 60.0f, 0.4f, 0.225f, 0.05f, 0.225f}};
FirstPersonConfig *D_8080ABF0_bsfirstp[6] = {&D_8080A8A8_bsfirstp,
                                             &D_8080A934_bsfirstp,
                                             &D_8080A9C0_bsfirstp,
                                             &D_8080AA4C_bsfirstp,
                                             &D_8080AAD8_bsfirstp,
                                             &D_8080AB64_bsfirstp};
u8 D_8080AC08_bsfirstp[5][5] = {{8, 1, 0, 8, 0},
                                {8, 1, 0, 8, 0},
                                {4, 1, 0, 4, 0},
                                {8, 1, 0, 8, 0},
                                {16, 2, 0, 16, 0}};
FirstPersonEgg D_8080AC24_bsfirstp[7] = {
    {0, 7500.0f, 0.1f, 0.2f},
    {0, 5000.0f, 0.35f, 0.7f},
    {0, 5000.0f, 0.2f, 0.4f},
    {1, 3000.0f, 0.2f, 0.4f},
    {1, 3000.0f, 1.0f, 1.0f},
    {1, 3000.0f, 0.35f, 0.7f},
    {0, 11250.0f, 0.075f, 0.075f}};
u8 D_8080AC94_bsfirstp[100] = {
    0x30, 0x30, 0x0,  0x0,  0x0, 0x0,  0x0, 0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x0,
    0x64, 0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0,  0x0,  0x0,  0x0,  0x1,  0xFF, 0x0,  0x64,
    0x0,  0x32, 0x0,  0x32, 0x0, 0x19, 0x0, 0xA,  0x0,  0xA,  0x1,  0xFF, 0x0,  0x64, 0x0,
    0x32, 0x0,  0x32, 0x0,  0x0, 0x0,  0x0, 0x0,  0x0,  0x1,  0xFF, 0x0,  0x64, 0x0,  0x32,
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0xA,  0x1,  0xFF, 0x0,  0x64, 0x0,  0x0,  0x0,
    0x32, 0x0,  0x0,  0x0,  0xA, 0x0,  0x0, 0x1,  0xFF, 0x0,  0x64, 0x0,  0x0,  0x0,  0x32,
    0x0,  0x19, 0x0,  0x0,  0x0, 0x0,  0x1, 0xFF, 0x0,  0x0};
Mass43EggAimRecord D_8080ACF8_bsfirstp[6] = {
    7, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 0, 0, 0,  0, 0, 0, 0,
    7, 6, 6, 4,  4, 3, 3, 2,  2, 5, 5, 2,  2, 1, 1, 1,  1, 5, 3, 3,  4, 0, 0, 0,  0, 0, 0, 0,
    7, 2, 2, 3,  3, 3, 3, 2,  2, 3, 1, 2,  2, 1, 1, 1,  1, 1, 3, 3,  2, 0, 0, 0,  0, 0, 0, 0,
    7, 6, 6, 6,  6, 1, 1, 2,  2, 2, 1, 2,  2, 1, 1, 1,  1, 1, 1, 1,  2, 0, 0, 0,  0, 0, 0, 0,
    7, 5, 5, 5,  5, 1, 1, 3,  3, 3, 1, 3,  3, 1, 1, 1,  1, 1, 1, 1,  3, 0, 0, 0,  0, 0, 0, 0,
    7, 4, 4, 4,  4, 1, 1, 3,  3, 3, 1, 3,  3, 1, 1, 1,  1, 1, 1, 1,  3, 0, 0, 0,  0, 0, 0, 0};
Mass43EggAimRecord D_8080AD4C_bsfirstp[6] = {
    7, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 0, 0, 0,  0, 0, 0, 0,
    7, 6, 6, 1,  1, 1, 1, 5,  5, 3, 4, 4,  3, 2, 3, 2,  2, 4, 2, 3,  5, 0, 0, 0,  0, 0, 0, 0,
    7, 3, 3, 1,  1, 1, 1, 2,  2, 2, 3, 3,  3, 1, 3, 2,  2, 2, 1, 3,  2, 0, 0, 0,  0, 0, 0, 0,
    7, 6, 6, 1,  1, 1, 1, 2,  2, 1, 6, 6,  2, 1, 2, 1,  1, 1, 1, 2,  2, 0, 0, 0,  0, 0, 0, 0,
    7, 5, 5, 1,  1, 1, 1, 3,  3, 1, 5, 5,  3, 1, 3, 1,  1, 1, 1, 3,  3, 0, 0, 0,  0, 0, 0, 0,
    7, 4, 4, 1,  1, 1, 1, 3,  3, 1, 4, 4,  3, 1, 3, 1,  1, 1, 1, 3,  3, 0, 0, 0,  0, 0, 0, 0};
Mass43EggAimRecord D_8080ADA0_bsfirstp[6] = {
    7, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 1, 1, 1,  1, 0, 0, 0,  0, 0, 0, 0,
    7, 5, 5, 6,  6, 3, 4, 4,  5, 2, 1, 1,  1, 3, 3, 2,  2, 4, 1, 2,  3, 0, 0, 0,  0, 0, 0, 0,
    7, 3, 3, 2,  2, 3, 2, 2,  3, 3, 1, 1,  1, 1, 1, 2,  2, 3, 1, 3,  2, 0, 0, 0,  0, 0, 0, 0,
    7, 2, 2, 6,  6, 1, 1, 1,  6, 2, 1, 1,  6, 1, 1, 2,  2, 1, 1, 2,  1, 0, 0, 0,  0, 0, 0, 0,
    7, 3, 3, 5,  5, 1, 1, 1,  5, 3, 1, 1,  5, 1, 1, 3,  3, 1, 1, 3,  1, 0, 0, 0,  0, 0, 0, 0,
    7, 3, 3, 4,  4, 1, 1, 1,  4, 3, 1, 1,  4, 1, 1, 3,  3, 1, 1, 3,  1, 0, 0, 0,  0, 0, 0, 0};
s16 D_8080ADF4_bsfirstp[5][8] = {
    0x982, 0xC3A, 0x982, 0xC3B, 0x982, 0xC3C, 0x982, 0xC3D,
    0x984, 0xC42, 0x984, 0xC43, 0x984, 0xC44, 0x984, 0xC45,
    0x986, 0xC4A, 0x986, 0xC4B, 0x986, 0xC4C, 0x986, 0xC4D,
    0x988, 0xC52, 0x988, 0xC53, 0x988, 0xC54, 0x988, 0xC55,
    0x98D, 0xC56, 0x98D, 0xC57, 0x98D, 0xC58, 0x98D, 0xC59};
s32 D_8080AE44_bsfirstp[5][8] = {
    0x983, 0xC3E, 0x983, 0xC3F, 0x983, 0xC40, 0x983, 0xC41,
    0x985, 0xC46, 0x985, 0xC47, 0x985, 0xC48, 0x985, 0xC49,
    0x987, 0xC4E, 0x987, 0xC4F, 0x987, 0xC50, 0x987, 0xC51,
    0x989, 0x0,   0x98A, 0x0,   0x98B, 0x0,   0x98C, 0x0,
    0x98E, 0x0,   0x98F, 0x0,   0x990, 0x0,   0x991, 0x0};
FirstPersonAnim D_8080AEE4_bsfirstp[10] = {
    {ASSET_26C_ANIM_BSFIRSTP_IDLE, 3, 7.5f}, {ASSET_318_ANIM_BSFIRSTP_IDLE_2, 0, 4.0f}, {ASSET_319_ANIM_BSFIRSTP_IDLE_3, 0, 2.9f}, {ASSET_26C_ANIM_BSFIRSTP_IDLE, 3, 1.0f}, {ASSET_319_ANIM_BSFIRSTP_IDLE_3, 0, 2.9f},
    {ASSET_26C_ANIM_BSFIRSTP_IDLE, 3, 1.0f}, {ASSET_319_ANIM_BSFIRSTP_IDLE_3, 0, 2.9f}, {ASSET_318_ANIM_BSFIRSTP_IDLE_2, 0, 4.0f}, {ASSET_26C_ANIM_BSFIRSTP_IDLE, 3, 5.0f}, {0, 1, 0.0f}};
FirstPersonAnim D_8080AF34_bsfirstp[3] = {{ASSET_47F_ANIM_BSFIRSTP_MUMBO_JINJO_IDLE_VIEW, 3, 7.5f}, {ASSET_496_ANIM_BSFIRSTP_MUMBO_JINJO_IDLE_VIEW, 0, 8.0f}, {0, 1, 0.0f}};
FirstPersonAnim D_8080AF4C_bsfirstp[3] = {{ASSET_4E9_ANIM_BSFIRSTP_JAMJARS_IDLE_VIEW, 3, 7.5f}, {ASSET_4EA_ANIM_BSFIRSTP_JAMJARS_IDLE_VIEW, 0, 8.0f}, {0, 1, 0.0f}};
FirstPersonAnim D_8080AF64_bsfirstp[10] = {
    {ASSET_4D2_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 3, 7.5f}, {ASSET_4D1_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 0, 4.0f}, {ASSET_4D2_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 0, 2.9f}, {ASSET_4D2_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 3, 1.0f}, {ASSET_4D2_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 0, 2.9f},
    {ASSET_4D2_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 3, 1.0f}, {ASSET_4D2_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 0, 2.9f}, {ASSET_4D1_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 0, 4.0f}, {ASSET_4D2_ANIM_BSFIRSTP_GRUNTY_IDLE_VIEW, 3, 5.0f}, {0, 1, 0.0f}};
FirstPersonAnim *D_8080AFB4_bsfirstp[6] = {NULL,
                                           D_8080AEE4_bsfirstp,
                                           D_8080AF34_bsfirstp,
                                           D_8080AF34_bsfirstp,
                                           D_8080AF4C_bsfirstp,
                                           D_8080AF64_bsfirstp};
FirstPersonAnim D_8080AFCC_bsfirstp[6] = {{ASSET_AD_ANIM_BSKAZSTILL_IDLE_4, 0, 7.5f},   {ASSET_272_ANIM_BSFIRSTP_IDLE_BODY, 0, 1.0f}, {ASSET_477_ANIM_BSFIRSTP_MUMBO_JINJO_IDLE, 0, 6.41f},
                                          {ASSET_477_ANIM_BSFIRSTP_MUMBO_JINJO_IDLE, 0, 6.41f}, {ASSET_4E2_ANIM_BSFIRSTP_JAMJARS_IDLE, 0, 4.8f}, {ASSET_4D6_ANIM_BSFIRSTP_GRUNTY_IDLE, 0, 3.0f}};
f32 D_8080AFFC_bsfirstp[6][2] = {{0.05f, 0.45f}, {0.05f, 0.47f}, {0.05f, 0.47f},
                                 {0.05f, 0.47f}, {0.05f, 0.47f}, {0.05f, 0.47f}};
s16 D_8080B02C_bsfirstp[6] = {0x0, ASSET_26C_ANIM_BSFIRSTP_IDLE, ASSET_47F_ANIM_BSFIRSTP_MUMBO_JINJO_IDLE_VIEW, ASSET_47F_ANIM_BSFIRSTP_MUMBO_JINJO_IDLE_VIEW, ASSET_4E9_ANIM_BSFIRSTP_JAMJARS_IDLE_VIEW, ASSET_4D0_ANIM_BSFIRSTP_GRUNTY_WALK_VIEW};
FirstPersonWalkAnim D_8080B038_bsfirstp[6] = {
    {ASSET_A7_ANIM_BSKAZMOVE_WALK, {0, 0}, 1.0f, 0.54f}, {ASSET_271_ANIM_BSFIRSTP_WALK_BODY, {0, 0}, 2.0f, 0.6f}, {ASSET_478_ANIM_BSFIRSTP_MUMBO_JINJO_WALK, {0, 0}, 2.0f, 0.6f},
    {ASSET_478_ANIM_BSFIRSTP_MUMBO_JINJO_WALK, {0, 0}, 2.0f, 0.6f}, {ASSET_4E3_ANIM_BSFIRSTP_JAMJARS_WALK, {0, 0}, 2.0f, 0.6f}, {ASSET_4D7_ANIM_BSFIRSTP_GRUNTY_WALK, {0, 0}, 2.0f, 0.6f}};
FirstPersonWalkAnim D_8080B080_bsfirstp[6] = {
    {ASSET_A6_ANIM_BSKAZMOVE_RUN, {0, 0}, 0.54f, 0.35f}, {ASSET_270_ANIM_BSFIRSTP_RUN_BODY, {0, 0}, 1.0f, 0.44f}, {ASSET_479_ANIM_BSFIRSTP_MUMBO_JINJO_RUN, {0, 0}, 1.0f, 0.44f},
    {ASSET_479_ANIM_BSFIRSTP_MUMBO_JINJO_RUN, {0, 0}, 1.0f, 0.44f}, {ASSET_4E1_ANIM_BSFIRSTP_JAMJARS_RUN, {0, 0}, 1.0f, 0.44f}, {ASSET_4D5_ANIM_BSFIRSTP_GRUNTY_RUN, {0, 0}, 1.0f, 0.44f}};
FirstPersonAnim D_8080B0C8_bsfirstp[5] = {
    {ASSET_275_ANIM_BSFIRSTP_OW, 0, 0.9f}, {ASSET_47E_ANIM_BSFIRSTP_MUMBO_JINJO_HURT_VIEW, 0, 0.64f}, {ASSET_47E_ANIM_BSFIRSTP_MUMBO_JINJO_HURT_VIEW, 0, 0.64f}, {ASSET_4E8_ANIM_BSFIRSTP_JAMJARS_HURT_VIEW, 0, 1.0f}, {ASSET_4CF_ANIM_BSFIRSTP_GRUNTY_HURT_VIEW, 0, 0.9f}};
FirstPersonAnim D_8080B0F0_bsfirstp[5] = {
    {ASSET_273_ANIM_BSFIRSTP_OW_BODY, 0, 0.8f}, {ASSET_47A_ANIM_BSFIRSTP_MUMBO_JINJO_HURT, 0, 1.25f}, {ASSET_47A_ANIM_BSFIRSTP_MUMBO_JINJO_HURT, 0, 1.25f}, {ASSET_4DE_ANIM_BSFIRSTP_JAMJARS_HURT, 0, 0.5f}, {ASSET_4D8_ANIM_BSFIRSTP_GRUNTY_HURT, 0, 0.8f}};
FirstPersonAnim D_8080B118_bsfirstp[5] = {
    {ASSET_505_ANIM_BSFIRSTP_SMALL_DIE_VIEW, 0, 1.2f}, {ASSET_53D_ANIM_BSFIRSTP_MUMBO_JINJO_SMALL_DIE_VIEW, 0, 1.9f}, {ASSET_53D_ANIM_BSFIRSTP_MUMBO_JINJO_SMALL_DIE_VIEW, 0, 1.9f}, {ASSET_507_ANIM_BSFIRSTP_JAMJARS_SMALL_DIE_VIEW, 0, 1.5f}, {ASSET_503_ANIM_BSFIRSTP_GRUNTY_SMALL_DIE_VIEW, 0, 1.9f}};
FirstPersonAnim D_8080B140_bsfirstp[5] = {
    {ASSET_274_ANIM_BSFIRSTP_DIE_BODY, 0, 2.0f}, {ASSET_47B_ANIM_BSFIRSTP_MUMBO_JINJO_SMALL_DIE, 0, 2.29f}, {ASSET_47B_ANIM_BSFIRSTP_MUMBO_JINJO_SMALL_DIE, 0, 2.29f}, {ASSET_4E4_ANIM_BSFIRSTP_JAMJARS_SMALL_DIE, 0, 2.6f}, {ASSET_4D9_ANIM_BSFIRSTP_GRUNTY_SMALL_DIE, 0, 2.0f}};
FirstPersonAnim D_8080B168_bsfirstp[5] = {
    {ASSET_506_ANIM_BSFIRSTP_EXPLODE_DIE_VIEW, 0, 0.7f}, {ASSET_53E_ANIM_BSFIRSTP_MUMBO_JINJO_EXPLODE_DIE_VIEW, 0, 0.7f}, {ASSET_53E_ANIM_BSFIRSTP_MUMBO_JINJO_EXPLODE_DIE_VIEW, 0, 0.7f}, {ASSET_508_ANIM_BSFIRSTP_JAMJARS_EXPLODE_DIE_VIEW, 0, 0.7f}, {ASSET_504_ANIM_BSFIRSTP_GRUNTY_EXPLODE_DIE_VIEW, 0, 0.9f}};
FirstPersonAnim D_8080B190_bsfirstp[5] = {
    {ASSET_31A_ANIM_BSFIRSTP_DIE_EXPLODE_BODY, 0, 1.1f}, {ASSET_47C_ANIM_BSFIRSTP_MUMBO_JINJO_EXPLODE_DIE, 0, 2.2f}, {ASSET_47C_ANIM_BSFIRSTP_MUMBO_JINJO_EXPLODE_DIE, 0, 2.2f}, {ASSET_4E5_ANIM_BSFIRSTP_JAMJARS_EXPLODE_DIE, 0, 1.2f}, {ASSET_4DA_ANIM_BSFIRSTP_GRUNTY_EXPLODE_DIE, 0, 1.1f}};
FirstPersonAnim D_8080B1B8_bsfirstp[5] = {
    {ASSET_26C_ANIM_BSFIRSTP_IDLE, 0, 1.0f}, {ASSET_47F_ANIM_BSFIRSTP_MUMBO_JINJO_IDLE_VIEW, 0, 1.0f}, {ASSET_47F_ANIM_BSFIRSTP_MUMBO_JINJO_IDLE_VIEW, 0, 1.0f}, {ASSET_4E9_ANIM_BSFIRSTP_JAMJARS_IDLE_VIEW, 0, 1.0f}, {ASSET_4D0_ANIM_BSFIRSTP_GRUNTY_WALK_VIEW, 0, 1.0f}};
FirstPersonAnim D_8080B1E0_bsfirstp[5] = {
    {ASSET_314_ANIM_BSFIRSTP_BEAK_BAYONET_BODY, 0, 1.0f}, {ASSET_4A2_ANIM_BSFIRSTP_MUMBO_JINJO_BEAK_BAYONET, 0, 1.0f}, {ASSET_4A2_ANIM_BSFIRSTP_MUMBO_JINJO_BEAK_BAYONET, 0, 1.0f}, {ASSET_4E0_ANIM_BSFIRSTP_JAMJARS_BEAK_BAYONET, 0, 1.0f}, {ASSET_4D4_ANIM_BSFIRSTP_GRUNTY_BEAK_BAYONET, 0, 1.0f}};
FirstPersonAnim D_8080B208_bsfirstp[5] = {
    {ASSET_26D_ANIM_BSFIRSTP_HEAVY_EGG_FIRE, 0, 1.0f}, {ASSET_497_ANIM_BSFIRSTP_MUMBO_JINJO_HEAVY_EGG_FIRE_VIEW, 0, 1.0f}, {ASSET_497_ANIM_BSFIRSTP_MUMBO_JINJO_HEAVY_EGG_FIRE_VIEW, 0, 1.0f}, {ASSET_4EB_ANIM_BSFIRSTP_JAMJARS_HEAVY_EGG_FIRE_VIEW, 0, 1.0f}, {ASSET_4CC_ANIM_BSFIRSTP_GRUNTY_HEAVY_EGG_FIRE_VIEW, 0, 1.0f}};
FirstPersonAnim D_8080B230_bsfirstp[5] = {
    {ASSET_315_ANIM_BSFIRSTP_HEAVY_EGG_FIRE_BODY, 0, 0.9f}, {ASSET_4A3_ANIM_BSFIRSTP_MUMBO_JINJO_HEAVY_EGG_FIRE, 0, 1.0f}, {ASSET_4A3_ANIM_BSFIRSTP_MUMBO_JINJO_HEAVY_EGG_FIRE, 0, 1.0f}, {ASSET_4DF_ANIM_BSFIRSTP_JAMJARS_HEAVY_EGG_FIRE, 0, 1.0f}, {ASSET_4D3_ANIM_BSFIRSTP_GRUNTY_HEAVY_EGG_FIRE, 0, 0.9f}};
FirstPersonAnim D_8080B258_bsfirstp[5] = {
    {ASSET_26E_ANIM_BSFIRSTP_EGG_FIRE, 0, 0.4f}, {ASSET_47D_ANIM_BSFIRSTP_MUMBO_JINJO_EGG_FIRE_VIEW, 0, 0.25f}, {ASSET_47D_ANIM_BSFIRSTP_MUMBO_JINJO_EGG_FIRE_VIEW, 0, 0.25f}, {ASSET_4E6_ANIM_BSFIRSTP_JAMJARS_EGG_FIRE_VIEW, 0, 0.4f}, {ASSET_4CD_ANIM_BSFIRSTP_GRUNTY_EGG_FIRE_VIEW, 0, 0.4f}};
FirstPersonSfx D_8080B280_bsfirstp[12] = {
    {SFX_4A5_KAZOOIE_CHOKING_UP, 32767, 1.0f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.0f},
    {SFX_590_FIRE_EGG_SHOOT, 32767, 1.0f},
    {SFX_597_ICE_EGG_SHOOT, 32767, 1.0f},
    {SFX_591_GRENADE_EGG_SHOOT, 32767, 1.0f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.0f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.0f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.0f},
    {SFX_42A_BANJO_GAAH, 22000, 1.0f},
    {SFX_5A1_KAZOOIE_ATTACK_3, 22000, 1.0f},
    {0, 0, 0.0f},
    {0, 0, 0.0f},
};
FirstPersonSfx D_8080B2E0_bsfirstp[12] = {
    {SFX_4A5_KAZOOIE_CHOKING_UP, 32767, 1.25f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.33f},
    {SFX_590_FIRE_EGG_SHOOT, 32767, 1.25f},
    {SFX_597_ICE_EGG_SHOOT, 32767, 1.25f},
    {SFX_591_GRENADE_EGG_SHOOT, 32767, 1.25f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.25f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.25f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.25f},
    {SFX_511_MUMBO_JUMP, 22000, 1.0f},
    {SFX_5A1_KAZOOIE_ATTACK_3, 22000, 1.15f},
    {SFX_50F_MUMBO_OW_1, 22000, 1.0f},
    {SFX_50E_MUMBO_DIE, 22000, 1.0f},
};
FirstPersonSfx D_8080B340_bsfirstp[12] = {
    {SFX_4A5_KAZOOIE_CHOKING_UP, 32767, 1.25f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.33f},
    {SFX_590_FIRE_EGG_SHOOT, 32767, 1.25f},
    {SFX_597_ICE_EGG_SHOOT, 32767, 1.25f},
    {SFX_591_GRENADE_EGG_SHOOT, 32767, 1.25f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.25f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.25f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.25f},
    {SFX_4F2_JINJO_TALKING, 22000, 1.0f},
    {SFX_5A1_KAZOOIE_ATTACK_3, 22000, 1.25f},
    {SFX_4F2_JINJO_TALKING, 32767, 1.5f},
    {SFX_4F2_JINJO_TALKING, 32767, 0.7f},
};
FirstPersonSfx D_8080B3A0_bsfirstp[12] = {
    {SFX_4A5_KAZOOIE_CHOKING_UP, 32767, 1.25f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.33f},
    {SFX_590_FIRE_EGG_SHOOT, 32767, 1.25f},
    {SFX_597_ICE_EGG_SHOOT, 32767, 1.25f},
    {SFX_591_GRENADE_EGG_SHOOT, 32767, 1.25f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.25f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.25f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.25f},
    {SFX_68C_JAMJARS_TALK_1, 32767, 1.0f},
    {SFX_5A1_KAZOOIE_ATTACK_3, 22000, 1.3f},
    {SFX_68D_JAMJARS_TALK_2, 32767, 1.0f},
    {SFX_683_JAMJARS_DIE, 32767, 0.8f},
};
FirstPersonSfx D_8080B400_bsfirstp[12] = {
    {SFX_4A5_KAZOOIE_CHOKING_UP, 32767, 1.25f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.33f},
    {SFX_590_FIRE_EGG_SHOOT, 32767, 1.25f},
    {SFX_597_ICE_EGG_SHOOT, 32767, 1.25f},
    {SFX_591_GRENADE_EGG_SHOOT, 32767, 1.25f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.25f},
    {SFX_58F_CLOCKWORK_EGG_SHOOT, 32767, 1.25f},
    {SFX_43E_KAZOOIE_HEGH, 32767, 1.25f},
    {SFX_485_GRUNTY_AH, 32767, 1.0f},
    {SFX_5A1_KAZOOIE_ATTACK_3, 22000, 1.2f},
    {SFX_48B_GRUNTY_YOW, 32767, 1.0f},
    {SFX_497_GRUNTY_DAMAGE, 32767, 1.0f},
};
FirstPersonSfx *D_8080B460_bsfirstp[5] = {
    D_8080B280_bsfirstp, D_8080B2E0_bsfirstp, D_8080B340_bsfirstp, D_8080B3A0_bsfirstp, D_8080B400_bsfirstp};
BsScript D_8080B474_bsfirstp[4] = {
    func_808031D0_bsfirstp,
    func_80803134_bsfirstp,
    func_80803204_bsfirstp,
    _bsfirstp_entrypoint_26
};
BsScript D_8080B484_bsfirstp[4] = {
    func_80803320_bsfirstp,
    func_808032C0_bsfirstp,
    func_80803340_bsfirstp,
    _bsfirstp_entrypoint_26
};
BsScript D_8080B494_bsfirstp[4] = {
    func_80803784_bsfirstp,
    func_808036F0_bsfirstp,
    func_808037E4_bsfirstp,
    func_80803828_bsfirstp
};
s16 D_8080B4A4_bsfirstp[4] = {19, SFX_52B_FREEZE, 24, 0};
f32 D_8080B4AC_bsfirstp[3] = {-1.75f, 74.0f, 3.8f};
f32 D_8080B4B8_bsfirstp[3] = {-0.32f, 34.3f, 1.32f};
f32 D_8080B4C4_bsfirstp[3] = {4.1f, 4e+01f, 1.2e+02f};
BsScript D_8080B4D0_bsfirstp[4] = {
    func_80803F6C_bsfirstp,
    func_80803E84_bsfirstp,
    func_80803F94_bsfirstp,
    _bsfirstp_entrypoint_26
};
BsScript D_8080B4E0_bsfirstp[4] = {
    func_80804210_bsfirstp,
    func_808041D0_bsfirstp,
    func_80804238_bsfirstp,
    func_808058F0_bsfirstp
};
BsScript D_8080B4F0_bsfirstp[4] = {
    func_8080436C_bsfirstp,
    func_8080432C_bsfirstp,
    func_80804394_bsfirstp,
    func_808058F0_bsfirstp
};
BsScript D_8080B500_bsfirstp[4] = {
    func_80804B84_bsfirstp,
    func_80804B10_bsfirstp,
    func_80804BA4_bsfirstp,
    func_80804A64_bsfirstp
};
BsScript D_8080B510_bsfirstp[4] = {
    func_80804D80_bsfirstp,
    func_80804D18_bsfirstp,
    func_80804DA0_bsfirstp,
    func_80804A64_bsfirstp
};
BsScript D_8080B520_bsfirstp[4] = {
    func_80804EB4_bsfirstp,
    func_80804E1C_bsfirstp,
    func_80804ED4_bsfirstp,
    func_80804A64_bsfirstp
};
BsScript D_8080B530_bsfirstp[4] = {
    func_80804FB4_bsfirstp,
    func_80804F28_bsfirstp,
    func_80804FD4_bsfirstp,
    func_80804A64_bsfirstp
};
BsScript D_8080B540_bsfirstp[4] = {
    func_808050B0_bsfirstp,
    func_80805058_bsfirstp,
    func_808050D8_bsfirstp,
    _bsdrone_entrypoint_3
};
BsScript D_8080B550_bsfirstp[4] = {
    func_8080519C_bsfirstp,
    func_8080511C_bsfirstp,
    func_808051C4_bsfirstp,
    _bsdrone_entrypoint_3
};
BsScript D_8080B560_bsfirstp[4] = {
    func_80806CC0_bsfirstp,
    func_80806C58_bsfirstp,
    func_80806D64_bsfirstp,
    func_80806D90_bsfirstp
};
BsScript D_8080B570_bsfirstp[4] = {
    func_80806E9C_bsfirstp,
    func_80806E0C_bsfirstp,
    func_80806EC4_bsfirstp,
    func_80807024_bsfirstp
};
BsScript D_8080B580_bsfirstp[4] = {
    func_808071D8_bsfirstp,
    func_80807208_bsfirstp,
    func_80807264_bsfirstp,
    NULL
};
BsScript D_8080B590_bsfirstp[4] = {
    func_808074D0_bsfirstp,
    func_80807504_bsfirstp,
    func_8080762C_bsfirstp,
    func_80807394_bsfirstp
};
BsScript D_8080B5A0_bsfirstp[4] = {
    func_808077AC_bsfirstp,
    func_808077E0_bsfirstp,
    func_80807864_bsfirstp,
    func_80807394_bsfirstp
};
BsScript D_8080B5B0_bsfirstp[4] = {
    func_808088A4_bsfirstp,
    func_80808848_bsfirstp,
    func_808088D0_bsfirstp,
    _bsfirstp_entrypoint_26
};
BsScript D_8080B5C0_bsfirstp[4] = {
    func_80808A8C_bsfirstp,
    func_80808A24_bsfirstp,
    func_80808AAC_bsfirstp,
    _bsfirstp_entrypoint_26
};
BsScript D_8080B5D0_bsfirstp[4] = {
    func_80809384_bsfirstp,
    func_80809334_bsfirstp,
    func_808093A4_bsfirstp,
    _bsfirstp_entrypoint_26
};

BsFirstP* func_80800000_bsfirstp(PlayerState* arg0)
{
	BsFirstP* temp_a0;
	_bastatemem_entrypoint_0(arg0, sizeof(BsFirstP));
	temp_a0 = arg0->stateMem;
	aligned8_memset(temp_a0, 0U, sizeof(BsFirstP));
	return temp_a0;
}

void func_80800040_bsfirstp(PlayerState* self)
{
    _bastatemem_entrypoint_1(self);
}

// First-person weapon/arms model: anim helpers, bone tweaks, sway, tints, model swap.
void bsfirstp_entrypoint_0(PlayerState *player, f32 *out_pos, f32 *out_vec)
{
    BsFirstP *fp;
    FirstPersonView *data;

    fp = player->stateMem;
    data = func_80802484_bsfirstp(player);
    out_vec[0] = data->unk1C;
    out_vec[1] = data->unk20;
    out_vec[2] = data->unk24;
    out_pos[0] = fp->unk18 + data->unk10;
    out_pos[1] = fp->unk1C + data->unk14;
    out_pos[2] = data->unk18;
    func_8080800C_bsfirstp(player);
}

void bsfirstp_entrypoint_1(PlayerState* self, s32 arg1)
{
	AnimCtrl* temp_s0;

	switch (arg1)
	{
		case 0:
			temp_s0 = baanim_getAnimCtrlPtr(self);
			func_80801000_bsfirstp(self);
			func_8008B304(temp_s0);
			modelRender_setBoneTransformList(func_8008B4D4(temp_s0));
			return;
		case 1:
			temp_s0 = func_8008D04C(self);
			if (func_80800864_bsfirstp(self) != 0)
			{
				func_80800F14_bsfirstp(self);
			}
			func_8008B304(temp_s0);
			modelRender_setBoneTransformList(func_8008B4D4(temp_s0));
			return;
	}
}

void func_80800190_bsfirstp(PlayerState* self)
{
	BsFirstP* temp = self->stateMem;
	func_80800858_bsfirstp(self, 0);
	ml_vec3f_clear(temp->unk2C);
	temp->unk50 = 0.0f;
}

void func_808001D0_bsfirstp(PlayerState* self)
{
	func_80808C48_bsfirstp(self);
	func_80800858_bsfirstp(self, 0);
}

void func_808001FC_bsfirstp(PlayerState* arg0) 
{
	anctrl_setPlaybackType(func_8008D04C(arg0), 3);
}

s32 func_80800228_bsfirstp(PlayerState* arg0)
{
	s32 var_v1;

	if (anctrl_getPlaybackType(func_8008D04C(arg0)) == 3)
	{
		var_v1 = 1;
	}
	else
	{
		var_v1 = 0;
	}
	return var_v1;
}

void func_80800264_bsfirstp(PlayerState* arg0, f32 arg1)
{
	func_8008B10C(func_8008D04C(arg0), arg1);
}

void func_80800290_bsfirstp(PlayerState* arg0, enum asset_e arg1, f32 arg2)
{
	baanim_playForDuration_loopStartingAt(arg0, arg1, arg2, baanim_getTimer(arg0));
}

void func_808002CC_bsfirstp(PlayerState* arg0, enum asset_e arg1, f32 arg2, f32 arg3)
{
	AnimCtrl* temp_v0;

	temp_v0 = func_8008D04C(arg0);
	anctrl_reset(temp_v0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setStart(temp_v0, arg3);
	anctrl_setPlaybackType(temp_v0, 2);
	anctrl_start(temp_v0);
}

void func_80800340_bsfirstp(PlayerState* arg0, enum asset_e arg1, f32 arg2, f32 arg3)
{
	AnimCtrl* temp_v0;

	temp_v0 = func_8008D04C(arg0);
	anctrl_reset(temp_v0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setStart(temp_v0, arg3);
	anctrl_setPlaybackType(temp_v0, 1);
	anctrl_start(temp_v0);
}

void func_808003B4_bsfirstp(PlayerState* arg0, enum asset_e arg1, f32 arg2) {
	AnimCtrl* temp_v0;

	temp_v0 = func_8008D04C(arg0);
	anctrl_reset(temp_v0);
	anctrl_setSmoothTransition(temp_v0, 0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setPlaybackType(temp_v0, 1);
	anctrl_start(temp_v0);
}

void func_80800424_bsfirstp(PlayerState* arg0, enum asset_e arg1, f32 arg2) {
	AnimCtrl* temp_v0;

	temp_v0 = func_8008D04C(arg0);
	anctrl_reset(temp_v0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setPlaybackType(temp_v0, 1);
	anctrl_start(temp_v0);
}

void func_80800488_bsfirstp(PlayerState* arg0, enum asset_e arg1, f32 arg2) {
	AnimCtrl* temp_v0;

	temp_v0 = func_8008D04C(arg0);
	anctrl_reset(temp_v0);
	anctrl_setSmoothTransition(temp_v0, 0);
	anctrl_setIndex(temp_v0, arg1);
	anctrl_setDuration(temp_v0, arg2);
	anctrl_setPlaybackType(temp_v0, 2);
	anctrl_start(temp_v0);
}

void func_808004F8_bsfirstp(PlayerState* arg0)
{
	BsFirstP* temp_v0;
	f32 sp18;

	temp_v0 = arg0->stateMem;
	sp18 = temp_v0->unk20C;
	func_800EEC70(temp_v0->unk2C, sp18, yaw_get(arg0), 150.0f);
}

void func_8080053C_bsfirstp(PlayerState* arg0) {
	BsFirstP* sp1C;

	sp1C = arg0->stateMem;
	func_808004F8_bsfirstp(arg0);
	ml_vec3f_clear(sp1C->unk38);
}

void func_8080056C_bsfirstp(PlayerState* arg0)
{
	BsFirstP* temp_s0;
	f32 sp40[3];
	f32 sp3C;
	f32 sp38;
	f32 sp34;
	f32 sp30;
	f32 temp;

	temp_s0 = arg0->stateMem;
	sp3C = func_800D9004();
	baphysics_get_position_change(arg0, sp40);
	ml_vec3f_subtract(sp40, temp_s0->unk2C);
	func_808004F8_bsfirstp(arg0);
	ml_vec3f_add(sp40, temp_s0->unk2C);
	ml_vec3f_apply_scale(sp40, 1.0f / sp3C);
	temp_s0->unk38[0] += (sp40[0] - temp_s0->unk38[0]) * 0.2f;
	temp_s0->unk38[2] += (sp40[2] - temp_s0->unk38[2]) * 0.2f;
	temp = ml_vec2f_magnitude(temp_s0->unk38);
	sp38 = func_80806170_bsfirstp(arg0, temp);
	sp34 = func_800F1CF0(temp_s0->unk38, temp_s0->unk2C);
	sp30 = sqrtf(1.0f - SQ(sp34));
	temp_s0->unk44[0] = ml_clamp_abs_f(sp38 * sp34, 1.0f);
	temp_s0->unk44[1] = ml_clamp_abs_f(sp38 * sp30, 1.0f);
	temp = func_80809938_bsfirstp(arg0);
	temp = ml_clamp_abs_f(temp, 1.0f);
	temp_s0->unk44[2] += (temp - temp_s0->unk44[2]) * 0.2f;
}

void func_808006DC_bsfirstp(PlayerState *player)
{
    BsFirstP *fp = player->stateMem;
    f32 fwd;
    f32 side;
    f32 scaled;
    f32 amp;
    f32 sine;
    fwd = mlAbsF(fp->unk44[0]);
    side = fp->unk44[1];
    if (fp->unk0 == 3) {
        fwd *= 1.333f;
        side *= 1.333f;
    }
    scaled = side * 0.75f;
    amp = scaled < fwd ? fwd : scaled;
    if (amp != 0.0f) {
        fp->unk54 = ml_normalizeAngle_f(fp->unk54 + amp * 12.5f);
        sine = ml_sin_deg(fp->unk54);
        fp->unk58 = sine * amp;
    } else {
        fp->unk54 = 0.0f;
        fp->unk58 = 0.0f;
    }
    scaled = fwd * 0.75f;
    amp = scaled < side ? side : scaled;
    if (amp != 0.0f) {
        fp->unk5C = ml_normalizeAngle_f(fp->unk5C + amp * 25.0f);
        sine = ml_sin_deg(fp->unk5C);
        fp->unk60 = sine * amp;
    } else {
        fp->unk5C = 0.0f;
        fp->unk60 = 0.0f;
    }
}

void func_80800830_bsfirstp(PlayerState* self)
{
    func_8080056C_bsfirstp(self);
    func_808006DC_bsfirstp(self);
}

void func_80800858_bsfirstp(PlayerState* arg0, s32 arg1)
{
	BsFirstP* temp = arg0->stateMem;
	temp->unk28 = arg1;
}

s32 func_80800864_bsfirstp(PlayerState* arg0)
{
	BsFirstP* temp = arg0->stateMem;
	s32 returnV0;
	if (temp->unk28 != 0)
	{
		returnV0 = 1;
	}
	else
	{
		returnV0 = 0;
	}
	return returnV0;
}

void func_80800888_bsfirstp(PlayerState* arg0, s32 arg1)
{
	BsFirstP* temp = arg0->stateMem;
	temp->unk8C = arg1;
	func_80800900_bsfirstp(arg0, 1.0f);
}

s32 func_808008B0_bsfirstp(PlayerState* arg0)
{
	BsFirstP* temp = arg0->stateMem;
	f32 var_f2 = temp->unk90 - func_800D9004() * 5.5f;

	return func_80800900_bsfirstp(arg0, var_f2);
}

s32 func_80800900_bsfirstp(PlayerState* arg0, f32 arg1) {
	s32 var_a0;
	BsFirstP* temp_v1;

	temp_v1 = arg0->stateMem;

	if (arg1 <= 0.0f)
	{
		var_a0 = 0;
		arg1 = 0.0f;
	}
	else
	{
		var_a0 = 1;
	}

	temp_v1->unk90 = arg1;

	temp_v1->unk18 = D_8080A5B0_bsfirstp[temp_v1->unk8C][0] * arg1;
	temp_v1->unk1C = D_8080A5B0_bsfirstp[temp_v1->unk8C][1] * arg1;
	temp_v1->unk20 = D_8080A5B0_bsfirstp[temp_v1->unk8C][2] * arg1;
	temp_v1->unk24 = D_8080A5B0_bsfirstp[temp_v1->unk8C][3] * arg1;

	return var_a0;
}
void func_80800978_bsfirstp(PlayerState *player, FirstPersonView *data, f32 *out_x, f32 *out_y)
{
    BsFirstP *fp;
    f32 x_val;
    f32 y_val;
    f32 bound;
    fp = player->stateMem;
    x_val = fp->unkC8 * 0.02712967992f;
    y_val = fp->unkCC * 0.01768659241f;
    if (x_val > 0.0f)
        bound = -data->unk34;
    else
        bound = data->unk38;
    x_val *= bound;
    if (y_val > 0.0f)
        bound = -data->unk3C;
    else
        bound = data->unk40;
    y_val *= bound;
    out_x[0] = data->unk30 * x_val;
    out_y[0] = data->unk30 * y_val;
    out_x[1] = x_val - out_x[0];
    out_y[1] = y_val - out_y[0];
}

void func_80800A18_bsfirstp(PlayerState *player, Unkfunc_800E0960_1 *pose)
{
    FirstPersonView *data;
    f32 part_x[2];
    f32 part_y[2];
    BsFirstP *fp;
    f32 sway;
    f32 bob;

    data = func_80802484_bsfirstp(player);
    func_80800978_bsfirstp(player, data, part_x, part_y);
    func_800E0AFC(pose, data->unk28, 1.0f, part_x[0], part_y[0], 0.0f);
    func_800E0AFC(pose, data->unk2C, 1.0f, 0.0f, part_y[1], -part_x[1]);
    fp = player->stateMem;
    sway = fp->unk44[0] * 20.0f;
    bob = fp->unk60 * -15.0f;
    func_800E0AFC(pose, 0x2D, 1.0f, 0.0f, sway, bob);
    func_800E0AFC(pose, 0x2E, 1.0f, 0.0f, sway, bob);
    func_800E0AFC(pose, 0x2F, 1.0f, 0.0f, sway, bob);
}

void func_80800B44_bsfirstp(PlayerState *player, Unkfunc_800E0960_1 *pose)
{
    FirstPersonView *data;
    f32 part_x[2];
    f32 part_y[2];
    f32 sway;
    f32 bob;

    data = func_80802484_bsfirstp(player);
    func_80800978_bsfirstp(player, data, part_x, part_y);
    func_800E0AFC(pose, data->unk28, 1.0f, part_x[0], part_y[0], 0.0f);
    func_800E0AFC(pose, data->unk2C, 1.0f, part_x[1], part_y[1], 0.0f);
    sway = ((BsFirstP *) player->stateMem)->unk44[0] * 20.0f;
    bob = ((BsFirstP *) player->stateMem)->unk60 * -15.0f;
    func_800E0AFC(pose, 0x2B, 0.5f, 0.0f, sway, bob);
    func_800E0AFC(pose, 0x2C, 0.5f, 0.0f, sway, bob);
    func_800E0AFC(pose, 0x2D, 0.5f, 0.0f, sway, bob);
    func_800E0AFC(pose, 0x2E, 0.5f, 0.0f, sway, bob);
}

void func_80800C88_bsfirstp(PlayerState *player, Unkfunc_800E0960_1 *pose)
{
    FirstPersonView *data;
    f32 part_x[2];
    f32 part_y[2];
    data = func_80802484_bsfirstp(player);
    func_80800978_bsfirstp(player, data, part_x, part_y);
    func_800E0AFC(pose, data->unk28, 1.0f, part_x[0], part_y[0], 0.0f);
    func_800E0AFC(pose, data->unk2C, 1.0f, 0.0f, part_y[1], -part_x[1]);
}

void func_80800D18_bsfirstp(PlayerState *player, Unkfunc_800E0960_1 *pose)
{
    FirstPersonView *data;
    f32 part_x[2];
    f32 part_y[2];
    f32 sway;
    f32 bob;
    BsFirstP *fp;
    f32 bob_neg;

    data = func_80802484_bsfirstp(player);
    func_80800978_bsfirstp(player, data, part_x, part_y);
    func_800E0AFC(pose, data->unk28, 1.0f, -part_x[0], part_y[0], 0.0f);
    func_800E0AFC(pose, data->unk2C, 1.0f, -part_x[1], part_y[1], 0.0f);
    fp = player->stateMem;
    sway = fp->unk44[0] * -20.0f;
    bob = fp->unk60 * -15.0f;
    bob_neg = -bob;
    func_800E0AFC(pose, 0x3C, 0.5f, 0.0f, sway, bob_neg);
    func_800E0AFC(pose, 0x3E, 0.5f, 0.0f, sway, bob_neg);
    func_800E0AFC(pose, 0x3F, 0.5f, 0.0f, sway, bob);
    func_800E0AFC(pose, 0x40, 0.5f, 0.0f, sway, bob);
    func_800E0AFC(pose, 0x54, 0.5f, bob, sway, 0.0f);
    func_800E0AFC(pose, 0x5A, 0.5f, bob, sway, 0.0f);
    func_800E0AFC(pose, 0x5B, 0.5f, bob, sway, 0.0f);
    func_800E0AFC(pose, 0x5C, 0.5f, bob, sway, 0.0f);
    func_800E0AFC(pose, 0x5D, 0.5f, bob, sway, 0.0f);
}

void func_80800F14_bsfirstp(PlayerState *player)
{
    BsFirstP *fp;
    Unkfunc_800E0960_1 *pose;

    fp = player->stateMem;
    pose = func_8009370C(player);
    func_800E0ACC(pose);
    func_800E0AF0(pose, 1.0f);
    fp->unk18 = fp->unk58 * 0.02f;
    fp->unk1C = fp->unk60 * 0.03f;
    switch (func_800A3280(player)) {
        case 1:
        case 6:
            func_80800A18_bsfirstp(player, pose);
            break;
        case 4:
            func_80800B44_bsfirstp(player, pose);
            break;
        case 5:
            func_80800C88_bsfirstp(player, pose);
            break;
        case 2:
        case 3:
            func_80800D18_bsfirstp(player, pose);
    }
}

void func_80801000_bsfirstp(PlayerState *player)
{
    BsFirstP *fp;
    Unkfunc_800E0960_1 *pose;
    f32 vert[2];
    f32 horiz[2];
    f32 rate;
    f32 offset;

    fp = player->stateMem;
    pose = func_80092AD8(player);
    func_800E0ACC(pose);
    func_800E0AF0(pose, 1.0f);
    vert[0] = ml_clamp_abs_f(func_80806130_bsfirstp(player), 80.0f);
    rate = ml_mapNormal_f(func_8080613C_bsfirstp(player), 360.0f, 720.0f);
    func_80805380_bsfirstp(&fp->unk50, vert[0], rate, rate * (1.0f / 24.0f));
    vert[0] = fp->unk50;
    vert[1] = ml_absNormalizeAngle_f(fp->unkCC + vert[0]);
    horiz[0] = fp->unk20C;
    horiz[1] = ml_absNormalizeAngle_f(fp->unk20C + fp->unkC8);
    switch (fp->unk0) {
        case 1:
        case 5: {
            f32 adj_a;
            const f32 eighth = 0.125f;
            f32 adj_b;
            offset = vert[0];
            func_800E0AFC(pose, (u8) (fp->unk0 == 1 ? 0x2B : 3), 1.0f, 0.0f, offset,
                          0.0f);
            adj_a = -horiz[0] * 0.4f;
            offset *= -0.5f;
            func_800E0AFC(pose, 1, 1.0f, adj_a, offset, 0.0f);
            adj_a = -horiz[0] * 0.6f;
            func_800E0AFC(pose, 0x12, 1.0f, adj_a, offset, 0.0f);
            offset = -0.25f * vert[0] + vert[1] * eighth;
            func_800E0AFC(pose, 0x49, 1.0f, -horiz[1] * 0.1f, offset, 0.0f);
            func_800E0AFC(pose, 0x4B, 1.0f, -horiz[1] * 0.5f, offset, 0.0f);
            offset = vert[1] * eighth;
            adj_b = vert[1] * 0.0625f;
            func_800E0AFC(pose, 8, 1.0f, 0.0f, offset, adj_b);
            offset = -horiz[1] * 0.0625f;
            adj_b = horiz[1] * eighth;
            func_800E0AFC(pose, 0xE, 1.0f, 0.0f, offset, adj_b);
            break;
        }

        case 4: {
            f32 adj_a;
            f32 adj_b;
            f32 adj_c;
            const f32 quarter = 0.25f;
            adj_a = vert[0] * 0.5f;
            if (adj_a != 0.0f) {
                func_800E0AFC(pose, 3, 1.0f, 0.0f, adj_a, 0.0f);
                func_800E0AFC(pose, 6, 1.0f, 0.0f, adj_a, 0.0f);
                func_800E0AFC(pose, 0x14, 1.0f, 0.0f, adj_a, 0.0f);
            }
            adj_b = -horiz[0] * 0.4f;
            adj_a = -vert[0] * 0.25f;
            func_800E0AFC(pose, 1, 1.0f, adj_b, adj_a, 0.0f);
            adj_b = -horiz[0] * 0.6f;
            func_800E0AFC(pose, 0x12, 1.0f, adj_b, adj_a, 0.0f);
            adj_c = horiz[1] * quarter;
            offset = quarter * vert[1] - vert[0] * 0.5f;
            func_800E0AFC(pose, 0x1E, 1.0f, 0.0f, adj_c, offset);
            func_800E0AFC(pose, 0x3A, 1.0f, 0.0f, -adj_c, offset);
            break;
        }
        case 2:
        case 3: {
            f32 adj_a;
            f32 adj_b;
            const f32 quarter = 0.25f;
            func_800E0AFC(pose, 3, 1.0f, 0.0f, vert[0], 0.0f);
            func_800E0AFC(pose, 1, 1.0f, -horiz[0] * 0.4f, -vert[0] * 0.67f, 0.0f);
            func_800E0AFC(pose, 0x12, 1.0f, -horiz[0] * 0.6f, -vert[0] * 0.33f, 0.0f);
            adj_a = horiz[1] * quarter;
            adj_b = quarter * vert[1] - vert[0] * 0.33f;
            func_800E0AFC(pose, 0x1E, 1.0f, 0.0f, adj_a, adj_b);
            func_800E0AFC(pose, 0x3A, 1.0f, -adj_a, adj_b, 0.0f);
            break;
        }

        case 0:
            func_800E0AFC(pose, 3, 1.0f, 0, vert[0], 0);
            func_800E0AFC(pose, 0x6C, 1.0f, -horiz[0], -vert[0], 0);
    }
}

void func_808015C0_bsfirstp(PlayerState *player, f32 *out_pos, f32 *out_rot)
    {
        FirstPersonView *data;
        f32 heading;
        data = func_80802484_bsfirstp(player);
        player_getCoords(player, out_pos);
        out_pos[1] += data->unk8;
        out_rot[0] = 0.0f;
        heading = yaw_get(player) + 180.0f;
        out_rot[1] = heading;
        out_rot[2] = 0.0f;
    }

f32 func_80801640_bsfirstp(PlayerState* self)
{
    return func_800C517C(func_800A4C68(self));
}

void func_80801668_bsfirstp(PlayerState *player, f32 volume)
{
    BsFirstP *fp = player->stateMem;
    fp->unk9C = func_80801640_bsfirstp(player);
    fp->unk98 = volume;
}

void func_808016A0_bsfirstp(PlayerState *player)
{
    BsFirstP *fp;
    f32 current;
    f32 target;
    f32 step;
    f32 dir;
    f32 diff;

    fp = player->stateMem;
    target = fp->unk98;
    current = fp->unk9C;
    if (target != current) {
        diff = target - current;
        dir = func_800F2108(diff);
        target = mlAbsF(diff);
        step = target * 0.5f;

        if (step < 0.5f) {
            if (target > 0.5f)
                step = 0.5f;
            else
                step = target;
        }

        current += step * dir;
        fp->unk9C = current;
        func_800C5148(func_800A4C68(player), current);
    }
}

// Camera glue: position and rotation from the player, FOV blending, start/stop, death camera.
void func_8080175C_bsfirstp(PlayerState *player)
{
    BsFirstP *fp = player->stateMem;
    f32 volume = fp->unk98;
    fp->unk9C = volume;
    func_800C5148(func_800A4C68(player), volume);
}

void bsfirstp_entrypoint_2(PlayerState *player)
{
    FirstPersonView *char_data;
    DynCam *camera;
    f32 position[3];
    f32 rotation[3];

    char_data = func_80802484_bsfirstp(player);
    camera = func_800A4CA8(player);
    func_80111590(camera, 0.0f, 0.0f, 360.0f, 360.0f);
    func_80110730(camera, 1);
    func_808015C0_bsfirstp(player, position, rotation);
    _ncba1p_entrypoint_6(camera, position);
    _ncba1p_entrypoint_7(camera, rotation);
    if (func_800A3404(player)) {
        _ncba1p_entrypoint_2(camera);
        _ncba1p_entrypoint_4(camera, 0);
    }
    func_8010FD60(func_800A4C88(player), char_data->unk0);
    func_80801668_bsfirstp(player, char_data->unk4);
}

void func_8080187C_bsfirstp(PlayerState *actor)
{
    if (func_800A5090(actor) == NULL) {
        func_800A5004(actor);
        view_setNearAndFar(func_800A5090(actor), 1.0f, 1000.0f);
        func_80801668_bsfirstp(actor, func_80801640_bsfirstp(actor));
    }
}

void func_808018E0_bsfirstp(PlayerState *actor)
{
    func_80110730(func_800A4CA8(actor), 0);
    func_8010FD38(func_800A4C88(actor), 0);
    func_800A5044(actor);
}

void func_80801928_bsfirstp(PlayerState *actor)
{
    BsFirstP *fp;
    f32 position[3];
    f32 rotation[3];

    if (func_800A5090(actor) != NULL) {
        fp = actor->stateMem;
        func_808015C0_bsfirstp(actor, position, rotation);
        rotation[0] = fp->unk20C;
        _ncba1p_entrypoint_6(func_800A4CA8(actor), position);
        _ncba1p_entrypoint_7(func_800A4CA8(actor), rotation);
        func_808019B0_bsfirstp(actor);
    }
    func_808016A0_bsfirstp(actor);
}

void func_808019B0_bsfirstp(PlayerState *player)
{
    FirstPersonView *data;
    Unk8010FB34 *handle;
    data = func_80802484_bsfirstp(player);
    handle = func_800A4C88(player);
    func_8010FD60(handle, data->unk0);
}

void func_808019EC_bsfirstp(PlayerState *actor)
{
    if (func_800A4D40(actor) && func_800A5090(actor)) {
        func_808019B0_bsfirstp(actor);
        func_8080175C_bsfirstp(actor);
    }
}

void func_80801A34_bsfirstp(PlayerState* self)
{
    func_8080187C_bsfirstp(self);
    bsfirstp_entrypoint_2(self);
}
void func_80801A5C_bsfirstp(PlayerState *actor)
{
    func_8080187C_bsfirstp(actor);
    func_800A3544(actor, 1);
    bsfirstp_entrypoint_2(actor);
    func_8080175C_bsfirstp(actor);
}

int func_80801A98_bsfirstp(PlayerState *actor)
{
    DynCam *camera;
    camera = func_800A4CA8(actor);
    return _ncba1p_entrypoint_10(camera) == 2;
}

// Aiming input: egg cursor, stick/C-button filters, yaw/pitch limits, auto-centre.
void func_80801AC4_bsfirstp(PlayerState *player)
{
    BsFirstP *fp = player->stateMem;
    fp->unkA0 = 0;
    func_80801B64_bsfirstp(player, 0);
}

void func_80801AEC_bsfirstp(PlayerState* self)
{
    func_80801B64_bsfirstp(self,0);
}

void func_80801B0C_bsfirstp(PlayerState *player, s32 *out_a, s32 *out_b)
{
    if (func_800F424C(player)) {
        *out_a = bainput_func_80097B28(player);
        *out_b = *out_a;
    } else {
        *out_a = 0;
        *out_b = 0;
    }
}

void func_80801B64_bsfirstp(PlayerState *player, s32 mode)
{
    switch (mode) {
        case 0:
            func_80801BDC_bsfirstp(player);
            break;
        case 1:
            func_80801D30_bsfirstp(player);
            break;
        case 2:
            func_80801C18_bsfirstp(player);
            break;
        case 3:
            func_80801C74_bsfirstp(player);
    }
}

void func_80801BDC_bsfirstp(PlayerState *player)
{
    BsFirstP *fp = player->stateMem;
    _baeggcursor_entrypoint_7(player, 1);
    func_80801D70_bsfirstp(player);
    fp->unkA8 = 0;
}

void func_80801C18_bsfirstp(PlayerState *player)
{
    BsFirstP *fp = player->stateMem;
    s32 cursor_state = fp->unkA8;
    if (cursor_state != 0 && cursor_state != 2) {
        _baeggcursor_entrypoint_7(player, 1);
        fp->unkAC = fp->unkA8;
        fp->unkA8 = 2;
        fp->unkA4 = fp->unkA0;
        fp->unkA0 = 0;
    }
}

void func_80801C74_bsfirstp(PlayerState *player)
{
    BsFirstP *fp;
    s32 saved_state;
    s32 aim_mode;
    fp = player->stateMem;
    if (fp->unkA8 == 2) {
        saved_state = fp->unkAC;

        switch (saved_state) {
            case 0:
                fp->unkA8 = 0;
                return;

            case 1:
                fp->unkA8 = 1;
                func_80801D70_bsfirstp(player);
                aim_mode = fp->unkA4;
                if (fp->unkA4 != 0) {
                    if (aim_mode == 1) {
                        _baeggcursor_entrypoint_7(player, 2);
                        func_80802438_bsfirstp(player, 1);
                    }
                } else {
                    _baeggcursor_entrypoint_7(player, 1);
                    func_80802438_bsfirstp(player, 0);
                }
        }
    }
}

void func_80801D30_bsfirstp(PlayerState *player)
{
    BsFirstP *fp;

    fp = player->stateMem;
    fp->unkA8 = 1;
    fp->unkB0 = 0;
    _baeggcursor_entrypoint_7(player, 1);
    func_80802438_bsfirstp(player, 0);
}

void func_80801D70_bsfirstp(PlayerState *player)
{
    BsFirstP *fp = player->stateMem;
    fp->unkB8[0] = 152.0f;
    fp->unkB8[1] = 114.0f;
    fp->unkB4 = 0.0f;
    fp->unkC0[0] = 0.0f;
    fp->unkC0[1] = 0.0f;
    _baeggcursor_entrypoint_10(player, 152.0f, 114.0f);
}

void func_80801DC0_bsfirstp(PlayerState *player)
{
    BsFirstP *fp = player->stateMem;
    s32 cursor_state = fp->unkA8;
    if (cursor_state == 1 || cursor_state == 2) {
        func_80801E18_bsfirstp(player);
        func_80801FD0_bsfirstp(player, fp->unkC);
        func_808023A0_bsfirstp(player);
    }
}

void func_80801E18_bsfirstp(PlayerState *player)
{
    BsFirstP *fp;
    s32 input_a;
    s32 input_b;
    if (1) { // Matching: empty block, needed for the match.
    }

    fp = player->stateMem;
    func_80801B0C_bsfirstp(player, &input_a, &input_b);
    switch (fp->unkB0) {
        case 0:
            if (input_a != 0) {
                fp->unkB0 = 1;
                _baeggcursor_entrypoint_10(player, fp->unkB8[0], fp->unkB8[1]);
                _baeggcursor_entrypoint_7(player, 3);
                func_8010D930(12, -1, 0, D_8080A630_bsfirstp);
            }

            break;

        case 1:
            if (_baeggcursor_entrypoint_9(player) != 0) {
                fp->unkB0 = 2;
                func_80802438_bsfirstp(player, 1);
            } else if (input_b == 0) {

                fp->unkB0 = 3;
            }
            break;
        case 2:
            if (input_b == 0) {
                fp->unkB0 = 5;
                _baeggcursor_entrypoint_7(player, 4);
                func_8010D930(12, -1, 0, D_8080A640_bsfirstp);
            }
            break;
        case 3:
            if (_baeggcursor_entrypoint_9(player) != 0) {
                fp->unkB0 = 4;
                func_80802438_bsfirstp(player, 1);
            }
            break;
        case 4:
            fp->unkB0 = 5;
            _baeggcursor_entrypoint_7(player, 4);
            func_8010D930(12, -1, 0, D_8080A640_bsfirstp);
            break;
        case 5:
            if (_baeggcursor_entrypoint_2(player) != 4) {
                fp->unkB0 = 0;
                func_80802438_bsfirstp(player, 0);
            }
            break;
    }
}

void func_80801FD0_bsfirstp(PlayerState *player, s32 preset)
{
        BsFirstP *fp;
        f32 dt;
        f32 range[2];
        f32 margin[2];
        f32 speed[2];
        f32 blend;
        f32 *row;
        f32 *cursor;
        f32 *offset;
        f32 target[2];
        f32 input[2];
        s32 pad; // Matching: unused, only reserves a stack slot.

        fp = player->stateMem;
        blend = fp->unkB4;
        cursor = fp->unkB8;
        dt = func_800D9004();
        switch (fp->unkA0) {
            case 0:
                blend -= dt * 4.0f;
                if (blend < 0)
                    blend = 0;
                break;
            case 1:
                blend += dt * 4.0f;
                if (blend >= 1)
                    blend = 1;
        }
        fp->unkB4 = blend;
        row = D_8080A5D0_bsfirstp[preset];
        range[0] = row[0] + (row[6] - row[0]) * blend;
        range[1] = row[1] + (row[7] - row[1]) * blend;
        margin[0] = row[2] + (row[8] - row[2]) * blend;
        margin[1] = row[3] + (row[9] - row[3]) * blend;
        speed[0] = row[4] + (row[10] - row[4]) * blend;
        speed[1] = row[5] + (row[11] - row[5]) * blend;
        if (fp->unkA8 == 1) {
            input[0] = fp->unk164.x.unk4;
            input[1] = fp->unk164.y.unk4;
        } else {
            input[0] = 0.0f;
            input[1] = 0.0f;
        }
        target[0] = input[0] * range[0] + 152.0f;
        target[1] = input[1] * range[1] + 114.0f;
        cursor[0] = func_8080222C_bsfirstp(cursor[0], target[0], speed[0]);
        cursor[1] = func_8080222C_bsfirstp(cursor[1], target[1], speed[1]);
        _baeggcursor_entrypoint_10(player, cursor[0], cursor[1]);
        offset = fp->unkC0;
        offset[0] = func_80802304_bsfirstp(cursor[0] - 152.0f, range[0], margin[0]);
        offset[1] = func_80802304_bsfirstp(cursor[1] - 114.0f, range[1], margin[1]);
    }

f32 func_8080222C_bsfirstp(f32 value, f32 target, f32 max_step)
    {
        f32 step;
        s32 i;
        for (i = 0; i < time_getDeltaReal_frames() * 5; i++) {
            step = ml_clamp_abs_f((target - value) * 0.04f, max_step);
            value += step;
        }
        if (mlAbsF(step) < 0.02f)
            value = target;
        return value;
    }

f32 func_80802304_bsfirstp(f32 value, f32 limit, f32 margin)
    {
        f32 result;
        f32 edge;
        f32 inv_margin;

        result = 0.0f;
        if (margin != 0) {
            edge = limit - margin;
            inv_margin = 1.0f / margin;
            if (edge < value) {
                result = (value - edge) * inv_margin;
            } else if (value < -edge) {
                result = (value + edge) * inv_margin;
            }
            result = ml_clamp_abs_f(result, 1.0f);
        }
        return result;
    }

void func_808023A0_bsfirstp(PlayerState *player)
{
        BsFirstP *fp;
        f32 *cursor;
        f32 aspect;
        f32 x_offset;
        f32 scale;
        fp = player->stateMem;
        cursor = fp->unkB8;
        aspect = func_800A8AF0(func_800A4C68(player));
        x_offset = 152.0f - cursor[0];
        scale = aspect * 0.75f;
        x_offset *= scale;
        fp->unkCC = ml_absNormalizeAngle_f(ml_atan2_deg(x_offset, 152.0f));
        fp->unkC8 = ml_absNormalizeAngle_f(ml_atan2_deg(114.0f - cursor[1], 114.0f));
    }

void func_80802438_bsfirstp(PlayerState *player, s32 value)
{
        BsFirstP *fp = player->stateMem;
        fp->unkA0 = value;
    }

s32 func_80802444_bsfirstp(PlayerState *actor)
    {
        void **fp_ptr;
        BsFirstP *fp;
        fp_ptr = &actor->stateMem;
        fp = *fp_ptr;
        return fp->unkA0 == 1;
    }

// Per-character data lookups, indexed by func_800A3280().
FirstPersonConfig *func_80802458_bsfirstp(PlayerState *player)
{
    return D_8080ABF0_bsfirstp[func_800A3280(player)];
}

FirstPersonView *func_80802484_bsfirstp(PlayerState *player) {
	return D_8080A890_bsfirstp[func_800A3280(player)];
}

f32 *func_808024B0_bsfirstp(PlayerState *player)
    {
        return D_8080AFFC_bsfirstp[func_800A3280(player)];
    }

FirstPersonAnim *func_808024DC_bsfirstp(PlayerState *player)
    {
        return D_8080AFB4_bsfirstp[func_800A3280(player)];
    }

FirstPersonAnim *func_80802508_bsfirstp(PlayerState *player)
    {
        return &D_8080AFCC_bsfirstp[func_800A3280(player)];
    }

int func_80802534_bsfirstp(PlayerState *player)
    {
        return D_8080B02C_bsfirstp[func_800A3280(player)];
    }

FirstPersonWalkAnim *func_80802560_bsfirstp(PlayerState *player)
    {
        return &D_8080B038_bsfirstp[func_800A3280(player)];
    }

FirstPersonWalkAnim *func_80802594_bsfirstp(PlayerState *player)
    {
        return &D_8080B080_bsfirstp[func_800A3280(player)];
    }

void func_808025C8_bsfirstp(PlayerState *player, FirstPersonAnim **out_first_anim, FirstPersonAnim **out_second_anim)
    {
        s32 char_index;
        char_index = func_800A3280(player) - 1;
        *out_first_anim = D_8080B1B8_bsfirstp + char_index;
        *out_second_anim = D_8080B1E0_bsfirstp + char_index;
    }

void func_8080261C_bsfirstp(PlayerState *player, FirstPersonAnim **out_first_anim, FirstPersonAnim **out_second_anim)
    {
        s32 char_index;
        char_index = func_800A3280(player) - 1;
        *out_first_anim = D_8080B208_bsfirstp + char_index;
        *out_second_anim = D_8080B230_bsfirstp + char_index;
    }

void func_80802670_bsfirstp(PlayerState *player, FirstPersonAnim **out_anim)
    {
        s32 char_index;
        char_index = func_800A3280(player) - 1;
        *out_anim = D_8080B258_bsfirstp + char_index;
    }

void func_808026AC_bsfirstp(PlayerState *player, FirstPersonAnim **out_first_anim, FirstPersonAnim **out_second_anim)
    {
        s32 char_index;
        char_index = func_800A3280(player) - 1;
        *out_first_anim = D_8080B0C8_bsfirstp + char_index;
        *out_second_anim = D_8080B0F0_bsfirstp + char_index;
    }

void func_80802700_bsfirstp(PlayerState *player, FirstPersonAnim **out_first_anim, FirstPersonAnim **out_second_anim)
    {
        s32 char_index;
        char_index = func_800A3280(player) - 1;
        *out_first_anim = D_8080B118_bsfirstp + char_index;
        *out_second_anim = D_8080B140_bsfirstp + char_index;
    }

void func_80802754_bsfirstp(PlayerState *player, FirstPersonAnim **out_first_anim, FirstPersonAnim **out_second_anim)
    {
        s32 char_index;
        char_index = func_800A3280(player) - 1;
        *out_first_anim = D_8080B168_bsfirstp + char_index;
        *out_second_anim = D_8080B190_bsfirstp + char_index;
    }

FirstPersonEgg *func_808027A8_bsfirstp(s32 index)
    {
        return &D_8080AC24_bsfirstp[index - 1];
    }

u32 bsfirstp_entrypoint_3(s32 state_id, s32 index, s32 field)
    {
        Mass43EggAimRecord record;
        s32 word;
        s32 part;
        u32 value;
        if (!index)
            return 0;
        switch (state_id) {
            case 0x165:
                record = D_8080AD4C_bsfirstp[index - 1];
                break;
            case 0x164:
                record = D_8080ADA0_bsfirstp[index - 1];
                break;
            case 0x166:
                record = D_8080ACF8_bsfirstp[index - 1];
                break;
        }
        word = field >> 2;
        part = field & 3;
        switch (part) {
            case 0:
                value = record.local_0[word].unk0_12;
                break;
            case 1:
                value = record.local_0[word].unk0_8;
                break;
            case 2:
                value = record.local_0[word].unk0_4;
                break;
            case 3:
                value = record.local_0[word].unk0_0;
                break;
        }
        return value;
    }

void bsfirstp_entrypoint_4(PlayerState *player, s32 row)
    {
        u8 *entry;
        s32 i;
        entry = &D_8080AC94_bsfirstp[0];
        entry += (row * 14) + 2;
        for (i = 1; i < 8; i++) {
            // Matching: the redundant test is needed for the match.
            if ((i && i) && i) {
            }
            _badeathmatch_entrypoint_10(player, i, entry[-2], entry[-1]);
            entry += 2;
        }
    }

void bsfirstp_entrypoint_5(PlayerState *player, s32 column, s32 row)
    {
        // Matching: unused pad is needed for the match.
        s32 pad[2];
        s32 value;

        value = D_8080AC08_bsfirstp[row - 1][column - 1];
        func_800A18C8(player, value);
        player_setCurrentHealth(player, value);
    }

s32 func_80802A40_bsfirstp(PlayerState *player, s32 index)
    {
        FirstPersonSfx *entry;

        entry = D_8080B460_bsfirstp[func_800A3280(player) - 1];
        entry += index;
        if (entry->volume == 0) {
            return 0;
        }
        func_8009DF18(player, entry->sfx, entry->pitch, entry->volume);
        return 1;
    }

void func_80802AA8_bsfirstp(PlayerState *player, s16 index, s16 *out_a, s16 *out_b)
    {
        u32 char_id;
        s32 double_index;
        s32 *table_a;
        s16 *table_b;
        char_id = func_800A3280(player);
        double_index = index * 2;
        // Matching: characters count from 1, so the loads index back one row.
        table_a = &D_8080AE44_bsfirstp[char_id][double_index];
        table_b = &D_8080ADF4_bsfirstp[char_id][double_index];
        out_a[0] = table_a[-8];
        out_a[1] = table_b[-8];
        out_b[0] = table_a[-7];
        out_b[1] = table_b[-7];
    }

void bsfirstp_entrypoint_6(PlayerState *player, f32 *out_first, f32 *out_third, f32 *out_second)
    {
        FirstPersonConfig *values;

        values = func_80802458_bsfirstp(player);
        *out_first = values->unk14;
        *out_second = values->unk18;
        *out_third = values->unk1C;
        if (!game_isMultiplayer()) {
            *out_first *= 0.67f;
        }
    }

void bsfirstp_entrypoint_7(PlayerState *player, f32 *out_a, f32 *out_b)
    {
        FirstPersonConfig *values = func_80802458_bsfirstp(player);
        *out_a = values->unkC;
        *out_b = values->unk10;
    }

void func_80802BD8_bsfirstp(PlayerState* self)
{
}
void func_80802BE0_bsfirstp(PlayerState* self)
{
}
// Multiplayer (player + 0x158 != 0) dispatches to the deathmatch code.
void func_80802BE8_bsfirstp(PlayerState *player, f32 unk_0)
{
    if (player->deathmatch == 0) {
        func_80094430(player, unk_0);
    } else {
        _badeathmatch_entrypoint_8(player, unk_0);
    }
}

s32 func_80802C30_bsfirstp(PlayerState *player)
    {
        if (!player->deathmatch) {
            return player_getCurrentEggType(player);
        } else {
            return _badeathmatch_entrypoint_6(player);
        }
    }

void func_80802C6C_bsfirstp(PlayerState* self)
{
    func_800FC660(0xF);
}

s32 func_80802C90_bsfirstp(PlayerState* self)
{
	if (self->deathmatch == 0)
	{
		return func_80094BC0(self);
	}
	return _badeathmatch_entrypoint_9(self, _badeathmatch_entrypoint_6(self));
}

void func_80802CD8_bsfirstp(PlayerState *player, s32 index)
    {
        if (player->deathmatch == 0) {
            func_80094C0C(player, index);
        } else {
            _badeathmatch_entrypoint_5(player, index, -1);
        }
    }

s32 func_80802D14_bsfirstp(PlayerState* arg0)
{
	if (arg0->deathmatch == 0)
	{
		//Swap to the next egg type
		return func_80094A10(arg0);
	}
	return _badeathmatch_entrypoint_0(arg0);
}

s32 func_80802D50_bsfirstp(PlayerState* arg0, BanjoStateId* arg1)
{
	BsFirstP* temp_a2;
	s32 var_v1;

	temp_a2 = arg0->stateMem;
	if (func_80802C90_bsfirstp(arg0) != 0)
	{
		var_v1 = 1;
	}
	else
	{
		var_v1 = 0;
	}
	switch (temp_a2->unkE2)
	{
	case 0:
		return 0;
	case 1:
		if (var_v1 == 0)
		{
			temp_a2->unkE2 = 0;
			if (temp_a2->unkE6 == 0)
			{
				temp_a2->unkE6 = 1;
				func_80802C6C_bsfirstp(arg0);
			}
			return 0;
		}
		break;
	case 2:
		if (var_v1 == 0)
		{

			temp_a2->unkE2 = 0;
			//Number of Times we failed to fire
			switch (temp_a2->unkE6)
			{
				case 0:
					temp_a2->unkE6 = 1;
					func_80802C6C_bsfirstp(arg0);
					return 0;
				case 1:
					temp_a2->unkE8 = func_80802D14_bsfirstp(arg0);
					func_80802E7C_bsfirstp(temp_a2);
				default:
					return 0;
			}
			break;
		}
		break;
	}
	switch (func_80802E7C_bsfirstp(temp_a2))
	{
	case 0:
		*arg1 = BS_STATE_D8_FP_EGG_FIRE;
		break;
	case 1:
		*arg1 = BS_STATE_D6_FP_HEAVY_EGG_FIRE;
		break;
	}
	return 1;
}

int func_80802E7C_bsfirstp(BsFirstP *state)
{
    s16 previous;
    FirstPersonEgg *entry;
    unsigned short previous_raw;
    entry = func_808027A8_bsfirstp(state->unkE8);
    // Matching: the extra copies and `^ 0` are needed for the match.
    previous_raw = state->unkE2 ^ 0;
    previous = previous_raw;
    state->unkE0 = 2;
    state->unkE2 = 0;
    state->unkE6 = 0;
    state->unkE4 = previous;
    state->unkD8 = entry->unk8;
    state->unkDC = entry->unkC;
    return entry->unk0;
}

void func_80802ED4_bsfirstp(PlayerState *player)
{
    BsFirstP *state = player->stateMem;
    state->unkE0 = 4;
    func_80803124_bsfirstp(player, 0);
}

void func_80802F00_bsfirstp(PlayerState* self)
{
    func_80802ED4_bsfirstp(self);
}

void func_80802F20_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    f32 delta;
    state = player->stateMem;
    if (!bs_currentStateHasFlag(player, 0x10000)) {
        if (state->unkE0 != 4)
            func_80803124_bsfirstp(player, 4);
    } else {
        if (state->unkE0 == 4)
            func_80803124_bsfirstp(player, 0);
        if (bakey_pressed(player, BUTTON_Z))
            state->unkD4 = 1;
        if (bakey_held(player, BUTTON_Z))
            state->unkD6 = 1;
        else
            state->unkD6 = 0;
        delta = func_800D9004();
        switch (state->unkE0) {
            case 0:
                if (state->unkD4)
                    func_808030E0_bsfirstp(player, 2);
                else if (state->unkD6)
                    func_808030E0_bsfirstp(player, 1);
                break;
            case 1:
                if (ml_timer_update(&state->unkDC, delta))
                    state->unkE0 = 0;
                if (state->unkD4)
                    func_808030E0_bsfirstp(player, 2);
                break;
            case 2:
                if (ml_timer_update(&state->unkD8, delta))
                    state->unkE0 = 1;
                if (ml_timer_update(&state->unkDC, delta))
                    state->unkE0 = 0;
                break;
            case 3:
                ml_timer_update(&state->unkD8, delta);
                ml_timer_update(&state->unkDC, delta);
                state->unkD4 = 0;
        }
    }
}

void func_808030E0_bsfirstp(PlayerState *player, long value)
{
    BsFirstP *state;
    state = player->stateMem;
    state->unkD4 = 0;
    if (state->unkE2 < value) {
        state->unkE2 = value;
        state->unkE8 = func_80802C30_bsfirstp(player);
    }
}

void func_80803124_bsfirstp(PlayerState *player, s32 unused)
{
    BsFirstP *state = player->stateMem;
    state->unkE0 = 0;
}

void func_80803134_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    FirstPersonAnim *first_anim;
    FirstPersonAnim *second_anim;

    state = player->stateMem;
    func_80807BB8_bsfirstp(player);
    func_80808DB0_bsfirstp(player);
    player->unk15C.word = 0;
    func_8080261C_bsfirstp(player, &first_anim, &second_anim);
    func_80800424_bsfirstp(player, first_anim->anim, first_anim->duration);
    baanim_playForDuration_onceSmooth(player, second_anim->anim, second_anim->duration);
    _baeggsetup_entrypoint_7(player, &_bsfirstp_entrypoint_10);
    state->unkE0 = 3;
    func_800A0D94(player, 1);
}

void func_808031D0_bsfirstp(PlayerState *player)
{
    BsFirstP *state = player->stateMem;
    state->unkE0 = 0;
    func_800A0D94(player, 0);
    func_80807C8C_bsfirstp(player);
}

void func_80803204_bsfirstp(PlayerState *player)
{
    s32 phase;
    func_80807D48_bsfirstp(player);
    func_80808E78_bsfirstp(player);
    func_8080633C_bsfirstp(player, 1.0f);
    phase = player->unk15C.word;
    switch (phase) {
        case 0:
            if (anctrl_isAt(func_8008D04C(player), 0.600000024f) != 0) {
                func_80803124_bsfirstp(player, 0);
                player->unk15C.word = 1;
            }

            return;

        case 1:
            if (func_80800228_bsfirstp(player) != 0) {
                bs_setState(player, BS_STATE_CA_FP_IDLE);
            }
    }
}

BsScript bsfirstp_entrypoint_8(s32 index)
{
    return D_8080B474_bsfirstp[index];
}

void func_808032C0_bsfirstp(PlayerState *player)
{
    FirstPersonAnim *anim;

    func_80807BB8_bsfirstp(player);
    func_80808DB0_bsfirstp(player);
    func_80802670_bsfirstp(player, &anim);
    func_80800424_bsfirstp(player, anim->anim, anim->duration);
    _baeggsetup_entrypoint_7(player, _bsfirstp_entrypoint_10);
}

void func_80803320_bsfirstp(PlayerState* self)
{
    func_80807C8C_bsfirstp(self);
}
void func_80803340_bsfirstp(PlayerState *player)
{
    s32 next_state;
    BanjoStateId unk_0;
    FirstPersonAnim *anim_entry;
    BsFirstP *state;
    s16 mode;

    next_state = 0;
    func_80807D48_bsfirstp(player);
    func_80808E78_bsfirstp(player);
    func_8080633C_bsfirstp(player, 1.0f);
    if (func_80802D50_bsfirstp(player, &unk_0)) {
        func_80802670_bsfirstp(player, &anim_entry);
        func_80800424_bsfirstp(player, anim_entry->anim, anim_entry->duration);
        _baeggsetup_entrypoint_7(player, &_bsfirstp_entrypoint_10);
    }
    state = player->stateMem;
    mode = func_80809540_bsfirstp(player, state->unk218);
    switch (mode) {
        case 0:
            if (state->unk218 != 0) {
                func_80808D80_bsfirstp(player);
                state->unk218 = 0;
            }
            break;
        case 1:
            if (state->unk218 != 1) {
                func_80809684_bsfirstp(player, 1);
            }
            func_80809740_bsfirstp(player);
            break;
        case 2:
            if (state->unk218 != 2) {
                func_80809684_bsfirstp(player, 2);
            }
            func_80809740_bsfirstp(player);
    }
    if (func_80800228_bsfirstp(player)) {
        next_state = func_808094F4_bsfirstp(player);
    }
    if (next_state != 0) {
        bs_setState(player, next_state);
    }
}

BsScript bsfirstp_entrypoint_9(s32 index)
{
    return D_8080B484_bsfirstp[index];
}

// Egg firing and ammo, hit spheres, player-vs-player contact, damage, knockback, freeze egg.
// Egg spawn callback.
void bsfirstp_entrypoint_10(s32 egg)
{
    PlayerState *player;
    BsFirstP *state;
    FirstPersonEgg *entry;
    f32 origin[3];
    f32 unk_0[3];
    f32 direction[3];

    player = character_getPlayerState(egg);
    state = player->stateMem;
    entry = func_808027A8_bsfirstp(state->unkE8);
    func_808035EC_bsfirstp(player, origin, direction);
    ml_vec3f_set_length(direction, 90.0f);
    ml_vec3f_sum(unk_0, origin, direction);
    ml_vec3f_set_length(direction, entry->unk4);
    ml_translateAngleDist(direction, yaw_get(player) - 90.0f, state->unk1CC.unk8 * 0.33f);
    func_8009E0AC(player, 0);
    func_80802A40_bsfirstp(player, state->unkE8);
    func_8009E0AC(player, 1);
    _baeggcursor_entrypoint_8(player);
    _bainvisible_entrypoint_7(player, 3, 1.0f, 1.0f, 0.25f);
    _baeggsetup_entrypoint_3(egg, state->unkE8, origin, unk_0, direction);
    func_80802CD8_bsfirstp(player, state->unkE8);
}

void func_808035EC_bsfirstp(PlayerState *player, f32 *out_pos, f32 *out_dir)
{
    f32 cursor[2];
    f32 unk_0[2];
    f32 unk_1[3];
    f32 unk_2[3];
    FirstPersonView *table;

    table = func_80802484_bsfirstp(player);
    _baeggcursor_entrypoint_3(player, &cursor[0], &cursor[1]);
    func_800C5008(func_800A4C68(player), cursor, unk_0);
    ml_vec3f_assign_value(unk_2, unk_0[0], unk_0[1], 100.0f);
    func_800C4E58(func_800A4C68(player), unk_2, unk_1);
    func_800A4CE8(player, out_pos);
    ml_getdiff_vec3f(out_dir, unk_1, out_pos);
    player_getPrevCoords(player, out_pos);
    out_dir[1] += table->unk48 * 2.5f / ml_vec3f_magnitude(out_dir);
    out_pos[1] += table->unk48;
    ml_vec3f_set_length(out_dir, 1.0f);
}

void func_808036F0_bsfirstp(PlayerState *player)
{
    func_80807BB8_bsfirstp(player);
    func_800A38F0(player, 0, 1);
    func_808061AC_bsfirstp(player, 0);
    anctrl_setPlaybackType(baanim_getAnimCtrlPtr(player), 3);
    func_808001FC_bsfirstp(player);
    _chbaddiesetup_entrypoint_1(_bsfirstp_entrypoint_12, player->unk184);
}

void func_80803760_bsfirstp(PlayerState *player)
{
    _batimer_set(player, 0, 5.0f);
}

void func_80803784_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    state = player->stateMem;
    if (state->unk114 != 0) {
        event_sendToActorByMarker(state->unk114, EVENT_04_UNFROZEN, player->unk184);
        state->unk114 = 0;
    }
    func_800A38F0(player, 1, 1);
    func_80807C8C_bsfirstp(player);
}

void func_808037E4_bsfirstp(PlayerState *player)
{
    s32 next_state;
    next_state = 0;
    if (_batimer_decrement(player, 0)) {
        next_state = 0xCA;
    }
    if (next_state != 0) {
        bs_setState(player, next_state);
    }
}

void func_80803828_bsfirstp(PlayerState *player)
{
    BsFirstP *state = player->stateMem;
    if (bs_getInterruptType(player) == 0xF) {
        if (state->unk114) {
            state->unk114 = 0;
        }
    } else {
        bsfirstp_entrypoint_26(player);
    }
}

BsScript bsfirstp_entrypoint_11(s32 index)
{
    return D_8080B494_bsfirstp[index];
}

void bsfirstp_entrypoint_12(s32 unk_0)
{
    PlayerState *player;
    BsFirstP *state;
    f32 position[3];

    player = character_getPlayerState(unk_0);
    if (bs_getCurrentState(player) == BS_STATE_D9_FP_FROZEN) {
        state = player->stateMem;
        state->unk114 = _ch1pfreeze_entrypoint_1(unk_0);
        player_getCoords(player, position);
        func_8010D930(7, -1, position, D_8080B4A4_bsfirstp);
        _batimer_set(player, 0, 5.0f);
    }
}

void bsfirstp_entrypoint_13(PlayerState *player, f32 *out_vec, s16 mode)
{
    f32 player_pos[3];
    f32 midpoint[3];
    f32 offset[3];

    if (baflag_isTrue(player, 0x3B)) {
        switch (mode) {
            case 1:
                mode = 3;
                break;
            case 3:
                mode = 1;
                break;
        }
    }
    if (bs_currentStateHasFlag(player, 0x20))
        mode = 2;
    switch (mode) {
        case 1:
            ml_vec3f_copy(out_vec, D_8080B4AC_bsfirstp);
            break;
        case 2:
            ml_vec3f_copy(out_vec, D_8080B4B8_bsfirstp);
            break;
        case 3:
            ml_vec3f_sum(midpoint, D_8080B4AC_bsfirstp, D_8080B4B8_bsfirstp);
            ml_vec3f_apply_scale(midpoint, 0.5f);
            ml_getdiff_vec3f(offset, D_8080B4C4_bsfirstp, midpoint);
            ml_vec3f_apply_scale(offset, func_80803B68_bsfirstp(player));
            ml_vec3f_sum(out_vec, midpoint, offset);
    }
    player_getCoords(player, player_pos);
    ml_vec3f_pitch_rotate_copy(out_vec, out_vec, bapitch_get(player));
    ml_vec3f_yaw_rotate_copy(out_vec, out_vec, yaw_get(player));
    ml_vec3f_add(out_vec, player_pos);
}

void func_80803A84_bsfirstp(PlayerState *player)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        func_8009E4E0(player, i, _bsfirstp_entrypoint_13);
    }
    func_8009E4E0(player, 2, NULL);
    func_80803B58_bsfirstp(player, 0.0f);
}

void func_80803B04_bsfirstp(PlayerState *player)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        func_8009E4E0(player, i, NULL);
    }
}

void func_80803B58_bsfirstp(PlayerState *player, f32 unk_0)
{
    BsFirstP *state;
    state = (BsFirstP *) player->stateMem;
    state->unk110 = unk_0;
}

f32 func_80803B68_bsfirstp(PlayerState *player)
{
    BsFirstP *state;

    state = player->stateMem;
    return state->unk110;
}

void bsfirstp_entrypoint_14(PlayerState *player)
{
    s32 player_index = player->unk184;
    s32 i;
    f32 own_pos[3];
    f32 own_radius;
    f32 own_radius_sq;
    f32 sphere_a_pos[3];
    f32 sphere_a_radius;
    f32 sphere_b_radius;
    f32 sphere_b_pos[3];
    f32 sphere_b_limit;
    PlayerState *other;

    func_8009E154(player, 0, own_pos);
    own_radius = func_8009E138(player, 0);
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (i != player_index) {
            other = character_getPlayerStateBounded(i);

            if (other != NULL) {
                own_radius_sq = own_radius * own_radius;
                func_8009E154(other, 2, sphere_a_pos);
                func_8009E154(other, 1, sphere_b_pos);
                sphere_a_radius = func_8009E138(other, 2);
                sphere_b_radius = func_8009E138(other, 1);
                sphere_b_limit = sphere_b_radius * sphere_b_radius + own_radius_sq;
                if (ml_vec3f_distance_sq(own_pos, sphere_a_pos) <
                        sphere_a_radius * sphere_a_radius + own_radius_sq ||
                    ml_vec3f_distance_sq(own_pos, sphere_b_pos) < sphere_b_limit)
                    func_800F7C58(i, 0x6D, player_index);
            }
        }
    }
}

s32 func_80803CD4_bsfirstp(PlayerState *player, s32 unk_0, s32 unk_1, s32 damage, f32 *direction)
{
    BsFirstP *state;
    f32 rumble;
    int notify;
    s32 result;
    state = player->stateMem;
    if (bs_stateHasFlag(player, bs_getCurrentState(player), 4))
        return 0;
    if (func_8009BD44(player) == 3)
        return 0;
    if (_gcstatusDll_entrypoint_20() == 1) {
        if (_gcstatusDll_entrypoint_14() == 5) {
            if (_gcstatusDll_entrypoint_15() == player->unk184) {
                damage = 0;
                notify = 1;
                result = 1;
            } else if (damage) {
                notify = 1;
                result = 2;
            }

            else {
                notify = 0;
                result = 1;
            }
        } else {
            damage = 0;
            notify = 1;
            result = 1;
        }
    } else {
        player_affectCurrentHealth(player, -damage);

        if (player_getCurrentHealth(player)) {
            notify = 0;
            result = 1;
        }

        else {
            notify = 1;
            result = 2;
        }
    }
    if (notify)
        event_sendToActorsOfType(PROP_2C4_FPS_GAME, EVENT_70_MULTIPLAYER_KILL, (player->unk184 << 4) | unk_1);
    rumble = ml_map_f(damage, 0.0f, 8.0f, 0.8f, 1.4f);
    _bamotor_entrypoint_0(player, rumble, 0.25f);
    state->unkEC = unk_0;
    state->unkF0 = unk_1;
    state->unkF4 = damage;
    ml_vec3f_copy(state->unkF8, direction);
    return result;
}

void func_80803E84_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    AnimCtrl *anim_ctrl;
    FirstPersonAnim *first_anim;
    FirstPersonAnim *second_anim;

    state = player->stateMem;
    anim_ctrl = baanim_getAnimCtrlPtr(player);
    func_80807BB8_bsfirstp(player);
    func_808026AC_bsfirstp(player, &first_anim, &second_anim);
    func_80800424_bsfirstp(player, first_anim->anim, first_anim->duration);
    baanim_playForDuration_onceSmooth(player, second_anim->anim, second_anim->duration);
    anctrl_setSubrange(anim_ctrl, 0.0f, 0.43f);
    if (func_80802A40_bsfirstp(player, 0xA) == 0) {
        func_8009D89C(player, 1.0f);
    }
    _bainvisible_entrypoint_7(player, 3, 1.0, 1.0, 0.5);
    func_80808F38_bsfirstp(player);
    state->unk4 = 0;
    func_8009BDAC(player, 1.25f);
}

void func_80803F6C_bsfirstp(PlayerState* self)
{
    func_808090D8_bsfirstp(self);
    func_80807C8C_bsfirstp(self);
}
void func_80803F94_bsfirstp(PlayerState *player)
{
    BsFirstP *state = player->stateMem;
    s32 next_state = 0;
    AnimCtrl *anim_ctrl;

    func_80807D48_bsfirstp(player);
    func_80804848_bsfirstp(player, state->unkC);
    func_80801928_bsfirstp(player);
    func_80801DC0_bsfirstp(player);
    __bsfirstp_sendAPressed(player);
    func_80802F20_bsfirstp(player);
    func_80809198_bsfirstp(player);
    switch (state->unk4) {
        case 0:
            if (func_8008DF8C(player, 0x5A)) {
                anim_ctrl = baanim_getAnimCtrlPtr(player);
                anctrl_setSubrange(anim_ctrl, 0.0f, 1.0f);
                anctrl_setPlaybackType(anim_ctrl, 1);
                state->unk4 = 1;
            }

            break;

        case 1:
            if (player_isStable(player)) {
                state->unk4 = 2;
                func_800F7F98(player->unk184, 0);
            }

            break;
        case 2:
            func_80809D24_bsfirstp(player);
            func_8080682C_bsfirstp(player);
            func_808099B4_bsfirstp(player);
            next_state = func_808094F4_bsfirstp(player);
            if (next_state == 0xCA && !baanim_isStopped(player))
                next_state = 0;
    }
    bs_setState(player, next_state);
}

BsScript bsfirstp_entrypoint_15(s32 index)
{
    return D_8080B4D0_bsfirstp[index];
}

void func_80804104_bsfirstp(PlayerState *player, FirstPersonAnim *first_anim, FirstPersonAnim *second_anim)
{
    if (first_anim->anim) func_80800424_bsfirstp(player, first_anim->anim, first_anim->duration);
    baanim_playForDuration_onceSmooth(player, second_anim->anim, second_anim->duration);
    func_800FC660(11);
    if (!func_80802A40_bsfirstp(player, 11)) func_8009D89C(player, 1.0f);
    _bainvisible_entrypoint_3(player);
    baphysics_set_target_horizontal_velocity(player, 0.0f);
    player->unk15C.word = 0;
    func_80808F38_bsfirstp(player);
    if (!game_isMultiplayer()) _basudie_entrypoint_1(player);
    if (!func_800EA068(8)) func_800F7E64(player->unk184, TRANSFORM_1_BK);
}

void func_808041D0_bsfirstp(PlayerState *player)
{
    FirstPersonAnim *first_anim;
    FirstPersonAnim *second_anim;
    func_80807BB8_bsfirstp(player);
    func_80802700_bsfirstp(player, &first_anim, &second_anim);
    func_80804104_bsfirstp(player, first_anim, second_anim);
}

void func_80804210_bsfirstp(PlayerState* self)
{
    func_808090D8_bsfirstp(self);
    func_80807C8C_bsfirstp(self);
}
void func_80804238_bsfirstp(PlayerState *player)
{
    s32 phase;

    phase = player->unk15C.word;
    switch (phase) {
        case 0:
            if (anctrl_isStopped(baanim_getAnimCtrlPtr(player)) != 0) {
                _batimer_set(player, 0, 3.0f);
                func_800A38F0(player, 0, 1);
                player->unk15C.word = 1;
            }

            break;

        case 1:
            if (_batimer_decrement(player, 0) != 0) {
                if (game_isMultiplayer() != 0) {
                    event_sendToActorsOfType(PROP_2C4_FPS_GAME, EVENT_71_MULTIPLAYER_RESPAWN, player->unk184);
                } else {
                    _basudie_entrypoint_0(player);
                }
                player->unk15C.word = 2;
            }

            break;
    }
    func_80809198_bsfirstp(player);
    func_80807D48_bsfirstp(player);
    func_80809250_bsfirstp(player);
}

BsScript bsfirstp_entrypoint_16(s32 index)
{
    return D_8080B4E0_bsfirstp[index];
}

void func_8080432C_bsfirstp(PlayerState *player)
{
    FirstPersonAnim *first_anim;
    FirstPersonAnim *second_anim;
    func_80807BB8_bsfirstp(player);
    func_80802754_bsfirstp(player, &first_anim, &second_anim);
    func_80804104_bsfirstp(player, first_anim, second_anim);
}

void func_8080436C_bsfirstp(PlayerState* self)
{
    func_808090D8_bsfirstp(self);
    func_80807C8C_bsfirstp(self);
}
void func_80804394_bsfirstp(PlayerState *player)
{
    s32 phase;

    phase = player->unk15C.word;
    switch (phase) {
        case 0:
            if (anctrl_isStopped(baanim_getAnimCtrlPtr(player)) != 0) {
                _batimer_set(player, 0, 3.0f);
                func_800A38F0(player, 0, 1);
                player->unk15C.word = 1;
            }

            break;

        case 1:
            if (_batimer_decrement(player, 0) != 0) {
                if (game_isMultiplayer() != 0) {
                    event_sendToActorsOfType(PROP_2C4_FPS_GAME, EVENT_71_MULTIPLAYER_RESPAWN, player->unk184);
                } else {
                    _basudie_entrypoint_0(player);
                }
                player->unk15C.word = 2;
            }
    }
    func_80809198_bsfirstp(player);
    func_80809250_bsfirstp(player);
    func_80807D48_bsfirstp(player);
}

BsScript bsfirstp_entrypoint_17(s32 index)
{
    return D_8080B4F0_bsfirstp[index];
}

// Eases a strafe axis toward -1, 0 or 1 depending on which keys are held.
void func_80804488_bsfirstp(PlayerState *player, s32 key_neg, s32 key_pos, f32 *axis)
{
    s32 held;
    f32 target;
    f32 step;

    held = bakey_held(player, key_neg) ? 1 : 0;
    held += bakey_held(player, key_pos) ? 2 : 0;
    switch (held) {
        case 0:
        case 3:
            target = 0.0f;
            break;
        case 1:
            target = -1.0f;
            break;
        case 2:
            target = 1.0f;
            break;
    }
    if (target == -axis[1])
        step = 0.667f;
    else if (target == 0.0f)
        step = 0.5f;
    else
        step = 0.333f;
    if (mlAbsF(target - axis[0]) < step) {
        axis[0] = target;
        axis[1] = target;
    } else if (axis[0] < target)
        axis[0] += step;
    else
        axis[0] -= step;
}

void func_808045FC_bsfirstp(FirstPersonTrend *trend, f32 value)
{
    f32 unk_0;
    f32 unk_1;
    f32 unk_2;

    switch (trend->unkC) {
        case -1:
            if (value < trend->unk0) {
                trend->unk14 = value;
            }

            if (value == trend->unk0 && value == 0.0f) {
                trend->unkC = 0;
            }

            if (value > trend->unk0 &&
                value > trend->unk10) {
                trend->unk18 = value;
                trend->unkC = 1;
            }

            break;

        case 0:
            if (value < 0.0f) {
                trend->unkC = -1;
                trend->unk14 = value;
                trend->unk18 = 0.0f;
            } else if (value > 0.0f) {
                trend->unkC = 1;
                trend->unk14 = 0.0f;
                trend->unk18 = value;
            }
            break;
        case 1:
            if (value > trend->unk0) {
                trend->unk18 = value;
            }
            if (value == trend->unk0 && value == 0.0f) {
                trend->unkC = 0;
            }
            if (value < trend->unk0 &&
                value < trend->unk10) {
                trend->unk14 = value;
                trend->unkC = -1;
            }
    }
    trend->unk10 = trend->unk0;
    trend->unk0 = value;
    trend->unk8 = trend->unk18 - trend->unk14;
    unk_0 = func_800F2108(value);
    unk_1 = value * unk_0 + 1.0f;
    unk_2 = unk_1 * unk_1;
    trend->unk4 = (unk_1 * unk_2 - 1.0f) * (unk_0 / 7.0f);
}

void func_808047EC_bsfirstp(PlayerState *player)
    {
        BsFirstP *state_mem;

        state_mem = player->stateMem;
        bzero(&state_mem->unk12C, sizeof(FirstPersonStick));
        bzero(&state_mem->unk164, sizeof(FirstPersonStick));
        func_80804848_bsfirstp(player, state_mem->unkC);
    }

void func_8080483C_bsfirstp(PlayerState *player, s32 value)
    {
        BsFirstP *state_mem = player->stateMem;
        state_mem->unk118 = value;
    }

void func_80804848_bsfirstp(PlayerState *player, s32 mode)
{
        BsFirstP *state_mem;
        f32 unk_0;
        f32 unk_1;
        f32 unk_2;
        state_mem = player->stateMem;
        func_80804488_bsfirstp(player, 10, 13, state_mem->unk11C);
        func_80804488_bsfirstp(player, 11, 12, state_mem->unk124);
        switch (mode) {
            case -1:
                func_808045FC_bsfirstp(&state_mem->unk12C.x, 0.0f);
                func_808045FC_bsfirstp(&state_mem->unk12C.y, 0.0f);
                func_808045FC_bsfirstp(&state_mem->unk164.x, 0.0f);
                func_808045FC_bsfirstp(&state_mem->unk164.y, 0.0f);
                break;
            case 0:
                if (state_mem->unk118)
                    unk_0 = 0.0f;
                else
                    unk_0 = bastick_getY(player);
                if (state_mem->unk118)
                    unk_1 = bastick_getY(player);
                else
                    unk_1 = state_mem->unk124[0];
                func_808045FC_bsfirstp(&state_mem->unk12C.x, state_mem->unk11C[0]);
                func_808045FC_bsfirstp(&state_mem->unk12C.y, unk_0);
                func_808045FC_bsfirstp(&state_mem->unk164.x, bastick_getX(player));
                func_808045FC_bsfirstp(&state_mem->unk164.y, unk_1);
                break;
            case 1:
                if (state_mem->unk118)
                    unk_2 = 0.0f;
                else
                    unk_2 = state_mem->unk124[0];
                func_808045FC_bsfirstp(&state_mem->unk12C.x, state_mem->unk11C[0]);
                func_808045FC_bsfirstp(&state_mem->unk12C.y, unk_2);
                func_808045FC_bsfirstp(&state_mem->unk164.x, bastick_getX(player));
                func_808045FC_bsfirstp(&state_mem->unk164.y, bastick_getY(player));
        }
    }

void bsfirstp_entrypoint_18(PlayerState *param_0, s32 param_1)
    {
        PlayerState *player;
        player = character_getPlayerState(param_1);
        bs_setState(player, BS_STATE_C8_FP_ENTER_SLOW);
        player->unk15C.word = 1;
    }

void func_80804A34_bsfirstp(s32 arg0)
{
}
// func_80804A3C_bsfirstp
void __bsfirstp_notifyEntered(PlayerState *player)
    {
        event_sendToAllActors(EVENT_77_PLAYER_ENTERED_FIRST_PERSON, player->unk184);
    }

void func_80804A64_bsfirstp(PlayerState *player)
{
    s32 transition;

    transition = 1;
    if (bs_getInterruptType(player) == 0x62) {
        if (!func_800A3404(player)) {
            func_80807EEC_bsfirstp(player);

            if (bs_getCurrentState(player) == BS_STATE_C8_FP_ENTER_SLOW) {
                func_80800888_bsfirstp(player, 1);
            } else {

                func_80800888_bsfirstp(player, 0);
            }
            transition = 2;
        }
    } else {
        bsfirstp_entrypoint_26(player);
        return;
    }
    bs_setInterruptResponse(player, transition);
}

void func_80804B10_bsfirstp(PlayerState *player)
{
    func_80807BB8_bsfirstp(player);
    player_setTransformation(player, TRANSFORM_9_FIRST_PERSON);
    func_80807DD4_bsfirstp(player);
    func_800936E8(player, 0);
    baanim_playForDuration_onceSmooth(player, ASSET_30C_ANIM_BSFIRSTP_ENTER, 2.0f);
    func_808003B4_bsfirstp(player, ASSET_310_ANIM_BSFIRSTP_ENTER_KAZOOIE, 2.0f);
    func_80804A34_bsfirstp(1);
    player->unk15C.word = 0;
}

void func_80804B84_bsfirstp(PlayerState* self)
{
    func_80807C8C_bsfirstp(self);
}
void func_80804BA4_bsfirstp(PlayerState *player)
{
    func_80807D48_bsfirstp(player);
    func_80809D24_bsfirstp(player);
    if (!func_800A3404(player)) {
        if (baanim_isAt(player, 0.1081f))
            func_800936E8(player, 1);
        if (baanim_isAt(player, 0.25f))
            func_8009DE38(player, 0x4000 + SFX_42E_KAZOOIE_AUW, 1.117f);
        if (player->unk15C.word == 0 && baanim_isAt(player, 0.4f))
            func_80801A34_bsfirstp(player);
        if (baanim_isAt(player, 0.5f))
            func_8009DB04(player, 0x4000 + SFX_639_FIRST_PERSON_ENTER_1, 1.0f, 20000);
        if (baanim_isAt(player, 0.61f))
            func_8009DB04(player, 0x4000 + SFX_63A_FIRST_PERSON_ENTER_2, 1.0f, 20000);
        if (player->unk15C.word == 1) {
            if (baanim_isStopped(player)) {
                __bsfirstp_notifyEntered(player);
                player->unk15C.word = 2;
            }
            func_80801928_bsfirstp(player);
        }
    } else {
        func_80801928_bsfirstp(player);
        if (!func_808008B0_bsfirstp(player)) {
            bs_setState(player, BS_STATE_CA_FP_IDLE);
            __bsfirstp_notifyEntered(player);
        }
    }
}

BsScript bsfirstp_entrypoint_19(s32 index)
{
    return D_8080B500_bsfirstp[index];
}

void func_80804D18_bsfirstp(PlayerState *player)
{
    func_80807BB8_bsfirstp(player);
    func_80807DD4_bsfirstp(player);
    baanim_playForDuration_loopStartingAt(player, ASSET_30D_ANIM_BSFIRSTP_THIRDPERSON_IDLE, 2.0f, 0.503600001f);
    func_808002CC_bsfirstp(player, ASSET_311_ANIM_BSFIRSTP_THIRDPERSON_IDLE_KAZOOIE, 2.0f, 0.503600001f);
    func_80801A34_bsfirstp(player);
}

void func_80804D80_bsfirstp(PlayerState* self)
{
    func_80807C8C_bsfirstp(self);
}
void func_80804DA0_bsfirstp(PlayerState *player)
{
    func_80807D48_bsfirstp(player);
    func_80809D24_bsfirstp(player);
    if (func_800A3404(player)) {
        func_80801928_bsfirstp(player);
        if (!func_808008B0_bsfirstp(player)) {
            bs_setState(player, BS_STATE_CA_FP_IDLE);
            __bsfirstp_notifyEntered(player);
        }
    }
}

BsScript bsfirstp_entrypoint_20(s32 index)
{
    return D_8080B510_bsfirstp[index];
}

void func_80804E1C_bsfirstp(PlayerState *player)
{
    if (func_800A3404(player) || _glcutDll_entrypoint_1()) {
        func_80807BB8_bsfirstp(player);
        func_80807F5C_bsfirstp(player);
    } else {
        func_80807BB8_bsfirstp(player);
        func_80807DD4_bsfirstp(player);
        baanim_playForDuration_loopStartingAt(player, ASSET_30D_ANIM_BSFIRSTP_THIRDPERSON_IDLE, 2.0f, 0.503600001f);
        func_808002CC_bsfirstp(player, ASSET_311_ANIM_BSFIRSTP_THIRDPERSON_IDLE_KAZOOIE, 2.0f, 0.503600001f);
    }
}

void func_80804EB4_bsfirstp(PlayerState* self)
{
    func_80807C8C_bsfirstp(self);
}
void func_80804ED4_bsfirstp(PlayerState *player)
{
    s32 next_state;
    func_80807D48_bsfirstp(player);
    next_state = func_800EA068(8) ? 0xCB : 0xC9;
    bs_setState(player, next_state);
}

BsScript bsfirstp_entrypoint_21(s32 index)
{
    return D_8080B520_bsfirstp[index];
}

void func_80804F28_bsfirstp(PlayerState *player)
{
    func_80807BB8_bsfirstp(player);
    baanim_playForDuration_onceSmoothStartingAt(player, ASSET_30C_ANIM_BSFIRSTP_ENTER, 2.0f, 0.375f);
    func_8008B188(baanim_getAnimCtrlPtr(player), 0);
    func_80800340_bsfirstp(player, ASSET_310_ANIM_BSFIRSTP_ENTER_KAZOOIE, 2.0f, 0.375f);
    func_8008B188(func_8008D04C(player), 0);
    func_80804A34_bsfirstp(0);
    func_808061AC_bsfirstp(player, 0);
}

void func_80804FB4_bsfirstp(PlayerState* self)
{
    func_80807C8C_bsfirstp(self);
}
void func_80804FD4_bsfirstp(PlayerState *player)
{

    func_80807D48_bsfirstp(player);
    if (baanim_isAt(player, 0.3f) != 0) {
        func_8009DBF0(player, 0x4000 + SFX_5A5_KAZOOIE_JUMP, 1.0f);
    }
    if (baanim_isStopped(player) != 0) {
        player_setTransformation(player, TRANSFORM_1_BK);
        bs_setState(player, BS_STATE_1_IDLE);
    }
}

BsScript bsfirstp_entrypoint_22(s32 index)
{
    return D_8080B530_bsfirstp[index];
}

void func_80805058_bsfirstp(PlayerState *player)
{
    _bsdrone_entrypoint_0(player);
    func_80807BB8_bsfirstp(player);
    baanim_playForDuration_loopStartingAt(player, ASSET_30D_ANIM_BSFIRSTP_THIRDPERSON_IDLE, 2.0f, 0.503600001f);
    func_808002CC_bsfirstp(player, ASSET_311_ANIM_BSFIRSTP_THIRDPERSON_IDLE_KAZOOIE, 2.0f, 0.503600001f);
}

void func_808050B0_bsfirstp(PlayerState* self)
{
    _bsdrone_entrypoint_2(self);
    func_80807C8C_bsfirstp(self);
}
void func_808050D8_bsfirstp(PlayerState* self)
{
    _bsdrone_entrypoint_1(self);
    func_80807D48_bsfirstp(self);
    func_80809D24_bsfirstp(self);
}

BsScript bsfirstp_entrypoint_23(s32 index)
{
    return D_8080B540_bsfirstp[index];
}

void func_8080511C_bsfirstp(PlayerState *player)
{
    _bsdrone_entrypoint_0(player);
    func_80807BB8_bsfirstp(player);
    if (func_800A3404(player) != 0) {
        func_80807F24_bsfirstp(player);
    }
    baanim_playForDuration_loop(player, ASSET_30E_ANIM_BSFIRSTP_THIRDPERSON_WALK, 1.5f);
    func_8008C990(player, 0.5f);
    func_80800488_bsfirstp(player, ASSET_312_ANIM_BSFIRSTP_THIRDPERSON_WALK_KAZOOIE, 1.5f);
    func_80800264_bsfirstp(player, 0.5f);
}

void func_8080519C_bsfirstp(PlayerState* self)
{
    _bsdrone_entrypoint_2(self);
    func_80807C8C_bsfirstp(self);
}
void func_808051C4_bsfirstp(PlayerState* self)
{
    _bsdrone_entrypoint_1(self);
    func_80807D48_bsfirstp(self);
    func_80809D24_bsfirstp(self);
}

BsScript bsfirstp_entrypoint_24(s32 index)
{
    return D_8080B550_bsfirstp[index];
}

// First-person mover (called by baphysics): walk/strafe velocity, braking, walk-cycle anim choice.
void bsfirstp_entrypoint_25(PlayerState *player, f32 speed)
{
    s32 pad0;
    void *unk_0;
    f32 speed_ratio;
    // Matching: extra temporary for the constant.
    float one;
    speed_ratio = mlAbsF(speed) * 0.003333333414f;
    one = 1.0f;
    if (speed_ratio > one) {
        speed_ratio = one;
    }
    anctrl_setDuration(baanim_getAnimCtrlPtr(player), (speed_ratio * (0.75f - one)) + one);
    anctrl_setDuration(func_8008D04C(player), (speed_ratio * (0.75f - one)) + one);
}

void func_808052A4_bsfirstp(f32 *param_0, f32 *param_1)
{
    f32 half;
    half = (*param_0) / 2;
    *param_0 = (*param_1) + half;
    *param_1 = half;
}

// Moves *value toward target at rate for the given time; returns the distance covered.
f32 func_808052C8_bsfirstp(f32 *value, f32 target, f32 rate, f32 time)
{
    f32 prev;
    f32 step_time;
    f32 end_value;
    f32 integral;

    integral = 0.0f;
    if (time != 0.0f) {
        if (target != (*value)) {
            if (target < (*value))
                rate = -rate;
            step_time = (target - (*value)) / rate;
            if (step_time <= time)
                end_value = target;
            else {
                step_time = time;
                end_value = (*value) + rate * time;
            }
            prev = *value;
            *value = end_value;
            integral += ((prev + end_value) * 0.5f) * step_time;
            time -= step_time;
        }
        integral += *value * time;
    }
    return integral;
}

void func_80805380_bsfirstp(f32 *angle, f32 target, f32 max_speed, f32 gain)
{
    s32 steps;
    f32 delta;
    f32 speed;
    steps = time_getDeltaReal_frames();
    while (steps != 0) {
        delta = ml_absNormalizeAngle_f(target - *angle);
        speed = delta * gain;
        if (speed != 0.0f) {
            if (speed < 0.0f)
                speed = ml_clamp_f(speed, -max_speed, -3.0f);
            else
                speed = ml_clamp_f(speed, 3.0f, max_speed);
        }
        *angle += func_800F212C(speed * (1.0f / 60.0f), delta);
        steps--;
    }
    *angle = ml_absNormalizeAngle_f(*angle);
}

f32 func_8080549C_bsfirstp(f32 *pos, f32 vel, f32 dist, f32 *time, f32 dt)
{
    f32 t;
    f32 d;
    f32 u;
    f32 p;
    f32 a;
    f32 h;
    f32 scale;
    f32 b;
    f32 r;

    scale = dt * 0.6366198063f;
    t = *time / scale;
    if (0.0f < *pos) {
        d = dist;
    } else {
        d = -dist;
    }
    u = vel / d;
    p = *pos / d;
    if (u < 0) {
        u = 0;
    }
    a = ml_asinf(1.0f - p);
    b = ml_asinf(1.0f - u);
    if (t < b - a) {
        b = a + t;
    }
    t -= b - a;
    if (t < 9.999999975e-07f) {
        t = 0.0f;
    }
    r = (b + ml_cosf_rad(b)) - (ml_cos_rad(a) + a);
    if (r < 9.999999975e-07f) {
        r = 0.0f;
    }
    h = 1.0f - func_800137C4(r);
    if (h < u + 9.999999975e-07f) {
        h = u;
    }
    *time = scale * t;
    *pos = d * h;
    r = scale * d * r;
    return r;
}

f32 func_80805644_bsfirstp(f32 *pos, f32 vel, f32 dist, f32 *time, f32 dt)
{
    f32 scale;
    f32 t;
    f32 a;
    f32 b;
    f32 limit;
    f32 u;
    f32 result;
    f32 h;
    f32 r;

    scale = dt * 0.6366198063f;
    t = time[0] / scale;
    h = pos[0] / dist;
    a = ml_acosf(1.0f - h);
    u = vel / dist;
    b = ml_acosf(1.0f - u);
    h = b;
    if (t < (b - a)) {
        h = a + t;
    }
    t = t - (h - a);
    if (t < 9.999999975e-07f) {
        t = 0.0f;
    }
    r = (h - ml_sin2f_rad(h)) - (a - ml_sin_rad(a));
    if (r < 9.999999975e-07f) {
        r = 0.0f;
    }
    h = 1.0f - (func_80013788(r));
    limit = u - 9.999999975e-07f;
    if (limit < h) {
        h = u;
    }
    time[0] = scale * t;
    pos[0] = dist * h;
    result = (scale * dist) * r;
    return result;
}

f32 func_808057C8_bsfirstp(f32 *pos, f32 vel, f32 dist, f32 time, f32 dt)
{
    f32 result;
    f32 sign;
    f32 signed_pos;
    f32 unk_0;

    result = 0.0f;
    if (*pos * (vel - *pos) < 0.0f) {
        result = func_8080549C_bsfirstp(pos, vel, dist, &time, dt);
    }
    if (time != 0.0f) {
        if (vel >= 0.0f) {
            sign = 1.0f;
        } else {
            sign = -1.0f;
        }
        signed_pos = *pos * sign;
        if (signed_pos < vel * sign) {
            result += sign * func_80805644_bsfirstp(&signed_pos, vel * sign, dist,
                                                        &time, dt);
            *pos = sign * signed_pos;
        }
    }
    result += *pos * time;
    return result;
}

void func_808058F0_bsfirstp(PlayerState *player)
{
    s32 next_state;
    s32 state;
    s32 transition;
    next_state = 0;
    state = bs_getInterruptType(player);
    transition = 1;
    if (state == 0x83) {
        transition = 2;
        next_state = 0xCA;
        func_8009BDAC(player, 1.5f);
        func_80807D70_bsfirstp(player);
        func_80801A5C_bsfirstp(player);
        func_8009337C(player, 0);
        func_800936E8(player, 1);
        func_80093370(player, 1);
    }
    bs_setInterruptResponse(player, transition);
    bs_setState(player, next_state);
}

void bsfirstp_entrypoint_26(PlayerState *player)
{
    s32 next_state;
    s32 state;
    s32 transition;
    f32 local_vec[3];
    f32 speed;
    f32 egg_pos[3];
    s32 egg_value;
    s32 egg_mode;
    s32 egg_type;
    s32 primary_state;
    s32 secondary_state;
    f32 temp_vec[3];
    s32 value_6d;
    s32 value[3];
    s32 value_2;
    f32 temp_vec_2[3];
    f32 temp_vec_3[4];
    f32 temp_vec_4[6];
    f32 temp_vec_5[6];
    f32 temp_vec_6[8];
    s32 result;

    next_state = 0;
    state = bs_getInterruptType(player);
    transition = 1;

    switch (state) {
        default:
            func_80099B94(player);
            return;

        case 0x99:
            func_808019EC_bsfirstp(player);
            break;

        case 0x4C:
            func_80099A7C(player, local_vec);
            _baduo_entrypoint_14(player, local_vec);

            next_state = 0xD7;
            transition = 2;
            break;

        case 0x4F:
            transition = 2;
            break;

        case 0x61:
            switch (func_80099A58(player)) {
                case 0:
                    next_state = 0xCC;
                    break;

                case 1:
                    func_800A3544(player, 0);
                    next_state = 0xC8;
                    break;

                case 2:
                    next_state = 0xC9;
            }

            func_800F7E64(player->unk184, TRANSFORM_9_FIRST_PERSON);

            transition = 2;
            break;

        case 0x73:
            func_80807EEC_bsfirstp(player);
            func_80801A5C_bsfirstp(player);
            transition = 2;
            break;

        case 0x62:
            if (func_800A3404(player) == 0) {
                func_80807EEC_bsfirstp(player);
                transition = 2;
            }
            break;

        case 0x63:
            if (func_800A3404(player) != 0) {
                func_80807F24_bsfirstp(player);
                transition = 2;
            }
            break;

        case 0x72:
            if (bs_getCurrentState(player) == BS_STATE_D2_BEAK_BAYONET) {
                func_80808678_bsfirstp(player, func_80099A4C(player));
                transition = 2;
            }
            break;

        case 0x5F:
            speed = func_80099A34(player);
            func_80802BE8_bsfirstp(player, speed);

            transition = 2;
            break;

        case 0x47:
            egg_value = _suegg_entrypoint_6(func_80099A4C(player), egg_pos, &egg_type);

            egg_mode = _gcegg_entrypoint_7(egg_type);

            switch (egg_type) {
                case 6:
                    egg_mode = 0;
                case 4:
                case 5:
                    primary_state = 0xDA;
                    secondary_state = 0xDC;
                    break;
                default:
                    primary_state = 0xDA;
                    secondary_state = 0xDB;
                    break;

                case 3:
                    if (bs_getCurrentState(player) != BS_STATE_D9_FP_FROZEN) {
                        primary_state = 0xD9;
                        secondary_state = 0;
                    } else {
                        func_80803760_bsfirstp(player);
                        primary_state = 0;
                        secondary_state = 0;
                    }
            }

            result = func_80803CD4_bsfirstp(player, state, egg_value, egg_mode, egg_pos);

            switch (result) {
                case 0:
                    break;
                case 2:
                    next_state = secondary_state;
                    transition = 2;
                    break;
                case 1:
                    next_state = primary_state;

                    if (egg_type == 6) {
                        _badeathmatch_entrypoint_5(player, 6, 1);
                        _sueggmisc_entrypoint_2(egg_pos, 6);
                    }

                    transition = 2;
            }
            break;

        case 0x6D:
            value_6d = func_80099A58(player);
            character_getCoords(value_6d, temp_vec);

            result = func_80803CD4_bsfirstp(player, state, value_6d, 1, temp_vec);

            switch (result) {
                case 1:
                    next_state = 0xDA;
                    transition = 2;
                    break;
                case 2:
                    next_state = 0xDB;
                    transition = 2;
            }
            break;

        case 0x4E:
            value[0] = func_80099A70(player);
            value_2 = func_80099A58(player);
            func_80099A7C(player, temp_vec_2);

            result = func_80803CD4_bsfirstp(player, state, value[0], value_2, temp_vec_2);

            switch (result) {
                case 1:
                    next_state = 0xDA;
                    transition = 2;
                    break;
                case 2:
                    next_state = 0xDC;
                    transition = 2;
            }
            break;

        case 0x20:
            func_80099A7C(player, temp_vec_3);

            result = func_80803CD4_bsfirstp(player, state, -1, 1, temp_vec_3);

            switch (result) {
                case 1:
                    next_state = 0xDA;
                    transition = 2;
                    break;
                case 2:
                    next_state = 0xDB;
                    transition = 2;
            }
            break;

        case 0x51:
            player_getPrevCoords(player, temp_vec_4);

            result = func_80803CD4_bsfirstp(player, state, -1, 1, temp_vec_4);

            switch (result) {
                case 1:
                    next_state = 0xDA;
                    transition = 2;
                    break;
                case 2:
                    next_state = 0xDC;
                    transition = 2;
            }
            break;

        case 0x45:
            ml_vec3f_clear(temp_vec_5);

            result = func_80803CD4_bsfirstp(player, state, -1, 8, temp_vec_5);

            if (result != 0) {
                next_state = 0xDB;
                transition = 2;
            }
            break;

        case 0x21:
        case 0x24:
            ml_vec3f_clear(temp_vec_6);

            result = func_80803CD4_bsfirstp(player, state, -1, 1, temp_vec_6);

            switch (result) {
                case 1:
                    next_state = 0xDA;
                    transition = 2;
                    break;
                case 2:
                    next_state = 0xDB;
                    transition = 2;
            }
    }

    bs_setInterruptResponse(player, transition);
    bs_setState(player, next_state);
}

void func_80805F48_bsfirstp(PlayerState* self)
{
    func_808061AC_bsfirstp(self,0);
}

void func_80805F68_bsfirstp(PlayerState* self)
{
    baphysics_init(self);
}

void bsfirstp_entrypoint_27(PlayerState *player)
{
    s32 mode;
    BsFirstP *state_mem;
    state_mem = player->stateMem;
    mode = state_mem->unk19C;
    switch (mode) {
        case 1:
            break;

        default:
            func_80806774_bsfirstp(player);
            break;

        case 2:
            func_8080649C_bsfirstp(player);
            break;

        case 3:
            func_80806588_bsfirstp(player);
    }

    func_80806000_bsfirstp(player);
}

void func_80806000_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    FirstPersonConfig *config;
    FirstPersonDirection *vec;
    f32 yaw_err;
    f32 length;
    f32 inv_denom;
    f32 denom;
    f32 abs_x;
    f32 unk_0;

    state_mem = player->stateMem;
    config = func_80802458_bsfirstp(player);
    vec = &state_mem->unk1B8;
    vec->unk0[0] = state_mem->unk1CC.unk8;
    vec->unk0[1] = 0.0f;
    vec->unk0[2] = baphysics_get_target_horizontal_velocity(player);
    yaw_err = -ml_absNormalizeAngle_f(baphysics_get_target_yaw(player) - yaw_get(player));
    ml_vec3f_yaw_rotate_copy(vec->unk0, vec->unk0, yaw_err);
    length = ml_vec2f_magnitude(vec->unk0);
    denom = ml_max_f(config->unk2C, length);
    inv_denom = 1.0f / denom;
    vec->unk0[0] *= inv_denom;
    vec->unk0[2] *= inv_denom;
    vec->unkC = length * inv_denom;
    abs_x = mlAbsF(vec->unk0[0]);
    unk_0 = ml_atan2_deg(abs_x, mlAbsF(vec->unk0[2]));
    if (vec->unk0[0] < 0.0f) {
        vec->unk10 = unk_0;
    } else {
        vec->unk10 = -unk_0;
    }
}

f32 func_80806130_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;

    state_mem = player->stateMem;
    return state_mem->unk1B8.unk10;
}

f32 func_8080613C_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;

    state_mem = player->stateMem;
    return state_mem->unk1B8.unkC;
}

void func_80806148_bsfirstp(PlayerState *player, f32 *param_1)
{
    BsFirstP *state_mem = player->stateMem;
    ml_vec3f_copy(param_1, state_mem->unk1B8.unk0);
}

f32 func_80806170_bsfirstp(PlayerState *player, f32 value)
{
    FirstPersonConfig *config;

    config = func_80802458_bsfirstp(player);
    value /= config->unk2C;
    return ml_clamp_abs_f(value, 1.0f);
}

// Switches the movement mode (0-3) and applies its physics settings.
void func_808061AC_bsfirstp(PlayerState *player, s32 mode)
{
    BsFirstP *state_mem;
    FirstPersonConfig *config;
    f32 unk_0;
    state_mem = player->stateMem;
    config = func_80802458_bsfirstp(player);
    switch (mode) {
        case 0:
            baphysics_set_gravity(player, config->unk20);
            func_80806774_bsfirstp(player);
            baphysics_set_type(player, BA_PHYSICS_0_NONE);
            break;
        case 1:
            baphysics_set_gravity(player, config->unk20);
            baphysics_set_type(player, 0x10);
            baphysics_set_target_horizontal_velocity(player, 0);
            break;
        case 2:
            baphysics_set_gravity(player, config->unk24);
            state_mem->unk1CC.unkC = 0.0f;
            state_mem->unk1CC.unk8 = 0.0f;
            baphysics_set_type(player, 0x10);
            break;
        case 3:
            baphysics_set_gravity(player, config->unk24);
            if (state_mem->unk19C != 3) {
                player_getCoords_Dupe(player, state_mem->unk1A0);
                ml_vec3f_copy(state_mem->unk1AC, state_mem->unk1A0);
                state_mem->unk1DC.unk0 = 0.0f;
                unk_0 = baphysics_get_horizontal_velocity(player);
                state_mem->unk1DC.unk8 =
                    -ml_cos_deg(ml_absNormalizeAngle_f(
                        (player->unkC8->unk40[0] - yaw_get(player)) -
                        90.0f)) *
                    unk_0;
                state_mem->unk1DC.unk4 = state_mem->unk12C.x.unk0 * config->unk44;
            }
            baphysics_set_type(player, 0x11);
    }
    state_mem->unk19C = mode;
}

void func_8080633C_bsfirstp(PlayerState *player, f32 scale)
{
    BsFirstP *state_mem;
    FirstPersonConfig *config;
    FirstPersonTrend *stick;
    f32 unk_0;
    f32 unk_1;
    f32 unk_2;
    f32 yaw;
    f32 velocity;

    state_mem = player->stateMem;
    config = func_80802458_bsfirstp(player);
    stick = &state_mem->unk12C.x;
    unk_1 = 1.0f - config->unk30 * mlAbsF(func_80809938_bsfirstp(player));
    unk_2 = 1.0f - config->unk40 * mlAbsF(func_80809938_bsfirstp(player));
    velocity = func_800F122C(state_mem->unk12C.y.unk0, config->unk28, config->unk2C) *
              (unk_1 * scale);
    yaw = yaw_get(player);
    baphysics_set_target_horizontal_velocity(player, velocity);
    baphysics_set_target_yaw(player, yaw);
    state_mem->unk1CC.unk0 = config->unk34 * stick->unk0;
    state_mem->unk1CC.unk0 = state_mem->unk1CC.unk0 * (unk_2 * scale);
    if (stick->unkC) {
        state_mem->unk1CC.unk4 =
            config->unk38 * ((1.0f < stick->unk8) ? stick->unk8 : 1.0f);
    } else {
        state_mem->unk1CC.unk4 = config->unk3C;
    }
}

void func_8080649C_bsfirstp(PlayerState *player)
{
    BsFirstP *data;
    FirstPersonMovementStep *step;
    f32 unk_0;
    f32 unk_1;
    f32 step_dt;
    f32 extra_dt;
    f32 yaw;
    f32 offset[3];
    f32 pos[3];

    data = player->stateMem;
    step = &data->unk1CC;
    step_dt = 1.0f / 30.0f;
    extra_dt = func_800D9004() - step_dt;
    unk_0 =
        func_808052C8_bsfirstp(&step->unk8, step->unk0, step->unk4, step_dt);
    unk_1 =
        func_808052C8_bsfirstp(&step->unk8, step->unk0, step->unk4, extra_dt);
    func_808052A4_bsfirstp(&unk_1, &step->unkC);
    yaw = yaw_get(player) - 90.0f;
    func_800EFCD8(offset, yaw, unk_0 + unk_1);
    offset[1] = 0.0f;
    baphysics_get_target_coords(player, pos);
    ml_vec3f_add(pos, offset);
    baphysics_set_target_coords(player, pos);
}

void func_80806588_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    FirstPersonConfig *config;
    f32 yaw;
    f32 speed;
    f32 dt;
    f32 *pos;
    f32 *velocity;
    f32 *delta;
    f32 *orbit;
    FirstPersonSpring *spring;
    f32 unk_0;
    f32 unk_1;
    f32 swing;

    state_mem = player->stateMem;
    orbit = state_mem->unk1AC;
    spring = &state_mem->unk1DC;
    config = func_80802458_bsfirstp(player);
    dt = func_800D9004();
    pos = player->unkC8->unk4;
    delta = player->unkC8->unk28;
    velocity = player->unkC8->unk10;
    ml_vec3f_add(state_mem->unk1A0, pos);
    ml_vec3f_subtract(state_mem->unk1A0, orbit);
    spring->unk4 = state_mem->unk12C.x.unk0 * config->unk44;
    spring->unk0 += func_800FF060(spring->unk4 - spring->unk0, &spring->unk8, config->unk4C,
                                   config->unk50, config->unk48, dt);
    swing = spring->unk0;
    yaw = yaw_get(player);
    speed = (6.283185f * swing);
    speed *= (state_mem->unk24C * 0.0027777778f);
    unk_0 = ml_cosf_deg(yaw);
    unk_1 = ml_cachedSinf();
    state_mem->unk1AC[0] = state_mem->unk1A0[0] - swing * unk_0;
    state_mem->unk1AC[1] = pos[1];
    state_mem->unk1AC[2] = state_mem->unk1A0[2] + swing * unk_1;
    ml_getdiff_vec3f(delta, orbit, pos);
    ml_vec3f_copy(pos, orbit);
    ml_getScaledVec3f(velocity, delta, 1.0f / dt);
    if (30.0f < mlAbsF(spring->unk8)) {
        speed = ml_vec2f_magnitude(velocity);
        yaw = func_80013B70(velocity[0], velocity[2], speed);
    }
    baphysics_set_target_horizontal_velocity(player, speed);
    baphysics_set_target_yaw(player, yaw);
}

void func_80806774_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;

    state_mem = player->stateMem;
    func_8009B7C0(player);
    state_mem->unk1CC.unkC = 0.0f;
    state_mem->unk1CC.unk0 = 0.0f;
    state_mem->unk1CC.unk8 = 0.0f;
}

void func_808067B0_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    state_mem->unk20C = func_80809D94_bsfirstp(player);
    state_mem->unk210 = 0.0f;
    state_mem->unk214 = 0.0f;
}

void func_808067E8_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    state_mem = player->stateMem;
    bcopy(&func_80802458_bsfirstp(player)->unk54, &state_mem->unk1E8, sizeof(FirstPersonPitchConfig));
    func_808067B0_bsfirstp(player);
}

void func_8080682C_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    f32 pitch_delta;
    f32 min_pitch;
    f32 max_pitch;

    state_mem = player->stateMem;
    switch (state_mem->unkC) {
        case 0:
            pitch_delta = func_808068E8_bsfirstp(player);
            break;
        case 1:
            pitch_delta = func_80806928_bsfirstp(player);
            break;
    }
    state_mem->unk20C = ml_absNormalizeAngle_f(state_mem->unk20C + pitch_delta);
    min_pitch = func_80809D94_bsfirstp(player);
    min_pitch = state_mem->unk1E8.unk4 + min_pitch;
    max_pitch = state_mem->unk1E8.unk0;
    if (state_mem->unk20C < min_pitch)
        state_mem->unk20C = min_pitch;
    if (max_pitch < state_mem->unk20C)
        state_mem->unk20C = max_pitch;
}

f32 func_808068E8_bsfirstp(PlayerState *player)
{
    if (func_80809D6C_bsfirstp(player)) {
        return func_808069BC_bsfirstp(player);
    }
    return func_808069FC_bsfirstp(player);
}

f32 func_80806928_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    f32 target_pitch;

    state_mem = player->stateMem;
    if (-state_mem->unk164.y.unk4 < 0.0f)
        target_pitch = state_mem->unk1E8.unk0 * -state_mem->unk164.y.unk4;
    else
        target_pitch = -state_mem->unk1E8.unk4 * -state_mem->unk164.y.unk4;
    if (state_mem->unk10)
        target_pitch += func_80809D94_bsfirstp(player);
    state_mem->unk208 = target_pitch;
    return ml_absNormalizeAngle_f(target_pitch - state_mem->unk20C) / 12.0f;
}

f32 func_808069BC_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    f32 pitch = func_80809D94_bsfirstp(player);
    state_mem->unk208 = pitch;
    return ml_absNormalizeAngle_f(pitch - state_mem->unk20C) / 6.0f;
}

f32 func_808069FC_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    f32 unk_0;
    f32 unk_1;
    FirstPersonTrend *stick;

    state_mem = player->stateMem;
    if (state_mem->unkA8 == 0) {
        stick = &state_mem->unk164.y;
        unk_1 = func_800F122C(-stick->unk0, 0.0f, state_mem->unk1E8.unk8);
        if (stick->unkC != 0) {
            unk_0 = state_mem->unk1E8.unk10 / (1.0f + stick->unk8);
        } else {
            unk_0 = state_mem->unk1E8.unk18;
        }
    } else {
        unk_1 = func_800F122C(-state_mem->unkC0[1], 0.0f, state_mem->unk1E8.unkC);
        if (state_mem->unkC0[1] != 0.0f) {
            unk_0 = state_mem->unk1E8.unk14;
        } else {
            unk_0 = state_mem->unk1E8.unk1C;
        }
    }
    return func_80806AD0_bsfirstp(player, unk_1, unk_0);
}

f32 func_80806AD0_bsfirstp(PlayerState *player, f32 unk_0, f32 unk_1)
{
    BsFirstP *data;
    f32 *step_state;
    f32 dt;
    f32 extra_dt;
    f32 step;
    f32 extra_step;

    data = player->stateMem;
    dt = func_800D9004();
    extra_dt = dt - 0.03333333507f;
    step_state = &data->unk210;
    step = func_808057C8_bsfirstp(step_state, unk_0, data->unk1E8.unk8, 0.03333333507f, unk_1);
    if (extra_dt != 0.0f)
        extra_step = func_808057C8_bsfirstp(step_state, unk_0, data->unk1E8.unk8, extra_dt, unk_1);
    else
        extra_step = 0.0f;
    func_808052A4_bsfirstp(&extra_step, &data->unk214);
    return step + extra_step;
}

void bsfirstp_entrypoint_28(PlayerState *player, PlayerState *other)
{
    BsFirstP *state_mem;
    BsFirstP *other_mem;
    state_mem = player->stateMem;
    other_mem = other->stateMem;
    state_mem->unk64 = other->unk184;
    other_mem->unk68 = player->unk184;
}

void func_80806BA0_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    state = player->stateMem;
    switch (func_80809540_bsfirstp(player, state->unk218)) {
        default:
        case 0:
            if (state->unk218) {
                func_80808D80_bsfirstp(player);
                state->unk218 = 0;
            }
            return;
        case 1:
            if (state->unk218 != 1)
                func_80809684_bsfirstp(player, 1);
            break;
        case 2:
            if (state->unk218 != 2)
                func_80809684_bsfirstp(player, 2);
    }
    func_80809740_bsfirstp(player);
}

void func_80806C58_bsfirstp(PlayerState *player)
{
    func_80807BB8_bsfirstp(player);
    func_800936E8(player, 0);
    func_8009337C(player, 1);
    func_8009B7C0(player);
    func_80801B64_bsfirstp(player, 2);
    func_808061AC_bsfirstp(player, 0);
    func_800A16BC(1);
}

void func_80806CC0_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    state = player->stateMem;
    if (state->unk64 >= 0) {
        func_800F7B9C(state->unk64, 0x4F);
        state->unk64 = -1;
    }
    func_8080175C_bsfirstp(player);
    func_800936E8(player, 1);
    func_8009337C(player, 0);
    func_80801B64_bsfirstp(player, 3);
    state->unk8 = -1;
    func_80808DB0_bsfirstp(player);
    func_80807C8C_bsfirstp(player);
    func_800A16BC(0);
    _bababykaz_entrypoint_9(player);
}

void func_80806D64_bsfirstp(PlayerState *player)
{
    func_8080633C_bsfirstp(player, 1.0f);
    func_80801928_bsfirstp(player);
}

void func_80806D90_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;

    state_mem = player->stateMem;
    if (bs_getInterruptType(player) == 0x4F) {
        state_mem->unk64 = -1;
        bs_setState(player, BS_STATE_CA_FP_IDLE);
        bs_setInterruptResponse(player, 2);
    } else {
        bsfirstp_entrypoint_26(player);
    }
}

BsScript bsfirstp_entrypoint_29(s32 index)
{
    return D_8080B560_bsfirstp[index];
}

void func_80806E0C_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    func_80807BB8_bsfirstp(player);
    state_mem = player->stateMem;
    func_800A34E4(player, 0);
    func_800A34A0(player, 0);
    state_mem->unk0 = 0;
    state_mem->unk4 = 0;
    func_800936CC(player, 3);
    func_808061AC_bsfirstp(player, 1);
    // Matching: the comma expression and "- -" offset are needed for the match.
    state_mem->unk218 = (0, 0xFF);
    func_80806BA0_bsfirstp(player);
    _bsbabykaz_entrypoint_4(player);
    func_80801A34_bsfirstp(player);
}

void func_80806E9C_bsfirstp(PlayerState* self)
{
    _bsbabykaz_entrypoint_3(self);
    func_80807C8C_bsfirstp(self);
}
void func_80806EC4_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    s32 handle;

    _bsbabykaz_entrypoint_5(player);
    func_8080800C_bsfirstp(player);
    if (game_isMultiplayer()) {
        handle = state_mem->unk68;
        event_sendToActorsOfType(PROP_2C4_FPS_GAME, EVENT_75_MULTIPLAYER_CLOCKWORK_KAZOOIE_TIME, (_bababykaz_entrypoint_12(player) << 16) | (handle & 0xFFFF));
    }
    if (_bababykaz_entrypoint_3(player)) {
        bs_setState(player, 0xA1);
        return;
    }
    switch (state_mem->unk4) {
        case 0:
            if (func_80801A98_bsfirstp(player)) {
                func_800936E8(player, 1);
                func_8009337C(player, 1);
                func_80808DB0_bsfirstp(player);
                state_mem->unk4++;
            }
            break;
        case 1:
            func_80804848_bsfirstp(player, state_mem->unkC);
            func_80801DC0_bsfirstp(player);
            func_80809D24_bsfirstp(player);
            func_8080682C_bsfirstp(player);
            func_808099B4_bsfirstp(player);
            func_8080633C_bsfirstp(player, 1.0f);
            __bsfirstp_sendAPressed(player);
            if (bakey_pressed(player, BUTTON_B))
                _bsbabykaz_entrypoint_13(player);
    }
    func_80801928_bsfirstp(player);
    func_80806BA0_bsfirstp(player);
}

void func_80807024_bsfirstp(PlayerState *player)
{
    s32 unk_0;
    s32 unk_1;
    PlayerState *unk_2;
    s32 unk_3;
    BsFirstP *state_mem;
    BsFirstP *mem_alt;
    PlayerState *unk_4;

    switch (bs_getInterruptType(player)) {
        case 0x1F:
        case 0x21:
        case 0x24:
        case 0x47:
        case 0x4E:
            _bsbabykaz_entrypoint_13(player);
            bs_setInterruptResponse(player, 2);
            break;
        case 0x4F:
            _bsbabykaz_entrypoint_13(player);
            bs_setInterruptResponse(player, 2);
            _batimer_set(player, 0, 0.0f);
            break;
        case 0x8E:
            player->unk160.word = 0;
            bs_setState(player, 0xA1);
            bs_setInterruptResponse(player, 2);
            _batimer_set(player, 0, 0);
            break;
        case 0x7D:
            if (player->deathmatch) {
                state_mem = player->stateMem;
                unk_2 = character_getPlayerState(state_mem->unk68);
                unk_0 = func_80099A58(player);
                unk_3 = _badeathmatch_entrypoint_4(unk_0);
                unk_1 = func_80099A64(player);
                _badeathmatch_entrypoint_5(unk_2, unk_3, unk_1);
            } else {
                func_80099B94(player);
            }
            break;
        case 0x5F:
            if (player->deathmatch) {
                mem_alt = player->stateMem;
                unk_4 = character_getPlayerState(mem_alt->unk68);
                func_80802BE8_bsfirstp(unk_4, func_80099A34(player));
            }
            break;
        default:
            func_80099B94(player);
    }
}

BsScript bsfirstp_entrypoint_30(s32 index)
{
    return D_8080B570_bsfirstp[index];
}

void func_808071D8_bsfirstp(PlayerState* self)
{
    baenablemask_pop(self);
    _bsbabykaz_entrypoint_3(self);
    func_80807C8C_bsfirstp(self);
}

void func_80807208_bsfirstp(PlayerState *player)
{
    func_80807BB8_bsfirstp(player);
    _bsbabykaz_entrypoint_4(player);
    _bsbabykaz_entrypoint_0(player);
    _bababykaz_entrypoint_9(player);
    baenablemask_push(player, 0x20);
    _batimer_set(player, 0, 0.5f);
}

void func_80807264_bsfirstp(PlayerState *player)
{
    s32 value;
    _batimer_decrement(player, 0);
    value = _batimer_isZero(player, 0);
    if (!(value == 0)) {
        value = _bababykaz_entrypoint_4(player);
        func_800F9AAC(player->unk184, value);
    }
}

BsScript bsfirstp_entrypoint_31(s32 index)
{
    return D_8080B580_bsfirstp[index];
}

void func_808072C8_bsfirstp(PlayerState *player)
{
    s32 flag;
    flag = func_800A3404(player);
    if (flag != 0 && func_800DB9B0() != 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    func_8009337C(player, 1);
    func_800936E8(player, flag);
}

void func_80807328_bsfirstp(PlayerState *player)
{
    func_80807D48_bsfirstp(player);
    func_80804848_bsfirstp(player, -1);
    func_80801928_bsfirstp(player);
    func_80801DC0_bsfirstp(player);
    func_80808DB0_bsfirstp(player);
    func_80809D24_bsfirstp(player);
    func_8080682C_bsfirstp(player);
    func_808099B4_bsfirstp(player);
    func_80800830_bsfirstp(player);
}

extern s32 _ncpoddialog_entrypoint_10(u32);
void func_80807394_bsfirstp(PlayerState *player)
{
    s32 state;
    s32 unk_0;

    unk_0 = 1;
    state = bs_getInterruptType(player);
    switch (state) {
        case 0x62:
            if (func_800A3404(player) == 0) {
                func_80807EEC_bsfirstp(player);
                unk_0 = 2;
            }
            goto block_14;
        case 0x64:
            if ((func_800A3404(player) != 0) && (game_isMultiplayer() == 0)) {
                func_80807F24_bsfirstp(player);
                baanim_playForDuration_loop(player, ASSET_30D_ANIM_BSFIRSTP_THIRDPERSON_IDLE, 2.0f);
                func_80800488_bsfirstp(player, ASSET_311_ANIM_BSFIRSTP_THIRDPERSON_IDLE_KAZOOIE, 2.0f);
                unk_0 = 2;
            }
            if (_ncpoddialog_entrypoint_10(func_80099A58(player)) != 0) {
                player->unk15C.word = 1;
                unk_0 = 2;
            }
            goto block_14;
        case 0x63:
            if (func_800A3404(player) != 0) {
                func_80807F24_bsfirstp(player);
                unk_0 = 2;
            }
            goto block_14;
        default:
            bsfirstp_entrypoint_26(player);
            return;
    }
block_14:
    bs_setInterruptResponse(player, unk_0);
    bs_setState(player, BS_STATE_0_INVALID);
}

void func_808074D0_bsfirstp(PlayerState *player)
{
    func_800936E8(player, 1);
    _bsrest_entrypoint_14(player);
    func_80807C8C_bsfirstp(player);
}

void func_80807504_bsfirstp(PlayerState *player)
{
    s32 mode;
    if (func_800A3404(player) != 0) {
        if (func_800DB9B0() != 0) {
            player->unk15C.word = 2;
        } else {
            player->unk15C.word = 0;
        }
    } else if (bs_getPreviousState(player) == BS_STATE_C8_FP_ENTER_SLOW) {
        player->unk15C.word = 3;
    } else {
        player->unk15C.word = 1;
    }
    func_808061AC_bsfirstp(player, 0);
    mode = player->unk15C.word;
    switch (mode) {
        case 2:
            _bsrest_entrypoint_16(player);
            func_80807BB8_bsfirstp(player);
            baanim_playForDuration_loop(player, ASSET_272_ANIM_BSFIRSTP_IDLE_BODY, 2.0f);
            func_800936E8(player, 0);
            func_8009337C(player, 1);
            return;

        case 0:
            _bsrest_entrypoint_16(player);
            func_80807BB8_bsfirstp(player);
            baanim_playForDuration_loop(player, ASSET_272_ANIM_BSFIRSTP_IDLE_BODY, 2.0f);
            return;

        case 1:
            _bsrest_entrypoint_16(player);
            func_80807BB8_bsfirstp(player);

        case 3:
            return;
    }
}

void func_8080762C_bsfirstp(PlayerState *player)
{
    switch (player->unk15C.word) {
        case 0:

        case 2:
            func_808072C8_bsfirstp(player);
            func_80807328_bsfirstp(player);
            if (_bsrest_entrypoint_20(player) != 0) {
                func_80807F5C_bsfirstp(player);
            }

            return;

        case 1:
            func_80807328_bsfirstp(player);
            if (_bsrest_entrypoint_20(player) != 0) {
                func_80807F5C_bsfirstp(player);
            }
            break;

        case 3:
            if (baanim_isAt(player, 0.1081f) != 0) {
                func_800936E8(player, 1);
            }
            if (baanim_isStopped(player) != 0) {
                baanim_playForDuration_loopStartingAt(player, ASSET_30D_ANIM_BSFIRSTP_THIRDPERSON_IDLE, 2.0f, 0.503600001f);
                func_808002CC_bsfirstp(player, ASSET_311_ANIM_BSFIRSTP_THIRDPERSON_IDLE_KAZOOIE, 2.0f, 0.503600001f);
                func_8008B1C8(baanim_getAnimCtrlPtr(player), 0.75f);
                func_8008B1C8(func_8008D04C(player), 0.75f);
                _bsrest_entrypoint_16(player);
                player->unk15C.word = 4;
            }
            func_80807328_bsfirstp(player);
            return;

        case 4:
            func_80807328_bsfirstp(player);
            if (_bsrest_entrypoint_20(player) != 0) {
                func_80807EEC_bsfirstp(player);
                func_80807F5C_bsfirstp(player);
            }
    }
}

BsScript bsfirstp_entrypoint_32(s32 index)
{
    return D_8080B590_bsfirstp[index];
}

void func_808077AC_bsfirstp(PlayerState *player)
{
    func_80801B64_bsfirstp(player, 3);
    _bsrest_entrypoint_14(player);
    func_80807C8C_bsfirstp(player);
}

void func_808077E0_bsfirstp(PlayerState *player)
{
    func_80801B64_bsfirstp(player, 2);
    func_80807BB8_bsfirstp(player);
    _bsrest_entrypoint_16(player);
    if (func_800A3404(player) != 0) {
        baanim_playForDuration_loopSmooth(player, ASSET_272_ANIM_BSFIRSTP_IDLE_BODY, 2.0f);
    } else {
        baanim_playForDuration_loop(player, ASSET_30D_ANIM_BSFIRSTP_THIRDPERSON_IDLE, 2.0f);
        func_80800488_bsfirstp(player, ASSET_311_ANIM_BSFIRSTP_THIRDPERSON_IDLE_KAZOOIE, 2.0f);
    }
    player->unk15C.word = 0;
}

void func_80807864_bsfirstp(PlayerState *player)
{
    s32 mode;

    if (bs_getControlState(player) == 0) {
        player->unk15C.word = 1;
    }
    mode = player->unk15C.word;
    switch (mode) {
        case 0:
            _bsrest_entrypoint_20(player);
            yaw_update(player);
            func_80807328_bsfirstp(player);
            return;
        case 1:
            func_80807F5C_bsfirstp(player);
    }
}

BsScript bsfirstp_entrypoint_33(s32 index)
{
    return D_8080B5A0_bsfirstp[index];
}

void func_808078F4_bsfirstp(PlayerState *player)
{
    FirstPersonConfig *config;
    FirstPersonView *unk_0;
    s16 unk_1[2];
    s16 unk_2[2];
    s16 unk_3;
    f32 unk_4;
    unk_0 = func_80802484_bsfirstp(player);
    config = func_80802458_bsfirstp(player);
    if (!game_isMultiplayer()) {
        if (bs_getDragonKazooieState()) {
            unk_1[0] = 0x726;
            unk_1[1] = 0x725;
            unk_2[0] = 0;
            unk_2[1] = 0;
        } else {
            func_80802AA8_bsfirstp(player, 0, unk_1, unk_2);
        }
    } else {
        unk_3 = func_800A940C(player->unk184);
        func_80802AA8_bsfirstp(player, unk_3, unk_1, unk_2);
    }
    if (game_isMultiplayer()) {
        unk_4 = unk_0->unk44;
    } else {
        unk_4 = 1.0f;
    }
    func_80092EC8(player, unk_1[0]);
    if (unk_2[0])
        func_8009312C(player, unk_2[0]);
    player_setModelScale(player, unk_4);
    func_8008CF7C(player);
    func_800936CC(player, 2);
    func_8009359C(player, unk_1[1]);
    if (unk_2[1])
        func_8009316C(player, unk_2[1]);
    func_800936D8(player, unk_0->unkC);
    func_8009E55C(player, 0, config->unk0);
    func_8009E55C(player, 1, config->unk4);
}

void func_80807A70_bsfirstp(PlayerState *player)
{
    BsFirstP *state = player->stateMem;
    if (state->unk0 != -1) {
        func_800936CC(player, 0);
        func_8009359C(player, 0);
        player_setModelScale(player, 1.0f);
        func_8008CFF0(player);
        func_80093370(player, 1);
        func_8009337C(player, 1);
        state->unk0 = -1;
    }
}

void func_80807AF8_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    s32 unk_0;

    state = player->stateMem;
    unk_0 = 1;
    if (game_isMultiplayer()) {
        if (func_800EA068(0x4000))
            unk_0 = _gcstatusDll_entrypoint_13(player->unk184);
        else
            _gcstatusDll_entrypoint_3(player->unk184, 1);
    }
    func_800A34A0(player, unk_0);
    state->unk0 = unk_0;
    state->unk64 = -1;
    state->unk68 = -1;
    state->unk8 = -1;
    func_8009B7C0(player);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_0_NONE, 0, 0x10);
    bainput_enable(player, 3, 0);
}

// Sets up the first-person state block (0x2A8 bytes at PlayerState+0x188).
void func_80807BB8_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;

    if (!bs_matchesPreviousStateType(player, BS_STATETYPE_5_FIRST_PERSON)) {
        state_mem = func_80800000_bsfirstp(player);
        func_80807AF8_bsfirstp(player);
        func_800947EC(player, 8, 1);
        state_mem->unkC = 0;
        state_mem->unk10 = 1;
        func_80801AC4_bsfirstp(player);
        func_80805F48_bsfirstp(player);
        func_80809CD8_bsfirstp(player);
        func_808067E8_bsfirstp(player);
        func_8080995C_bsfirstp(player);
        func_80803A84_bsfirstp(player);
        func_808047EC_bsfirstp(player);
        func_80802BD8_bsfirstp(player);
        func_80802F00_bsfirstp(player);
        func_80809C90_bsfirstp(player);
        _bafpctrl_entrypoint_14(player, 1);
        func_80800190_bsfirstp(player);
        func_80807F9C_bsfirstp(player);
    }
}

// Tears down what func_80807BB8_bsfirstp sets up.
void func_80807C8C_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    s32 handle;

    state_mem = player->stateMem;
    if (bs_matchesNextStateType(player, BS_STATETYPE_5_FIRST_PERSON) == 0) {
        handle = state_mem->unk68;
        if (handle >= 0) {
            func_800F7B9C(handle, 0x4F);
            state_mem->unk68 = -1;
        }
        func_80807A70_bsfirstp(player);
        func_80801AEC_bsfirstp(player);
        func_80805F68_bsfirstp(player);
        bainput_enable(player, 3, 1);
        func_800947EC(player, 8, 0);
        func_80809CB4_bsfirstp(player);
        func_80803B04_bsfirstp(player);
        func_808018E0_bsfirstp(player);
        func_80808084_bsfirstp(player);
        func_80800040_bsfirstp(player);
    }
}

void func_80807D48_bsfirstp(PlayerState* self)
{
    func_80802BE0_bsfirstp(self);
    func_8080800C_bsfirstp(self);
}
void func_80807D70_bsfirstp(PlayerState *player)
{
    func_808001D0_bsfirstp(player);
    func_80809DA0_bsfirstp(player, 1);
    func_808067B0_bsfirstp(player);
    func_80801B64_bsfirstp(player, 1);
    func_80802ED4_bsfirstp(player);
    func_800A34E4(player, 0);
    func_8009BD50(player);
}

void func_80807DD4_bsfirstp(PlayerState *player)
{
    s16 unk_0;
    s16 unk_1;
    s16 unk_2;
    s16 unk_3;

    if (func_800A3404(player) != 0) {
        func_808078F4_bsfirstp(player);
        func_80807D70_bsfirstp(player);
        func_8080053C_bsfirstp(player);
        baphysics_init(player);
        func_800936E8(player, 1);
        func_8009337C(player, 0);
        func_80093370(player, 1);
        return;
    }
    _bapreload_entrypoint_0(player, TRANSFORM_A_BANJO, &unk_0, &unk_1);
    _bapreload_entrypoint_0(player, TRANSFORM_B_KAZOOIE, &unk_2, &unk_3);
    func_800936CC(player, 1);
    func_80092EC8(player, unk_0);
    player_setModelScale(player, 1.0f);
    func_8009337C(player, 1);
    func_8009359C(player, unk_2);
    func_800936D8(player, 1.0f);
    func_800936E8(player, 1);
    func_800A34E4(player, 1);
    func_8008CF7C(player);
    func_808003B4_bsfirstp(player, ASSET_310_ANIM_BSFIRSTP_ENTER_KAZOOIE, 2.0f);
}

void func_80807EEC_bsfirstp(PlayerState *player)
{
    if (!func_800A3404(player)) {
        func_800A3544(player, 1);
        func_80807DD4_bsfirstp(player);
    }
}

void func_80807F24_bsfirstp(PlayerState *player)
{
    if (func_800A3404(player)) {
        func_800A3544(player, 0);
        func_80807DD4_bsfirstp(player);
    }
}

void func_80807F5C_bsfirstp(PlayerState *player)
{
    func_800A3544(player, 1);
    func_80807DD4_bsfirstp(player);
    func_80801A5C_bsfirstp(player);
    bs_setState(player, BS_STATE_CA_FP_IDLE);
}

void func_80807F9C_bsfirstp(PlayerState* self)
{
    func_80807FBC_bsfirstp(self);
}

void func_80807FBC_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    func_80808100_bsfirstp(player, state_mem->unk6C);
    func_808080A4_bsfirstp(player, 0xFF);
    func_808080B4_bsfirstp(player, state_mem->unk6C, state_mem->unk72);
}

void func_8080800C_bsfirstp(PlayerState* player)
{
    s16 target[3];
    s32 i;
    BsFirstP *state;

    state = player->stateMem;
    func_80808100_bsfirstp(player, target);
    for (i = 0; i != 3; i++) {
        state->unk6C[i] = (state->unk6C[i] * 3 + target[i]) >> 2;
    }
    func_808080B4_bsfirstp(player, state->unk6C, state->unk72);
}

void func_80808084_bsfirstp(PlayerState* self)
{
    func_80092744(self,0);
}

void func_808080A4_bsfirstp(PlayerState *player, u8 value)
{
    BsFirstP *state_mem;
    state_mem = player->stateMem;
    state_mem->unk72 = value;
}

void func_808080B4_bsfirstp(PlayerState *player, s16 *color, u8 unk_0)
{
    func_80092744(player, 1);
    func_80092750(player, color[0], color[1], color[2], unk_0);
}

// Writes the light color at the player into color as 0-255 RGB.
void func_80808100_bsfirstp(PlayerState *player, s16 *color)
{
    f32 light[3];
    func_80808148_bsfirstp(player, light);
    func_8080853C_bsfirstp(light, 20.0f);
    func_808084AC_bsfirstp(light, 0.5f);
    func_808085A8_bsfirstp(light, color);
}

// Interpolates the vertex colors of the floor triangle under the player into color.
void func_80808148_bsfirstp(PlayerState *player, f32 *color)
{
    f32 pos[3];
    f32 to_v0[3];
    f32 offset[3];
    f32 denom;
    f32 swap;
    f32 weight;
    s32 i;
    s32 j;
    f32 perp[3];
    f32 edge[3];
    f32 hit[3];
    u8 vert_rgba[12];
    s32 vert_rgb[9];
    f32 verts[11];
    f32 dist;

    color[2] = 255.0f;
    color[1] = 255.0f;
    color[0] = 255.0f;
    player_getCoords(player, pos);
    if (!(player_getFloorProperties(player) & 0x200000)) {
        player_getFloorVertices(player, (f32 (*)[3]) verts);
        func_800965E0(player, vert_rgba);
        for (i = 0; i < 3; i++) {
            verts[i * 3 + 1] = 0.0f;
            for (j = 0; j < 3; j++) {
                vert_rgb[i * 3 + j] = vert_rgba[i * 4 + j];
            }
            // Matching: needed for the match.
            color = (f32 *) ((intptr_t) color * 1);
        }
        if (func_800F36D4(vert_rgb, &vert_rgb[3]) != 0 && func_800F36D4(vert_rgb, &vert_rgb[6]) != 0) {
            ml_vec3i_to_vec3f(color, vert_rgb);
            return;
        }
        pos[1] = 0.0f;
        ml_getdiff_vec3f(to_v0, pos, verts);
        to_v0[1] = 0.0f;
        ml_getdiff_vec3f(edge, verts, &verts[3]);
        edge[1] = 0.0f;
        ml_getdiff_vec3f(perp, &verts[6], &verts[3]);
        swap = perp[0];
        perp[1] = 0.0f;
        perp[0] = -perp[2];
        perp[2] = swap;
        denom = ml_vec3f_dot_product(to_v0, perp);
        if (denom == 0.0f) {
            denom = 0.1f;
        }
        ml_vec3f_assign_value(
            hit,
            verts[0] +
                (((-((perp[2] * edge[2]) + ((edge[0] * perp[0]) + (edge[1] * perp[1])))) / denom) *
                 to_v0[0]),
            0,
            verts[2] +
                (((-((edge[2] * perp[2]) + ((edge[0] * perp[0]) + (edge[1] * perp[1])))) / denom) *
                 to_v0[2]));
        ml_getdiff_vec3f(offset, hit, &verts[3]);
        dist = ml_vec3f_magnitude(offset);
        weight = dist / (ml_vec3f_magnitude(perp) + 0.01f);
        for (i = 0; i < 3; i++) {
            color[i] = (f32) vert_rgb[3 + i] + (f32) (vert_rgb[6 + i] - vert_rgb[3 + i]) * weight;
        }
        ml_getdiff_vec3f(offset, hit, verts);
        dist = ml_vec3f_magnitude(to_v0);
        weight = 1.0f - dist / (ml_vec3f_magnitude(offset) + 0.01f);
        for (i = 0; i < 3; i++) {
            color[i] = color[i] + ((f32) vert_rgb[i] - color[i]) * weight;
        }
    }
}

// Blends each channel toward the channel average.
void func_808084AC_bsfirstp(f32 *color, f32 amount)
{
    f32 average;
    s32 i;

    average = ((color[0] + color[1]) + color[2]) * 0.3333333433f;
    for (i = 0; i != 3; i++) {
        color[i] = ml_mapNormal_f(amount, average, color[i]);
    }
}

// Raises each channel toward 255 by amount / 256.
void func_8080853C_bsfirstp(f32 *color, f32 amount)
{
    s32 i;
    f32 scale;

    scale = 1.0f - amount * 0.00390625f;
    for (i = 0; i < 3; i++) {
        color[i] = color[i] * scale + amount;
    }
}

// Clamps each channel to 0-255 and stores it rounded into out.
void func_808085A8_bsfirstp(f32 color[3], s16 *out)
{
    s32 i;
    f32 round_bias;
    float max_value;
    f32 tmp;
    f32 channel;
    for (i = 0; i < 3; i++) {
        channel = color[i];
        if (channel < 0.0f) {
            out[i] = 0;
        } else {
            // Matching: the extra temporaries are needed for the match.
            max_value = 255.0;
            round_bias = (tmp = 0.5f);
            if (channel > max_value) {
                out[i] = 0xFF;
            } else {
                out[i] = (tmp = channel + round_bias);
            }
        }
    }
}

int func_80808630_bsfirstp(PlayerState *player)
{
    if (ability_getValue(ABILITY_1A_BEAK_BAYONET) && bakey_pressed(player, BUTTON_B)) {
        return 1;
    }
    return 0;
}

void func_80808678_bsfirstp(PlayerState *player, Unk80132ED0 *unk_0)
{
    func_808086B0_bsfirstp(player, 3);
    func_8080633C_bsfirstp(player, 0.150000006f);
}

void func_808086B0_bsfirstp(PlayerState *player, s32 phase)
{
    FirstPersonConfig *data;
    FirstPersonAnim *anim_a;
    FirstPersonAnim *anim_b;
    data = func_80802458_bsfirstp(player);
    switch (phase) {
        case 1:
            baphysics_set_target_horizontal_velocity(
                player, baphysics_get_target_horizontal_velocity(player) * 0.3f);
            func_80802A40_bsfirstp(player, 8);
            func_808025C8_bsfirstp(player, &anim_a, &anim_b);
            func_80800424_bsfirstp(player, anim_a->anim, anim_a->duration);
            baanim_playForDuration_onceSmooth(player, anim_b->anim, anim_b->duration);
            break;

        case 2:
            baphysics_set_target_horizontal_velocity(player, 1000.f);
            func_8009E55C(player, 2, data->unk8);
            func_8009E5A4(player, 2, 3);
            func_8009E4E0(player, 2, _bsfirstp_entrypoint_13);
            baflag_set(player, 0x3B);
            func_80802A40_bsfirstp(player, 9);
            break;

        case 3:
            func_8080633C_bsfirstp(player, 0.3f);
            if (baphysics_get_target_horizontal_velocity(player) < 0.0f) {
                baphysics_set_target_horizontal_velocity(player, 0);
            }
            func_8009E5A4(player, 2, 2);
            func_8009E55C(player, 2, 0.0f);
            baflag_clear(player, 0x3B);
    }

    player->unk15C.word = phase;
}

void func_80808848_bsfirstp(PlayerState *player)
{
    func_80807BB8_bsfirstp(player);
    func_80808DB0_bsfirstp(player);
    _bainvisible_entrypoint_7(player, 3, 1.0f, 1.0f, 0.4f);
    func_808086B0_bsfirstp(player, 1);
}

void func_808088A4_bsfirstp(PlayerState* self)
{
    func_808086B0_bsfirstp(self,0x3);
    func_80807C8C_bsfirstp(self);
}

void func_808088D0_bsfirstp(PlayerState *player)
{
    s32 next_state = 0;
    AnimCtrl *anim_ctrl;

    anim_ctrl = func_8008D04C(player);
    func_80808E78_bsfirstp(player);
    switch (player->unk15C.word) {
        case 1:
            if (anctrl_isAt(anim_ctrl, 0.285f))
                func_808086B0_bsfirstp(player, 2);
            break;
        case 2:
            baphysics_set_target_yaw(player, yaw_get(player));
            if (anctrl_isAt(anim_ctrl, 0.8f))
                func_808086B0_bsfirstp(player, 3);
            break;
        case 3:
            if (anctrl_isStopped(anim_ctrl))
                next_state = 0xCA;
    }
    func_80803B58_bsfirstp(
        player,
        ml_sin_deg((ml_clamp_f(anctrl_getAnimTimer(anim_ctrl), 0.285f, 0.8f) - 0.285f) *
                      1.9417477f * 180.0f));
    bs_setState(player, next_state);
}

BsScript bsfirstp_entrypoint_34(s32 index)
{
    return D_8080B5B0_bsfirstp[index];
}

void func_80808A24_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;

    state_mem = player->stateMem;
    func_80807BB8_bsfirstp(player);
    state_mem->unk8 = -1;
    func_80808DB0_bsfirstp(player);
    player->unk160.word = 0;
    func_80808CAC_bsfirstp(player, 1);
    func_80800858_bsfirstp(player, 1);
    func_80808D80_bsfirstp(player);
}

void func_80808A8C_bsfirstp(PlayerState* self)
{
    func_80807C8C_bsfirstp(self);
}

void func_80808AAC_bsfirstp(PlayerState* arg0)
{
	BanjoStateId temp_v0;

	func_80807D48_bsfirstp(arg0);
	func_80808E78_bsfirstp(arg0);
	func_8080633C_bsfirstp(arg0, 1.0f);
	temp_v0 = func_80808B24_bsfirstp(arg0);
	if (temp_v0 != BS_STATE_0_INVALID)
	{
		bs_setState(arg0, temp_v0);
		return;
	}
	func_80808B8C_bsfirstp(arg0);
}

BsScript bsfirstp_entrypoint_35(s32 arg0)
{
	return D_8080B5C0_bsfirstp[arg0];
}

BanjoStateId func_80808B24_bsfirstp(PlayerState* arg0)
{
	BanjoStateId sp1C;

	if (func_80802D50_bsfirstp(arg0, &sp1C) != 0)
	{
		return sp1C;
	}
	if (func_80808630_bsfirstp(arg0) != 0)
	{
		return BS_STATE_D2_BEAK_BAYONET;
	}
	if (func_80809540_bsfirstp(arg0, 0) != 0)
	{
		return BS_STATE_D1_FP_WALK;
	}
	return BS_STATE_0_INVALID;
}

void func_80808B8C_bsfirstp(PlayerState *player)
{
    if (func_80802444_bsfirstp(player) == 1) {
        if (player->unk15C.word >= 2) {
            player->unk160.word = 0;
            func_80808CAC_bsfirstp(player, 1);
        }
    } else {
        switch (player->unk15C.word) {
            case 0:
                break;
            case 1:
                player->unk16C -= func_800D9004();
                if (player->unk16C < 0.0f)
                    func_80808CAC_bsfirstp(player, 1);
                break;
            default:
                if (func_80800228_bsfirstp(player))
                    func_80808CAC_bsfirstp(player, 1);
        }
    }
}

void func_80808C48_bsfirstp(PlayerState *player)
{
    player->unk160.word = 0;
    player->unk16C = 5.0f;
    func_80808CAC_bsfirstp(player, 0);
    func_80808D80_bsfirstp(player);
    func_8008B304(baanim_getAnimCtrlPtr(player));
    func_8008B304(func_8008D04C(player));
}

// Plays the next entry of the animation script.
void func_80808CAC_bsfirstp(PlayerState *player, s32 mode)
{
    FirstPersonAnim *step;
    s32 tmp;

    step = &func_808024DC_bsfirstp(player)[player->unk160.word++];
    if (mode) {
        func_80800424_bsfirstp(player, step->anim, step->duration);
    } else {
        func_808003B4_bsfirstp(player, step->anim, step->duration);
    }
    player->unk15C.word = 2;
    tmp = step->flags;
    if (tmp & 1) {
        func_808001FC_bsfirstp(player);
        player->unk15C.word = 0;
        tmp = step->flags;
    }
    if (tmp & 2) {
        player->unk16C = step->duration;
        player->unk15C.word = 1;
    }
    step++;
    if (step->anim == 0) {
        player->unk160.word = step->flags;
    }
}

void func_80808D80_bsfirstp(PlayerState *player)
{
    FirstPersonAnim *anim = func_80802508_bsfirstp(player);
    baanim_playForDuration_loopSmooth(player, anim->anim, anim->duration);
}

void func_80808DB0_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    s32 mode = func_80802444_bsfirstp(player);
    if (mode != state_mem->unk8) {
        state_mem->unk8 = mode;
        mode = func_80802444_bsfirstp(player);
        switch (mode) {
            case 0:
                func_808061AC_bsfirstp(player, 2);
                func_80809DA0_bsfirstp(player, 0);
                func_8080483C_bsfirstp(player, 0);
                func_808099A8_bsfirstp(player, 1);
                return;
            case 1:
                func_808061AC_bsfirstp(player, 3);
                func_80809DA0_bsfirstp(player, -1);
                func_8080483C_bsfirstp(player, 1);
                func_808099A8_bsfirstp(player, 2);
        }
    }
}

void func_80808E78_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;

    func_80804848_bsfirstp(player, state_mem->unkC);
    func_80801928_bsfirstp(player);
    func_80801DC0_bsfirstp(player);
    func_80808DB0_bsfirstp(player);
    func_80809D24_bsfirstp(player);
    func_8080682C_bsfirstp(player);
    func_808099B4_bsfirstp(player);
    func_80800830_bsfirstp(player);
    __bsfirstp_sendAPressed(player);
    func_80802F20_bsfirstp(player);
}

// func_80808EF0_bsfirstp
void __bsfirstp_sendAPressed(PlayerState *player)
{
    f32 pos[4];
    if (bakey_pressed(player, BUTTON_A)) {
        player_getCoords(player, pos);
        event_sendToPropActorsNear(pos, EVENT_6F_FIRST_PERSON_A_PRESSED, player->unk184);
    }
}

void func_80808F38_bsfirstp(PlayerState *player)
{
    BsFirstP *fp_state;
    s32 variant;
    s32 *variant_ptr = &variant;
    f32 yaw;
    f32 pos[3];
    s32 pad;
    f32 *row;

    fp_state = player->stateMem;
    variant = 0;
    if (game_isMultiplayer() && _gcstatusDll_entrypoint_14() == 5 &&
        _gcstatusDll_entrypoint_15() != player->unk184) {
        variant = 1;
    }
    func_8008E944(player);
    func_800F7F98(player->unk184, 1);
    _bababykaz_entrypoint_14(player);
    if (variant == 0) {
        if (fp_state->unkEC == 0x45) {
            variant = 2;
        } else {
            switch (fp_state->unkF4) {
                default:
                case 1:
                    variant = 3;
                    break;
                case 2:
                    variant = 4;
                    break;
                case 4:
                    variant = 5;
            }
        }
    }
    player_getCoords(player, pos);
    func_800F1E6C(fp_state->unkF8, pos, &yaw);
    row = D_8080A650_bsfirstp[variant];
    // Matching: needed for the match.
    if (1) {
    }
    baphysics_set_target_horizontal_velocity(player, row[0]);
    baphysics_set_target_yaw(player, yaw);
    baphysics_set_horizontal_velocity(player, yaw, row[0]);
    baphysics_set_vertical_velocity(player, row[1]);
    baphysics_set_gravity(player, row[2]);
    fp_state->unk10C = row[3];
    func_8080911C_bsfirstp(player, 0);
    yaw_applyIdeal(player);
}

void func_808090D8_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    state_mem->unk8 = -1;
    func_80808DB0_bsfirstp(player);
    func_8008E95C(player);
    func_800F7F98(player->unk184, 0);
}

void func_8080911C_bsfirstp(PlayerState *player, s32 mode)
{
    BsFirstP *state_mem;
    state_mem = player->stateMem;
    switch (mode) {
        case 0:
            func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
            break;
        case 1:
            func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_0_NONE, 0, 0x10);
    }
    state_mem->unk108 = mode;
}

void func_80809198_bsfirstp(PlayerState *player)
{
    BsFirstP *fp_state;
    f32 scale;
    fp_state = player->stateMem;
    switch (fp_state->unk108) {
        case 0:
            if (ml_timer_update(&fp_state->unk10C, func_800D9004()))
                func_8080911C_bsfirstp(player, 1);
            break;
        case 1:
            if (bs_currentStateHasFlag(player, 4))
                scale = 0.0f;
            else
                scale = D_8080A650_bsfirstp[fp_state->unk104][4];
            func_8080633C_bsfirstp(player, scale);
    }
}

// Camera position follows the player; camera rotation comes from the current animation.
void func_80809250_bsfirstp(PlayerState *player)
{
    f32 rot_sample[3][3];
    AnimCtrl *anim_ctrl;
    f32 timer;
    AnimationFileBin *anim_data;
    s32 anim_id;
    f32 cam_rot[3];
    f32 cam_pos[3];
    FirstPersonView *cam_offset;

    anim_ctrl = baanim_getAnimCtrlPtr(player);
    timer = anctrl_getAnimTimer(anim_ctrl);
    anim_id = anctrl_getIndex(anim_ctrl);
    anim_data = asset_load(anim_id);
    func_800E0050(anim_data, timer, 3, rot_sample);
    cam_offset = func_80802484_bsfirstp(player);
    player_getCoords(player, cam_pos);
    cam_pos[1] += cam_offset->unk8;
    cam_rot[0] = -rot_sample[0][0];
    cam_rot[1] = rot_sample[0][1] + yaw_get(player) + 180.0f;
    cam_rot[2] = rot_sample[0][2];
    _ncba1p_entrypoint_6(func_800A4CA8(player), cam_pos);
    _ncba1p_entrypoint_7(func_800A4CA8(player), cam_rot);
}

void func_80809334_bsfirstp(PlayerState *player)
{
    func_80807BB8_bsfirstp(player);
    func_80808DB0_bsfirstp(player);
    func_80809900_bsfirstp(player);
    func_80800858_bsfirstp(player, 1);
    func_80809684_bsfirstp(player, 0);
}

void func_80809384_bsfirstp(PlayerState* self)
{
    func_80807C8C_bsfirstp(self);
}
void func_808093A4_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    s32 next_state;
    s32 forced_state;
    s32 zone;

    state_mem = player->stateMem;
    func_80807D48_bsfirstp(player);
    func_80808E78_bsfirstp(player);
    func_8080633C_bsfirstp(player, 1.0f);
    forced_state = func_808094A4_bsfirstp(player);
    next_state = forced_state;
    if (forced_state == 0) {
        zone = func_80809540_bsfirstp(player, state_mem->unk218);
        switch (zone) {
            case 0:
                next_state = 0xCA;
                break;
            case 1:
                if (state_mem->unk218 != 1) {
                    func_80809684_bsfirstp(player, 1);
                }
                break;
            case 2:
                if (state_mem->unk218 != 2) {
                    func_80809684_bsfirstp(player, 2);
                }
        }
        func_80809740_bsfirstp(player);
    }
    if (next_state != 0) {
        bs_setState(player, next_state);
    }
}

BsScript bsfirstp_entrypoint_36(s32 index)
{
    return D_8080B5D0_bsfirstp[index];
}

int func_808094A4_bsfirstp(PlayerState *player)
{
    BanjoStateId next_state;
    if (func_80802D50_bsfirstp(player, &next_state)) {
        return next_state;
    }
    if (func_80808630_bsfirstp(player) != 0) {
        return 0xD2;
    }
    return 0;
}

int func_808094F4_bsfirstp(PlayerState *player)
{
    s32 zone;
    zone = func_80809540_bsfirstp(player, 1);
    switch (zone) {
        case 0:
            return 0xCA;

        case 1:
        case 2:
            return 0xD1;

        default:
            return 0;
    }
}

// Returns the next zone (0-2); zones change with 5% hysteresis.
int func_80809540_bsfirstp(PlayerState *player, s32 zone)
{
    BsFirstP *fp_state;
    f32 *thresholds;
    f32 level;
    f32 forward_vel;
    f32 side_vel;
    f32 abs_side;
    f32 abs_forward;

    fp_state = player->stateMem;
    thresholds = func_808024B0_bsfirstp(player);
    level = func_8080613C_bsfirstp(player);
    forward_vel = baphysics_get_target_horizontal_velocity(player);
    side_vel = fp_state->unk1CC.unk0;
    abs_forward = mlAbsF(forward_vel);
    abs_side = mlAbsF(side_vel);
    switch (zone) {
        case 0:
            if (abs_side + abs_forward > 0.0f)
                return 1;
            break;
        case 1:
            if (0.0f - (abs_side + abs_forward) == 0.0f && level < thresholds[0])
                return 0;
            if (thresholds[1] * 1.05f < level)
                return 2;
            break;
        case 2:
            if (level < thresholds[1] * 0.95f)
                return 1;
    }
    return zone;
}

void func_80809684_bsfirstp(PlayerState *player, s32 zone)
{
    BsFirstP *state_mem;
    f32 *thresholds;
    FirstPersonWalkAnim *entry;

    state_mem = player->stateMem;
    thresholds = func_808024B0_bsfirstp(player);
    state_mem->unk218 = zone;
    switch (zone) {
        case 0:
            return;
        case 1:
            entry = func_80802560_bsfirstp(player);
            break;
        case 2:
            entry = func_80802594_bsfirstp(player);
    }
    func_80800290_bsfirstp(player, entry->anim, entry->unk4);
    state_mem->unk21C = entry->unk4;
    state_mem->unk220 = entry->unk8;
    state_mem->unk224 = thresholds[0];
    state_mem->unk228 = thresholds[1];
}

void func_80809740_bsfirstp(PlayerState *player)
{
    f32 duration;
    AnimCtrl *anim_ctrl;
    f32 move_dir[3];
    f32 rel;
    f32 level;
    f32 lo;
    f32 hi;
    BsFirstP *fp_state;
    fp_state = player->stateMem;
    anim_ctrl = baanim_getAnimCtrlPtr(player);
    func_80806148_bsfirstp(player, move_dir);
    if (move_dir[2] >= 0.0f)
        fp_state->unk219 = 1;
    else
        fp_state->unk219 = 0;
    func_8008B188(anim_ctrl, fp_state->unk219);
    level = func_8080613C_bsfirstp(player);
    switch (fp_state->unk218) {
        case 0:
            lo = 0.0f;
            hi = fp_state->unk224;
            break;
        case 1:
            lo = fp_state->unk224;
            hi = fp_state->unk228;
            break;
        case 2:
            lo = fp_state->unk228;
            hi = 1.0f;
            break;
    }
    if (lo != hi) {
        rel = level - lo;
        level = ml_clamp_f(rel / (hi - lo), 0.0f, 1.0f);
    } else
        level = 1.0f;
    lo = fp_state->unk21C;
    hi = fp_state->unk220;
    duration = (hi - lo) * level + lo;
    anctrl_setDuration(anim_ctrl, duration);
    if (!func_800EA068(0x20)) {
        switch (fp_state->unk218) {
            case 1:
                func_800A2CE8(player, 0.45f, 4);
                func_800A2CE8(player, 0.9f, 3);
                break;
            case 2:
                func_800A2CE8(player, 0.45f, 4);
                func_800A2CE8(player, 0.95f, 3);
                break;
        }
    }
}

void func_80809900_bsfirstp(PlayerState *player)
{
    func_80800424_bsfirstp(player, func_80802534_bsfirstp(player), 1.0f);
    func_808001FC_bsfirstp(player);
}

f32 func_80809938_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    f32 ratio = (1.0f / state_mem->unk230.unk0) * state_mem->unk24C;
    return ratio;
}

void func_8080995C_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;

    state_mem = player->stateMem;
    bcopy(&func_80802458_bsfirstp(player)->unk74, &state_mem->unk230, sizeof(FirstPersonYawConfig));
    state_mem->unk248 = 0;
    state_mem->unk24C = 0.0f;
    state_mem->unk250 = 0.0f;
}

void func_808099A8_bsfirstp(PlayerState *player, s32 mode)
{
    BsFirstP *state_mem = player->stateMem;
    state_mem->unk248 = mode;
}

void func_808099B4_bsfirstp(PlayerState *player)
{
    s16 *mode_ptr;
    s16 mode;
    mode = ((BsFirstP *) player->stateMem)->unk248;
    mode_ptr = &((BsFirstP *) player->stateMem)->unk248;
    switch (mode) {
        case 1:
            func_80809A10_bsfirstp(player);
            return;

        case 2:
            func_80809A7C_bsfirstp(player);
            // Matching: needed for the match.
            mode = *mode_ptr;

        case 0:
            return;
    }
}

void func_80809A10_bsfirstp(PlayerState *player)
{
    f32 unk_0;
    f32 unk_1;
    f32 unk_2;
    BsFirstP *state_mem;

    state_mem = player->stateMem;
    unk_2 = state_mem->unk230.unk0;
    unk_0 = -unk_2 * state_mem->unk164.x.unk4;
    if (state_mem->unk164.x.unkC) {
        unk_1 = state_mem->unk230.unk8 / (1.0f + state_mem->unk164.x.unk8);
    } else {
        unk_1 = state_mem->unk230.unk10;
    }
    func_80809AF8_bsfirstp(player, unk_0, unk_1, unk_2);
}

void func_80809A7C_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    float unk_0;
    float unk_1;

    state_mem = player->stateMem;
    unk_0 = func_800F122C(-state_mem->unkC0[0], 5.0f,
                            state_mem->unk230.unk4);
    if (state_mem->unkC0[0] != 0.0f) {
        unk_1 = state_mem->unk230.unkC;
    } else {
        unk_1 = state_mem->unk230.unk14;
    }
    func_80809AF8_bsfirstp(player, unk_0, unk_1, state_mem->unk230.unk4);
}

// Steps the yaw: one fixed 1/30 s step plus the remaining frame time.
void func_80809AF8_bsfirstp(PlayerState *player, f32 param_1, f32 param_2, f32 param_3)
{
    BsFirstP *state_mem;
    f32 yaw;
    f32 extra_time;
    f32 step;
    f32 extra_step;
    f32 delta_yaw;
    f32 new_yaw;

    state_mem = player->stateMem;
    extra_time = func_800D9004() - (1.0f / 30.0f);
    step = func_808057C8_bsfirstp(&state_mem->unk24C, param_1, param_3, 1.0f / 30.0f, param_2);
    if (extra_time != 0.0f) {
        extra_step = func_808057C8_bsfirstp(&state_mem->unk24C, param_1, param_3, extra_time, param_2);
    } else {
        extra_step = 0.0f;
    }
    func_808052A4_bsfirstp(&extra_step, &state_mem->unk250);
    delta_yaw = step + extra_step;
    yaw = yaw_get(player);
    new_yaw = ml_normalizeAngle_f(yaw + delta_yaw);
    yaw_setIdeal(player, new_yaw);
    yaw_set(player, new_yaw);
}

void bsfirstp_entrypoint_37(PlayerState *player)
{
    s32 id;
    id = func_800A89F8();
    if (id == func_800A4C68(player)) {
        func_80809C30_bsfirstp(player);
    }
}

void func_80809C30_bsfirstp(PlayerState *player)
{
    if (func_80093DF4(player, 2) != 0 && func_800936F4(player) != 0 &&
        func_8009239C(player) != 0) {
        func_80093E18(player, graphics_getGraphicsBuffer());
    }
}

void func_80809C90_bsfirstp(PlayerState *player)
{
    func_8009ADF0(player, 0xb, 1);
}

void func_80809CB4_bsfirstp(PlayerState *player)
{
    func_8009ADF0(player, 0xB, 0);
}

void func_80809CD8_bsfirstp(PlayerState* self)
{
    func_80809CF8_bsfirstp(self);
}

void func_80809CF8_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    state_mem->unk254.unk48 = 162.5f;
    state_mem->unk254.unk4C = 8.0f;
    state_mem->unk254.unk8 = 0.0f;
    state_mem->unk254.unk10 = 0;
}

void func_80809D24_bsfirstp(PlayerState *player)
{
    func_80809DD0_bsfirstp(player);
    func_80809F74_bsfirstp(player);
    func_8080A03C_bsfirstp(player);
    func_8080A194_bsfirstp(player);
    func_8080A250_bsfirstp(player);
}

s32 func_80809D6C_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem = player->stateMem;
    return state_mem->unk254.unk0 == 1 ? 1 : 0;
}

f32 func_80809D94_bsfirstp(PlayerState *player)
{
    BsFirstP *state_mem;
    BsFirstP *state_ptr;
    state_mem = player->stateMem;
    // Matching: the comma expression is needed for the match.
    state_ptr = (0, state_mem);
    return state_ptr->unk254.unk8;
}

void func_80809DA0_bsfirstp(PlayerState *player, s32 value)
{
    BsFirstP *state_mem;

    state_mem = player->stateMem;
    if (value == 0) {
        if (state_mem->unk254.unk0 < 0) {
            state_mem->unk254.unk0 = value;
            state_mem->unk254.unk4 = 0;
        }
    } else {
        state_mem->unk254.unk0 = value;
        state_mem->unk254.unk4 = 0;
    }
}

void func_80809DD0_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    s32 unk_0;
    f32 unk_1;
    f32 unk_2;

    state = player->stateMem;
    unk_0 = 0;
    if (state->unkA0 == 1) {
        unk_1 = state->unkC0[1];
    } else {
        unk_0 = state->unk10;
        unk_1 = state->unk164.y.unk0;
    }
    switch (unk_0) {
        case 0:
            state->unk254.unk0 = 0;
            break;
        case 1:
            unk_2 = mlAbsF(state->unk12C.y.unk0);
            if (mlAbsF(unk_1) > 0.01f) {
                if (unk_2 > 0.5f) {
                    state->unk254.unk4 = 1;
                } else {
                    state->unk254.unk4 = 0;
                }
                state->unk254.unk0 = 0;
            } else if (!state->unk254.unk0) {
                if (state->unk254.unk4) {
                    if (unk_2 < 0.25f) {
                        state->unk254.unk0 = 1;
                    }
                } else if (unk_2 > 0.75f) {
                    state->unk254.unk0 = 1;
                }
            }
    }
}

// Vertical ray 300 units above and below pos.
CollisionTri *func_80809EF8_bsfirstp(f32 *pos, f32 *end, f32 *unk_0)
{
    f32 top[3];
    ml_vec3f_copy(top, pos);
    top[1] += 300.0f;
    ml_vec3f_copy(end, pos);
    end[1] += -300.0f;
    return mapModel_intersectLine(top, end, unk_0, 0x8020020);
}

void func_80809F74_bsfirstp(PlayerState *player)
{
    BsFirstP *state[1];
    FirstPersonSlope *block;
    f32 unk_0[3];
    f32 unk_1[3];
    f32 yaw;
    u32 unk_2;
    s32 pad_x[2];

    state[0] = player->stateMem;
    unk_2 = player_getFloorProperties(player);
    yaw = yaw_get(player);
    player_getFloorNormal(player, unk_0);
    if (func_800F1B78(unk_1, unk_0, yaw, 1.0f) && !(unk_2 & 0x8000000)) {
        block = &state[0]->unk254;
        block->unk1C = -unk_1[0];
        if (unk_2 & 0x10000000) {
            block->unk18 = 3;
        } else {
            block->unk18 = 1;
        }
    } else {
        block = &state[0]->unk254;
        block->unk1C = 0.0f;
        if (unk_2 & 0x10000000) {
            block->unk18 = 2;
        } else {
            block->unk18 = 0;
        }
    }
}

void func_8080A03C_bsfirstp(PlayerState *player)
{
    BsFirstP *state[1];
    CollisionTri *hit;
    f32 pos[3];
    f32 rot[3];
    f32 dist;
    FirstPersonSlope *aim;
    s32 flag;
    f32 diff[3];
    FirstPersonSlope *aim2;

    state[0] = player->stateMem;
    player_getCoords_Dupe(player, pos);
    aim = &state[0]->unk254;
    dist = aim->unk48;
    rot[0] = ml_sin2f_deg(yaw_get(player));
    // Matching: second pointer variable to the same struct.
    aim2 = aim;
    rot[1] = 0.0f;
    rot[2] = ml_cachedCos2f();
    ml_vec3f_scaled_sum(aim2->unk20, pos, rot, dist);
    hit = func_80809EF8_bsfirstp(aim2->unk20, aim2->unk2C, aim2->unk38);
    if (hit != NULL) {
        flag = hit->flags & 0x10000000;
        aim2->unk14 = 1;
        if (ml_vec2f_magnitude_sq(aim2->unk38) > 0.01f) {
            if (flag)
                aim2->unk50 = 3;
            else
                aim2->unk50 = 1;
        } else {
            if (flag)
                aim2->unk50 = 2;
            else
                aim2->unk50 = 0;
        }
    } else {
        aim2->unk14 = 0;
        aim2->unk50 = 0;
    }
    ml_getdiff_vec3f(diff, aim2->unk2C, pos);
    dist = ml_absNormalizeAngle_f(ml_atan2_deg(diff[1], ml_vec2f_magnitude(diff)));
    aim2->unk44 = ml_clamp_abs_f(dist, 30.0f);
}

void func_8080A194_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    s32 unk_0;
    s32 unk_1;
    s32 unk_2;
    s32 unk_3;
    s32 unk_4;
    s32 unk_5;
    FirstPersonSlope *sub;
    state = player->stateMem;
    unk_0 = state->unk254.unk18;
    unk_1 = state->unk254.unk50;
    unk_3 = unk_0 == 3;
    unk_2 = unk_3;
    if (!unk_3)
        unk_3 = unk_0 == 2;
    sub = &state->unk254;
    unk_4 = unk_1 == 3;
    if (unk_4 && !unk_3)
        sub->unk14 = 0;
    unk_5 = unk_4;
    if (!unk_5)
        unk_5 = unk_1 == 2;
    if (!unk_5 & unk_2)
        sub->unk14 = 0;
    if (sub->unk14) {
        sub->unk8 = sub->unk44;
        return;
    }
    if (sub->unk48 == 25.0f && sub->unkC >= 5)
        sub->unk8 = sub->unk1C;
}

void func_8080A250_bsfirstp(PlayerState *player)
{
    BsFirstP *state;
    FirstPersonSlope *accel;

    state = player->stateMem;
    accel = &state->unk254;
    switch (state->unk254.unkC) {
        case 0:
            accel->unk4C *= 0.5f;
            if (accel->unk4C < 1.0f)
                accel->unk4C = 1.0f;
            break;
        case 1:
            break;
        default:
            accel->unk4C *= 2.0f;
            if (accel->unk4C > 32.0f)
                accel->unk4C = 32.0f;
    }
    if (accel->unk14) {
        accel->unk48 += accel->unk4C;
        if (accel->unk48 > 300.0f)
            accel->unk48 = 300.0f;
    } else {
        accel->unk48 -= 8.0f;
        if (accel->unk48 < 25.0f)
            accel->unk48 = 25.0f;
    }
    if (accel->unk10 == accel->unk14)
        accel->unkC++;
    else {
        accel->unkC = 0;
        accel->unk10 = accel->unk14;
    }
    if (accel->unkC >= 5 && accel->unk14 == 0)
        accel->unk48 = 25.0f;
}
