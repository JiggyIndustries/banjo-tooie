#include "core2/actormodel.h"

// actor_setModel?
s32 func_80103140(Actor* arg0, u16 arg1, u16 arg2)
{
    s32 pad;
    s32 wasSet;
    s32 result;
    u16 modelId;

    modelId = arg0->unk0->unk14;
    if ((arg1 == modelId) && (arg2 == arg0->unk0->unk16)) {
        return modelId;
    }
    wasSet = arg0->unk70_3;
    actor_freeModel(arg0);
    func_80103938(arg0);
    arg0->unk74_31 = FALSE;
    arg0->unk0->unkC = 0;
    arg0->unk68_16 = 0;
    arg0->unk68_0 = 0;
    arg0->unk60_0 = 0;
    arg0->unk0->unk18_21 = 0;
    if (arg0->unk8C) {
        func_80104328(arg0);
    }
    result = func_800D58FC(arg1);
    arg0->unk0->unk14 = arg1;
    arg0->unk0->unk16 = arg2;
    if (result == 0) {
        arg0->unk0->unk0->unkA_1 = TRUE;
    } else {
        arg0->unk0->unk0->unkA_1 = FALSE;
    }
    if (result == 0) {
        func_80103328(arg0);
    }
    func_80103930(arg0);
    if (wasSet && !arg0->unk70_3 && (result == 0)) {
        actor_getModel(arg0->unk0);
        func_800D62E4(arg0->unk0->unk14);
    }
    return modelId;
}

s32 func_801032B0(Actor* arg0, u16 arg1, u16 arg2)
{
    s32 modelId;
    s32 unk8C;

    unk8C = arg0->unk8C;
    arg0->unk8C = 0;
    modelId = func_80103140(arg0, arg1, arg2);
    if (arg0->unk8C) {
        func_80104328(arg0);
    }
    arg0->unk8C = unk8C;
    return modelId;
}

void func_80103328(Actor* arg0)
{
    s32 min[3];
    s32 max[3];
    f32 center[3];
    VertexList* vtx;
    f32 radius;
    ModelBin* model;

    if (arg0->unk68_16 == 0) {
        model = func_80103964(arg0->unk0);
        if (model != NULL) {
            func_800D62E4(arg0->unk0->unk14);
            vtx = modelbin_getVtxList(model);
            arg0->unk68_16 = vtx->local_norm;
            arg0->unk68_0 = vtx->global_norm;
            arg0->unk60_0 = func_800B2248(vtx);
            func_800B2198(vtx, min, max);
            arg0->unk88 = min[1];
            arg0->unk8A = max[1];
            func_800B237C(vtx, center, &radius);
            ml_vec3f_to_vec3s(&arg0->unk0->unk1E, center);
            arg0->unk0->unk18_21 = radius;
        }
    }
}

ModelBin *func_8010347C(Unk80132ED0* arg0)
{
    Actor* actor;

    actor = actorList_getFromMarker(arg0);
    func_80103328(actor);
    modelRender_setSecondaryModel(arg0->unk14, actor->unk68_16, actor->unk68_0);
    return NULL;
}

