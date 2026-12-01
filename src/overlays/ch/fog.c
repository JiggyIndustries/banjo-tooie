#include "ch/fog.h"

#define FOG_DATA(a) ((FogData*)((a)->actorData))

void func_8080032C_chfog(Actor* this);
void func_80800174_chfog(Actor* this, GraphicsBuffers *gfx);
void func_80800000_chfog(Actor* this);
void func_80800020_chfog(Actor* this);
s32 func_808009F0_chfog(Actor* this, s32 msg, s32 arg2);

ActorData D_80800A90_chfog = {MARKER_25C_FOG, PROP_178_FOG, ASSET_68C_MODEL_FOG, 1, NULL, func_8080032C_chfog, func_80105834, func_80800174_chfog,
    0, 0, 0.0f, 0, 0, {{2, 5124}}, func_80800000_chfog, NULL, 0, 0, func_80800020_chfog,
    actor_new, {{-32768, 1026}}, func_808009F0_chfog, NULL};

void func_80800000_chfog(Actor* this)
{
    hudtimer_popWaterType();
}

void func_80800020_chfog(Actor* this)
{
    viewport_getPosition_vec3f(this->rotation);
    ml_vec3f_clear(this->position);
    ml_vec3f_clear(FOG_DATA(this)->velocity);
    FOG_DATA(this)->dirX = 1.0f;
    FOG_DATA(this)->dirY = 1.0f;
    switch (map_getCurrent()) {
        case MAP_10D_GI_FLOOR_4_QUALITY_CONTROL:
            if (!flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED)) {
                actor_mark_delete(this);
            } else if (this->unk78_5 && func_800F6438(character_getActiveIndex())) {
                FOG_DATA(this)->timer = 0.0f;
                hudtimer_pushWaterType(4);
            }
            this->unk64_19 = TRUE;
            FOG_DATA(this)->unkC = 0.0f;
            break;

        case MAP_138_CCL_CHEESE_WEDGE:
            hudtimer_pushWaterType(6);
            break;

        case MAP_162_GI_FLOOR_4_CLINKERS_CAVERN:
            func_80101FDC(this, 2);
            _subaddiefade_entrypoint_2(this);
            hudtimer_pushWaterType(7);
            break;

        case MAP_19A_CK_CAULDRON_KEEP_HAG_1:
            func_80101FDC(this, 2);
            _subaddiefade_entrypoint_2(this);
            hudtimer_pushWaterType(8);
            this->unk74_17 = FALSE;
            break;

        default:
            hudtimer_pushWaterType(2);
            break;
    }
}

void func_80800174_chfog(Actor* this, GraphicsBuffers *gfx)
{
    f32 pos[3];
    f32 rot[3];
    Actor* other;
    Actor* found;

    switch (map_getCurrent()) {
        case MAP_10D_GI_FLOOR_4_QUALITY_CONTROL:
            other = _subaddiefind_entrypoint_2(PROP_416_GI_QUALITY_CONTROL_DOOR, 0);
            if (other != NULL) {
                actor_draw(other, gfx);
            }
            modelRender_setAppendageVisibility(3, 1);
            break;

        case MAP_DB_GGM_CANARY_CAVE:
            found = _subaddiefind_entrypoint_2(PROP_176_CANARY_MARY_CAGE, 0);
            if (found != NULL) {
                event_setPointer(gfx);
                event_sendToActorByMarker(found->unk0, EVENT_AB_DRAW, 0);
            }
            modelRender_setAppendageVisibility(3, 1);
            break;

        case MAP_138_CCL_CHEESE_WEDGE:
            modelRender_setAppendageVisibility(3, 2);
            break;

        case MAP_162_GI_FLOOR_4_CLINKERS_CAVERN:
            modelRender_setAppendageVisibility(3, 2);
            break;

        case MAP_19A_CK_CAULDRON_KEEP_HAG_1:
            modelRender_setAppendageVisibility(3, 3);
            break;

        default:
            modelRender_setAppendageVisibility(3, 1);
            break;
    }
    viewport_backupState();
    ml_vec3f_assign_value(pos, 0.0f, 0.0f, 300.0f);
    ml_vec3f_clear(rot);
    viewport_setPosition_vec3f(pos);
    viewport_setRotation_vec3f(rot);
    viewport_update();
    viewport_setRenderPerspectiveMatrix(gfx);
    rot[0] = -90.0f;
    modelRender_setAlpha(_subaddiefade_entrypoint_0(this));
    modelRender_setDepthMode(0);
    func_800DE448(this->position, rot, 0.2f, NULL, func_8010347C(this->unk0));
    viewport_restoreState();
    viewport_setRenderPerspectiveMatrix(gfx);
}

