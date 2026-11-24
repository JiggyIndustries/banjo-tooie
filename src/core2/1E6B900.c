#include "core2/1E6B900.h"

// PlayerState+0x50 is the player model component (size 0x118, see func_80092010).
// QQ and PP use the parameter name param_0 directly.
#define MODEL(p) (*(LocalModel **) ((u8 *) (p) + 0x50))
#define LOCAL_INDEX (*(u8 **) ((u8 *) param_0 + 0x64))[1]
typedef struct {
    s16 field_0;
    u8 pad_2[2];
    void *field_4;
    f32 field_8;
    s16 field_C, field_E;
    u8 field_10, field_11, field_12, field_13, field_14, field_15;
    s16 field_16[3];
} LocalSub;
typedef struct {
    s32 field_0;
    u8 field_4;
    u8 pad_5[3];
    u8 field_8, field_9;
    u8 pad_A[2];
    void *field_C;
} LocalAction;
typedef struct {
    s16 field_0;
    u8 pad_2[6];
    void *field_8;
    s16 field_C;
    u8 pad_E[2];
    u8 field_10, field_11, field_12, field_13;
    u8 pad_14[3];
    u8 field_17, field_18, field_19;
    u8 pad_1A[2];
    f32 field_1C;
    u8 pad_20[12];
    f32 field_2C[3];
    u8 pad_38[12];
    f32 field_44[3];
    u8 pad_50[20];
    f32 field_64[3];
    u8 pad_70[4];
    f32 field_74;
    LocalAction field_78;
    u8 pad_88[8];
    LocalSub field_90;
    f32 field_AC[3], field_B8[3];
    u8 field_C4;
    u8 pad_C5[3];
    f32 field_C8;
} LocalModel;
extern void func_800A06E8(PlayerState *);
extern void func_800A7130(void *, s32);
typedef struct {
    u8 pad_0[0x20];
    f32 local_0;
    f32 local_1;
    f32 local_2;
} local_0;
typedef struct {
    u8 pad_0[0x50];
    local_0 *local_0;
} local_1;
extern s32 _glzone_entrypoint_6();
extern void _bsfirstp_entrypoint_1(PlayerState *, s32);
extern int D_80117DDC[];
extern int D_80117DD8[];
typedef struct {
    u8 pad[0x10C];
    s32 local_0;
    s32 local_1;
    s32 local_2;
} State94070;
typedef struct {
    u8 pad[0x50];
    State94070 *local_0;
} Actor94070;
typedef struct {
    f32 local_0;
    u8 pad[12];
} Entry94070;
extern void func_800E4BB8(s32);
extern s32 D_80117DD4;
typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
} S_94644;
void func_8009359C();
void func_80093AB8();
int func_80093FD4();
void func_80094070();
void func_800941C8(u8 *param_0, s32 param_1);
s32 func_800942D0();
void func_80094430(s32 param_0, f32 param_1);
void func_80094D04();

void func_8009216C(PlayerState* arg0, f32* arg1, f32* arg2);
void func_80092224(PlayerState* arg0);
void func_80092234(PlayerState* arg0);
void func_800923A8(PlayerState* arg0, s32 arg1);
void func_80094370(PlayerState* arg0);
void func_8009375C(u8 *player, u8 *param_1, s32 slot);
void func_80093864(PlayerState *player, s32 ctx, s32 slot);
void func_80093E18(u8 *player, s32 ctx);
f32 func_80093ECC(s32 player, s32 *pos, s32 rot, f32 *vec);
s32 func_80093F30(s32 index);
void func_80094574(PlayerState *param_0, s32 wanted_egg);
void _babackpack_entrypoint_3_raw(PlayerState *, f32 *, f32 *, f32, f32 *);
float _batimer_get_raw();
void event_sendToActorsOfType_raw(int param_0, int param_1, int param_2);
void func_8008C200_raw();
s32 func_8009216C_raw();
int func_80093738_raw();
s32 func_80093F7C_2arg();
u8 func_80094C64_raw();
int func_80094C88_raw();
s32 func_8009E964_noarg(void);
float func_8009E9F0_raw(float param_0);
void func_800A7108_raw(s32, s32);
s32 func_800ADD80_raw();
void func_800ADFE0_raw();
void func_800D2498_raw(int param_0, s32 param_1, int param_2);
void func_800D6CEC_raw();
void func_800D70F8_raw();
void func_800DE448_raw(f32 *, f32 *, f32, f32 *, void *);
s32 func_800E09B8_raw(s32);
s32 func_80100D24_raw();
int func_80100E18_raw(s16);
void player_getCoords_raw();

// TU-NOTE: the .data of this file is defined here in C, values taken from the ROM.
// D_80117E3D = D_80117E3C + 0x1, D_80117DD4 = D_80117DD0 + 0x4, D_80117DD8 = D_80117DD0 + 0x8,
// D_80117DDC = D_80117DD0 + 0xC are linker symbols (undefined_syms.us.txt) inside these objects.
// The extern declarations above match the objects (same addresses): D_80117E30 is u32.
Entry94070 D_80117DD0[2] = {0.0f,   0x0, 0x1, 0x38, 0x80, 0x0, 0x0, 0x6, 0x2A, 0x0, 0x0, 0x8, 0x38,
                            8e+02f, 0x0, 0x1, 0x11, 0x70, 0x0, 0x0, 0x6, 0x2B, 0x0, 0x0, 0x8, 0x39};
u8 D_80117DF0[48] = {0x0,  0xB8, 0x0, 0x1, 0x0, 0xD6, 0x0, 0x1, 0x1, 0xA7, 0x0, 0x1,
                     0x1,  0xA8, 0x0, 0x1, 0x1, 0xA9, 0x0, 0x1, 0x1, 0x12, 0x0, 0x1,
                     0x1,  0x27, 0x0, 0x1, 0x1, 0x28, 0x0, 0x1, 0x1, 0x36, 0x0, 0x1,
                     0xFF, 0xFF, 0x0, 0x0, 0x0, 0x0,  0x0, 0x0, 0x0, 0x0,  0x0, 0x0};
u32 D_80117E20[2] = {0x1020403, 0x5000000};
u32 D_80117E28[1] = {0x1000000};
u32 D_80117E2C[1] = {0x7000000};
u8* D_80117E30[3] = {D_80117E20, D_80117E28, D_80117E2C};
u8 D_80117E3C[18][2] = {{0, 0}, {3, 0}, {2, 0}, {2, 0}, {1, 0}, {1, 0}, {1, 0}, {0, 1}, {0, 0x40}, {0, 0x41},
    {0, 0x42}, {0, 0x43}, {0, 0x44}, {0xFF, 0xFF}, {0, 0}, {0, 0}, {0, 0}, {0, 0}};

s32 func_80092010(void)
{
	return 0x118;
}

