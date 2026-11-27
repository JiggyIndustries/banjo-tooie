#include "fx/step.h"

FxStepPairEntry D_80800830_fxstep[26] = {{1, 1028, 1028, 1.0f, 1.2f, 0.05f, 9000}, {2, 1027, 1027, 1.0f, 1.2f, 0.05f, 3000},
    {3, 1029, 1029, 1.0f, 1.2f, 0.05f, 11000}, {4, 1034, 1034, 1.0f, 1.2f, 0.05f,
    13000}, {5, 1049, 1049, 1.0f, 1.2f, 0.05f, 9000}, {6, 1026, 1026, 1.0f, 1.2f,
    0.05f, 7000}, {7, 1051, 1051, 1.0f, 1.0f, 0.05f, 10000}, {8, 1025, 1025, 0.7f,
    0.8f, 0.05f, 17000}, {11, 1034, 1034, 0.5f, 0.55f, 0.01f, 16000}, {9, 1113, 1113,
    1.0f, 1.1f, 0.05f, 21000}, {10, 1114, 1114, 1.0f, 1.1f, 0.05f, 21000}, {12, 1154,
    1154, 0.85f, 0.89f, 0.05f, 21000}, {13, 1008, 1008, 0.96f, 1.04f, 0.02f, 10000},
    {14, 1034, 1034, 1.2f, 1.35f, 0.05f, 13000}, {15, 1135, 1135, 0.95f, 1.1f, 0.05f,
    16000}, {16, 1051, 1051, 1.0f, 1.0f, 0.05f, 9000}, {17, 1198, 1198, 1.0f, 1.0f,
    0.05f, 9000}, {18, 1212, 1212, 1.0f, 1.0f, 0.05f, 9000}, {19, 1390, 1390, 1.0f,
    1.1f, 0.05f, 11000}, {21, 1034, 1034, 1.0f, 1.2f, 0.05f, 13000}, {22, 1390, 1390,
    1.0f, 1.1f, 0.05f, 13000}, {23, 1474, 1474, 1.4f, 1.5f, 0.05f, 25000}, {26, 1237,
    1237, 1.0f, 1.5f, 0.05f, 25000}, {20, 1551, 1551, 1.0f, 1.2f, 0.05f, 11000},
    {24, 1026, 1026, 1.0f, 1.2f, 0.05f, 7000}, {0, 0, 0, 0.0f, 0.0f, 0.0f, 0}};
FxStepEntry D_80800AA0_fxstep[23] = {{1, 1098, 1.0f, 0.05f, 12000}, {2, 1102, 1.0f, 0.05f, 3000}, {3, 1029, 1.0f, 0.05f,
    14000}, {4, 1034, 1.0f, 0.05f, 13000}, {5, 1104, 1.0f, 0.05f, 11000}, {6, 1100,
    1.0f, 0.05f, 10000}, {7, 1051, 1.0f, 0.05f, 17000}, {8, 1025, 0.7f, 0.05f, 17000},
    {11, 1034, 0.5f, 0.03f, 17000}, {9, 1113, 1.0f, 0.05f, 22000}, {10, 1114, 1.0f,
    0.05f, 22000}, {12, 1154, 0.9f, 0.05f, 22000}, {16, 1051, 1.0f, 0.05f, 22000},
    {17, 1198, 1.0f, 0.05f, 22000}, {18, 1212, 1.0f, 0.05f, 22000}, {19, 1390, 1.0f,
    0.05f, 32767}, {21, 1034, 1.0f, 0.05f, 13000}, {22, 1390, 0.85f, 0.05f, 28000},
    {23, 1474, 1.4f, 0.05f, 32000}, {26, 1237, 1.0f, 0.05f, 32000}, {20, 1551, 1.0f,
    0.05f, 14000}, {24, 1100, 1.0f, 0.05f, 10000}, {0, 0, 0.0f, 0.0f, 0}};

s32 func_80800000_fxstep(FxStep* this)
{
    f32 height;

    height = this->unk10 - this->position[1];
    if (height > 0.0f && height < 60.0f)
    {
        return 4;
    }
    if (this->unk0 == 0)
    {
        return 0;
    }
    return func_800C84B0(this->unk0);
}

