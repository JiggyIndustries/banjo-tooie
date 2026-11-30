#include "core2/particle/particleemittermanager.h"

typedef struct UNKD_80127F28 {
    f32 freeTime;
    Emitter *p_emitter;
    u32 isActive : 1;
    u32 capacity : 10;
    u32 unk8_0 : 21;
}UNKD_80127F28;
// Index of the emitter being created, spared by pem_freeEmitters.
u8 D_80127F20;
// Emitter slots.
UNKD_80127F28 D_80127F28[46];

// func_800B56D0
Emitter *pem_getEmitterByIndex(u8 arg0)
{
    if (D_80127F28[arg0].p_emitter == 0)
    {
        D_80127F20 = arg0;
        D_80127F28[arg0].p_emitter = func_800B53A4(D_80127F28[arg0].capacity);
        func_800B5534(D_80127F28[arg0].p_emitter);
        D_80127F20 = 0;
    }
    D_80127F28[arg0].freeTime = 1.0f;
    return D_80127F28[arg0].p_emitter;
}

// func_800B5758
u8 pem_newEmitter(s32 arg0)
{
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].isActive == 0)
        {
            D_80127F28[index].isActive++;
            D_80127F28[index].p_emitter = 0;
            D_80127F28[index].capacity = arg0;
            return index;
        }
    }
    return 0;
}

// func_800B5824
void pem_freeAll(void)
{
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].isActive != 0)
        {
            pem_free(index);
        }
    }
}

// func_800B5884
void pem_setAllInactive(void)
{
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        D_80127F28[index].isActive = 0;
    }
}

// func_800B58D4
void pem_free(u8 arg0)
{
    if (D_80127F28[arg0].p_emitter != 0)
    {
        func_800B5450(D_80127F28[arg0].p_emitter);
    }
    D_80127F28[arg0].isActive = 0;
}

// func_800B592C
void pem_updateAll(void)
{
    int index;
    f32 temp_f20;
    Emitter *temp_a0;
    temp_f20 = time_getDelta();
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].isActive != 0)
        {
            temp_a0 = D_80127F28[index].p_emitter;
            if ((temp_a0 != 0) && (func_800BA28C(temp_a0) != 0))
            {
                D_80127F28[index].freeTime = D_80127F28[index].freeTime - temp_f20;
                if (D_80127F28[index].freeTime <= 0.0f) {
                    func_800B5450(D_80127F28[index].p_emitter);
                    D_80127F28[index].p_emitter = 0U;
                }
            }
        }
    }
}

// func_800B59E0
void pem_freeEmitters(void)
{
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].isActive != 0)
        {
            if ((D_80127F28[index].p_emitter != 0) && (index != D_80127F20))
            {
                func_800B5450(D_80127F28[index].p_emitter);
                D_80127F28[index].p_emitter = 0U;
            }
        }
    }
}

// func_800B5A6C
void pem_defragAll(void)
{
    Emitter *temp_a0;
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].isActive != 0)
        {
            temp_a0 = D_80127F28[index].p_emitter;
            if (temp_a0 != 0)
            {
                D_80127F28[index].p_emitter = func_800B5548(temp_a0);
            }
        }
    }
}

// func_800B5AD4
void pem_freeDependencies(void)
{
    _fxsparkle_entrypoint_2();
    func_800B4428();
    func_800B5B40();
}

// func_800B5B04
void pem_initDependencies(void)
{
    func_800B5B88();
    _fxsparkle_entrypoint_3();
    func_800B43E0();
}