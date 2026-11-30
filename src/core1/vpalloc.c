#include "core1/vpalloc.h"

void func_80015860(s32);
s32 func_80015828(void);

s16 D_8003F5E0 = -1;

u8 D_80079710[8];
Viewport D_80079718[8];
s16 D_80079778[32]; /* Vp slots: 0 free, 1 in use this frame, -1 claimed */
Vp D_800797B8[32];
s16 widescreen_enabled;

void set_widescreen(s32 enabled) {
    widescreen_enabled = enabled;
}

void func_800157EC(Viewport* viewport, Gfx** gfx) {
    gSPViewport((*gfx)++, OS_PHYSICAL_TO_K0(&D_800797B8[viewport->vpIndex]));
}

/* with all 32 slots taken this writes past the end, into D_800797B8[0] */
s32 func_80015828(void) {
    s32 i;

    for (i = 0; i < ARRLEN(D_80079778); i++) {
        if (D_80079778[i] == 0) {
            break;
        }
    }
    D_80079778[i] = -1;
    return i;
}

void func_80015860(s32 i) {
    D_80079778[i] = 1;
}

void func_80015878(void) {
    s32 i;

    for (i = 0; i < ARRLEN(D_80079778); i++) {
        if (D_80079778[i] > 0) {
            D_80079778[i] = 0;
        }
    }
    D_8003F5E0 = -1;
}

void func_800158E4(Viewport* viewport) {
    func_80015860(viewport->vpIndex);
    D_80079710[viewport - D_80079718] = 0;
}

Viewport* func_8001592C(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    Viewport* viewport;
    s32 index;

    for (i = 0; i < ARRLEN(D_80079710); i++) {
        if (D_80079710[i] == 0) {
            break;
        }
    }
    D_80079710[i] = 1;
    viewport = &D_80079718[i];
    viewport->vpIndex = func_80015828();
    index = viewport->vpIndex;
    viewport->x = x;
    viewport->y = y;
    viewport->w = w;
    viewport->h = h;
    D_800797B8[index].vp.vscale[0] = w * 2;
    D_800797B8[index].vp.vscale[1] = h * 2;
    D_800797B8[index].vp.vscale[2] = 0x1FF;
    D_800797B8[index].vp.vscale[3] = 0;
    D_800797B8[index].vp.vtrans[0] = ((f32)x + w * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[1] = ((f32)y + h * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[2] = 0x1FF;
    D_800797B8[index].vp.vtrans[3] = 0;
    osWritebackDCache(&D_800797B8[index], sizeof(D_800797B8));
    return viewport;
}

void func_80015A70(Viewport* viewport, f32 sx, f32 sy, f32 tx, f32 ty) {
    Vp* vp;

    func_80015860(viewport->vpIndex);
    viewport->vpIndex = func_80015828();
    vp = &D_800797B8[viewport->vpIndex];
    vp->vp.vscale[0] = sx * 4.0f;
    vp->vp.vscale[1] = sy * 4.0f;
    vp->vp.vscale[2] = 0x1FF;
    vp->vp.vscale[3] = 0;
    vp->vp.vtrans[0] = tx * 4.0f;
    vp->vp.vtrans[1] = ty * 4.0f;
    vp->vp.vtrans[2] = 0x1FF;
    vp->vp.vtrans[3] = 0;
    osWritebackDCache(vp, sizeof(D_800797B8));
}

void func_80015B34(Viewport* viewport, s32 x, s32 y, s32 w, s32 h) {
    s32 index;
    s32 x2;
    s32 y2;

    func_80015860(viewport->vpIndex);
    viewport->vpIndex = func_80015828();
    index = viewport->vpIndex;
    x2 = x + w;
    y2 = y + h;
    if (x < 0) {
        x = 0;
    } else if (x > 304) {
        x = 304;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 228) {
        y = 228;
    }
    if (x2 < 0) {
        x2 = 0;
    } else if (x2 > 304) {
        x2 = 304;
    }
    if (y2 < 0) {
        y2 = 0;
    } else if (y2 > 228) {
        y2 = 228;
    }
    w = x2 - x;
    h = y2 - y;
    viewport->x = x;
    viewport->y = y;
    viewport->w = w;
    viewport->h = h;
    D_800797B8[index].vp.vscale[0] = w * 2;
    D_800797B8[index].vp.vscale[1] = h * 2;
    D_800797B8[index].vp.vscale[2] = 0x1FF;
    D_800797B8[index].vp.vscale[3] = 0;
    D_800797B8[index].vp.vtrans[0] = ((f32)x + w * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[1] = ((f32)y + h * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[2] = 0x1FF;
    D_800797B8[index].vp.vtrans[3] = 0;
    osWritebackDCache(&D_800797B8[index], sizeof(D_800797B8));
}

void func_80015CC0(Viewport* viewport, s32* x, s32* y, s32* w, s32* h) {
    *x = viewport->x;
    *y = viewport->y;
    *w = viewport->w;
    *h = viewport->h;
}

void func_80015CE8(Viewport* viewport, View *arg1) {
    view_setAspectRatio(arg1, func_80015D14(viewport));
}

f32 func_80015D14(Viewport* viewport) {
    f32 aspect;

    aspect = (f32)viewport->w / (f32)viewport->h;
    if (widescreen_enabled) {
        aspect *= 1.3333334f;
    }
    return aspect;
}