void func_80092018(PlayerState* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 var_f0;

    if (arg0->unk50->unkC4 != 0)
    {
        var_f0 = arg0->unk50->unkC8;
    }
    else
    {
        var_f0 = arg0->unk50->unk28;
    }
    ml_vec3f_assign_value(sp34, arg0->unk50->unk20, var_f0, arg0->unk50->unk24);
    ml_vec3f_sum(sp28, arg0->unk50->unk2C, arg0->unk50->unk44);
    func_80019CD4();
    func_80019750(arg0->unk50->unk44, &sp34, arg0->unk50->unk1C, sp28);
    if (arg0->unk50->unkC4 != 0)
    {
        mlMtxRotPitch(arg0->unk50->unk28);
    }
    mlMtxGet(&arg0->unk50->unkCC);
}

void func_800920C8(PlayerState* arg0)
{
    func_80093504(arg0, arg0->unk50->unk64, arg0->unk50->unk50);
}

void func_800920F0(PlayerState* arg0)
{
    switch (arg0->unk50->unk15)
    {
    case 2:
        arg0->unk50->unk28 = ml_normalizeAngle_f(yaw_get(arg0) + 180.0f);
        return;
    default:
        arg0->unk50->unk28 = yaw_get(arg0);
    case 3:
        return;
    }
}

void func_8009216C(PlayerState* arg0, f32* arg1, f32* arg2)
{
    BaUnknown50* temp_v0;
    func_800920F0(arg0);
    arg0->unk50->unk24 = baroll_get(arg0);
    arg0->unk50->unk20 = func_8009BFCC(arg0);
    temp_v0 = arg0->unk50;
    ml_vec3f_assign_value(arg2, temp_v0->unk20, temp_v0->unk28, temp_v0->unk24);
    player_getCoords(arg0, arg1);
}

void func_800921E0(PlayerState* arg0, s32 arg1, f32* arg2)
{
    func_8009C2A0(arg0->unk50->unk4, arg1,arg2);
    if (ml_vec3f_is_zero(arg2) != 0)
    {
        player_getCoords(arg0, arg2);
    }
}

void func_80092224(PlayerState* arg0)
{
    arg0->unk50->unk1A = 1;
}

void func_80092234(PlayerState* arg0)
{
    arg0->unk50->unk1A = 1;
    arg0->unk50->unk16 = 1;
}

u8 func_8009224C(PlayerState* arg0)
{
    return arg0->unk50->unk1A;
}

s32 func_80092258(PlayerState* arg0)
{
    s32 sp34;
    u8 sp33;
    s32 sp2C;
    f32 var_f20;
    BaUnknown50* temp_v0;

    temp_v0 = arg0->unk50;
    var_f20 = temp_v0->unk88 != 0 ? temp_v0->unk8C : temp_v0->unk14;
    if (func_8009AD78(arg0, 0xC) != 0)
    {
        sp33 = 0;
        if (func_80093DF4(arg0, 2) != 0)
        {
            sp2C = func_800A89F8();
            if (func_800A4C68(arg0) == sp2C)
            {
                sp33 = 1;
            }
        }
        var_f20 *= _bainvisible_entrypoint_2(arg0, sp33);
    }
    return (u32)var_f20 & 0xFF;
}

u8 func_8009239C(PlayerState* arg0)
{
    return arg0->unk50->unk19;
}

void func_800923A8(PlayerState* arg0, s32 arg1)
{
    u8 sp1F;
    BaUnknown50* temp_v0_2;
    s32 temp_v0;

    temp_v0 = func_80092258(arg0);
    sp1F = temp_v0;
    func_800A2540(arg0, temp_v0);
    func_800DF464(2.0f);
    if (arg1 != 0)
    {
        temp_v0_2 = arg0->unk50;
        if (temp_v0_2->unk16 == 0)
        {
            func_800DF738(temp_v0_2->unk4);
        }
    }
    func_800DF830(1);
    temp_v0_2 = arg0->unk50;
    if (temp_v0_2->unk88 != 0)
    {
        func_800DF5D8(temp_v0_2->unk89, temp_v0_2->unk8A, temp_v0_2->unk8B, sp1F);
    }
}

// Draws the player model.
void func_80092444(PlayerState *player, s32 param_1)
{
    f32 local_0[3];
    f32 local_1[3];
    f32 unk_0[3];
    f32 scale;
    f32 yaw_vec[3];
    s32 local_6;
    union {
        void *model;
        LocalAction *action;
    } local_5;

if (MODEL(player)->field_90.field_12) {
    func_80093AB8(player, param_1);
    return;
}

if (func_800A89F8() != func_800A4C68(player) || MODEL(player)->field_18) {
    if (MODEL(player)->field_17) {
        local_5.action = &MODEL(player)->field_78;
        if (MODEL(player)->field_78.field_C) {
            if (local_5.action->field_4) {
                local_5.action->field_4 = 0;
                func_800A7108_raw(local_5.action->field_C, local_5.action->field_0);
            } else if (local_5.action->field_9) {
                local_5.action->field_9 = 0;
                func_800A7130(local_5.action->field_C, local_5.action->field_8);
            }
        }
        scale = MODEL(player)->field_1C;
        func_8009216C(player, local_1, local_0);
        func_80094070(player, local_1);
        ml_vec3f_copy(unk_0, MODEL(player)->field_2C);
        ml_vec3f_add(local_1, MODEL(player)->field_44);
        ml_vec3f_add(unk_0, MODEL(player)->field_44);
        if (func_800E3E8C(local_1, MODEL(player)->field_1C * MODEL(player)->field_74) &&
            MODEL(player)->field_C) {
            local_5.model = func_80092B04(player, 1);
            if (!MODEL(player)->field_10) {
                func_8008CA98(player);
                func_8008C200_raw(MODEL(player)->field_0, func_800B27E0(local_5.model),
                              func_8008AEDC(baanim_getAnimCtrlPtr(player)));
                MODEL(player)->field_13 ^= 1;
            }
            MODEL(player)->field_10 = 1;
            func_800A06E8(player);
            if (MODEL(player)->field_C4) {
                ml_vec3f_assign_value(yaw_vec, 0, local_0[1], 0);
                local_0[1] = MODEL(player)->field_C8;
                func_800DF4CC(yaw_vec);
            }
            if (MODEL(player)->field_12)
                func_800DF818(func_80100A74(MODEL(player)->field_12, 0));
            func_800DF72C(func_800AE080(MODEL(player)->field_0));
            func_800DF47C(func_80092234, player);
            func_800923A8(player, 1);
            func_800DF720(func_80100AC4(MODEL(player)->field_12));
            func_800DF440(0);
            func_800DE448_raw(local_1, local_0, scale, unk_0, local_5.model);
            if (MODEL(player)->field_11) {
                func_800923A8(player, 0);
                _babackpack_entrypoint_3_raw(player, local_1, local_0, scale, unk_0);
            }
        }
    }
}

}

void func_8009272C(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk11 = arg1;
}

s32 func_80092738(PlayerState* arg0)
{
    return arg0->unk50->unk11;
}

