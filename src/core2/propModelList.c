#include "core2/propModelList.h"

void func_800BFAD0(GraphicsBuffers *arg0, f32 *position, f32 *rotation, f32 scale, s32 arg4) {
    ModelBin *model;

    model = func_800BFC34(arg4);
    func_800DF428((f32) func_800D2F20());
    func_800DF470(1);
    modelRender_setDepthMode(1);
    func_800DF3E0();
    modelRender_setAnimatedTexturesCacheId(func_800D731C(arg4));
    func_800DE448(position, rotation, scale, NULL, model);
}

void func_800BFB58(GraphicsBuffers *gfx, f32 *arg1, f32 scale, s32 arg3, s32 r, s32 g, s32 b, s32 arg7, s32 arg8) {
    f32 vec[3];
    ImageStruct *image;

    image = func_800BFC94(arg3);
    ml_vec3f_assign_value(vec, scale, scale, scale);
    func_800E249C(func_800D2F20());
    func_800E24C0(1);
    func_800E24F8(0xFF - r * 0x10, 0xFF - g * 0x10, 0xFF - b * 0x10);
    func_800E2588((func_800AF5A8(image) & 0xB00) ? 1 : 3);
    func_800E2AA4(gfx, image, arg8, arg7, arg1, vec);
}

ModelBin *func_800BFC34(s32 arg0)
{
    return asset_load(arg0);
}

ModelBin *func_800BFC54(s32 arg0)
{
    return func_800D6B0C(arg0);
}

void func_800BFC74(s32 arg0)
{
    func_800D62E4(arg0);
}

ImageStruct *func_800BFC94(s32 arg0)
{
    return asset_load(arg0);
}

void func_800BFCB4(void) {
}

void func_800BFCBC(void) {
}

void func_800BFCC4(s32 arg0) {
}
