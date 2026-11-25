#include "core2/1E6B900.h"

// One model slot of the component.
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
} LocalSub;
typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 pad5[0x3];
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 unk9;
    /* 0xA */ u8 padA[0x2];
    /* 0xC */ Unk80132ED0 *unkC;
} LocalAction;
// PlayerState+0x50 is the player model component (size 0x118, see func_80092010); the header's
// BaUnknown50 lacks some of it.
typedef struct {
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
    /* 0x78 */ LocalAction unk78;
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
    /* 0x8A */ u8 unk8A;
    /* 0x8B */ u8 unk8B;
    /* 0x8C */ u8 unk8C;
    /* 0x90 */ LocalSub unk90;
    /* 0xAC */ f32 unkAC[3];
    /* 0xB8 */ f32 unkB8[3];
    /* 0xC4 */ u8 unkC4;
    /* 0xC8 */ f32 unkC8;
    /* 0xCC */ MtxF unkCC;
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ s32 unk110;
    /* 0x114 */ f32 unk114;
} LocalModel;
extern void func_800A06E8(PlayerState *);
extern void func_800A7130(Unk80132ED0 *, s32);
extern s32 _glzone_entrypoint_6();
extern void _bsfirstp_entrypoint_1(PlayerState *, s32);
typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s32 unkC;
} Entry94070;
typedef struct {
    /* 0x0 */ s16 map;
    /* 0x2 */ s16 index;
} Entry93FD4;
extern void func_800E4BB8(s32);
void func_80093AB8();
int func_80093FD4();
void func_80094070();
void func_800941C8(PlayerState *param_0, s32 param_1);
s32 func_800942D0();
void func_80094430(PlayerState *param_0, f32 param_1);
void func_80094D04();

void func_8009216C(PlayerState* arg0, f32* arg1, f32* arg2);
void func_80092224(PlayerState* arg0);
void func_80092234(PlayerState* arg0);
void func_800923A8(PlayerState* arg0, s32 arg1);
void func_80094370(PlayerState* arg0);
void *func_80093738(PlayerState* arg0);
void func_8009375C(PlayerState *player, GraphicsBuffers *ctx, s32 slot);
void func_80093864(PlayerState *player, GraphicsBuffers *ctx, s32 slot);
f32 func_80093ECC(PlayerState *player, f32 *pos, f32 *rot, f32 *vec);
s32 func_80093F30(s32 index);
void _babackpack_entrypoint_3_raw(PlayerState *, f32 *, f32 *, f32, f32 *);
void *func_80093F7C_2arg(PlayerState *, s32);

// TU-NOTE: the .data of this file is defined here in C, values taken from the ROM.
// D_80117E3D = D_80117E3C + 0x1, D_80117DD4 = D_80117DD0 + 0x4, D_80117DD8 = D_80117DD0 + 0x8,
// D_80117DDC = D_80117DD0 + 0xC are linker symbols (undefined_syms.us.txt) inside these objects.
Entry94070 D_80117DD0[2] = {{0.0f, 80000, 0x62A, 0x838}, {800.0f, 70000, 0x62B, 0x839}};
Entry93FD4 D_80117DF0[12] = {{0xB8, 1},  {0xD6, 1},  {0x1A7, 1}, {0x1A8, 1}, {0x1A9, 1}, {0x112, 1},
                             {0x127, 1}, {0x128, 1}, {0x136, 1}, {-1, 0},    {0, 0},     {0, 0}};
u8 D_80117E20[8] = {1, 2, 4, 3, 5, 0, 0, 0};
u8 D_80117E28[4] = {1, 0, 0, 0};
u8 D_80117E2C[4] = {7, 0, 0, 0};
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

if (((LocalModel *) player->unk50)->unk90.unk12) {
    func_80093AB8(player, param_1);
    return;
}

