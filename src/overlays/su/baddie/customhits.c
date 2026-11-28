#include "su/baddiecustomhits.h"

extern s32 _subaddiecustomhits_entrypoint_2(Unk80132ED0 *, f32 *, f32, f32 *, s32);

Unk800CD6B4 D_80800350_subaddiecustomhits = {NULL, NULL, NULL, _subaddiecustomhits_entrypoint_2};

void subaddiecustomhits_entrypoint_0(Actor* arg0, struct Unk800CD6B4 *(*arg1)(void))
{
    func_800EC358(arg0->unk0, arg1);
    arg0->unk74_31 = TRUE;
}

Unk800CD6B4 *subaddiecustomhits_entrypoint_1(void)
{
    return &D_80800350_subaddiecustomhits;
}

s32 subaddiecustomhits_entrypoint_2(Unk80132ED0* marker, f32* position, f32 radius, f32* normal, s32 flags)
{
    Actor* actor;
    ModelBin *asset;
    void* section;
    s32 result;
    AnimMtxList *model;
    CustomHitRecord* record;

    actor = actorList_getFromMarker(marker);
    asset = func_80103AA0(marker);
    model = func_801040A8(actor);
    if (asset == NULL || !animMtxList_getLength(model)) {
        return 0;
    }
    section = func_800B2824(asset);
    if (0.0f == actor->scale) {
        result = 0;
    } else {
        result = func_800B1F8C(section, actor->position, func_801027F4(actor), actor->scale, NULL, model, position, radius, normal, flags);
    }
    if (result) {
        record = func_80104124();
        ml_vec3f_copy(record->position, position);
        record->radius = radius;
        record->marker = marker->unk12_1;
        record->frame = globalTimer_getTime();
    }
    return result;
}

s32 subaddiecustomhits_entrypoint_3(Actor* arg0, f32* arg1, f32 arg2)
{
    f32 position[3];

    func_80103DFC(arg0, position);
    return !position_isWithinRangeOf(position, arg0->unk68_0 * arg0->scale + arg2, arg1);
}

s32 subaddiecustomhits_entrypoint_4(Actor* arg0, f32* arg1, f32* arg2)
{
    CustomHitRecord* record;
    f32 radius;

    record = func_80104124();
    if (record->marker == arg0->unk0->unk12_1 && globalTimer_getTime() == record->frame) {
        ml_vec3f_copy(arg1, record->position);
        if (arg2 != NULL) {
            *arg2 = record->radius;
        }
        return TRUE;
    }
    radius = func_80103F38(arg0, arg1);
    if (arg2 != NULL) {
        *arg2 = radius;
    }
    return FALSE;
}

f32 subaddiecustomhits_entrypoint_5(Actor* arg0, f32* arg1)
{
    Unk80132ED0* marker = arg0->unk0;

    if (!marker->unk0->unkA_1) {
        return func_800EC75C(marker, arg1);
    }
    func_80103328(arg0);
    ml_vec3f_copy(arg1, arg0->position);
    return arg0->unk68_0 * arg0->scale * 1.15f;
}