void func_80800078_fxstep(FxStep* this, s32 sfx, f32 pitch, f32 range, s32 volume)
{
    f32 halfRange;
    f32 randPitch;
    u8 id;

    halfRange = range * 0.5f;
    randPitch = rand_fBounded(pitch - halfRange, pitch + halfRange);
    id = (this->unk26) ? this->unk24 : this->unk25;
    sfxsource_set_position(id, this->position);
    sfxsource_setSfxId(id, sfx);
    sfxsource_setPitch(id, randPitch);
    sfxsource_setVolume(id, volume);
    func_800C3BDC(id);
    this->unk26 ^= 1;
}

void func_8080012C_fxstep(FxStep* this, s32 sfx1, s32 sfx2, f32 pitch1, f32 pitch2, f32 range, s32 volume)
{
    f32 pitch;
    f32 halfRange;
    s32 sfx;
    u8 id;

    pitch = (this->unk26) ? pitch1 : pitch2;
    halfRange = range * 0.5f;
    pitch = rand_fBounded(pitch - halfRange, pitch + halfRange);
    sfx = (this->unk26) ? sfx1 : sfx2;
    id = (this->unk26) ? this->unk24 : this->unk25;
    sfxsource_set_position(id, this->position);
    sfxsource_setSfxId(id, sfx);
    sfxsource_setPitch(id, pitch);
    sfxsource_setVolume(id, volume);
    func_800C3BDC(id);
    this->unk26 ^= 1;
}

