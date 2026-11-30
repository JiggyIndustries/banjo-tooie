#include "core2/model/modelbin.h"

struct DbAnim *func_800B26F0(ModelBin* arg0)
{
    if (arg0->unk28 == 0)
    {
        return NULL;
    }
    return (struct DbAnim *) ((u8 *) arg0 + arg0->unk28);
}

s16 func_800B270C(ModelBin* arg0)
{
    return arg0->unkA;
}

void* func_800B2714(ModelBin* arg0)
{
    return (void*)((u8 *) arg0 + arg0->unkC);
}

struct CollisionList *func_800B2720(ModelBin* arg0)
{
    if (arg0 == NULL)
    {
        return NULL;
    }
    if (arg0->unk1C == 0)
    {
        return NULL;
    }
    return (struct CollisionList *) ((u8 *) arg0 + arg0->unk1C);
}

struct DbId *func_800B274C(ModelBin* arg0)
{
    if (arg0->unk24 == 0)
    {
        return NULL;
    }
    return (struct DbId *) ((u8 *) arg0 + arg0->unk24);
}

// func_800B2768
struct DbMorph *modelbin_getMorph(ModelBin* arg0)
{
    if (arg0->unk40 == 0)
    {
        return NULL;
    }
    return (struct DbMorph *) ((u8 *) arg0 + arg0->unk40);
}

void* func_800B2784(ModelBin* arg0)
{
    if (arg0->unk3C == 0)
    {
        return NULL;
    }
    return (void*)((u8 *) arg0 + arg0->unk3C);
}

void* func_800B27A0(ModelBin* arg0)
{
    if (arg0->unk38 == 0)
    {
        return NULL;
    }
    return (void*)((u8 *) arg0 + arg0->unk38);
}

void* func_800B27BC(ModelBin* arg0)
{
    if (arg0->unk30 == 0)
    {
        return NULL;
    }
    return (void*)((u8 *) arg0 + arg0->unk30);
}

f32 func_800B27D8(ModelBin* arg0)
{
    return arg0->unk48;
}

// func_800B27E0
struct DbSkeleton *modelbin_getSkeleton(ModelBin* arg0)
{
    if (arg0->unk18 == 0)
    {
        return NULL;
    }
    return (struct DbSkeleton *) ((u8 *) arg0 + arg0->unk18);
}

struct DbTexList *func_800B27FC(ModelBin* arg0)
{
    return (struct DbTexList *) ((u8 *) arg0 + arg0->unk8);
}

void* func_800B2808(ModelBin* arg0)
{
    if (arg0->unk2C == 0)
    {
        return NULL;
    }
    return (void*)((u8 *) arg0 + arg0->unk2C);
}

struct VolumeSet *func_800B2824(ModelBin* arg0)
{
    if (arg0->unk14 == 0)
    {
        return NULL;
    }
    return (struct VolumeSet *) ((u8 *) arg0 + arg0->unk14);
}

// func_800B2840
struct VertexList *modelbin_getVtxList(ModelBin *arg0)
{
    return (struct VertexList *) ((u8 *) arg0 + arg0->unk10);
}

struct DbZone *func_800B284C(ModelBin* arg0)
{
    return (arg0->unk20 == 0) ? NULL : (struct DbZone *) ((u8 *) arg0 + arg0->unk20);
}

struct DbVpl *func_800B2868(ModelBin* arg0)
{
    if (arg0->unk34 == 0)
    {
        return NULL;
    }
    return (struct DbVpl *) ((u8 *) arg0 + arg0->unk34);
}