void func_80092744(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk88 = arg1;
}

void func_80092750(PlayerState* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    arg0->unk50->unk89 = arg1;
    arg0->unk50->unk8A = arg2;
    arg0->unk50->unk8B = arg3;
    arg0->unk50->unk8C = arg4;
}

void func_80092778(PlayerState* arg0)
{
    s16 sp1E;
    s16 sp1C;

    _bapreload_entrypoint_0(arg0, player_getTransformation(arg0), &sp1E, &sp1C);
    func_80092EC8(arg0, sp1E);
    func_8009312C(arg0, sp1C);
}

void func_800927C4(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4)
{
    PlayerState* temp_s0;
    f32 sp28[3];
    f32 temp;

    if (character_existsAtIndex(arg4) != 0)
    {
        temp_s0 = character_getPlayerState(arg4);
        ml_vec3f_assign_value(sp28, arg1, arg2, arg3);
        temp_s0->unk50->unk84 = func_80108474(arg0, sp28, 0)->unk0;
        func_800A70D0(temp_s0->unk50->unk84, temp_s0->unk184);
        func_800A7108(temp_s0->unk50->unk84, temp_s0->unk50->unk78);
    }
}

void func_80092864(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk78 = arg1;
    arg0->unk50->unk7C = 1;
}

void func_80092880(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk80 = arg1;
    arg0->unk50->unk81 = 1;
}

void func_80092898(PlayerState* arg0)
{
    _babackpack_entrypoint_9(arg0);
    arg0->unk50->unk11 = 0;
    arg0->unk50->unk14 = 0xFF;
    arg0->unk50->unk10 = 0;
    arg0->unk50->unk16 = 0;
    arg0->unk50->unk12 = 0;
    arg0->unk50->unk13 = 0;
    arg0->unk50->unkC = 0;
    arg0->unk50->unkA2 = 0;
    arg0->unk50->unk9C = 0;
    func_800936E8(arg0, 0);
    func_80093700(arg0, 1);
    arg0->unk50->unk0 = func_800AE020();
    func_800AE6FC(func_800AE080(arg0->unk50->unk0), func_800E09B8(0xA));
    arg0->unk50->unk88 = 0;
    arg0->unk50->unk4 = func_800DBFF8();
    arg0->unk50->unk84 = 0;
    arg0->unk50->unk7C = 0;
    arg0->unk50->unk81 = 0;
    ml_vec3f_clear(arg0->unk50->unk2C);
    ml_vec3f_clear(&arg0->unk50->unk38);
    ml_vec3f_clear(arg0->unk50->unk44);
    arg0->unk50->unk28 = arg0->unk50->unk24 = arg0->unk50->unk20 = 0.0f;
    func_80093370(arg0, 1);
    func_8009337C(arg0, 1);
    func_80093230(arg0, 1.0f);
    arg0->unk50->unk15 = 0;
    func_800931AC(arg0, 1);
    func_80092778(arg0);
    func_80092864(arg0, 1.0f);
}

void func_80092A1C(PlayerState* player)
{
    s32 local_0;

    func_80092EC8(((u8 *)player), 0);
    func_8009359C(((u8 *)player), 0);
    func_800ADFE0_raw((*(s16 *) ((s8 *) ((*(u8 **) ((s8 *) (((u8 *)player)) + (0x50)))) + (0))));
    (*(s16 *) ((s8 *) ((*(u8 **) ((s8 *) (((u8 *)player)) + (0x50)))) + (0))) = 0;
    func_800DBFD8((*(s32 *) ((s8 *) ((*(u8 **) ((s8 *) (((u8 *)player)) + (0x50)))) + (4))));
    (*(s32 *) ((s8 *) ((*(u8 **) ((s8 *) (((u8 *)player)) + (0x50)))) + (4))) = 0;
    local_0 = (*(s32 *) ((s8 *) ((*(u8 **) ((s8 *) (((u8 *)player)) + (0x50)))) + (0x84)));

if (local_0 != 0) {
    func_800A70B0(local_0);
}

(*(s32 *) ((s8 *) ((*(u8 **) ((s8 *) (((u8 *)player)) + (0x50)))) + (0x84))) = 0;
_babackpack_entrypoint_8(((u8 *)player));
}

void func_80092AA4(PlayerState* arg0)
{
    arg0->unk50->unk84 = 0;
}

void func_80092AB0(PlayerState* arg0)
{
    func_800E0ACC(func_80092AD8(arg0));
}

Unkfunc_800E0960_1 *func_80092AD8(PlayerState *player)
{
    return func_800AE6BC(func_800AE080(*(s16 *) (*(u8 **) ((u8 *) player + 0x50))));
}

void* func_80092B04(PlayerState* arg0, s32 arg1)
{
    void* temp_v0;

    if (arg0->unk50->unkC == 0x607)
    {
        return func_80093F7C(arg0);
    }
    temp_v0 = asset_load(arg0->unk50->unkC);
    if (arg1 == 0)
    {
        func_800D62E4(arg0->unk50->unkC, arg1, arg0);
    }
    return temp_v0;
}

s32 func_80092B80(PlayerState* arg0)
{
    return arg0->unk50->unkC;
}

f32 func_80092B8C(PlayerState* arg0, f32* arg1)
{
    ml_vec3f_copy(arg1, arg0->unk50->unk64);
    return arg0->unk50->unk70;
}

s32 func_80092BC4(PlayerState* arg0)
{
    return arg0->unk50->unkC4;
}

f32 func_80092BD0(PlayerState* arg0)
{
    return arg0->unk50->unkC8;
}

f32 func_80092BDC(PlayerState* arg0)
{
    return arg0->unk50->unk1C;
}

f32 func_80092BE8(PlayerState* arg0)
{
    return arg0->unk50->unk28;
}

f32 func_80092BF4(PlayerState* arg0)
{
    return arg0->unk50->unk2C[1];
}

void func_80092C00(PlayerState* arg0, f32* arg1)
{
    func_800921E0(arg0, 0x1, arg1);
}

void func_80092C24(PlayerState* arg0, f32* arg1)
{
    func_800921E0(arg0,0x2,arg1);
}

void func_80092C48(PlayerState* arg0,f32* arg1)
{
    func_800921E0(arg0,0x7,arg1);
}

void func_80092C6C(PlayerState* arg0,f32* arg1)
{
    func_800921E0(arg0,0x6,arg1);
}

void func_80092C90(PlayerState* arg0, f32* arg1, s32 arg2)
{
    func_800DBEFC(arg0->unk50->unk4, arg2, arg1);
    if (ml_vec3f_is_zero(arg1) != 0)
    {
        player_getCoords(arg0, arg1);
    }
}

s32 func_80092CDC(PlayerState* arg0, f32* arg1, s32 arg2)
{
    func_800DBEFC(arg0->unk50->unk4, arg2, arg1);
    return ml_vec3f_is_not_zero(arg1);
}

