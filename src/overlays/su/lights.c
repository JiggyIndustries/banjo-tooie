#include "su/lights.h"

extern Vector* D_80127EF0[3];

void func_808000D8_sulights(SuLight* light);
void func_808000D0_sulights(SuLight* light);
void func_80800194_sulights(SuLight* light);
void func_8080021C_sulights(SuLight* light);
void func_80800340_sulights(SuLight* light);
void func_8080038C_sulights(SuLight* light);

SuLightFuncs D_80800A00_sulights[6] = {{func_808000D8_sulights, func_808000D0_sulights}, {func_80800194_sulights, func_808000D0_sulights},
    {func_8080021C_sulights, NULL}, {func_808000D8_sulights, func_80800340_sulights},
    {func_80800194_sulights, func_8080038C_sulights}, {NULL, NULL}};

SuLight* func_80800000_sulights(s32 type, s32 id)
{
    SuLight* it;
    SuLight* end;

    if (D_80127EF0[0] == NULL) {
        D_80127EF0[0] = vector_new(sizeof(SuLight), 1);
    }
    end = vector_end(D_80127EF0[0]);
    for (it = vector_begin(D_80127EF0[0]); it < end && it->type != 0; it++) {
    }
    if (it == end) {
        it = vector_push_back(&D_80127EF0[0]);
    }
    it->type = type;
    it->id = id;
    it->timer = 0.0f;
    return it;
}

void func_808000D0_sulights(SuLight* light)
{
    light->type = 0;
}

void func_808000D8_sulights(SuLight* light)
{
    s32 i;
    s32 color[3];
    f32 t;

    t = light->timer / light->duration;
    for (i = 0; i < 3; i++) {
        color[i] = light->color[i] + light->colorDelta[i] * t;
    }
    light_setColors(light->id, color);
}

void func_80800194_sulights(SuLight* light)
{
    s32 i;
    f32 sp24[2];
    f32 t;

    t = light->timer / light->duration;
    for (i = 0; i < 2; i++) {
        sp24[i] = light->unk1C[i] + light->unk28[i] * t;
    }
    func_800C8D4C(light->id, sp24);
}

void func_8080021C_sulights(SuLight* light)
{
    s32 i;
    s32 color[3];
    f32 sign;

    sign = (rand_f() > 0.5f) ? 1.0f : -1.0f;
    func_800C8900(light->id, color);
    for (i = 0; i < 3; i++) {
        color[i] += sign * (light->duration * light->colorDelta[i] * light->timer);
        if (light->colorDelta[i] + light->color[i] < color[i]) {
            color[i] = light->colorDelta[i] + light->color[i];
        }
        if (color[i] < light->color[i] - light->colorDelta[i]) {
            color[i] = light->color[i] - light->colorDelta[i];
        }
    }
    light_setColors(light->id, color);
    light->timer = 0.0f;
}

void func_80800340_sulights(SuLight* light)
{
    s32 i;

    light->timer = 0.0f;
    for (i = 0; i < 3; i++) {
        light->color[i] += light->colorDelta[i];
        light->colorDelta[i] = light->colorDelta[i] * -1;
    }
}

void func_8080038C_sulights(SuLight* light)
{
    s32 i;

    light->timer = 0.0f;
    for (i = 0; i < 2; i++) {
        light->unk1C[i] += light->unk28[i];
        light->unk28[i] = light->unk28[i] * -1.0f;
    }
}

void sulights_entrypoint_0(s32 id, s32 color[3], s32 target[3], f32 duration)
{
    s32 i;
    SuLight* light;

    light = func_80800000_sulights(1, id);
    light->duration = (duration < 0.001f) ? 0.001f : duration;
    ml_vec3i_copy(light->color, color);
    for (i = 0; i < 3; i++) {
        light->colorDelta[i] = target[i] - color[i];
    }
    light_setColors(id, color);
}

void sulights_entrypoint_1(s32 id, s32 target[3], f32 duration)
{
    s32 color[3];

    func_800C8900(id, color);
    sulights_entrypoint_0(id, color, target, duration);
}

void sulights_entrypoint_2(s32 id, f32 arg1[2], f32 arg2[2], f32 duration)
{
    SuLight* light;
    s32 i;

    light = func_80800000_sulights(2, id);
    light->duration = (duration < 0.001f) ? 0.001f : duration;
    for (i = 0; i < 2; i++) {
        light->unk1C[i] = arg1[i];
        light->unk28[i] = arg2[i] - arg1[i];
    }
    func_800C8D4C(id, arg1);
}

void sulights_entrypoint_3(s32 id, f32 arg1[2], f32 duration)
{
    f32 sp18[2];

    func_800C883C(id, sp18);
    sulights_entrypoint_2(id, sp18, arg1, duration);
}

void sulights_entrypoint_4(s32 id, s32 color[3], s32 range[3], f32 duration)
{
    SuLight* light;

    light = func_80800000_sulights(3, id);
    light->duration = 4.0f / ((duration < 0.001f) ? 0.001f : duration);
    light->color[0] = color[0];
    light->color[1] = color[1];
    light->color[2] = color[2];
    light->colorDelta[0] = range[0];
    light->colorDelta[1] = range[1];
    light->colorDelta[2] = range[2];
    light_setColors(id, color);
}

void sulights_entrypoint_5(s32 id, s32 color[3], s32 target[3], f32 duration)
{
    SuLight* light;
    s32 i;

    light = func_80800000_sulights(4, id);
    light->duration = (duration < 0.001f) ? 0.001f : duration * 0.5f;
    light->color[0] = color[0];
    light->color[1] = color[1];
    light->color[2] = color[2];
    for (i = 0; i < 3; i++) {
        light->colorDelta[i] = target[i] - color[i];
    }
    light_setColors(id, color);
}

void sulights_entrypoint_6(s32 id, f32 arg1[2], f32 arg2[2], f32 duration)
{
    SuLight* light;
    s32 i;

    light = func_80800000_sulights(5, id);
    light->duration = (duration < 0.001f) ? 0.001f : duration * 0.5f;
    for (i = 0; i < 2; i++) {
        light->unk1C[i] = arg1[i];
        light->unk28[i] = arg2[i] - arg1[i];
    }
    func_800C8D4C(id, arg1);
}

void sulights_entrypoint_7(s32 id)
{
    SuLight* end;
    SuLight* it;

    if (D_80127EF0[0] != NULL) {
        end = vector_end(D_80127EF0[0]);
        for (it = vector_begin(D_80127EF0[0]); it < end; it++) {
            if (it->type != 0 && id == it->id) {
                func_808000D0_sulights(it);
            }
        }
    }
}

void sulights_entrypoint_8(void)
{
    if (D_80127EF0[0] != NULL) {
        vector_free(D_80127EF0[0]);
        D_80127EF0[0] = NULL;
    }
}

void sulights_entrypoint_9(void)
{
    f32 dt;
    SuLight* end;
    SuLight* it;

    dt = time_getDelta();
    end = vector_end(D_80127EF0[0]);
    for (it = vector_begin(D_80127EF0[0]); it < end; it++) {
        if (it->type != 0) {
            it->timer += dt;
            if (it->duration < it->timer) {
                it->timer = it->duration;
            }
            D_80800A00_sulights[it->type - 1].update(it);
            if (it->duration <= it->timer && D_80800A00_sulights[it->type - 1].finish != NULL) {
                D_80800A00_sulights[it->type - 1].finish(it);
            }
        }
    }
}