if (func_800A89F8() != func_800A4C68(player) || ((LocalModel *) player->unk50)->unk18) {
    if (((LocalModel *) player->unk50)->unk17) {
        local_5.action = &((LocalModel *) player->unk50)->unk78;
        if (((LocalModel *) player->unk50)->unk78.unkC) {
            if (local_5.action->unk4) {
                local_5.action->unk4 = 0;
                func_800A7108(local_5.action->unkC, local_5.action->unk0);
            } else if (local_5.action->unk9) {
                local_5.action->unk9 = 0;
                func_800A7130(local_5.action->unkC, local_5.action->unk8);
            }
        }
        scale = ((LocalModel *) player->unk50)->unk1C;
        func_8009216C(player, local_1, local_0);
        func_80094070(player, local_1);
        ml_vec3f_copy(unk_0, ((LocalModel *) player->unk50)->unk2C);
        ml_vec3f_add(local_1, ((LocalModel *) player->unk50)->unk44);
        ml_vec3f_add(unk_0, ((LocalModel *) player->unk50)->unk44);
        if (func_800E3E8C(local_1, ((LocalModel *) player->unk50)->unk74 * ((LocalModel *) player->unk50)->unk1C) &&
            ((LocalModel *) player->unk50)->unkC) {
            local_5.model = func_80092B04(player, 1);
            if (!((LocalModel *) player->unk50)->unk10) {
                func_8008CA98(player);
                func_8008C200(((LocalModel *) player->unk50)->unk0, func_800B27E0(local_5.model),
                              func_8008AEDC(baanim_getAnimCtrlPtr(player)));
                ((LocalModel *) player->unk50)->unk13 ^= 1;
            }
            ((LocalModel *) player->unk50)->unk10 = 1;
            func_800A06E8(player);
            if (((LocalModel *) player->unk50)->unkC4) {
                ml_vec3f_assign_value(yaw_vec, 0, local_0[1], 0);
                local_0[1] = ((LocalModel *) player->unk50)->unkC8;
                func_800DF4CC(yaw_vec);
            }
            if (((LocalModel *) player->unk50)->unk12)
                func_800DF818(func_80100A74(((LocalModel *) player->unk50)->unk12, 0));
            func_800DF72C(func_800AE080(((LocalModel *) player->unk50)->unk0));
            func_800DF47C(func_80092234, player);
            func_800923A8(player, 1);
            func_800DF720(func_80100AC4(((LocalModel *) player->unk50)->unk12));
            func_800DF440(0);
            func_800DE448(local_1, local_0, scale, unk_0, local_5.model);
            if (((LocalModel *) player->unk50)->unk11) {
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
    Unk80132ED0 *local_0;

    func_80092EC8(player, 0);
    func_8009359C(player, 0);
    func_800ADFE0(((LocalModel *) player->unk50)->unk0);
    ((LocalModel *) player->unk50)->unk0 = 0;
    func_800DBFD8(player->unk50->unk4);
    player->unk50->unk4 = 0;
    local_0 = player->unk50->unk84;

if (local_0 != 0) {
    func_800A70B0(local_0);
}

player->unk50->unk84 = 0;
_babackpack_entrypoint_8(player);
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
    return func_800AE6BC(func_800AE080(((LocalModel *) player->unk50)->unk0));
}

void* func_80092B04(PlayerState* arg0, s32 arg1)
{
    void* temp_v0;

    if (arg0->unk50->unkC == 0x607)
    {
        return func_80093F7C_2arg(arg0, arg1);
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

void func_80092D9C(PlayerState* arg0,f32 *arg1)
{
    func_800921E0(arg0,0x3,arg1);
}

void func_80092DC0(PlayerState* arg0,f32 *arg1)
{
    func_800921E0(arg0,0x4,arg1);
}

void func_80092DE4(PlayerState* arg0,f32 *arg1)
{
    func_800921E0(arg0,0x8,arg1);
}

void func_80092E08(PlayerState* arg0,f32 *arg1)
{
    func_800921E0(arg0,0x9,arg1);
}

void func_80092E2C(PlayerState* arg0,f32 *arg1)
{
    func_800921E0(arg0,0xA,arg1);
}

s32 func_80092E50(PlayerState* arg0)
{
    return arg0->unk50->unk15;
}

void func_80092E5C(PlayerState* arg0,f32 *arg1)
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
    ModelBin *model_asset;
    s32 unk_0;
    u8 local_1;

if (model_id != player->unk50->unkC) {
    if (player->unk50->unkC != 0) {
        func_800D70F8(player->unk50->unkC, 0);
        func_800D6CEC(player->unk50->unkC);
        player->unk50->unkE = 0;
    }

    local_1 = player->unk50->unk12;
    if (local_1 != 0) {
        func_80100E18((s16) local_1);
        player->unk50->unk12 = 0;
    }

    player->unk50->unkC = (s16) model_id;
    func_80093FD4(player, model_id);

    if (model_id != 0) {
        model_asset = func_80092B04(player, 0);
        func_800D70F8(player->unk50->unkC, 1);
        func_800ADD80(((LocalModel *) player->unk50)->unk0, func_800B27E0(model_asset));

        if (player->unk50->unk12 == 0) {
            if (func_800B26F0(model_asset) != 0) {
                unk_0 = 1;
            } else {
                unk_0 = 0;
            }
            player->unk50->unk12 =
                func_80100D24(model_asset, player->unk50->unkC, unk_0,
                              func_800A25D0(player), 0, 0);
        }

        func_800B237C(func_800B2840(model_asset), ((LocalModel *) player->unk50)->unk50,
                      &player->unk50->unk5C);
        ((LocalModel *) player->unk50)->unk50[2] = 0.0f;
        ((LocalModel *) player->unk50)->unk50[0] = ((LocalModel *) player->unk50)->unk50[2];
        ml_vec3f_copy(((LocalModel *) player->unk50)->unk64, ((LocalModel *) player->unk50)->unk50);
        player->unk50->unk70 = player->unk50->unk5C;
        player->unk50->unk60 = player->unk50->unk74 =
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

void func_80093504(PlayerState* arg0, s32 *arg1, s32 *arg2)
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
    ModelBin *local_0;
    LocalSub *local_1;
    s32 unk_0;
    s32 unk_1;
    local_1 = &((LocalModel *) player->unk50)->unk90;

if (model_id != local_1->unkC) {
    if (local_1->unkC) {
        if (local_1->unk10) {
            func_80100E18(local_1->unk10);
            local_1->unk10 = 0;
        }
        func_800ADFE0(local_1->unk0);
        local_1->unk0 = 0;
        func_800D70F8(local_1->unkC, 0);
        func_800D6CEC(local_1->unkC);
        local_1->unkC = 0;
        local_1->unkE = 0;
    }
    if (!model_id) {
        local_1->unk12 = 0;
        return;
    }
    local_1->unkC = model_id;
    local_0 = func_80093738(player);
    func_800D70F8(local_1->unkC, 1);
    if (func_800B26F0(local_0))
        unk_0 = 1;
    else
        unk_0 = 0;
    unk_1 = func_800A25D0(player);
    local_1->unk10 = func_80100D24(local_0, local_1->unkC, unk_0, unk_1, 0, 0);
    local_1->unk0 = func_800AE020();
    func_800AE6FC(func_800AE080(local_1->unk0), func_800E09B8(0xC));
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

void *func_80093738(PlayerState* arg0)
{
    return asset_load(arg0->unk50->unk9C);
}

// slot 0: main model, slot 1: secondary model.
void func_8009375C(PlayerState *player, GraphicsBuffers *ctx, s32 slot)
{
    AnimCtrl *local_0;
    s16 local_1;
    ModelBin *model_asset;
    Mtx *unk_0;
    void *unk_1;

    unk_0 = ctx->mtx + 1;

switch (slot) {
    case 0:
        model_asset = func_80092B04(player, 0);
        local_1 = ((LocalModel *) player->unk50)->unk0;
        local_0 = baanim_getAnimCtrlPtr(player);
        player->unk50->unk10 = 1;
        ((LocalModel *) player->unk50)->unk8 = unk_0;
        break;
    case 1:
        model_asset = func_80093738(player);
        local_1 = ((LocalModel *) player->unk50)->unk90.unk0;
        local_0 = func_8008D04C(player);
        player->unk50->unkA1 = 1;
        ((LocalModel *) player->unk50)->unk90.unk4 = unk_0;
}

unk_1 = func_800B27E0(model_asset);
func_8008C200(local_1, unk_1, func_8008AEDC(local_0));
func_800AE598(func_800AE080(local_1), &ctx->mtx);
}

// Draws one model slot of the player: 0 = main model, 1 = secondary model.
void func_80093864(PlayerState *player, GraphicsBuffers *ctx, s32 slot)
{
    f32 local_0[3];
    f32 local_1[3];
    f32 unk_0[3];
    f32 scale;
    ModelBin *model;
    AnimMtxList *unk_1;

switch (slot) {
    case 0:
        func_8009216C(player, local_1, local_0);
        scale = ((LocalModel *) player->unk50)->unk1C;
        model = func_80092B04(player, 1);
        unk_1 = func_800AE080(((LocalModel *) player->unk50)->unk0);
        if (model) {
            if (((LocalModel *) player->unk50)->unk12) {
                func_800DF720(func_80100AC4(((LocalModel *) player->unk50)->unk12));
                func_800DF818(func_80100A74(((LocalModel *) player->unk50)->unk12, 0));
            }
            func_800DF714(((LocalModel *) player->unk50)->unk8);
            func_800DF72C(unk_1);
            func_800A06E8(player);
            func_800DF47C(func_80092234, player);
            func_800DF440(0);
            if (func_800A946C() == 1)
                func_800DF574(1);
        }
        break;
    case 1:
        scale = ((LocalModel *) player->unk50)->unk90.unk8;
        model = func_80093738(player);
        unk_1 = func_800AE080(((LocalModel *) player->unk50)->unk90.unk0);
        ml_vec3f_copy(local_1, ((LocalModel *) player->unk50)->unkAC);
        ml_vec3f_copy(local_0, ((LocalModel *) player->unk50)->unkB8);
        if (model) {
            if (((LocalModel *) player->unk50)->unk90.unk10) {
                func_800DF720(func_80100AC4(((LocalModel *) player->unk50)->unk90.unk10));
                func_800DF818(func_80100A74(((LocalModel *) player->unk50)->unk90.unk10, 0));
            }
            func_800DF714(((LocalModel *) player->unk50)->unk90.unk4);
            func_800DF72C(unk_1);
            func_800DF3E0();
            func_800DF47C(func_80092224, player);
            func_800A0714(player, ((LocalModel *) player->unk50)->unk90.unkC);
        }
}

ml_vec3f_copy(unk_0, ((LocalModel *) player->unk50)->unk2C);
ml_vec3f_add(local_1, ((LocalModel *) player->unk50)->unk44);
ml_vec3f_add(unk_0, ((LocalModel *) player->unk50)->unk44);

if (model) {
    func_800923A8(player, slot == 0);
    func_800DE448(local_1, local_0, scale, unk_0, model);
}

}

void func_80093AB8(player, ctx) PlayerState *player;
GraphicsBuffers *ctx;
{
    s32 local_0;
    s32 local_1;
    f32 pos[3];
    LocalModel *model;
    s32 unk_1;

if (((LocalModel *) player->unk50)->unk17) {
    local_0 = func_800A89F8();
    model = ((LocalModel *) player->unk50);
    switch (model->unk90.unk12) {
        case 1:
            local_1 = 3;
            break;
        case 2:
        case 3:
            switch (model->unk19) {
                case 0:
                    local_1 = 3;
                    break;
                case 1:
                    local_1 = 3;
                    if (func_800A4C68(player) == local_0) {
                        if (((LocalModel *) player->unk50)->unk90.unk13)
                            local_1 = 1;
                        else if (!((LocalModel *) player->unk50)->unk18)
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
            player_getCoords(player, pos);
            if (!func_800E3E8C(pos, ((LocalModel *) player->unk50)->unk74 * ((LocalModel *) player->unk50)->unk1C))
                return;
            unk_1 = func_800BEC1C();
            if (unk_1) {
                if (!((LocalModel *) player->unk50)->unk90.unk15) {
                    ((LocalModel *) player->unk50)->unk90.unk15 = 1;
                    ml_vec3f_add(pos, ((LocalModel *) player->unk50)->unk64);
                    ((LocalModel *) player->unk50)->unk90.unk14 = _dbzone_entrypoint_4(
                        func_800BEC28(0), pos, ((LocalModel *) player->unk50)->unk90.unk16);
                }
                if (((LocalModel *) player->unk50)->unk90.unk14 &&
                    !_glzone_entrypoint_6(unk_1, ((LocalModel *) player->unk50)->unk90.unk16,
                                          ((LocalModel *) player->unk50)->unk90.unk14))
                    return;
            }
    }
    switch (((LocalModel *) player->unk50)->unk90.unk12) {
        case 1:
            if (((LocalModel *) player->unk50)->unk18 || func_800A4C68(player) != local_0) {
                if (!((LocalModel *) player->unk50)->unk10) {
                    func_8008CA98(player);
                    func_8009375C(player, ctx, 0);
                }
                func_80093864(player, ctx, 0);
                if (((LocalModel *) player->unk50)->unk90.unk13) {
                    func_8009216C(player, ((LocalModel *) player->unk50)->unkAC, ((LocalModel *) player->unk50)->unkB8);
                    if (!((LocalModel *) player->unk50)->unk90.unk11) {
                        func_8008D058(player);
                        func_8009375C(player, ctx, 1);
                    }
                    func_80093864(player, ctx, 1);
                }
            }
            break;
        case 2:
            if (local_1 == 3) {
                if (!((LocalModel *) player->unk50)->unk10) {
                    _bsfirstp_entrypoint_1(player, 0);
                    func_8009375C(player, ctx, 0);
                }
                func_80093864(player, ctx, 0);
            }
            break;
        case 3:
            if (local_1 == 3) {
                if (!((LocalModel *) player->unk50)->unk10) {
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

void func_80093E18(PlayerState *player, GraphicsBuffers *ctx)
{
    s8 pad[4];
    s32 unk_1;
    s32 unk_0;
    LocalModel *model;
    unk_0 = func_800A89F8();
    unk_1 = func_800A88C4(unk_0, func_800A5090(player));
    func_800E44FC(ctx);

if (player->unk50->unkA1 == 0) {
    _bsfirstp_entrypoint_1(player, 1);
    {
        model = (LocalModel *) player->unk50;
        _bsfirstp_entrypoint_0(player, model->unkAC, model->unkB8);
        func_8009375C(player, ctx, 1);
    }
}

func_80093864(player, ctx, 1);
func_800A88C4(unk_0, unk_1);
func_800E44FC(ctx);
}

f32 func_80093ECC(PlayerState *player, f32 *pos, f32 *rot, f32 *vec)
{
    func_8009216C(player, pos, rot);
    ml_vec3f_copy(vec, player->unk50->unk2C);
    ml_vec3f_add(pos, player->unk50->unk44);
    ml_vec3f_add(vec, player->unk50->unk44);
    return player->unk50->unk1C;
}

s32 func_80093F30(s32 index)
{
    if (bs_getDragonKazooieState()) {
        return D_80117DD0[index].unkC;
    }
    return D_80117DD0[index].unk8;
}

void *func_80093F7C_impl(player, flag)
PlayerState *player;
s32 flag;
{
    void *local_0;

    local_0 = asset_load(((LocalModel *) player->unk50)->unk10C);

if (flag == 0) {
    func_800D62E4(((LocalModel *) player->unk50)->unk10C);
}

return local_0;
}

// For model 0x607, picks the model variant from the per-map table; otherwise clears it.
int func_80093FD4(player, model_id)
PlayerState *player;
u32 model_id;
{
    s32 local_0;
    s32 local_1;

if (model_id == 0x607) {
    local_0 = map_getCurrent();
    local_1 = 0;
    if (D_80117DF0[0].map != -1) {
        do {
            if (D_80117DF0[local_1].map == local_0)
                break;
            local_1++;
        } while (D_80117DF0[local_1].map != -1);
    }
    local_0 = func_80093F30(D_80117DF0[local_1].index);
    func_800941C8(player, local_0);
    return;
}
{
    func_800941C8(player, 0);
}

}

// Chooses the model variant from the camera distance to pos.
void func_80094070(player, pos) PlayerState *player;
f32 *pos;
{
    f32 dist;
    f32 local_0[3];
    s32 local_1;
    s32 variant;

if (((LocalModel *) player->unk50)->unk10C && timer_reachedZero_dupe(&((LocalModel *) player->unk50)->unk114)) {
    func_800E3980(local_0);
    dist = ml_vec3f_distance(pos, local_0);
    for (local_1 = 0; local_1 < 2; local_1++) {
        if (dist < D_80117DD0[local_1].unk0)
            break;
    }
    local_1--;
    variant = func_80093F30(local_1);
    if (variant != ((LocalModel *) player->unk50)->unk10C) {
        if (func_800942D0(player, local_1)) {
            if (((LocalModel *) player->unk50)->unk110 && variant != ((LocalModel *) player->unk50)->unk110) {
                func_800E4BB8(((LocalModel *) player->unk50)->unk110);
            }
            ((LocalModel *) player->unk50)->unk110 = variant;
            if (func_800E488C(((LocalModel *) player->unk50)->unk110)) {
                func_800941C8(player, ((LocalModel *) player->unk50)->unk110);
            }
        } else if (((LocalModel *) player->unk50)->unk110) {
            func_800E4BB8(((LocalModel *) player->unk50)->unk110);
            ((LocalModel *) player->unk50)->unk110 = 0;
        }
    } else if (((LocalModel *) player->unk50)->unk110) {
        func_800E4BB8(((LocalModel *) player->unk50)->unk110);
        ((LocalModel *) player->unk50)->unk110 = 0;
    }
}

}

void func_800941C8(PlayerState *player, s32 variant)
{
    s32 unk_0;
    s32 old_variant;
    ModelBin *local_1;
    u8 unk_1;
    LocalModel *model;

    model = (LocalModel *) player->unk50;
    old_variant = model->unk10C;

if (old_variant != 0) {
    func_800D70F8(old_variant, 0);
    func_800D6CEC(((LocalModel *) player->unk50)->unk10C);
    model = (LocalModel *) player->unk50;
}

unk_1 = model->unk12;

if (unk_1 != 0) {
    func_80100E18((s16) unk_1);
    player->unk50->unk12 = 0;
    model = (LocalModel *) player->unk50;
}

model->unk10C = variant;
((LocalModel *) player->unk50)->unk110 = 0;

if (variant != 0) {
    ((LocalModel *) player->unk50)->unk114 = 0.0f;
    local_1 = func_80093F7C_2arg(player, 0);
    func_800D70F8(((LocalModel *) player->unk50)->unk10C, 1);
    if (func_800B26F0(local_1) != 0) {
        unk_0 = 1;
    } else {
        unk_0 = 0;
    }
    player->unk50->unk12 =
        func_80100D24(local_1, ((LocalModel *) player->unk50)->unk10C, unk_0,
                      func_800A25D0(player), 0, 0);
}

}

// Whether enough heap is free (threshold 0x32000) for the given variant.
s32 func_800942D0(player, index)
PlayerState *player;
s32 index;
{
    s32 local_0;

    func_8001BDAC(&local_0, 1);

if (((LocalModel *) player->unk50)->unk110 != 0) {
    local_0 += D_80117DD0[index].unk4;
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
    if ((func_800C954C() == 0) && (func_800F6774(player->unk184) != 0) &&
        (_batimer_decrement(player, 0xD) != 0)) {
        func_8009E9F0(0.0f);
        func_80094430(player, 0);
        event_sendToActorsOfType(0x1CD, 0x76, 0);
    }

if (func_800C0638() == 0) {
    func_800D2498(0x105, (s32) _batimer_get(player, 0xD), 0);
}

}

// Starts (duration > 0) or ends the unlimited-egg timer.
void func_80094430(PlayerState *player, f32 duration)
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
    func_8009E9E4(func_80094510(player));
    func_8009E9F0(_batimer_get(player, 13));
}

// Selects wanted_egg if available, else the first available egg, else index 0.
void func_80094574(PlayerState *param_0, s32 wanted_egg)
{
    s32 local_0;
    param_0->unk64[1] = 0;
    while ((local_0 = func_80094510(param_0)) != 0) {
        if (_gcegg_entrypoint_6(local_0) && local_0 == wanted_egg)
            return;
        param_0->unk64[1]++;
    }
    param_0->unk64[1] = 0;
    while ((local_0 = func_80094510(param_0)) != 0) {
        if (_gcegg_entrypoint_6(local_0))
            return;
        param_0->unk64[1]++;
    }
    param_0->unk64[1] = 0;
}

void func_80094644(PlayerState* player)
{
    s32 timer;
    player->unk64[2] = 0;
    func_80094370(player);
    func_80094574(player, func_8009E964());
    timer = (s32) func_8009E970();
    if (timer != 0) {
        func_80094430(player, (f32) timer);
    }
    player->unk64[3] = 0;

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

int func_80094824_impl(PlayerState *player)
{
    if (bainput_func_80097C7C(player)) {
        func_80094A10(player);
        func_80094C88(player);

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

int func_80094C0C_impl(PlayerState *player, s32 egg)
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
PlayerState *player;
{
    s32 local_0;
    s32 local_1;
    s32 egg;
    local_1 = 0;
    egg = func_80094C64(player, 0);
    while (egg != 0) {
        if (_gcegg_entrypoint_6(egg)) {
            local_0 = _gcegg_entrypoint_5(egg);
            inventory_showValue(local_0);
        }

local_1++;
egg = func_80094C64(player, local_1);

}
}

void func_80094D04(player) PlayerState *player;
{
    s32 local_0;
    s32 local_1;
    s32 unk_0;
    s32 egg;
    s32 i;

    i = 0;
    local_0 = func_80094C64(player, 0);
    egg = local_0;
    if (local_0 != 0) {
        do {
            if ((i != player->unk64[1]) &&
                (_gcegg_entrypoint_6(egg) != 0)) {
                unk_0 = func_800D27C8(func_800D1C5C(_gcegg_entrypoint_5(egg)));
                if (unk_0 >= 0) {
                    func_800FAA34(unk_0);
                }
            }
            i += 1;
            local_1 = func_80094C64(player, i);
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
