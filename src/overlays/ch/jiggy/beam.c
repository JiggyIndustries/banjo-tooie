#include "ch/jiggybeam.h"

typedef struct {
    /* 0x00 */ f32 unk0;
} JiggyBeamData;

#define JIGGYBEAM_DATA(a) ((JiggyBeamData*)(a)->actorData)

void chjiggybeam_update(void);
void func_80800024_chjiggybeam(Actor* arg0, GraphicsBuffers *arg1);
void func_8080000C_chjiggybeam(Actor* arg0);
s32 chjiggybeam_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_80800070_chjiggybeam = {MARKER_158_GENERIC, PROP_4B3_JIGGY_BEAM, ASSET_81B_MODEL_BEAM, 1, NULL, (void (*)(Actor *)) chjiggybeam_update, func_80102EC0, func_80800024_chjiggybeam,
    0, 0, 0.0f, 0, 0, {{2, 1024}}, NULL, NULL, 0, 0, func_8080000C_chjiggybeam, actor_new,
    {{-32768, 1026}}, chjiggybeam_eventHandler, NULL};
s32 D_808000B8_chjiggybeam[6] = {0xFF, 0xFF, 0xFF, 0, 0, 0};

ActorData* chjiggybeam_entrypoint_0(void)
{
    return &D_80800070_chjiggybeam;
}

void func_8080000C_chjiggybeam(Actor* arg0) {
    JIGGYBEAM_DATA(arg0)->unk0 = 1.0f;
}

void chjiggybeam_update(void) {
}

void func_80800024_chjiggybeam(Actor* arg0, GraphicsBuffers *arg1) {
    f32 rotation[3];

    viewport_getRotation_vec3f(rotation);
    actor_draw(arg0, arg1);
}

s32 chjiggybeam_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    return 0;
}
