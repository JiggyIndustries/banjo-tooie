#include "fx/spgold.h"

extern u8 D_80127120;

s16 D_80800090_fxspgold[24] = {
    27, -250, -250, 21, 102, 204, 34, 56, 56, 7, 7, 39, 0, 200, 0, 240, 43, 179, 179, 22, 4096, 0,
    0, 0
};

void fxspgold_entrypoint_0(void)
{
    pem_free(D_80127120);
}

void fxspgold_entrypoint_1(void)
{
    D_80127120 = pem_newEmitter(0x14);
}

Emitter *fxspgold_entrypoint_2(f32 arg0[3])
{
    return func_800BABB8(pem_getEmitterByIndex(D_80127120), arg0, NULL, 1.0f, D_80800090_fxspgold);
}
