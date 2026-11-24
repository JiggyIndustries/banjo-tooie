#include "su/baddiecustomhits.h"

typedef struct {
    f32 position[3];
    f32 radius;
    s32 marker;
    s32 frame;
} CustomHitRecord;

// TU-NOTE: the overlay .data is defined here in C (values from the ROM); the extern of
// D_80800350_subaddiecustomhits is declared as int[] to match the object.
extern void _subaddiecustomhits_entrypoint_2();

void* D_80800350_subaddiecustomhits[4] = {NULL, NULL, NULL, _subaddiecustomhits_entrypoint_2};

void subaddiecustomhits_entrypoint_0(Actor* arg0, void* arg1)
{
    func_800EC358(arg0->unk0, arg1);
    arg0->unk74_31 = TRUE;
}

void** subaddiecustomhits_entrypoint_1(void)
{
    return D_80800350_subaddiecustomhits;
}

s32 subaddiecustomhits_entrypoint_2(Unk80132ED0* marker, f32* position, f32 radius, f32* normal, s32 flags)
{
    Actor* actor;
    void* asset;
    void* section;
    s32 result;
    s32 model;
    CustomHitRecord* record;

    actor = func_80106790(marker);
    asset = func_80103AA0(marker);
    model = func_801040A8(actor);
    if (asset == NULL || !func_800AE0B8(model)) {
        return 0;
    }
    section = func_800B2824(asset);
    if (0.0f == actor->scale) {
        result = 0;
    } else {
        result = func_800B1F8C(section, actor->position, func_801027F4(actor), actor->scale, 0, model, position, radius, normal, flags);
    }
    if (result) {
        record = func_80104124();
        ml_vec3f_copy(record->position, position);
        record->radius = radius;
        record->marker = marker->unk12_1;
        record->frame = func_8001211C();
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
    if (record->marker == arg0->unk0->unk12_1 && func_8001211C() == record->frame) {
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
        return func_800EC75C((s32)marker, arg1);
    }
    func_80103328(arg0);
    ml_vec3f_copy(arg1, arg0->position);
    return arg0->unk68_0 * arg0->scale * 1.15f;
}