// func_80103508
void actor_setupModel(Actor* arg0)
{
    ActorData* data;
    Unk80132ED0* marker;
    u32 *palette;
    ModelBin* model;
    s32 var_a3;
    s32 count;
    s32 tint[3];

    if (arg0->unk70_3) {
        return;
    }
    marker = arg0->unk0;
    data = actor_getActorData(arg0);
    model = func_801039A4(marker);
    if (model == NULL) {
        model = actor_getModel(marker);
    }
    func_80103328(arg0);
    if ((u32)marker->unk16 != 0) {
        palette = asset_load(marker->unk16);
    } else {
        palette = NULL;
    }
    var_a3 = (arg0->unk7A_6) ? 1 : 0;
    count = (arg0->unk70_24) ? 2 : ((arg0->unk70_21) ? 1 : 0);
    if ((var_a3 || count) && (arg0->unk60 == 0)) {
        if (arg0->unk94_15) {
            _subaddiefade_entrypoint_9(arg0, tint);
        }
        arg0->unk60 = func_80100D24(model, marker->unk14, count, var_a3, marker->unk16, (arg0->unk94_15) ? tint : NULL);
    }
    if ((palette != NULL) && (count >= 2)) {
        func_800B25D8(func_80103D24(arg0), modelbin_getVtxList(model), palette);
    }
    if (palette != NULL) {
        func_800B25D8(func_80103C94(arg0), modelbin_getVtxList(model), palette);
        func_800D6CEC(marker->unk16);
    }
    if ((marker->unk4 == NULL) && func_80102FA0(data, 0x40)) {
        marker->unk4 = func_800DBFF8();
    }
    if ((arg0->unk90 == 0) && func_80102FA0(data, 0x1000)) {
        func_80105DFC(arg0);
    }
    if ((marker->unk10 == 0) && func_80102FA0(data, 0x20)) {
        marker->unk10 = func_800AE020();
    }
    if ((arg0->unk80 == 0) && func_80102FA0(data, 0x4000)) {
        arg0->unk80 = func_800D88F8();
    }
    if ((arg0->unk8C == 0) && arg0->unk74_23) {
        func_80102424(arg0, arg0->unk70_10);
    }
    if ((arg0->unk8E == 0) && func_80102FA0(data, 0x40000)) {
        func_80104460(arg0);
    }
    arg0->unk70_3 = TRUE;
    event_sendToActor(arg0, EVENT_29_MODEL_LOADED, (s32)model);
}

// func_8010381C
void actor_freeModel(Actor* arg0)
{
    Unk80132ED0* marker = arg0->unk0;

    if (!arg0->unk70_3) {
        return;
    }
    if (arg0->unk60) {
        func_80100E18(arg0->unk60);
        arg0->unk60 = 0;
    }
    if (marker->unk4) {
        func_800DBFD8(marker->unk4);
        marker->unk4 = NULL;
    }
    if (arg0->unk90) {
        func_80106138(arg0);
    }
    if (marker->unk10) {
        func_800ADFE0(marker->unk10);
        marker->unk10 = 0;
    }
    if (arg0->unk80) {
        func_800D8954(arg0->unk80);
        arg0->unk80 = 0;
    }
    if (arg0->unk74_23 && arg0->unk8C) {
        func_80104328(arg0);
    }
    if (arg0->unk8E) {
        func_80104504(arg0);
    }
    arg0->unk70_3 = FALSE;
    event_sendToActor(arg0, EVENT_2A_MODEL_UNLOADED, 0);
}

void func_80103930(Actor* arg0)
{
}

void func_80103938(Actor* arg0)
{
    if (arg0->unk8E) {
        func_80104504(arg0);
    }
}

ModelBin *func_80103964(Unk80132ED0* arg0)
{
    if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
        return NULL;
    }
    return asset_load(arg0->unk14);
}

ModelBin *func_801039A4(Unk80132ED0* arg0)
{
    if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
        return NULL;
    }
    return func_800D6B0C(arg0->unk14);
}

// func_801039E4
ModelBin *actor_getModel(Unk80132ED0* arg0)
{
    ModelBin* model;
    Actor* actor;

    model = func_80103964(arg0);
    if (model == NULL) {
        return 0;
    }
    actor = actorList_getFromMarker(arg0);
    func_80103D48(actor);
    actor_setupModel(actor);
    if (!actor->unk74_31 && !arg0->unkC) {
        if (arg0->unk0->unkA_1 && func_800B2824(model)) {
            _subaddiecustomhits_entrypoint_0(actor, _subaddiecustomhits_entrypoint_1);
        }
        actor->unk74_31 = TRUE;
    }
    func_80103D70(actor);
    return model;
}

ModelBin *func_80103AA0(Unk80132ED0* arg0)
{
    return func_801039A4(arg0);
}

s32 func_80103AC0(Actor* arg0)
{
    return func_800D6C34(arg0->unk0->unk14);
}

ImageStruct *func_80103AE4(Unk80132ED0* arg0)
{
    if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
        return NULL;
    }
    return asset_load(arg0->unk14);
}

struct VertexList *func_80103B24(Actor* arg0, s32 arg1, ModelBin* arg2)
{
    if (arg2 == NULL) {
        return 0;
    }
    if (arg0->unk70_24 && arg0->unk60) {
        return func_80100A74(arg0->unk60, arg0->unk70_23 ^ arg1);
    }
    if (arg0->unk70_21 && arg0->unk60) {
        return func_80100A74(arg0->unk60, 0);
    }
    return modelbin_getVtxList(arg2);
}

