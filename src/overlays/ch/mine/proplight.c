#include "ch/mine/proplight.h"

void func_80800228_chmineproplight(Actor *arg0);
void func_80800168_chmineproplight(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chmineproplight(Actor* arg0);

ActorData D_80800240_chmineproplight = {MARKER_158_GENERIC, PROP_24C_GGM_MINE_PROP_LIGHT, 0xFFFF, 1, NULL, func_80800228_chmineproplight, func_80105834, func_80800168_chmineproplight,
    0, 0, 0.0f, 0, 0, {{10, 2052}}, NULL, NULL, 0, 0, func_8080000C_chmineproplight,
    actor_new, {{-32760, 10258}}, NULL, NULL};

ActorData* chmineproplight_entrypoint_0(void)
{
    return &D_80800240_chmineproplight;
}

void func_8080000C_chmineproplight(Actor* arg0)
{
    Cube *sp44;
    PropLightRecord* sp40;
    s32 pos[3];
    PropLightRecord* record;

    ml_vec3f_to_vec3i(pos, arg0->position);
    if (_gccubesearch_entrypoint_16(pos, &sp44, (Prop **) &sp40, 2, 500)) {
        record = sp40;
        record->unkB_5 = 1;
        record->unkB_4 = 0;
        ml_vec3s_to_vec3f(arg0->position, record->position);
        arg0->rotation[1] = ml_normalizeAngle_f(record->unk2 * 2.0f);
        arg0->rotation[0] = ml_normalizeAngle_f(record->unk3 * 2.0f);
        func_80103140(arg0, (u16)_gsproplookup_entrypoint_0((PropLookupKey *) record), 0);
        func_80102FDC(arg0, record->unkA * 0.01f);
        func_80103014(arg0);
        func_80108944(arg0, arg0);
        func_8010A828(arg0, 5);
    } else {
        actor_mark_delete(arg0);
    }
}

void func_80800168_chmineproplight(Actor* arg0, GraphicsBuffers* arg1)
{
    switch (func_800EB854()) {
        case 2:
            modelRender_setDepthMode(1);
            modelRender_draw(arg1, arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(ASSET_695_MODEL_GGM_MINE_LIGHT_PART_1));
            modelRender_setAnimatedTexturesCacheId(func_800D731C(ASSET_696_MODEL_GGM_MINE_LIGHT_PART_2));
            modelRender_setDepthMode(1);
            modelRender_draw(arg1, arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(ASSET_696_MODEL_GGM_MINE_LIGHT_PART_2));
            break;

        case 0:
            actor_draw(arg0, arg1);
            break;
    }
}

void func_80800228_chmineproplight(Actor *arg0) 
{
}