s32 func_80800210_fxstep(FxStep* this, f32 pitch, f32 volume, s32 surface)
{
    s32 i;

    for (i = 0; D_80800830_fxstep[i].id != 0; i++)
    {
        if (surface == D_80800830_fxstep[i].id)
        {
            func_8080012C_fxstep(this, D_80800830_fxstep[i].unk2, D_80800830_fxstep[i].unk4, D_80800830_fxstep[i].unk8 + pitch, D_80800830_fxstep[i].unkC + pitch, D_80800830_fxstep[i].unk10, D_80800830_fxstep[i].unk14 * volume);
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_808002B4_fxstep(FxStep* this, f32 pitch, f32 volume, s32 surface)
{
    s32 i;

    for (i = 0; D_80800AA0_fxstep[i].id != 0; i++)
    {
        if (surface == D_80800AA0_fxstep[i].id)
        {
            func_80800078_fxstep(this, D_80800AA0_fxstep[i].unk2, D_80800AA0_fxstep[i].unk4 + pitch, D_80800AA0_fxstep[i].unk8, D_80800AA0_fxstep[i].unkC * volume);
            return TRUE;
        }
    }
    return FALSE;
}

void func_80800344_fxstep(FxStep* this, f32 pitch, f32 volume, s32 playSound)
{
    s32 surface;

    surface = func_80800000_fxstep(this);
    if (playSound)
    {
        func_80800210_fxstep(this, pitch, volume, surface);
    }
    if (this->unk14 != NULL)
    {
        this->unk14(this, surface, this->unk18);
    }
}

void func_808003B4_fxstep(FxStep* this, f32 pitch, f32 volume, s32 playSound)
{
    s32 surface;

    surface = func_80800000_fxstep(this);
    if (playSound)
    {
        func_808002B4_fxstep(this, pitch, volume, surface);
    }
    if (this->unk1C != NULL)
    {
        this->unk1C(this, surface, this->unk20);
    }
}

void fxstep_entrypoint_0(FxStep* this)
{
    sfxsource_freeSfxsourceByIndex(this->unk24);
    sfxsource_freeSfxsourceByIndex(this->unk25);
    heap_free(this);
}

FxStep* fxstep_entrypoint_1(void)
{
    FxStep* this;

    this = heap_alloc(sizeof(FxStep));
    this->unk26 = 0;
    this->unk27 = 1;
    this->unk24 = sfxsource_createSfxsourceAndReturnIndex();
    sfxSource_setunk43_7ByIndex(this->unk24, 3);
    func_800C3418(this->unk24, 0);
    this->unk25 = sfxsource_createSfxsourceAndReturnIndex();
    sfxSource_setunk43_7ByIndex(this->unk25, 3);
    func_800C3418(this->unk25, 0);
    ml_vec3f_clear(this->position);
    fxstep_entrypoint_4(this, NULL, 0);
    fxstep_entrypoint_5(this, 0, 0.0f);
    fxstep_entrypoint_7(this, NULL, 0);
    return this;
}

void fxstep_entrypoint_2(FxStep* this, s32 arg1)
{
    this->unk26 = arg1;
}

void fxstep_entrypoint_3(FxStep* this, s32 arg1)
{
    this->unk27 = arg1;
}

void fxstep_entrypoint_4(FxStep* this, void (*callback)(FxStep*, s32, s32), s32 arg2)
{
    this->unk1C = callback;
    this->unk20 = arg2;
}

void fxstep_entrypoint_5(FxStep* this, s32 arg1, f32 arg2)
{
    this->unk0 = arg1;
    this->unk10 = arg2;
}

void fxstep_entrypoint_6(FxStep* this, f32 position[3])
{
    ml_vec3f_copy(this->position, position);
}

void fxstep_entrypoint_7(FxStep* this, void (*callback)(FxStep*, s32, s32), s32 arg2)
{
    this->unk14 = callback;
    this->unk18 = arg2;
}

void fxstep_entrypoint_8(FxStep* this, f32 pitch, f32 volume)
{
    func_808003B4_fxstep(this, pitch, volume, this->unk27);
}

void fxstep_entrypoint_9(FxStep* this)
{
    func_808003B4_fxstep(this, 0.0f, 1.0f, FALSE);
}

void fxstep_entrypoint_10(FxStep *this, s32 surface)
{
    func_808002B4_fxstep(this, 0.0f, 1.0f, surface);
}

void fxstep_entrypoint_11(FxStep* this, f32 pitch, f32 volume)
{
    func_80800344_fxstep(this, pitch, volume, this->unk27);
}

void fxstep_entrypoint_12(FxStep* this)
{
    func_80800344_fxstep(this, 0.0f, 1.0f, FALSE);
}

void fxstep_entrypoint_13(FxStep *this, s32 surface)
{
    if (this->unk27)
    {
        func_80800210_fxstep(this, 0.0f, 1.0f, surface);
    }
}

void fxstep_entrypoint_14(s32 surface, s32 arg1, f32 position[3], s32 arg3, s32 arg4)
{
    s32 sfx;
    s32 volume;
    f32 pitch;
    u8 id;

    if (fxstep_entrypoint_15(surface, arg1, &sfx, &volume, &pitch))
    {
        id = sfxsource_createSfxsourceAndReturnIndex();
        sfxSource_setunk43_7ByIndex(id, 1);
        sfxsource_set_position(id, position);
        sfxsource_setSfxId(id, sfx);
        sfxsource_setPitch(id, rand_fBounded(-0.05f, 0.05f) + pitch);
        sfxsource_setVolume(id, volume);
        sfxsource_set_fade_distances(id, arg3, arg4);
        func_800C3BDC(id);
    }
}

s32 fxstep_entrypoint_15(s32 surface, s32 arg1, s32* sfx, s32* volume, f32* pitch)
{
    s32 i;

    for (i = 0; D_80800830_fxstep[i].id != 0; i++)
    {
        if (surface == D_80800830_fxstep[i].id)
        {
            if (arg1)
            {
                *pitch = D_80800830_fxstep[i].unk8;
                *sfx = D_80800830_fxstep[i].unk2;
            }
            else
            {
                *pitch = D_80800830_fxstep[i].unkC;
                *sfx = D_80800830_fxstep[i].unk4;
            }
            *pitch += rand_fBounded(-0.05f, 0.05f);
            *volume = D_80800830_fxstep[i].unk14;
            return TRUE;
        }
    }
    return FALSE;
}
