#include "ba/react.h"

BaReactInfo D_808000B0_bareact[17] = {{1, 1, 5.1e+02f, -1.2e+03f, 2e+02f}, {2, 1, 6e+02f, -1.5e+03f, 3e+02f}, {3, 1, 5.1e+02f,
    -1.2e+03f, 1e+02f}, {4, 1, 5.1e+02f, -1.2e+03f, 2e+02f}, {5, 1, 5.1e+02f, -1.2e+03f,
    3e+02f}, {6, 1, 5.1e+02f, -1.2e+03f, 4e+02f}, {7, 1, 5.1e+02f, -1.2e+03f, 5e+02f},
    {8, 1, 6e+02f, -1.5e+03f, 1e+02f}, {9, 1, 6e+02f, -1.5e+03f, 2e+02f}, {0xA, 1,
    6e+02f, -1.5e+03f, 3e+02f}, {0xB, 1, 6e+02f, -1.5e+03f, 4e+02f}, {0xC, 1, 6e+02f,
    -1.5e+03f, 5e+02f}, {0xD, 2, 3e+02f, -1.2e+03f, 0.0f}, {0xF, 1, 3e+02f, -1.2e+03f,
    0.0f}, {0xE, 3, 3e+02f, -1.2e+03f, 0.0f}, {0x10, 3, 3e+02f, -1.2e+03f, 0.0f},
    {0, 0, 0.0f, 0.0f, 0.0f}};

s32 bareact_entrypoint_0(void) 
{
    return 0x4;
}

void bareact_entrypoint_1(PlayerState* self, s32 arg1)
{
    s32 i;

    for (i = 0; D_808000B0_bareact[i].unk0 != 0; i++) {
        if (arg1 == D_808000B0_bareact[i].unk0) {
            self->react->info = &D_808000B0_bareact[i];
            return;
        }
    }
}

s32 bareact_entrypoint_2(PlayerState* self)
{
    return self->react->info->unk1;
}

f32 bareact_entrypoint_3(PlayerState* self)
{
    return self->react->info->unk4;
}

f32 bareact_entrypoint_4(PlayerState* self)
{
    return self->react->info->unkC;
}

f32 bareact_entrypoint_5(PlayerState* self)
{
    return self->react->info->unk8;
}
