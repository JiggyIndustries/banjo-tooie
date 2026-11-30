#include "common.h"
#include "core2/gameloop.h"
#include "core2/screenfade.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/inflate.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/musicplayer.h"
#include "core2/anctrl.h"
#include "gc/audiolist.h"
#include "gl/introsyncDll.h"
#include "memory.h"
#include "core2/vtx/gclights.h"

typedef struct {
    /* 0x0 */ u16 map;
    /* 0x2 */ u8 entry_id;
    /* 0x3 */ u8 exit_id;
} MapTransitions;

extern f32 func_800F1480(f32);

TransitionInfo D_80800CB0_gctransitionDll[25] = {
    {0x20, 8, 1, 0, 5.5f, 0, 0, 0.0f},
    {0x1E, 3, 1, 0, 1.9f, 0, 0, 0.0f},
    {0x1F, 4, 2, 0, 1.9f, 0, 0, 0.0f},
    {0x01, 3, 1, 0, 0.7f, 0, 0, 0.0f},
    {0x02, 4, 2, 0, 0.7f, 0, 0, 0.0f},
    {0x03, 5, 1, 0, 0.5f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x04, 6, 2, 0, 0.5f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x05, 5, 1, 0, 2.0f, ASSET_B43_MODEL_TRANSITION_UNKNOWN_2, 0, 3.5f},
    {0x06, 6, 2, 0, 0.9f, ASSET_B43_MODEL_TRANSITION_UNKNOWN_2, 0, 3.5f},
    {0x07, 1, 1, 0, 0.0f, 0, 0, 0.0f},
    {0x08, 8, 1, 0, 1.1f, 0, 0, 0.0f},
    {0x09, 9, 7, 0, 0.7f, 0, 0, 0.0f},
    {0x0A, 6, 2, 0, 3.5f, ASSET_B47_MODEL_TRANSITION_UNKNOWN_5, 0, 3.7f},
    {0x0B, 5, 1, 0, 0.3f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x0C, 6, 2, 0, 0.3f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x0D, 3, 1, 0, 0.6f, 0, 0, 0.0f},
    {0x0E, 5, 1, 0, 1.0f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x0F, 6, 2, 0, 1.0f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x10, 5, 1, 0, 2.5f, ASSET_6F9_MODEL_TRANSITION_WARP_SILO, ASSET_1F5_ANIM_TRANSITION_WARP_SILO, 0.269646f},
    {0x11, 6, 2, 0, 2.0f, ASSET_6F9_MODEL_TRANSITION_WARP_SILO, ASSET_1F5_ANIM_TRANSITION_WARP_SILO, 0.269646f},
    {0x12, 5, 1, 0, 1.2f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x13, 6, 2, 0, 1.2f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x14, 6, 2, 0, 2.2f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x15, 5, 1, 0, 2.2f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x00, 0, 0, 0, 0.0f, 0, 0, 0.0f},
};
// Descriptors used by gctransitionDll_entrypoint_7.
TransitionInfo D_80800EA4_gctransitionDll[22] = {
    {0x0A, 6, 2, 0, 3.5f, ASSET_B47_MODEL_TRANSITION_UNKNOWN_5, 0, 3.7f},
    {0x10, 5, 1, 0, 2.5f, ASSET_6F9_MODEL_TRANSITION_WARP_SILO, ASSET_1F5_ANIM_TRANSITION_WARP_SILO, 0.269646f},
    {0x11, 6, 2, 0, 2.0f, ASSET_6F9_MODEL_TRANSITION_WARP_SILO, ASSET_1F5_ANIM_TRANSITION_WARP_SILO, 0.269646f},
    {0x06, 6, 2, 0, 0.9f, ASSET_B43_MODEL_TRANSITION_UNKNOWN_2, 0, 3.5f},
    {0x05, 5, 1, 0, 2.5f, ASSET_B43_MODEL_TRANSITION_UNKNOWN_2, 0, 3.5f},
    {0x09, 9, 7, 0, 0.7f, 0, 0, 0.0f},
    {0x08, 8, 1, 0, 0.7f, 0, 0, 0.0f},
    {0x0E, 5, 1, 0, 1.0f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x0F, 6, 2, 0, 1.0f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x07, 1, 1, 0, 0.0f, 0, 0, 0.0f},
    {0x08, 8, 1, 0, 1.1f, 0, 0, 0.0f},
    {0x09, 9, 7, 0, 1.5f, 0, 0, 0.0f},
    {0x16, 5, 1, 0, 0.6f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x17, 6, 2, 0, 0.6f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x18, 5, 1, 0, 0.6f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x19, 6, 2, 0, 0.6f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x1A, 5, 1, 0, 0.5f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x1B, 6, 2, 0, 0.5f, ASSET_B42_MODEL_TRANSITION_UNKNOWN_1, 0, 25.0f},
    {0x1C, 5, 1, 0, 1.0f, ASSET_B43_MODEL_TRANSITION_UNKNOWN_2, 0, 3.7f},
    {0x1D, 6, 2, 0, 1.0f, ASSET_B43_MODEL_TRANSITION_UNKNOWN_2, 0, 3.7f},
    {0x01, 3, 1, 0, 0.7f, 0, 0, 0.0f},
    {0x02, 4, 2, 0, 0.7f, 0, 0, 0.0f},
};
// Per-map entry/exit transition ids; the last entry is for every other map.
MapTransitions D_8080105C_gctransitionDll[28] = {
    {0xA1, 0x1E, 0x04}, {0xA2, 0x01, 0x04}, {0xA3, 0x01, 0x04}, {0xA4, 0x01, 0x04},
    {0xA5, 0x01, 0x09}, {0xA6, 0x01, 0x04}, {0xA7, 0x08, 0x0A}, {0xA8, 0x01, 0x04},
    {0xA9, 0x01, 0x04}, {0xAA, 0x01, 0x04}, {0xAB, 0x01, 0x04}, {0xAC, 0x01, 0x09},
    {0x18E, 0x1E, 0x04}, {0x18C, 0x01, 0x04}, {0x18D, 0x01, 0x04}, {0x18F, 0x01, 0x04},
    {0x190, 0x01, 0x04}, {0x17E, 0x01, 0x04}, {0x191, 0x01, 0x04}, {0x192, 0x01, 0x04},
    {0x194, 0x01, 0x04}, {0x195, 0x01, 0x04}, {0x196, 0x01, 0x04}, {0x197, 0x01, 0x04},
    {0x198, 0x01, 0x04}, {0x193, 0x01, 0x04}, {0x199, 0x01, 0x04}, {0, 0x05, 0x06},
};
s32 D_808010CC_gctransitionDll[3] = {255, 255, 255};
s32 D_808010D8_gctransitionDll[3] = {0, 0, 0};
f32 D_808010E4_gctransitionDll = 63.60261f;
f32 D_808010E8_gctransitionDll = 5e+02f;

