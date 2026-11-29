#include "fx/leaves.h"

void func_80800000_fxleaves(FxLeaves* this)
{
    f32 playerPos[3];
    f32 sp68[3];
    f32 rotation[3];
    f32 dist;
    s32 i;
    FxLeaf* leaf;
    f32 position[3];

    if (vector_size(this->leaves) < this->maxCount)
    {
        activePlayer_getCoords(playerPos);
        viewport_getLookVector(sp68);
        viewport_getRotation_vec3f(rotation);
        leaf = vector_push_back(&this->leaves);
        dist = rand_fBounded(50.0f, 1200.0f);
        ml_vec3f_assign_value(position, 0.0f, rand_fBounded(200.0f, 500.0f), -dist);
        if (ml_vec3f_magnitude_sq(this->playerDelta) < 25.0f)
        {
            ml_vec3f_yaw_rotate_copy(position, position, rand_fBounded(0.0f, 360.0f));
        }
        else
        {
            ml_vec3f_yaw_rotate_copy(position, position, rotation[1] + rand_fBounded(-70.0f, 70.0f));
        }
        ml_vec3f_sum(position, playerPos, position);
        if (dist < 600.0f)
        {
            for (i = 0; i < 10 && viewport_isPointPlane_3f(position[0], position[1] - 10.0f, position[2]); i++)
            {
                position[1] += 100.0f;
            }
        }
        ml_vec3f_copy(leaf->position, position);
        ml_vec3f_assign_value(leaf->velocity, 0.0f, -100.0f, 0.0f);
        ml_vec3f_clear(leaf->rotation);
        ml_vec3f_assign_value(leaf->angularVelocity, rand_fBounded(-300.0f, 300.0f), rand_fBounded(-300.0f, 300.0f), rand_fBounded(-300.0f, 300.0f));
        this->assetIndex++;
        if (this->assetIndex >= 4)
        {
            this->assetIndex = 0;
        }
        leaf->assetId = this->assetIds[this->assetIndex];
    }
}

void func_80800288_fxleaves(FxLeaves* this, s32 state)
{
    this->state = state;
}

void fxleaves_entrypoint_0(FxLeaves* this)
{
    vector_clear(this->leaves);
}

void fxleaves_entrypoint_1(FxLeaves* this)
{
    FxLeaf* begin;
    FxLeaf* end;
    FxLeaf* leaf;

    begin = vector_begin(this->leaves);
    end = vector_end(this->leaves);
    for (leaf = begin; leaf < end; leaf++)
    {
        modelRender_setDepthMode(2);
        func_800DE448(leaf->position, leaf->rotation, 1.0f, NULL, asset_load(leaf->assetId));
        leaf->unk34 = func_800DF350();
    }
}

int fxleaves_entrypoint_2(FxLeaves* this)
{
    return this->state != 1 && vector_size(this->leaves) == 0;
}

void fxleaves_entrypoint_3(FxLeaves* this)
{
    vector_free(this->leaves);
    heap_free(this);
}

FxLeaves* fxleaves_entrypoint_4(s32 count)
{
    FxLeaves* this;

    this = heap_alloc(sizeof(FxLeaves));
    this->index = 0;
    this->playerPos[0] = this->playerPos[1] = this->playerPos[2] = 0.0f;
    this->playerDelta[0] = this->playerDelta[1] = this->playerDelta[2] = 0.0f;
    this->leaves = vector_new(sizeof(FxLeaf), count);
    this->maxCount = count;
    this->state = 0;
    this->assetIds[0] = ASSET_9ED_MODEL_LEAF_1;
    this->assetIds[1] = ASSET_9EE_MODEL_LEAF_2;
    this->assetIds[2] = ASSET_9EF_MODEL_LEAF_3;
    this->assetIds[3] = ASSET_9F0_MODEL_LEAF_4;
    this->assetIndex = 0;
    this->timer = 0.1f;
    return this;
}

void fxleaves_entrypoint_5(FxLeaves* this)
{
    func_80800288_fxleaves(this,1);
}

void fxleaves_entrypoint_6(FxLeaves* this)
{
    func_80800288_fxleaves(this,0x2);
}

void fxleaves_entrypoint_7(FxLeaves* this)
{
    f32 playerPos[3];
    f32 dt;
    s32 i;
    FxLeaf* leaf;

    dt = time_getDelta();
    activePlayer_getCoords(playerPos);
    ml_getdiff_vec3f(this->playerDelta, playerPos, this->playerPos);
    ml_vec3f_copy(this->playerPos, playerPos);
    if (func_800A5490())
    {
        vector_clear(this->leaves);
    }
    for (i = 0; i < vector_size(this->leaves); i++)
    {
        leaf = vector_at(this->leaves, i);
        leaf->position[0] += leaf->velocity[0] * dt;
        leaf->position[1] += leaf->velocity[1] * dt;
        leaf->position[2] += leaf->velocity[2] * dt;
        leaf->velocity[0] += rand_fBounded(-400.0f, 400.0f) * dt;
        leaf->velocity[2] += rand_fBounded(-400.0f, 400.0f) * dt;
        leaf->rotation[0] += leaf->angularVelocity[0] * dt;
        leaf->rotation[1] += leaf->angularVelocity[1] * dt;
        leaf->rotation[2] += leaf->angularVelocity[2] * dt;
        leaf->angularVelocity[0] += rand_fBounded(-300.0f, 300.0f) * dt;
        leaf->angularVelocity[1] += rand_fBounded(-300.0f, 300.0f) * dt;
        leaf->angularVelocity[2] += rand_fBounded(-300.0f, 300.0f) * dt;
        if (leaf->position[1] < playerPos[1] - 500.0f && !leaf->unk34)
        {
            vector_erase(this->leaves, i);
            i--;
        }
    }
    this->index++;
    if (this->index < vector_size(this->leaves))
    {
        leaf = vector_at(this->leaves, this->index);
        if (ml_vec3f_distance(leaf->position, playerPos) > 1320.0f)
        {
            vector_erase(this->leaves, this->index);
        }
    }
    else
    {
        this->index = 0;
    }
    if (ml_timer_update(&this->timer, dt))
    {
        if (this->state == 1 && !func_800A5490())
        {
            func_80800000_fxleaves(this);
        }
        this->timer = 0.1f;
    }
}