void func_80092D18(PlayerState* arg0, f32* arg1)
{
    ml_vec3f_copy(arg1, arg0->unk50->unk44);
}

void func_80092D44(PlayerState* arg0, f32* arg1)
{
    f32 sp24[3];
    f32 sp18[3];

    func_800921E0(arg0, 4, &sp18);
    func_800921E0(arg0, 3, &sp24);
    ml_vec3f_sum(arg1, sp18, sp24);
    ml_vec3f_apply_scale(arg1, 0.5f);
}

void func_80092D9C(PlayerState* arg0,s32 arg1)
{
    func_800921E0(arg0,0x3,arg1);
}

void func_80092DC0(PlayerState* arg0,s32 arg1)
{
    func_800921E0(arg0,0x4,arg1);
}

void func_80092DE4(PlayerState* arg0,s32 arg1)
{
    func_800921E0(arg0,0x8,arg1);
}

void func_80092E08(PlayerState* arg0,s32 arg1)
{
    func_800921E0(arg0,0x9,arg1);
}

void func_80092E2C(PlayerState* arg0,s32 arg1)
{
    func_800921E0(arg0,0xA,arg1);
}

s32 func_80092E50(PlayerState* arg0)
{
    return arg0->unk50->unk15;
}

void func_80092E5C(PlayerState* arg0,s32 arg1)
{
    func_800921E0(arg0,0x5,arg1);
}

void func_80092E80(PlayerState* arg0)
{
    func_800AE080(arg0->unk50->unk0);
}

s32 func_80092EA4(PlayerState* arg0)
{
    return arg0->unk50->unk17;
}

s32 func_80092EB0(PlayerState* arg0)
{
    return arg0->unk50->unk18;
}

void func_80092EBC(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk14 = arg1;
}

// Switches the model asset (model_id) of the player model component.
void func_80092EC8(PlayerState* player, s32 model_id)
{
    s32 model_asset;
    s32 unk_0;
    u8 local_1;

if (model_id != *(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0xC)) {
    if (*(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0xC) != 0) {
        func_800D70F8_raw(*(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0xC), 0);
        func_800D6CEC_raw(*(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0xC));
        *(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0xE) = 0;
    }

    local_1 = (*(u8 **) (((u8 *)player) + 0x50))[0x12];
    if (local_1 != 0) {
        func_80100E18_raw((s16) local_1);
        (*(u8 **) (((u8 *)player) + 0x50))[0x12] = 0;
    }

    *(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0xC) = (s16) model_id;
    func_80093FD4(((u8 *)player), model_id);

    if (model_id != 0) {
        model_asset = func_80092B04(((u8 *)player), 0);
        func_800D70F8_raw(*(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0xC), 1);
        func_800ADD80_raw(*(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0), func_800B27E0(model_asset));

        if ((*(u8 **) (((u8 *)player) + 0x50))[0x12] == 0) {
            if (func_800B26F0(model_asset) != 0) {
                unk_0 = 1;
            } else {
                unk_0 = 0;
            }
            (*(u8 **) (((u8 *)player) + 0x50))[0x12] =
                func_80100D24_raw(model_asset, *(s16 *) (*(u8 **) (((u8 *)player) + 0x50) + 0xC), unk_0,
                              func_800A25D0(((u8 *)player)), 0, 0);
        }

        func_800B237C(func_800B2840(model_asset), *(u8 **) (((u8 *)player) + 0x50) + 0x50,
                      *(u8 **) (((u8 *)player) + 0x50) + 0x5C);
        *(f32 *) (*(u8 **) (((u8 *)player) + 0x50) + 0x58) = 0.0f;
        *(f32 *) (*(u8 **) (((u8 *)player) + 0x50) + 0x50) = *(f32 *) (*(u8 **) (((u8 *)player) + 0x50) + 0x58);
        ml_vec3f_copy(*(u8 **) (((u8 *)player) + 0x50) + 0x64, *(u8 **) (((u8 *)player) + 0x50) + 0x50);
        *(f32 *) (*(u8 **) (((u8 *)player) + 0x50) + 0x70) = *(f32 *) (*(u8 **) (((u8 *)player) + 0x50) + 0x5C);
        *(f32 *) (*(u8 **) (((u8 *)player) + 0x50) + 0x60) = *(f32 *) (*(u8 **) (((u8 *)player) + 0x50) + 0x74) =
            func_800B2354(func_800B2840(model_asset));
    }
}

}

void func_80093070(PlayerState* arg0, s32 arg1, s32 arg2, u8* arg3)
{
    ImageStruct* sp34;
    ImageStruct* sp30;
    s32 sp2C;
    s32 sp20;
    u8 temp_v1;
    s32 temp_v0;

    sp34 = asset_load(arg2);
    sp30 = asset_load(arg1);
    temp_v0 = func_800A25D0(arg0);
    temp_v1 = *arg3;
    if (temp_v1 != 0)
    {
        func_80100E18(temp_v1);
    }
    *arg3 = func_80100D24(sp34, arg2, 1, temp_v0, 0, 0);
    sp2C = func_800B2840(sp34);
    func_800B25D8(func_80100A74(*arg3, 0), sp2C, sp30);
}

void func_8009312C(PlayerState* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        if (arg1 != arg0->unk50->unkE)
        {
            arg0->unk50->unkE = arg1;
            func_80093070(arg0, (s32)arg1, arg0->unk50->unkC, &arg0->unk50->unk12);
        }
    }
}

void func_8009316C(PlayerState* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        if (arg1 != arg0->unk50->unk9E)
        {
            arg0->unk50->unk9E = arg1;
            func_80093070(arg0, (s32)arg1, (s32)arg0->unk50->unk9C, &arg0->unk50->unkA0);
        }
    }
}

void func_800931AC(PlayerState* arg0, s32 arg1)
{
    if ((arg1 != arg0->unk50->unk15) && ((arg1 == 2) || (arg0->unk50->unk15 == 2)))
    {
        yaw_setIdeal(arg0, ml_normalizeAngle_f(yaw_get(arg0) + 180.0f));
        yaw_applyIdeal(arg0);
    }
    arg0->unk50->unk15 = (u8)arg1;
}

void func_80093230(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk1C = arg1;
    arg0->unk50->unk70 = arg0->unk50->unk5C * arg0->unk50->unk1C;
    arg0->unk50->unk74 = (arg0->unk50->unk60 * arg0->unk50->unk1C);
    ml_vec3f_apply_scale((f32*)arg0->unk50->unk64, arg0->unk50->unk1C);
}

void func_8009328C(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk28 = ml_normalizeAngle_f(arg1);
}

void func_800932BC(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unkC8 = arg1;
}

void func_800932CC(PlayerState* arg0, s32 arg1)
{
    if (arg1 != arg0->unk50->unkC4)
    {
        if (arg1 != 0)
        {
            arg0->unk50->unkC8 = 0.0f;
        }
        arg0->unk50->unkC4 = arg1;
    }
}