// Finds the descriptor with the given id.
TransitionInfo *func_80800000_gctransitionDll(s32 id)
{
    TransitionInfo *entry = &D_80800CB0_gctransitionDll[0];
    if (entry->id != 0) {
        do {
            if (id == entry->id) {
                return entry;
            }
            entry++;
        } while (entry->id);
    }
    return NULL;
}

// Finds the entry for the given map in the per-map table.
MapTransitions *func_8080004C_gctransitionDll(unsigned long map)
{
    MapTransitions *entry;
    MapTransitions *table;
    table = &D_8080105C_gctransitionDll[0];
    entry = table;
    while (entry->map != 0) {
        if (entry->map == map) {
            return entry;
        }
        entry++;
    }

    return entry;
}

void func_80800098_gctransitionDll(Transition *self, f32 *scale)
{
    *scale *= func_800A8AF0(self->unk0) * 0.75f;
}

// Starts a transition of the given kind from a descriptor (entry may be NULL).
void func_808000D8_gctransitionDll(Transition *self, s32 kind, TransitionInfo *entry)
{
    AnimCtrl *old_anctrl;
    s32 asset_id;
    AnimCtrl *anctrl;

    old_anctrl = self->anctrl;
    if (old_anctrl != NULL) {
        func_8008ADBC(old_anctrl);
        self->anctrl = NULL;
    }
    self->frames = 0;
    self->time = 0.0f;
    if (entry != NULL) {
        aligned4_memcpy(&self->info, entry, sizeof(TransitionInfo));
    } else {
        self->info.id = 0U;
    }
    if (kind == 2) {
        self->asset_id = ASSET_B45_MODEL_TRANSITION_UNKNOWN_3;
    } else if (kind == 7) {
        self->asset_id = ASSET_B46_MODEL_TRANSITION_UNKNOWN_4;
    } else if (entry != NULL) {
        asset_id = entry->asset_id;
        if (asset_id != 0) {
            self->asset_id = asset_id;
        }
    }
    if ((entry != NULL) && (entry->anim_id != 0)) {
        anctrl = func_8008AD80(0);
        self->anctrl = anctrl;
        anctrl_reset(anctrl);
        anctrl_setIndex(self->anctrl, entry->anim_id);
        anctrl_setDuration(self->anctrl, entry->duration);
        anctrl_setPlaybackType(self->anctrl, 1);
        if (kind == 6) {
            func_8008B188(self->anctrl, 0);
            func_80090684(1);
            func_800EA334(0);
        } else {
            osViBlack(1);
            func_8008B10C(self->anctrl, 0.25f);
        }
        anctrl_start(self->anctrl);
    }
    if (kind == 5) {
        comusic_playTrack(0x1D);
        func_800FCB54(0x1D, 0, 0x3E8, 0.4f);
        func_800FCA90(0x1D);
        func_800FC8EC(0x1D);
        goto block_27;
    }
    if (kind == 6) {
        if (self->info.id == 0xA) {
            _gcaudiolist_entrypoint_0(1);
        } else {
            comusic_playTrack(0x1E);
            func_800FCB54(0x1E, 0, 0x3E8, 0.2f);
            func_800FCA90(0x1E);
            func_800FC8EC(0x1E);
        }
        goto block_27;
    }
    if ((kind == 1) && (self->kind != 0)) {
        func_800C9214(self);
        return;
    }
block_27:
    self->ticks = 0;
    self->kind = (u8) kind;
}

