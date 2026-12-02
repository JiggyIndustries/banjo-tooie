#include "fx/rain.h"

void func_80800000_fxrain(FxRain* this)
{
    f32 sp64[3];
    f32 sp58[3];
    f32 rotation[3];
    f32 dist;
    s32 i;
    FxRainDrop* drop;
    f32 position[3];

    if (vector_size(this->drops) < this->maxCount)
    {
        viewport_getPosition_vec3f(sp64);
        viewport_getLookVector(sp58);
        viewport_getRotation_vec3f(rotation);
        drop = vector_push_back(&this->drops);
        dist = rand_fBounded(50.0f, 2000.0f);
        ml_vec3f_assign_value(position, 0.0f, rand_fBounded(200.0f, 300.0f), -dist);
        if (ml_vec3f_magnitude_sq(this->unk10) < 25.0f)
        {
            ml_vec3f_yaw_rotate_copy(position, position, rand_fBounded(0.0f, 360.0f));
        }
        else
        {
            ml_vec3f_yaw_rotate_copy(position, position, rotation[1] + rand_fBounded(-70.0f, 70.0f));
        }
        ml_vec3f_add(position, sp64);
        if (dist < 1000.0f)
        {
            for (i = 0; i < 10 && viewport_isPointPlane_3f(position[0], position[1] - 10.0f, position[2]); i++)
            {
                position[1] += 100.0f;
            }
        }
        ml_vec3f_copy(drop->position, position);
        ml_vec3f_assign_value(drop->velocity, 0.0f, rand_fBounded(-1600.0f, -1500.0f), 0.0f);
    }
}

void func_808001E8_fxrain(FxRain* this, s32 state)
{
    this->state = state;
}

void fxrain_entrypoint_0(FxRain* this)
{
    vector_clear(this->drops);
}

void fxrain_entrypoint_1(FxRain* this)
{
    FxRainDrop* begin;
    ModelBin *model;
    FxRainDrop* end;
    FxRainDrop* drop;

    model = asset_load(ASSET_9EC_MODEL_RAIN_DROP);
    begin = vector_begin(this->drops);
    end = vector_end(this->drops);
    for (drop = begin; drop < end; drop++)
    {
        modelRender_setDepthMode(2);
        func_800DE448(drop->position, NULL, 1.0f, NULL, model);
        drop->unk18 = func_800DF350();
    }
}

int fxrain_entrypoint_2(FxRain* this)
{
    return this->state != 1 && vector_size(this->drops) == 0;
}

s32 fxrain_entrypoint_3(FxRain* this)
{
    if (this->state != 1)
    {
        return FALSE;
    }
    switch (this->phase)
    {
        case 1:
        case 2:
            return TRUE;
        case 3:
            return this->phaseTimer < this->unk38[3] * 0.9f;
    }
    return FALSE;
}

void fxrain_entrypoint_4(FxRain* this)
{
    if (this->sfxId)
    {
        sfxsource_freeSfxsourceByIndex(this->sfxId);
        this->sfxId = 0;
    }
    vector_free(this->drops);
    heap_free(this);
}

FxRain* fxrain_entrypoint_5(s32 count)
{
    FxRain* this;

    this = heap_alloc(sizeof(FxRain));
    ml_vec3f_clear(this->unk4);
    ml_vec3f_clear(this->unk10);
    this->sfxId = 0;
    this->index = 0;
    this->phase = 0;
    this->drops = vector_new(sizeof(FxRainDrop), count);
    this->maxCount = count;
    this->state = 0;
    this->timer = 0.1f;
    return this;
}

void fxrain_entrypoint_6(FxRain* this, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    this->phase = 1;
    this->phaseTimer = 0.0f;
    this->unk38[0] = 0.1f;
    this->unk38[1] = arg1;
    this->unk38[2] = arg2;
    this->unk38[3] = arg3;
    this->unk38[4] = arg4;
}

void fxrain_entrypoint_7(FxRain* this)
{
    func_808001E8_fxrain(this,1);
}

void fxrain_entrypoint_8(FxRain* this)
{
    func_808001E8_fxrain(this, 2);
    if (this->sfxId)
    {
        func_800C3A40(this->sfxId, 0.0f, 0.0f, 3.0f);
        this->sfxId = 0;
    }
}

void fxrain_entrypoint_9(FxRain* this)
{
    f32 sp44[3];
    f32 dt;
    s32 i;
    FxRainDrop* drop;
    f32 maxDist;

    dt = time_getDelta();
    viewport_getPosition_vec3f(sp44);
    ml_getdiff_vec3f(this->unk10, sp44, this->unk4);
    ml_vec3f_copy(this->unk4, sp44);
    if (func_800A5490())
    {
        vector_clear(this->drops);
    }
    if (vector_size(this->drops) > 0)
    {
        if (this->sfxId == 0)
        {
            this->sfxId = sfxsource_createSfxsourceAndReturnIndex();
            sfxSource_setunk43_7ByIndex(this->sfxId, 3);
            sfxsource_setSfxId(this->sfxId, SFX_465_WATERFALL);
            func_800C37E0(this->sfxId, 0.95f, 1.05f, 0.01f);
            func_800C3A40(this->sfxId, 3.0f, 12960000.0f, 0.0f);
            func_800C3418(this->sfxId, 2);
            func_800C316C(this->sfxId, 5000, 6000, 5.0f);
            func_800C3BDC(this->sfxId);
        }
    }
    else if (this->sfxId)
    {
        sfxsource_freeSfxsourceByIndex(this->sfxId);
        this->sfxId = 0;
    }
    for (i = 0; i < vector_size(this->drops); i++)
    {
        drop = vector_at(this->drops, i);
        drop->position[0] += drop->velocity[0] * dt;
        drop->position[1] += drop->velocity[1] * dt;
        drop->position[2] += drop->velocity[2] * dt;
        if (drop->position[1] < sp44[1] - 500.0f && !drop->unk18)
        {
            vector_erase(this->drops, i);
            i--;
        }
    }
    this->index++;
    if (this->index < vector_size(this->drops))
    {
        drop = vector_at(this->drops, this->index);
        maxDist = 2200.0f;
        if (ml_vec3f_distance_sq(drop->position, sp44) > maxDist * maxDist)
        {
            vector_erase(this->drops, this->index);
        }
    }
    else
    {
        this->index = 0;
    }
    if (this->phase != 0)
    {
        this->phaseTimer += dt;
        if (this->unk38[this->phase] <= this->phaseTimer)
        {
            this->phase++;
            this->phaseTimer = 0.0f;
            if (this->phase >= 5)
            {
                this->phase = 1;
            }
        }
        if (this->phase == 1)
        {
            this->unk38[0] = (1.0f - this->phaseTimer / this->unk38[1]) * 0.1f;
        }
        else if (this->phase == 2)
        {
            this->unk38[0] = 0.01f;
        }
        else if (this->phase == 3)
        {
            this->unk38[0] = (this->phaseTimer / this->unk38[3]) * 0.1f;
        }
        else
        {
            this->unk38[0] = 0.01f;
        }
        if (this->unk38[0] <= 0.01f)
        {
            this->unk38[0] = 0.01f;
        }
    }
    if (ml_timer_update(&this->timer, dt))
    {
        if (this->state == 1 && !func_800A5490() && this->phase != 4)
        {
            func_80800000_fxrain(this);
        }
        if (this->phase)
        {
            this->timer = this->unk38[0];
        }
        else
        {
            this->timer = 0.01f;
        }
    }
}