void func_80093300(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk2C[1] = arg1;
    func_8009332C(arg0, arg1);
}

void func_8009332C(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk3C = arg1;
}

void func_8009333C(PlayerState* arg0, f32* arg1)
{
    ml_vec3f_copy(arg0->unk50->unk44, arg1);
}

void func_80093360(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk44[1] = arg1;
}

void func_80093370(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk17 = arg1;
}

void func_8009337C(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk18 = arg1;
}

void func_80093388(PlayerState* arg0)
{
    f32 temp_f12;
    f32 temp_f0;

    temp_f12 = arg0->unk50->unk3C - arg0->unk50->unk2C[1];
    temp_f0 = mlAbsF(temp_f12);
    if (temp_f0 < 0.01f)
    {
        arg0->unk50->unk2C[1] = arg0->unk50->unk3C;
        return;
    }
    else if (temp_f0 > 5.0f)
    {
        temp_f0 = 1.0f;
    }
    if (temp_f12 > 0.0f)
    {
        arg0->unk50->unk2C[1] += temp_f0;
    }
    else
    {
        arg0->unk50->unk2C[1] -= temp_f0;
    }
}

void func_80093448(PlayerState* arg0)
{
    s32 sp2C[3];

    if (arg0->unk50->unk84 == 0)
    {
        player_getCoords(arg0, &sp2C);
        _chbaddiesetup_entrypoint_5((s32)func_800927C4, 0x215, sp2C[0], sp2C[1], sp2C[2], arg0->unk184);
    }
    func_80093388(arg0);
    func_80092018(arg0);
    func_800920C8(arg0);
}

void func_800934C4(PlayerState* arg0)
{
    if (arg0->unk50->unk4 != 0)
    {
        arg0->unk50->unk4 = func_800DC060(arg0->unk50->unk4);
    }
}

void func_80093504(PlayerState* arg0, s32 arg1, s32 arg2)
{
    func_800F23D0(&arg0->unk50->unkCC, arg1, arg2);
}

void func_80093528(PlayerState* arg0)
{
    u8 temp_v1;

    arg0->unk50->unk1A = 0;
    func_800DBEB0(arg0->unk50->unk4);
    arg0->unk50->unk16 = 0;
    arg0->unk50->unkA5 = 0U;
    temp_v1 = arg0->unk50->unkA5;
    arg0->unk50->unkA1 = temp_v1;
    arg0->unk50->unk10 = temp_v1;
}

void func_80093584(PlayerState* arg0)
{
    arg0->unk50->unk94 = 0;
    arg0->unk50->unk8 = arg0->unk50->unk94;
}

// Switches the model asset of the secondary model slot.
void func_8009359C(player, model_id) PlayerState *player;
s32 model_id;
{
    void *local_0;
    LocalSub *local_1;
    s32 unk_0;
    s32 unk_1;
    local_1 = &MODEL(player)->field_90;

if (model_id != local_1->field_C) {
    if (local_1->field_C) {
        if (local_1->field_10) {
            func_80100E18_raw(local_1->field_10);
            local_1->field_10 = 0;
        }
        func_800ADFE0_raw(local_1->field_0);
        local_1->field_0 = 0;
        func_800D70F8_raw(local_1->field_C, 0);
        func_800D6CEC_raw(local_1->field_C);
        local_1->field_C = 0;
        local_1->field_E = 0;
    }
    if (!model_id) {
        local_1->field_12 = 0;
        return;
    }
    local_1->field_C = model_id;
    local_0 = func_80093738_raw(player);
    func_800D70F8_raw(local_1->field_C, 1);
    if (func_800B26F0(local_0))
        unk_0 = 1;
    else
        unk_0 = 0;
    unk_1 = func_800A25D0(player);
    local_1->field_10 = func_80100D24_raw(local_0, local_1->field_C, unk_0, unk_1, 0, 0);
    local_1->field_0 = func_800AE020();
    func_800AE6FC(func_800AE080(local_1->field_0), func_800E09B8_raw(0xC));
}

}

void func_800936CC(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unkA2 = arg1;
}

void func_800936D8(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk98 = arg1;
}

void func_800936E8(PlayerState* arg0, s32 arg1) 
{
    arg0->unk50->unkA3 = arg1;
}

s32 func_800936F4(PlayerState* arg0)
{
    return arg0->unk50->unkA3;
}

void func_80093700(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk19 = arg1;
}

void func_8009370C(PlayerState* arg0)
{
    func_800AE6BC(func_800AE080(arg0->unk50->unk90));
}

void func_80093738(PlayerState* arg0)
{
    asset_load(arg0->unk50->unk9C);
}

// slot 0: main model, slot 1: secondary model.
void func_8009375C(u8 *player, u8 *param_1, s32 slot)
{
    s32 local_0;
    s16 local_1;
    s32 model_asset;
    s32 unk_0;
    s32 unk_1;

    unk_0 = (*(s32 *) ((s8 *) (param_1) + (4))) + 0x40;

switch (slot) {
    case 0:
        model_asset = func_80092B04(player, 0);
        local_1 = *(s16 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0);
        local_0 = baanim_getAnimCtrlPtr(player);
        *(s8 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x10) = 1;
        *(s32 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 8) = unk_0;
        break;
    case 1:
        model_asset = func_80093738_raw(player);
        local_1 = *(s16 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x90);
        local_0 = func_8008D04C(player);
        *(s8 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0xA1) = 1;
        *(s32 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x94) = unk_0;
}

unk_1 = func_800B27E0(model_asset);
func_8008C200_raw(local_1, unk_1, func_8008AEDC(local_0));
func_800AE598(func_800AE080(local_1), param_1 + 4);
}

// Draws one model slot of the player: 0 = main model, 1 = secondary model.
void func_80093864(PlayerState *player, s32 ctx, s32 slot)
{
    f32 local_0[3];
    f32 local_1[3];
    f32 unk_0[3];
    f32 scale;
    void *model;
    void *unk_1;

switch (slot) {
    case 0:
        func_8009216C_raw(player, local_1, local_0);
        scale = MODEL(player)->field_1C;
        model = func_80092B04(player, 1);
        unk_1 = func_800AE080(MODEL(player)->field_0);
        if (model) {
            if (MODEL(player)->field_12) {
                func_800DF720(func_80100AC4(MODEL(player)->field_12));
                func_800DF818(func_80100A74(MODEL(player)->field_12, 0));
            }
            func_800DF714(MODEL(player)->field_8);
            func_800DF72C(unk_1);
            func_800A06E8(player);
            func_800DF47C(func_80092234, player);
            func_800DF440(0);
            if (func_800A946C() == 1)
                func_800DF574(1);
        }
        break;
    case 1:
        scale = MODEL(player)->field_90.field_8;
        model = func_80093738_raw(player);
        unk_1 = func_800AE080(MODEL(player)->field_90.field_0);
        ml_vec3f_copy(local_1, MODEL(player)->field_AC);
        ml_vec3f_copy(local_0, MODEL(player)->field_B8);
        if (model) {
            if (MODEL(player)->field_90.field_10) {
                func_800DF720(func_80100AC4(MODEL(player)->field_90.field_10));
                func_800DF818(func_80100A74(MODEL(player)->field_90.field_10, 0));
            }
            func_800DF714(MODEL(player)->field_90.field_4);
            func_800DF72C(unk_1);
            func_800DF3E0();
            func_800DF47C(func_80092224, player);
            func_800A0714(player, MODEL(player)->field_90.field_C);
        }
}

ml_vec3f_copy(unk_0, MODEL(player)->field_2C);
ml_vec3f_add(local_1, MODEL(player)->field_44);
ml_vec3f_add(unk_0, MODEL(player)->field_44);

if (model) {
    func_800923A8(player, slot == 0);
    func_800DE448_raw(local_1, local_0, scale, unk_0, model);
}

}

