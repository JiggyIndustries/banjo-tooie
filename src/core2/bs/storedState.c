// Probably the global (not per-player) player session state in bss 0x80127040-0x80127080:
// misc floats/flags with simple accessors, plus a stack of (map, entrance) return points.
#include "core2/bs/storedState.h"

#ifdef AVOID_UB
#define func_8009EC60_raw func_8009EC60
#else
// func_8009EC60 taking words.
void func_8009EC60_raw(s32, s32);
#endif

UnkD_80127040 D_80127040;
UnkD_80127068 D_80127068;

// Global player session variables with init and level reset.
// Resets the per-session floats and flags.
void func_8009E880(void)
{
    D_80127068.unkC = 1;
    D_80127068.unkD = 0;
    D_80127040.transformation = 1;
    D_80127040.unk0 = 0.0f;
    D_80127040.unk4 = 0.0f;
    D_80127040.unk8 = 0.0f;
}

void func_8009E8B4(void)
{
    func_800C6E58();
}

// Resets the player globals on game start.
void func_8009E8D4(void)
{
    ability_giveStartingAbilities();
    D_80127040.transformation = gameState_getTransformation();
    D_80127040.unk0 = 0.0f;
    D_80127040.unk4 = 0.0f;
    D_80127040.unk8 = 0.0f;
    D_80127068.unk18 = 0;
    D_80127068.unkC = 0;
    D_80127068.unkD = 0;
    D_80127068.unkE = 0;
    D_80127068.unkF = 0;
    D_80127068.unk10 = 1;
    D_80127068.unk0 = 0.0f;
    D_80127068.unk4 = 0.0f;
    D_80127068.unk8 = 0.0f;
    flag_setValueFalse(FLAG_3EC_ABILITY_DRAGON_KAZOOIE);
    func_8009EAE8(0);
}

u8 func_8009E958(void) {
    return D_80127040.transformation;
}

u8 func_8009E964(void) {
    return D_80127068.unk10;
}

f32 func_8009E970(void) {
    return D_80127040.unk8;
}

f32 func_8009E97C(void)
{
    return D_80127040.unk0;
}

f32 func_8009E988(void) {
    return D_80127040.unk4;
}

u8 func_8009E994(void) {
    return D_80127068.unkD;
}

void func_8009E9A0(void) {
}

void func_8009E9A8(void) {
    func_8009E9FC(0.0f);
    func_8009EB0C(0.0f);
}

void func_8009E9D8(TransformationId arg0) {
    D_80127040.transformation = arg0;
}

void func_8009E9E4(s32 arg0) {
    D_80127068.unk10 = arg0;
}

void func_8009E9F0(f32 arg0) {
    D_80127040.unk8 = arg0;
}

void func_8009E9FC(f32 unk_0)
{
    D_80127040.unk0 = unk_0;
}

void func_8009EA08(f32 arg0) {
    D_80127068.unk8 = arg0;
}

f32 func_8009EA14(void) {
    return D_80127068.unk4;
}

u8 func_8009EA20(void) {
    return D_80127068.unkF;
}

// Returns the Dragon Kazooie ability flag.
s32 bs_getDragonKazooieState(void)
{
    return flag_getValue(FLAG_3EC_ABILITY_DRAGON_KAZOOIE);
}

u8 func_8009EA4C(void) {
    return D_80127068.unkC;
}

s32 func_8009EA58(void)
{
    return D_80127068.unk18;
}

s32 func_8009EA64(void) {
    return D_80127068.unk14;
}

u8 func_8009EA70(void) {
    return D_80127068.unkE;
}

f32 func_8009EA7C(void)
{
    return D_80127068.unk0;
}

f32 func_8009EA88(void) {
    return D_80127068.unk8;
}

void func_8009EA94(f32 arg0) {
    D_80127068.unk4 = arg0;
}

void func_8009EAA0(s32 arg0) {
    D_80127068.unkF = arg0;
}

// Sets the Dragon Kazooie ability flag.
void bs_setDragonKazooieState(s32 arg0) {
    flag_setValue(FLAG_3EC_ABILITY_DRAGON_KAZOOIE, arg0);
}

void func_8009EAD0(s32 arg0) {
    D_80127068.unkC = arg0;
}

void func_8009EADC(s32 arg0) {
    D_80127068.unk18 = arg0;
}

void func_8009EAE8(PropId arg0) {
    D_80127068.unk14 = arg0;
}

void func_8009EAF4(s32 arg0) {
    D_80127068.unkE = arg0;
}

void func_8009EB00(f32 unk_0)
{
    D_80127068.unk0 = unk_0;
}

void func_8009EB0C(f32 arg0) {
    D_80127040.unk4 = arg0;
}

void func_8009EB18(s32 arg0) {
    D_80127068.unkD = arg0;
}

// Stack of (map, entrance) return points for leaving transformations and sub-areas.
// Pushes a (map, entrance) return point.
void func_8009EB24(s16 map_id, s16 entrance_id)
{
    s32 i;
    for (i = 3; i != 0; i--) {
        D_80127040.points[i].word = D_80127040.points[i - 1].word;
    }
    D_80127040.count++;
    func_8009EC60_raw(map_id, entrance_id);
}

void func_8009EB8C(s16 map_id, s16 entrance_id)
{
    func_8009EC3C();
    D_80127040.count++;
    func_8009EC60_raw(map_id, entrance_id);
}

// Pops the top return point.
void func_8009EBD0(void)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        D_80127040.points[i].word = D_80127040.points[i + 1].word;
    }

    D_80127040.count--;
}

s32 func_8009EC08(s16 *out_map_id, s16 *out_entrance_id)
{
    if (D_80127040.points[0].map != 0) {
        *out_map_id = D_80127040.points[0].map;
        *out_entrance_id = D_80127040.points[0].entrance;
        return 1;
    }
    return 0;
}

void func_8009EC3C(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        D_80127040.points[i].word = 0;
    }
    D_80127040.count = 0;
}

void func_8009EC60(s16 map_id, s16 entrance_id)
{
    D_80127040.points[0].map = map_id;
    D_80127040.points[0].entrance = entrance_id;
}

u8 func_8009EC7C(void) {
    return D_80127040.count;
}

// Replaces the return point matching (map, entrance).
s32 func_8009EC88(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; i < D_80127040.count; i++) {
        if (arg0 == D_80127040.points[i].map && arg1 == D_80127040.points[i].entrance) {
            D_80127040.points[i].map = arg2;
            D_80127040.points[i].entrance = arg3;
            return 1;
        }
    }

    return 0;
}
