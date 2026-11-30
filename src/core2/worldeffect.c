#include "common.h"
#include "core2/worldeffect.h"
#include "id/twinkle.h"
#include "id/twinklecolour.h"
#include "id/worldeffect.h"

extern Vector* D_80127EF0[3];
extern u8 D_80135480[4];

void func_800EE530(IdTwinkle* arg0);
void func_800EE5AC(IdTwinkleColor* arg0);

void (*D_80123590[16])(void *) = {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    (void (*)(void *)) func_800EE55C, (void (*)(void *)) func_800EE530, NULL, NULL, (void (*)(void *)) func_800EE5AC};

void func_800EE530(IdTwinkle* arg0) {
    arg0->points = defrag(arg0->points);
}

void func_800EE55C(IdBounceData *arg0) {
    s32 sp1C;

    sp1C = arg0->vel_end - arg0->vel_buf;
    arg0->vel_buf = defrag(arg0->vel_buf);
    arg0->vel_end = arg0->vel_buf + sp1C;
}

void func_800EE5AC(IdTwinkleColor* arg0) {
    arg0->sparkles = defrag(arg0->sparkles);
}

struct GlIdMake *func_800EE5D8(struct GlIdMake *arg0) 
{
    struct GlIdMake *var_a3;
    unkStruct800EE530 *var_s0;
    unkStruct800EE530 *temp_s2;

    var_a3 = defrag(arg0);
    if (D_80127EF0[2] != NULL && var_a3 != arg0) 
    {
        temp_s2 = vector_end(D_80127EF0[2]);
        for (var_s0 = vector_begin(D_80127EF0[2]); var_s0 < temp_s2; var_s0++)
        {
            if (var_s0->unk0 == arg0)
            {
                var_s0->unk0 = var_a3;
            }
        }
    }

    return var_a3;
}

void func_800EE670(void) 
{
    unkStruct800EE530 *temp_s2;
    unkStruct800EE530 *var_s0;

    if (D_80127EF0[2] != NULL) 
    {
        temp_s2 = vector_end(D_80127EF0[2]);
        for (var_s0 = vector_begin(D_80127EF0[2]); var_s0 < temp_s2; var_s0++)
        {

            if (D_80123590[var_s0->unk6] != NULL) 
            {
                //This function has been func_800EE530 everytime I have seen it called
                D_80123590[var_s0->unk6](var_s0->unk8);
            }
        }

        D_80127EF0[2] = vector_defrag(D_80127EF0[2]);
    }
}

void func_800EE718(void) {
    if (D_80135480[3] != 0) {
        _idbounce_entrypoint_6();
    }
}

void func_800EE748(void) {
    if (D_80135480[3] != 0) {
        _idbounce_entrypoint_7();
    }
}
