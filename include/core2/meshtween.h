#ifndef __CORE2_MESHTWEEN_H__
#define __CORE2_MESHTWEEN_H__
#include "core2/mlgeom.h"
#include "gl/idmake.h"
#include "core2/map/gsworld.h"
#include "core2/sfx/source.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} unkStruct800EC898_var_t0;

typedef struct {
    s16 unk0[3];
    s16 unk6[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
} unkStruct800EC898;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
} unkStruct800ECD60_var1;

typedef struct unkStruct800ECD60 {
    u8  unk0;
    u8  pad01[3];
    f32 unk4;
    f32 unk8;
    void (*unkC)(void*);
    void (*unk10)(void*);
    s16 unk14[3];
    s16 unk1A[3];

    f32 unk20;
    f32 unk24;

    u8  unk28;
    u8  unk29;
    u8  pad2A[2];

    f32 unk2C;
    f32 unk30;
    f32 unk34;

    f32 unk38;
    f32 unk3C;
    f32 unk40;

    f32 unk44;
    f32 unk48;
    s16 unk4C;
    s16 unk4E;
    f32 unk50[4];
    f32 unk60[4];
    f32 unk70;
    f32 unk74;
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    f32 unk90;
    f32 unk94;
    f32 unk98;
    f32 unk9C;
} unkStruct800ECD60;

typedef struct 
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} unkStruct800EDE54_arg1;

typedef struct 
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} unkStruct800EDE54_arg2;
void func_800EC890(void *);
void func_800EC898(unkStruct800EC898 *, s32, struct GlIdMake *, s32);
void func_800EC9E0(void *, struct GlIdMake *, s32);
void func_800ED964(unkStruct800ECD60*);
void func_800EDAF4(unkStruct800ECD60 *);
void func_800EDB20(unkStruct800ECD60 *, s32, struct GlIdMake *, s32);
void func_800EDCB8(unkStruct800ECD60*, f32);
void func_800EDCEC(unkStruct800ECD60*, f32);
void func_800EDDDC(unkStruct800ECD60*, f32*, f32*, f32);
void func_800EE010(unkStruct800ECD60*);
void func_800EE040(unkStruct800ECD60* arg0, SfxId arg1, f32 arg2, f32 arg3);
void func_800EE108(unkStruct800ECD60 *, struct GlIdMake *, s32);

#endif