void func_8080032C_chfog(Actor* this)
{
    f32 roll;
    f32 pitch;
    f32 yaw;
    f32 cam[3];
    f32 diff[3];
    s16 side;

    if (rand_f() < 0.01f) {
        FOG_DATA(this)->dirX = -FOG_DATA(this)->dirX;
    }
    if (rand_f() < 0.01f) {
        FOG_DATA(this)->dirY = -FOG_DATA(this)->dirY;
    }
    if (FOG_DATA(this)->dirX == 1.0f) {
        if (FOG_DATA(this)->velocity[0] < 0.15f) {
            FOG_DATA(this)->velocity[0] += 0.05f;
        }
    } else if (-0.15f < FOG_DATA(this)->velocity[0]) {
        FOG_DATA(this)->velocity[0] -= 0.05f;
    }
    if (FOG_DATA(this)->dirY == 1.0f) {
        if (FOG_DATA(this)->velocity[1] < 0.15f) {
            FOG_DATA(this)->velocity[1] += 0.05f;
        }
    } else if (-0.15f < FOG_DATA(this)->velocity[1]) {
        FOG_DATA(this)->velocity[1] -= 0.05f;
    }
    if (this->position[0] < -200.0f && FOG_DATA(this)->dirX != 1.0f) {
        FOG_DATA(this)->dirX = 1.0f;
    } else if (200.0f < this->position[0] && FOG_DATA(this)->dirX != -1.0f) {
        FOG_DATA(this)->dirX = -1.0f;
    } else {
        this->position[0] += FOG_DATA(this)->velocity[0];
    }
    if (this->position[1] < -200.0f && FOG_DATA(this)->dirY != 1.0f) {
        FOG_DATA(this)->dirY = 1.0f;
    } else if (200.0f < this->position[1] && FOG_DATA(this)->dirY != -1.0f) {
        FOG_DATA(this)->dirY = -1.0f;
    } else {
        this->position[1] += FOG_DATA(this)->velocity[1];
    }
    side = 0;
    viewport_getRotation_f3(&pitch, &yaw, &roll);
    viewport_getPosition_vec3f(cam);
    ml_getdiff_vec3f(diff, cam, this->rotation);
    if (!func_800F690C(character_getActiveIndex())) {
        if (135.0f < yaw && yaw < 225.0f) {
            if (diff[0] < -5.0f) {
                side = 1;
            }
            if (5.0f < diff[0]) {
                side = -1;
            }
        }
        if (315.0f < yaw || yaw < 45.0f) {
            if (diff[0] < -5.0f) {
                side = -1;
            }
            if (5.0f < diff[0]) {
                side = 1;
            }
        }
        if (45.0f < yaw && yaw < 135.0f) {
            if (diff[2] < -5.0f) {
                side = 1;
            }
            if (5.0f < diff[2]) {
                side = -1;
            }
        }
        if (225.0f < yaw && yaw < 315.0f) {
            if (diff[2] < -5.0f) {
                side = -1;
            }
            if (5.0f < diff[2]) {
                side = 1;
            }
        }
    } else {
        if (this->unk54 < yaw) {
            side = -1;
        }
        if (yaw < this->unk54) {
            side = 1;
        }
        if (pitch < this->unk50) {
            diff[1] = -5.0f;
        }
        if (this->unk50 < pitch) {
            diff[1] = 5.0f;
        }
        this->unk54 = yaw;
        this->unk50 = pitch;
    }
    ml_vec3f_copy(this->rotation, cam);
    if (side == 1) {
        FOG_DATA(this)->dirX = -1.0f;
        FOG_DATA(this)->velocity[0] += (-5.0f - FOG_DATA(this)->velocity[0]) * 0.5f;
    } else if (side == -1) {
        FOG_DATA(this)->dirX = 1.0f;
        FOG_DATA(this)->velocity[0] += (5.0f - FOG_DATA(this)->velocity[0]) * 0.5f;
    } else if (0.15f < FOG_DATA(this)->velocity[0] || FOG_DATA(this)->velocity[0] < 0.15f) {
        FOG_DATA(this)->velocity[0] *= 0.8f;
    }
    if (2.5f < diff[1]) {
        FOG_DATA(this)->dirY = -1.0f;
        FOG_DATA(this)->velocity[1] += (-2.0f - FOG_DATA(this)->velocity[1]) * 0.5f;
    } else if (diff[1] < -2.5f) {
        FOG_DATA(this)->dirY = 1.0f;
        FOG_DATA(this)->velocity[1] += (2.0f - FOG_DATA(this)->velocity[1]) * 0.5f;
    } else if (0.15f < FOG_DATA(this)->velocity[0] || FOG_DATA(this)->velocity[0] < 0.15f) {
        FOG_DATA(this)->velocity[0] *= 0.3f;
    }
    switch ((s32)this->unk70_10) {
        case 1:
            if (this->unk64_19 && !timer_reachedZero_dupe(&FOG_DATA(this)->timer)) {
                _subaddiefade_entrypoint_1(this, ml_map_f(FOG_DATA(this)->timer, 0.0f, 8.0f, 255.0f, 0.0f));
            }
            break;

        case 2:
            break;
    }
}

s32 func_808009F0_chfog(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_4F_FINISHED:
            _subaddiefade_entrypoint_3(this);
            hudtimer_popWaterType();
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chfog_entrypoint_0(void)
{
    return &D_80800A90_chfog;
}
