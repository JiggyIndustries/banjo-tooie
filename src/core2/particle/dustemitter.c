#include "core2/particle/dustemitter.h"

u8 D_80127F00[3];

u16 D_8011A5B0[8] = {0x9C9, 0x9CA, 0x9DC, 0, 0, 0, 0, 0};

void func_800B43E0(void)
{
    int index;
    for (index = 0; index < 3; index++)
    {
        D_80127F00[index] = pem_newEmitter(0x20);
    }
}

void func_800B4428(void)
{
    int index;
    for (index = 0; index < 3; index++)
    {
        pem_free(D_80127F00[index]);
    }
}

void func_800B4470(f32* position, f32* direction, u8 *arg2, s32 arg3, f32 arg4, f32 arg5, s32 arg6, s32 arg7, s32 arg8)
{
    Emitter *handle;
    s32 pad1;
    s32 pad2;
    f32 velocity[3];
    s32 flags;
    u16* asset;

    flags = 0x228;
    handle = pem_getEmitterByIndex(D_80127F00[arg8]);
    asset = &D_8011A5B0[arg8];
    func_800BA3FC(handle, *asset);
    func_800BA594(handle, 0.075f, 0.4f);
    func_800BA75C(handle, position);
    if (direction != NULL)
    {
        ml_getScaledVec3f(velocity, direction, 30.0f);
    }
    else
    {
        velocity[0] = velocity[1] = velocity[2] = 0.0f;
    }
    if (arg5 != 0.0f)
    {
        velocity[1] += arg5 / arg4;
    }
    func_800BA930(handle, velocity[0], velocity[1], velocity[2], velocity[0], velocity[1], velocity[2]);
    if (arg2 != NULL)
    {
        func_800BAB80(handle, arg2);
    }
    if (arg3 == 0)
    {
        flags = 0x238;
    }
    func_800BA5A8(handle, flags);
    func_800BA8F8(handle, arg4, arg4);
    func_800BA7C4(handle, arg6 / 175.0f, arg6 / 175.0f);
    func_800BA7FC(handle, (arg6 + arg7) / 175.0f, (arg6 + arg7) / 175.0f);
    if (asset == D_8011A5B0)
    {
        func_800BA5BC(handle, 15.0f / arg4, 15.0f / arg4);
    }
    else
    {
        func_800BA5B0(handle, 0, 0xC);
    }
    func_800BA22C(handle, 1);
}