void func_80093AB8(player, ctx) PlayerState *player;
s32 ctx;
{
    s32 local_0;
    s32 local_1;
    f32 pos[3];
    LocalModel *model;
    s32 unk_1;

if (MODEL(player)->field_17) {
    local_0 = func_800A89F8();
    model = MODEL(player);
    switch (model->field_90.field_12) {
        case 1:
            local_1 = 3;
            break;
        case 2:
        case 3:
            switch (model->field_19) {
                case 0:
                    local_1 = 3;
                    break;
                case 1:
                    local_1 = 3;
                    if (func_800A4C68(player) == local_0) {
                        if (MODEL(player)->field_90.field_13)
                            local_1 = 1;
                        else if (!MODEL(player)->field_18)
                            local_1 = 0;
                    }
                    break;
            }
            break;
    }
    switch (local_1) {
        case 0:
            return;
        case 1:
            break;
        case 3:
            player_getCoords_raw(player, pos);
            if (!func_800E3E8C(pos, MODEL(player)->field_1C * MODEL(player)->field_74))
                return;
            unk_1 = func_800BEC1C();
            if (unk_1) {
                if (!MODEL(player)->field_90.field_15) {
                    MODEL(player)->field_90.field_15 = 1;
                    ml_vec3f_add(pos, MODEL(player)->field_64);
                    MODEL(player)->field_90.field_14 = _dbzone_entrypoint_4(
                        func_800BEC28(0), pos, MODEL(player)->field_90.field_16);
                }
                if (MODEL(player)->field_90.field_14 &&
                    !_glzone_entrypoint_6(unk_1, MODEL(player)->field_90.field_16,
                                          MODEL(player)->field_90.field_14))
                    return;
            }
    }
    switch (MODEL(player)->field_90.field_12) {
        case 1:
            if (MODEL(player)->field_18 || func_800A4C68(player) != local_0) {
                if (!MODEL(player)->field_10) {
                    func_8008CA98(player);
                    func_8009375C(player, ctx, 0);
                }
                func_80093864(player, ctx, 0);
                if (MODEL(player)->field_90.field_13) {
                    func_8009216C(player, MODEL(player)->field_AC, MODEL(player)->field_B8);
                    if (!MODEL(player)->field_90.field_11) {
                        func_8008D058(player);
                        func_8009375C(player, ctx, 1);
                    }
                    func_80093864(player, ctx, 1);
                }
            }
            break;
        case 2:
            if (local_1 == 3) {
                if (!MODEL(player)->field_10) {
                    _bsfirstp_entrypoint_1(player, 0);
                    func_8009375C(player, ctx, 0);
                }
                func_80093864(player, ctx, 0);
            }
            break;
        case 3:
            if (local_1 == 3) {
                if (!MODEL(player)->field_10) {
                    _bsfirstp_entrypoint_1(player, 0);
                    func_8009375C(player, ctx, 0);
                }
                func_80093864(player, ctx, 0);
            }
    }
}

}

s32 func_80093DF4(PlayerState* arg0, s32 arg1)
{
    return arg1 == arg0->unk50->unkA2 ? 1 : 0;
}

void func_80093E18(u8 *player, s32 ctx)
{
    s8 pad[4];
    s32 unk_1;
    s32 unk_0;
    u8 *model;
    unk_0 = func_800A89F8();
    unk_1 = func_800A88C4(unk_0, func_800A5090(player));
    func_800E44FC(ctx);

if (*(u8 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0xA1) == 0) {
    _bsfirstp_entrypoint_1(player, 1);
    {
        model = *(u8 **) ((s8 *) player + 0x50);
        _bsfirstp_entrypoint_0(player, model + 0xAC, model + 0xB8);
        func_8009375C(player, ctx, 1);
    }
}

func_80093864(player, ctx, 1);
func_800A88C4(unk_0, unk_1);
func_800E44FC(ctx);
}

f32 func_80093ECC(s32 player, s32 *pos, s32 rot, f32 *vec)
{
    func_8009216C(player, pos, rot);
    ml_vec3f_copy(vec, (s32 *) ((u8 *) (((s32 *) player)[0x14]) + 0x2C));
    ml_vec3f_add(pos, (s32 *) ((u8 *) (((s32 *) player)[0x14]) + 0x44));
    ml_vec3f_add(vec, (s32 *) ((u8 *) (((s32 *) player)[0x14]) + 0x44));
    return *(f32 *) ((u8 *) (((s32 *) player)[0x14]) + 0x1C);
}

s32 func_80093F30(s32 index)
{
    int offset_32;
    long long offset;
    int offset_masked;
    offset = index * 4;
    offset_32 = offset;
    offset_masked = offset_32 & 0xFFFFFFFFFFFFFFFF;
    if (bs_getDragonKazooieState()) {
        offset = offset_masked;
        return D_80117DDC[offset];
    }
    {
        return D_80117DD8[offset & 0xFFFFFFFFFFFFFFFF];
    }
}

s32 func_80093F7C_impl(player, flag)
s32 player;
s32 flag;
{
    s32 local_0;

    local_0 = asset_load(*(s32 **) (*(s32 **) (player + 0x50) + 67));

if (flag == 0) {
    func_800D62E4(*(s32 **) (*(s32 **) (player + 0x50) + 67));
}

return local_0;
}

// For model 0x607, picks the model variant from the per-map table; otherwise clears it.
int func_80093FD4(player, model_id)
s32 player;
u32 model_id;
{
    s32 local_0;
    s32 local_1;
    s32 offset;

if (model_id == 0x607) {
    local_0 = map_getCurrent();
    local_1 = 0;
    if (*(s16 *) D_80117DF0 != -1) {
        do {
            if (*(s16 *) (D_80117DF0 + local_1 * 4) == local_0)
                break;
            local_1++;
        } while (*(s16 *) (D_80117DF0 + local_1 * 4) != -1);
    }
    offset = local_1 << 2;
    local_0 = func_80093F30(*(s16 *) (D_80117DF0 + offset + 2));
    func_800941C8(player, local_0);
    return;
}
{
    func_800941C8(player, 0);
}

}