struct VertexList *func_80103BBC(Actor* arg0)
{
    return func_80103B24(arg0, 0, func_801039A4(arg0->unk0));
}

struct VertexList *func_80103BF0(Actor* arg0, s32 arg1, ModelBin* arg2)
{
    if (arg2 == NULL) {
        arg2 = func_80103964(arg0->unk0);
    }
    if (arg2 == NULL) {
        return 0;
    }
    if (arg0->unk70_24) {
        return func_80100A74(arg0->unk60, arg0->unk70_23 ^ arg1);
    }
    if (arg0->unk70_21) {
        return func_80100A74(arg0->unk60, 0);
    }
    return modelbin_getVtxList(arg2);
}

struct VertexList *func_80103C94(Actor* arg0)
{
    return func_80103BF0(arg0, 0, NULL);
}

VertexList* func_80103CB8(Actor* arg0, ModelBin *arg1)
{
    return func_80103BF0(arg0, 0, arg1);
}

// func_80103CDC
VertexList *actor_getCurrentVertexList(Actor* arg0, ModelBin *arg1)
{
    return (void*)func_80103B24(arg0, 0, arg1);
}

VertexList *func_80103D00(Actor* arg0, ModelBin *arg1)
{
    return (void*)func_80103B24(arg0, 1, arg1);
}

struct VertexList *func_80103D24(Actor* arg0)
{
    return func_80103BF0(arg0, 1, NULL);
}

void func_80103D48(Actor* arg0)
{
    func_800D70F8(arg0->unk0->unk14, 1);
}

s32 func_80103D70(Actor* arg0)
{
    return func_800D70F8(arg0->unk0->unk14, 0);
}

VolumeSet *func_80103D98(Unk80132ED0* arg0)
{
    ModelBin* model;

    if (!func_800AE0E8(arg0->unk10)) {
        return NULL;
    }
    model = func_801039A4(arg0);
    if (model == NULL) {
        return NULL;
    }
    func_800D62E4(arg0->unk14);
    return func_800B2824(model);
}

void func_80103DFC(Actor* arg0, f32 arg1[3])
{
    if (arg0->unk0->unk14 == 0xFFFF) {
        ml_vec3f_copy(arg1, arg0->position);
        return;
    }
    func_80103328(arg0);
    ml_vec3f_copy(arg1, arg0->position);
    arg1[1] += arg0->scale * (arg0->unk88 + (arg0->unk8A - arg0->unk88) * 0.5f);
}

f32 func_80103EAC(Actor* arg0)
{
    func_80103328(arg0);
    return arg0->scale * arg0->unk60_0;
}

f32 func_80103EF4(Actor* arg0)
{
    func_80103328(arg0);
    return (arg0->unk8A - arg0->unk88) * arg0->scale;
}

f32 func_80103F38(Actor* arg0, f32 arg1[3])
{
    func_80103328(arg0);
    if (arg1 != NULL) {
        ml_vec3s_to_vec3f(arg1, &arg0->unk0->unk1E);
        ml_vec3f_apply_scale(arg1, arg0->scale);
        ml_vec3f_add(arg1, arg0->position);
    }
    return arg0->unk68_16 * arg0->scale;
}

f32 func_80103FB8(Actor* arg0)
{
    func_80103328(arg0);
    return arg0->unk68_0 * arg0->scale;
}

s32 func_80104004(Actor* arg0, f32 arg1[3], f32 arg2[3])
{
    s32 min[3];
    s32 max[3];
    VertexList* vtx;
    ModelBin* model;

    model = actor_getModel(arg0->unk0);
    if (model == NULL) {
        return 0;
    }
    func_800D62E4(arg0->unk0->unk14);
    vtx = modelbin_getVtxList(model);
    func_800B2198(vtx, min, max);
    ml_vec3i_to_vec3f(arg1, min);
    ml_vec3i_to_vec3f(arg2, max);
    ml_vec3f_apply_scale(arg1, arg0->scale);
    ml_vec3f_apply_scale(arg2, arg0->scale);
    return 1;
}

AnimMtxList *func_801040A8(Actor* arg0)
{
    return func_800AE080(arg0->unk0->unk10);
}