// Draws the active transition.
void gctransitionDll_entrypoint_0(Transition *self, GraphicsBuffers *gdl)
{
    f32 vp_position[3];
    f32 vp_rotation[3];
    f32 percentage;
    f32 unk_0[3];
    f32 scale;

    self->frames += 1;
    if (self->kind != 1) {
        viewport_backupState();
        if (self->anctrl != NULL) {
            ml_vec3f_assign_value(vp_position, 0.0f, 0.0f, 350.0f);
        } else {
            ml_vec3f_assign_value(vp_position, 0.0f, 0.0f, 300.0f);
        }
        ml_vec3f_clear(vp_rotation);
        viewport_setNearAndFar(D_808010E4_gctransitionDll, D_808010E8_gctransitionDll);
        viewport_setPosition_vec3f(vp_position);
        viewport_setRotation_vec3f(vp_rotation);
        viewport_update();
        viewport_setRenderPerspectiveMatrix(gdl);
        ml_vec3f_clear(unk_0);
        if (self->anctrl != NULL) {
            gDPSetTextureFilter(gdl->gfx++, G_TF_POINT);
            gDPSetColorDither(gdl->gfx++, G_CD_DISABLE);
            func_8008B304(self->anctrl);
            modelRender_setBoneTransformList(func_8008B4D4(self->anctrl));
        }
        modelRender_setDepthMode(0);
        if (self->kind == 2 || self->kind == 7) {
            func_800DE448(unk_0, vp_rotation, 1.0f, 0, asset_load(self->asset_id));
            if (self->anctrl != NULL) {
                gDPSetTextureFilter(gdl->gfx++, G_TF_BILERP);
                gDPSetColorDither(gdl->gfx++, G_CD_MAGICSQ);
            }
            viewport_restoreState();
            return;
        }
        percentage = self->time / self->info.duration;
        if (self->kind == 5) {
            switch (self->info.id) {
                default:
                    vp_rotation[2] = self->rotation - 90.0f * percentage;
                    scale = self->info.scale * percentage + 0.1f;
                    break;
                case 0x10:
                    scale = self->info.scale;
                    break;
                case 0x16:
                case 0x18:
                    vp_rotation[2] = 0;
                    scale = self->info.scale * percentage + 0.1f;
            }
            func_80800098_gctransitionDll(self, &scale);
            func_800DE448(unk_0, vp_rotation, scale, 0, asset_load(self->asset_id));
        } else if (self->kind == 6) {
            switch (self->info.id) {
                default:
                    vp_rotation[2] = self->rotation - 90.0f * percentage;
                    scale = (1.0f - percentage) * self->info.scale + 0.1f;
                    break;
                case 0x11:
                    scale = self->info.scale;
                    break;
                case 0xA:
                    vp_rotation[2] = 0;
                    percentage = func_800F1480(percentage);
                    scale = (1.0f - percentage) * self->info.scale + 0.1f;
                    break;
                case 0x17:
                case 0x19:
                    vp_rotation[2] = 0;
                    scale = (1.0f - percentage) * self->info.scale + 0.1f;
            }
            if (!((s32) self->ticks < 3) || self->info.id != 0x11) {
                func_80800098_gctransitionDll(self, &scale);
                func_800DE448(unk_0, vp_rotation, scale, 0, asset_load(self->asset_id));
            } else {
                modelRender_reset();
            }
        } else if (self->kind == 3) {
            func_800B99CC(gdl, (s32) ((1.0f - percentage) * 255.0f + 0.5f), D_808010D8_gctransitionDll);
        } else if (self->kind == 4) {
            func_800B99CC(gdl, (s32) (percentage * 255.0f + 0.5f), D_808010D8_gctransitionDll);
        } else if (self->kind == 8) {
            percentage = (percentage <= 0.5f) ? 1.0f : 1.0f - (percentage - 0.5f) / 0.5f;
            func_800B99CC(gdl, (s32) (percentage * 255.0f + 0.5f), D_808010CC_gctransitionDll);
        } else if (self->kind == 9) {
            func_800B99CC(gdl, (s32) (percentage * 255.0f + 0.5f), D_808010CC_gctransitionDll);
        }
        if (self->anctrl != NULL) {
            gDPSetTextureFilter(gdl->gfx++, G_TF_BILERP);
        }
        viewport_restoreState();
    }
}