// Chooses the model variant from the camera distance to pos.
void func_80094070(actor, pos) Actor94070 *actor;
f32 *pos;
{
    f32 dist;
    f32 local_0[3];
    s32 local_1;
    s32 variant;

if (actor->local_0->local_0 && timer_reachedZero_dupe(&actor->local_0->local_2)) {
    func_800E3980(local_0);
    dist = ml_vec3f_distance(pos, local_0);
    for (local_1 = 0; local_1 < 2; local_1++) {
        if (dist < D_80117DD0[local_1].local_0)
            break;
    }
    local_1--;
    variant = func_80093F30(local_1);
    if (variant != actor->local_0->local_0) {
        if (func_800942D0(actor, local_1)) {
            if (actor->local_0->local_1 && variant != actor->local_0->local_1) {
                func_800E4BB8(actor->local_0->local_1);
            }
            actor->local_0->local_1 = variant;
            if (func_800E488C(actor->local_0->local_1)) {
                func_800941C8(actor, actor->local_0->local_1);
            }
        } else if (actor->local_0->local_1) {
            func_800E4BB8(actor->local_0->local_1);
            actor->local_0->local_1 = 0;
        }
    } else if (actor->local_0->local_1) {
        func_800E4BB8(actor->local_0->local_1);
        actor->local_0->local_1 = 0;
    }
}

}

void func_800941C8(u8 *player, s32 variant)
{
    s32 unk_0;
    s32 old_variant;
    s32 local_1;
    u8 unk_1;
    u8 *model;

    model = (*(u8 **) ((s8 *) (player) + (0x50)));
    old_variant = (*(s32 *) ((s8 *) (model) + (0x10C)));

if (old_variant != 0) {
    func_800D70F8_raw(old_variant, 0);
    func_800D6CEC_raw(*(s32 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x10C));
    model = *(u8 **) ((s8 *) player + 0x50);
}

unk_1 = (*(u8 *) ((s8 *) (model) + (0x12)));

if (unk_1 != 0) {
    func_80100E18_raw((s16) unk_1);
    *(s8 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x12) = 0;
    model = *(u8 **) ((s8 *) player + 0x50);
}

(*(s32 *) ((s8 *) (model) + (0x10C))) = variant;
(*(s32 *) ((s8 *) ((*(u8 **) ((s8 *) (player) + (0x50)))) + (0x110))) = 0;

if (variant != 0) {
    *(f32 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x114) = 0.0f;
    local_1 = func_80093F7C_2arg(player, 0);
    func_800D70F8_raw(*(s32 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x10C), 1);
    if (func_800B26F0(local_1) != 0) {
        unk_0 = 1;
    } else {
        unk_0 = 0;
    }
    *(s8 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x12) =
        func_80100D24_raw(local_1, *(s32 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x10C), unk_0,
                      func_800A25D0(player), 0, 0);
}

}

// Whether enough heap is free (threshold 0x32000) for the given variant.
s32 func_800942D0(player, index)
u8 *player;
s32 index;
{
    s32 local_0;

    func_8001BDAC(&local_0, 1);

if (*(s32 *) ((s8 *) *(u8 **) ((s8 *) player + 0x50) + 0x110) != 0) {
    local_0 += *(s32 *) ((u8 *) &D_80117DD4 + (index * 0x10));
}

return local_0 >= 0x32001;
}

s32 func_80094340(void)
{
	return 0x4;
}

s32 func_80094348(PlayerState* arg0, s32 arg1)
{
    return arg0->unk64[2] & arg1 ? 1 : 0;
}
void func_80094370(PlayerState* arg0)
{
    func_800946C4(arg0,0);
}

// Ticks the unlimited-egg timer and shows it on the HUD.
void func_80094390(PlayerState* player)
{
    if ((func_800C954C() == 0) && (func_800F6774(*(s32 *) (((u8 *)player) + 0x184)) != 0) &&
        (_batimer_decrement(((u8 *)player), 0xD) != 0)) {
        func_8009E9F0_raw(0.0f);
        func_80094430(((u8 *)player), 0);
        event_sendToActorsOfType_raw(0x1CD, 0x76, 0);
    }

if (func_800C0638() == 0) {
    func_800D2498_raw(0x105, (s32) _batimer_get_raw(((u8 *)player), 0xD), 0);
}

}

// Starts (duration > 0) or ends the unlimited-egg timer.
void func_80094430(s32 player, f32 duration)
{
    if (duration != 0.0f) {
        func_800946C4(player, 2);
    } else {

func_80094370(player);
}
if (duration > 0.0f) {
    func_800947EC(player, 0x10, 1);
    _batimer_set(player, 0xD, duration);
    return;
}
func_800947EC(player, 0x10, 0);
_batimer_set(player, 0xD, 0);
}

s32 func_800944E0(PlayerState* arg0, s32 arg1)
{
    return D_80117E3C[arg1][0];
}

s32 func_800944F8(PlayerState* arg0, s32 arg1)
{
    return D_80117E3C[arg1][1];
}

//Return current egg type
s32 func_80094510(PlayerState* arg0)
{
    //arg0->unk64[0] is the index of the egg cycle pointer to reference. arg0->unk64[1] is the current egg cycle index
    return *(arg0->unk64[1] + D_80117E30[arg0->unk64[0]]);
}

void func_80094538(PlayerState* player)
{
    func_8009E9E4(func_80094510(((s32)player)));
    func_8009E9F0_raw(_batimer_get_raw(((s32)player), 13));
}

// Selects wanted_egg if available, else the first available egg, else index 0.
void func_80094574(PlayerState *param_0, s32 wanted_egg)
{
    s32 local_0;
    LOCAL_INDEX = 0;
    while ((local_0 = func_80094510(param_0)) != 0) {
        if (_gcegg_entrypoint_6(local_0) && local_0 == wanted_egg)
            return;
        LOCAL_INDEX++;
    }
    LOCAL_INDEX = 0;
    while ((local_0 = func_80094510(param_0)) != 0) {
        if (_gcegg_entrypoint_6(local_0))
            return;
        LOCAL_INDEX++;
    }
    LOCAL_INDEX = 0;
}

void func_80094644(PlayerState* player)
{
    s32 timer;
    (*(S_94644 **) ((u8 *) ((void *)player) + 0x64))->unk2 = 0;
    func_80094370(((void *)player));
    func_80094574(((void *)player), func_8009E964_noarg());
    timer = (s32) func_8009E970();
    if (timer != 0) {
        func_80094430(((void *)player), (f32) timer);
    }
    (*(S_94644 **) ((u8 *) ((void *)player) + 0x64))->unk3 = 0;

}

