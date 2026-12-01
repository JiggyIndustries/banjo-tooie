#include "core2/actordraw.h"
#include "su/expression.h"

s32 D_80135A90;
s16 D_80135A94;

void func_80101A50(Actor* arg0);
void func_80101BA0(Actor* arg0);

f32 D_801243E0[2] = {0.0f, -4.0f};
void (*D_801243E8[6])(Actor*) = {NULL, func_80101A50, func_80101BA0, NULL, NULL, NULL};

struct RouteSlot *func_801015B0(void)
{
    return (struct RouteSlot *) &D_80135A90;
}

void func_801015BC(void)
{
    D_80135A94 = 0;
}

void func_801015C8(void) {
}

// func_801015D0
BAD_RETURN(s32) actor_predrawMethod(Actor* arg0)
{
    u8 tmp;
    Unk80132ED0* marker;
    ExpressionState *expression;
    ModelBin *model;
    AnimCtrl* anctrl;
    DbSkeleton *sp28;
    AnimCtrl* anctrl2;

    model = actor_getModel(arg0->unk0);
    func_80103D48(arg0);
    anctrl = func_80104248(arg0);
    if (anctrl != NULL) {
        if (!arg0->unk7C_12) {
            func_8008B304(anctrl);
        }
        modelRender_setBoneTransformList(func_8008C27C(func_8008AEDC(anctrl)));
    }
    marker = arg0->unk0;
    expression = _suexpression_entrypoint_20(arg0);
    if (expression != NULL) {
        _suexpression_entrypoint_19(expression, arg0);
    }
    if (marker->unk10 != 0) {
        anctrl2 = func_80104248(arg0);
        sp28 = modelbin_getSkeleton(model);
        event_sendToActor(arg0, EVENT_9C_ACTOR_PRE_SKELETON, (s32) model);
        if (anctrl2 != NULL) {
            if (sp28 != NULL) {
                if (!arg0->unk7C_12) {
                    func_8008C200(marker->unk10, sp28, func_8008AEDC(anctrl2));
                }
                func_800DF72C(func_800AE080(marker->unk10));
            }
        } else if (sp28 != NULL) {
            func_800ADD80(marker->unk10, sp28);
        }
    }
    if (expression != NULL) {
        _suexpression_entrypoint_11(expression, arg0);
    }
    modelRender_setAlpha(arg0->alpha);
    modelRender_setDepthMode(arg0->unk7A_14);
    modelRender_setRefPoints(_subaddieskeleton_entrypoint_4(arg0));
    if (arg0->unk70_24 || arg0->unk70_21) {
        modelRender_setVertexList(actor_getCurrentVertexList(arg0, model));
    }
    func_80106A98(arg0, model);
    func_80101934(arg0);
    tmp = func_800D731C(arg0->unk0->unk14);
    if (tmp) {
        modelRender_setAnimatedTexturesCacheId(tmp);
    }
    func_80103D70(arg0);
    arg0->unk7C_12 = TRUE;
}

// A pre-draw that hands the actor's model to its event handler as EVENT_1F_ACTOR_PRE_DRAW.
// func_801017D0
BAD_RETURN(s32) actor_sendPreDrawEvent(Actor* arg0)
{
    s32 temp_v0[2];

    temp_v0[0] = (s32) actor_getModel(arg0->unk0);
    event_sendToActor(arg0, EVENT_1F_ACTOR_PRE_DRAW, temp_v0[0]);
}

// func_80101808
ModelBin *actor_drawWithPreDraw(Actor* arg0, BAD_RETURN(s32) (*arg1)(Actor *)) {
    s32 pad[2];
    f32* sp2C;
    f32* sp28;

    modelRender_setPreDrawCallback((void (*)(void *)) arg1, arg0);
    sp28 = func_801027F4(arg0);
    sp2C = func_801018D8(arg0);
    return func_800DE448(arg0->position, sp28, arg0->scale, sp2C, func_8010347C(arg0->unk0));
}

// func_80101870
void actor_draw(Actor* arg0, GraphicsBuffers *arg1) {
    func_80101970(arg0);
    actor_drawWithPreDraw(arg0, actor_predrawMethod);
}

// func_801018A4
void actor_drawWithPreDrawEvent(Actor* arg0, GraphicsBuffers *arg1)
{
    func_80101970(arg0);
    actor_drawWithPreDraw(arg0, actor_sendPreDrawEvent);
}

f32* func_801018D8(Actor* arg0)
{
    f32* result;

    if (arg0->unk94_16) {
        result = func_80101918(arg0->scale);
    } else {
        result = NULL;
    }
    return result;
}

f32* func_80101918(f32 arg0)
{
    D_801243E0[1] = -4.0f / arg0;
    return D_801243E0;
}

void func_80101934(Actor* arg0)
{
    if (arg0->unk74_0) {
        D_801243E8[arg0->unk74_0](arg0);
    }
}

void func_80101970(Actor* arg0)
{
    ActorData* data;
    f32 value;

    func_800DF470(arg0->unk70_20);
    data = actor_getActorData(arg0);
    value = (u32)data->unk1A;
    if (value != 0.0f) {
        func_800DF428(value);
    } else if (!arg0->unk0->unk12_0) {
        if (func_800EA068(0x200)) {
            value = 29999.0f;
        } else {
            value = func_800D2F20();
        }
        func_800DF428(value);
    }
    if (arg0->unk94_30) {
        func_800DF440(0);
    }
}

void func_80101A50(Actor* arg0)
{
    if (!arg0->unk7C_12) {
        switch (arg0->unk7A_12) {
            case 0:
                if (rand_f() < 0.03f) {
                    arg0->unk7A_12 = 1;
                }
                break;
            case 1:
                if (arg0->unk7A_9 == 3) {
                    arg0->unk7A_12 = 2;
                } else {
                    arg0->unk7A_9++;
                }
                break;
            case 2:
                arg0->unk7A_9--;
                if (arg0->unk7A_9 == 0) {
                    arg0->unk7A_12 = 0;
                }
                break;
        }
    }
    modelRender_setAppendageVisibility(1, arg0->unk7A_9 + 1);
    modelRender_setAppendageVisibility(2, arg0->unk7A_9 + 1);
}

void func_80101BA0(Actor* arg0)
{
    modelRender_setAppendageVisibility(1, 4);
    modelRender_setAppendageVisibility(2, 4);
}