// Starts the entry transition for the current map.
void gctransitionDll_entrypoint_1(Transition *self)
{
    TransitionInfo *entry;

    entry = func_80800000_gctransitionDll(func_8080004C_gctransitionDll(map_getCurrent())->entry_id);
    func_808000D8_gctransitionDll(self, entry->kind, entry);
}

int gctransitionDll_entrypoint_2(Transition *self)
{
    return self->kind == 1;
}

s32 gctransitionDll_entrypoint_3(Transition *self)
{
    return self->kind != 1;
}

int gctransitionDll_entrypoint_4(Transition *self)
{
    return self->kind == 4 || (self->kind == 2 && self->frames < 2) ||
           self->kind == 6 || self->kind == 9 ||
           (self->kind == 7 && self->frames < 2);
}

void gctransitionDll_entrypoint_5(Transition *self)
{
    func_808000D8_gctransitionDll(self, 1, NULL);
}

// Starts the exit transition for the current map.
void gctransitionDll_entrypoint_6(Transition *self)
{
    TransitionInfo *entry;

    entry = func_80800000_gctransitionDll(func_8080004C_gctransitionDll(map_getCurrent())->exit_id);
    func_808000D8_gctransitionDll(self, entry->kind, entry);
}

// Starts the transition described by D_80800EA4_gctransitionDll[index].
void gctransitionDll_entrypoint_7(Transition *self, s32 index)
{
    TransitionInfo *entry = &D_80800EA4_gctransitionDll[index];
    func_808000D8_gctransitionDll(self, entry->kind, entry);
}

// Initializes a transition object.
void gctransitionDll_entrypoint_8(Transition *self, s32 unk_0)
{
    self->info.id = 0;
    self->asset_id = 0;
    self->unk0 = unk_0;
    self->kind = 0;
    self->rotation = 0.0f;
    self->use_intro_clock = func_800E6A00();
    func_808000D8_gctransitionDll(self, 1, NULL);
}

// Per-frame update: advances the timer and moves to the next kind when done.
void gctransitionDll_entrypoint_9(Transition *self)
{
    f32 dt;
    dt = self->use_intro_clock ? _glintrosyncDll_entrypoint_5() : time_getDelta();
    if (self->info.id) {
        if (self->anctrl) {
            func_8008ADE4(self->anctrl);
            if (self->kind == 5) {
                switch (self->ticks) {
                    case 0:
                    case 3:
                        break;
                    case 1:
                        func_80090684(1);
                        func_800EA334(0);
                        break;
                    case 2:
                        gsworld_setEnableDraw(0);
                        break;
                    case 4:
                        osViBlack(0);
                        break;
                    default:
                        self->time += dt;
                }
            } else {
                switch (self->ticks) {
                    case 0:
                    case 1:
                        break;
                    case 2:
                        gsworld_setEnableDraw(0);
                        break;
                    default:
                        self->time += dt;
                        break;
                }
            }
        } else
            self->time += dt;
        if (self->info.duration < self->time ||
            (self->anctrl && anctrl_isStopped(self->anctrl))) {
            self->time = self->info.duration;
            if (self->kind == 5 || self->kind == 6) {
                self->rotation -= 90.0f;
                if (self->rotation < -360.0f)
                    self->rotation += 360.0f;
                if (self->rotation > 360.0f)
                    self->rotation -= 360.0f;
            }
            func_808000D8_gctransitionDll(self, self->info.next_kind, NULL);
            if (self->anctrl)
                func_800EA170();
        }
        self->ticks++;
    }
}