void func_800946C4(PlayerState* arg0, s32 arg1)
{
    switch (arg1)
    {
    case 0:
        func_800947EC(arg0, 1, 0);
        func_800947EC(arg0, 2, 0);
        func_800947EC(arg0, 4, 0);
        func_800947EC(arg0, 8, 0);
        break;
    case 1:
        func_800947EC(arg0, 1, 1);
        func_800947EC(arg0, 2, 1);
        func_800947EC(arg0, 4, 1);
        func_800947EC(arg0, 8, 0);
        break;
    case 2:
        func_800947EC(arg0, 1, 1);
        func_800947EC(arg0, 2, 1);
        func_800947EC(arg0, 4, 1);
        func_800947EC(arg0, 8, 0);
        break;
    }
    arg0->unk64[0] = (u8)arg1;
    arg0->unk64[1] = 0;
}

void func_800947EC(PlayerState* arg0, s32 arg1, s32 arg2)
{
    if (arg2 != 0)
    {
        arg0->unk64[2] |= arg1;
    }
    else
    {
        arg0->unk64[2] &= ~arg1;
    }
}

int func_80094824_impl(s32 player)
{
    if (bainput_func_80097C7C(player)) {
        func_80094A10(player);
        func_80094C88_raw(player);

}
func_80094D04(player);
}

void func_80094864(PlayerState* arg0)
{
	s32 sp24;

	if (func_800F6774(arg0->unk184) != 0)
	{
		if (func_80094348(arg0, 0x10) != 0)
		{
			func_80094390(arg0);
		}
		if (func_80094348(arg0, 8) != 0)
		{
			sp24 = _gcegg_entrypoint_5(func_80094510(arg0));
			if (func_80094348(arg0, 4) == 0)
			{
				inventory_showValue(sp24);
			}
		}
		if (func_80094348(arg0, 1) == 0)
		{
			switch (arg0->unk64[3])
			{
			case 0:
				if (bainput_func_80097C7C(arg0) != 0)
				{
					arg0->unk64[3] = 1U;
					func_80094E40(func_80094510(arg0));
					func_80094C88(arg0);
					return;
				}
				break;
			case 1:
				func_80094824(arg0);
				if (func_80094DA8(arg0) != 0)
				{
					arg0->unk64[3] = 2U;
					func_80094C88(arg0);
					return;
				}
				break;
			case 2:
				func_80094824(arg0);
				if (func_80094DA8(arg0) == 0)
				{
					arg0->unk64[3] = 0U;
				}
				break;
			}
		}
	}
}

int func_800949BC(PlayerState* arg0)
{
	return func_8009E674(arg0, 0x80000) || (_bafpctrl_entrypoint_5(arg0) && _baeggfire_entrypoint_8(arg0));
}

s32 func_80094A10(PlayerState* arg0)
{
	s32 nextEggType;
	s32 startEggType;

	startEggType = func_80094510(arg0);
	if (func_800949BC(arg0) != 0)
	{
		return startEggType;
	}
	do
	{
		//arg0->unk64[1] points to the index in the egg cycle
		arg0->unk64[1]++;
		nextEggType = func_80094510(arg0);
		if (nextEggType == 0)
		{
			arg0->unk64[1] = 0U;
			nextEggType = func_80094510(arg0);
		}
	} //Returns true if we have the ability for the associated egg type
	while (_gcegg_entrypoint_6(nextEggType) == 0);

	if (nextEggType != startEggType)
	{
		func_80094E40(nextEggType);
	}
	return nextEggType;
}

void func_80094AB4(PlayerState* arg0)
{
	s32 eggType;
	if (func_80094348(arg0, 2) == 0)
	{
		eggType = func_80094C64(arg0, (s32)arg0->unk64[1]);
		if (eggType != 0)
		{
			//If egg type is unlocked
			if (_gcegg_entrypoint_6(eggType) != 0)
			{
				//Show amount of eggs we have of the given type
				inventory_showValue(_gcegg_entrypoint_5(eggType));
			}
		}
	}
}

s32 func_80094B14(PlayerState *player)
{
    s32 local_0;
    local_0 = _gcegg_entrypoint_5(func_80094510(player));
    if (baflag_isTrue(player, 0x34) || (!func_80094348(player, 4) && inventory_hasZeroItems(local_0))) {
        inventory_showValue(local_0);
        func_800FC660(0xF);
        return 0;
    }
    if (func_80094510(player) == 5 && _character_findCharOfTransform(0x11) != -1)
        return 0;
    return 1;
}

s32 func_80094BC0(PlayerState *player)
{
    if (func_80094348(player, 4)) {
        return 1;
    }
    return inventory_getValue(_gcegg_entrypoint_5(func_80094510(player)));
}

int func_80094C0C_impl(s32 player, s32 egg)
{
    if (func_80094348(player, 4)) {
        return;
    }
    if (egg != 2 || bs_getDragonKazooieState() == 0) {
        inventory_decrementValue(_gcegg_entrypoint_5(egg));

}
}

//Get the egg type at the given index
s32 func_80094C64(PlayerState* arg0, s32 eggCycleIndex)
{
    return D_80117E30[arg0->unk64[0]][eggCycleIndex];
}

int func_80094C88_impl(player)
s32 player;
{
    s32 local_0;
    s32 local_1;
    s32 egg;
    local_1 = 0;
    egg = func_80094C64_raw(player, 0);
    while (egg != 0) {
        if (_gcegg_entrypoint_6(egg)) {
            local_0 = _gcegg_entrypoint_5(egg);
            inventory_showValue(local_0);
        }

local_1++;
egg = func_80094C64_raw(player, local_1);

}
}

void func_80094D04(player) u8 *player;
{
    s32 local_0;
    s32 local_1;
    s32 unk_0;
    s32 egg;
    s32 i;

    i = 0;
    local_0 = func_80094C64_raw(player, 0);
    egg = local_0;
    if (local_0 != 0) {
        do {
            if ((i != *(u8 *) ((s8 *) *(u8 **) ((s8 *) player + 0x64) + 1)) &&
                (_gcegg_entrypoint_6(egg) != 0)) {
                unk_0 = func_800D27C8(func_800D1C5C(_gcegg_entrypoint_5(egg)));
                if (unk_0 >= 0) {
                    func_800FAA34(unk_0);
                }
            }
            i += 1;
            local_1 = func_80094C64_raw(player, i);
            egg = local_1;
        } while (local_1 != 0);

}
}

s32 func_80094DA8(PlayerState* arg0)
{
	s32 eggType;
	s32 eggCycleIndex;

	eggCycleIndex = 0;
	eggType = func_80094C64(arg0, 0);
	while (eggType != 0)
	{
		//If we have the egg type unlocked and the ui is being shown
		if ((_gcegg_entrypoint_6(eggType) != 0) && (func_800D27F4(func_800D1C5C(_gcegg_entrypoint_5(eggType))) == 0))
		{
			return 0;
		}
		eggCycleIndex += 1;
		eggType = func_80094C64(arg0, eggCycleIndex);
	}
	return 1;
}

void func_80094E40(s32 arg0)
{
    func_800FC660(_gcegg_entrypoint_2(arg0));
}
