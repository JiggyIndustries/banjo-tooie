#include "tr/angler.h"

void func_80800000_trangler(ModelRenderState *arg0, s32 arg1, s32 arg2, f32 *arg3)
{
    Unk80137080* state;
    f32 position[3];
    f32 range;
    f32 scale;
    s32 light;
    s32 count;
    Unk8010E924* elem;

    state = func_8010E810();
    count = (arg1 < 0) ? -arg1 : arg1;
    state->unk18 = &state->unk14[count];
    func_800B237C(func_800DF8B4(arg0), position, &range);
    scale = func_800DF8C4(arg0);
    mlMtx_apply_vec3f(position, position);
    range *= scale;
    func_800DF900(arg0);
    if (arg2 != 0)
    {
        elem = func_8010E924(arg2, position, range, scale);
        elem->unk24 = -1.0f;
    }
    for (light = func_800C8760(0, 1); light != 0; light = func_800C878C(light, 0, 1))
    {
        func_8010E924(light, position, range, scale);
    }
    state->unk11 = state->unk14 - state->unk1C;
    mlMtxPop();
}

void trangler_entrypoint_0(ModelRenderState *arg0, s32 arg1, void *arg2, f32 *arg3)
{
    Unk80137080* state;

    state = func_8010E810();
    state->unk0 = arg0;
    state->unk10 = func_800DF8D4(arg0);
    state->unk14 = state->unk1C;
    func_80800000_trangler(arg0, (u16)(arg1 >> 16), (u16)arg1, arg3);
    func_800C87B8(state->unk4);
    func_8010EBE4(func_800DF8B4(arg0), func_800DF8CC(arg0), func_800DF8BC(arg0));
}
