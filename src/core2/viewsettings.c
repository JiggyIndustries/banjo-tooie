#include "core2/viewsettings.h"

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ u8 unkC;
} Unk8012A9A0Entry;

typedef struct {
    /* 0x00 */ Unk8012A9A0Entry unk0[5];
    /* 0x50 */ f32 unk50[5];
    /* 0x64 */ f32 unk64[5];
    /* 0x78 */ f32 unk78;
    /* 0x7C */ f32 unk7C;
} Unk8012A9A0;

Unk8012A9A0 D_8012A9A0;
s32 D_8011A880[4] = {0, 0, 0, 0};

#ifdef NON_MATCHING
#define D_8012AA04 (D_8012A9A0.unk64)
#else
extern f32 D_8012AA04[5];
#endif
extern Viewport *func_800A89A0_noarg(void);

void func_800C4B90(s32 arg0, f32 arg1, f32 arg2) {
    f32 aspect;
    f32 sp20;
    View *cam;
    Viewport *vp;

    cam = func_800A8984(arg0);
    vp = func_800A89A0(arg0);
    if (vp != NULL && cam != NULL) {
        sp20 = func_800A8AD4(arg0);
        aspect = func_80015D14(vp);
        D_8012A9A0.unk7C += (arg1 * sp20) / 40.0f;
        D_8012A9A0.unk78 += (arg2 * aspect) / 1.3333334f;
    }
}

s32 func_800C4C34(s32 arg0, f32 arg1[3], f32 arg2[2], s32* arg3) {
    f32 sp64[3];
    f32 sp58[3];
    f32 sp54;
    f32 sp50;
    f32 aspect;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    View *cam;

    cam = func_800A8984(arg0);
    view_getPosition_vec3f(cam, sp58);
    ml_getdiff_vec3f(sp64, arg1, sp58);
    func_800F23D0(func_800CA7AC(cam), sp64, sp64);
    *arg3 = (sp64[2] < -1e-05f);
    if (!*arg3) {
        arg2[1] = 0.0f;
        arg2[0] = 0.0f;
        return 0;
    }
    func_800A8A04(arg0, &x, &y, &w, &h);
    sp54 = func_800CA79C(cam) * h * 0.5f;
    sp50 = 1.0f / sp64[2];
    aspect = view_getAspectRatio(cam);
    arg2[0] = w * 0.5f - sp64[0] * sp54 * sp50 * (((f32)w / (f32)h) / aspect);
    arg2[1] = sp64[1] * sp54 * sp50 + h * 0.5f;
    if (arg2[0] < 0 || w < arg2[0] || arg2[1] < 0 || h < arg2[1]) {
        return 0;
    }
    arg2[0] += x;
    arg2[1] += y;
    return 1;
}

void func_800C4E58(s32 arg0, f32 arg1[3], f32 arg2[3]) {
    f32 sp54[3];
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    View *cam;

    cam = func_800A8984(arg0);
    func_800A8A04(arg0, &x, &y, &w, &h);
    sp4C = func_800CA79C(cam) * h * 0.5f;
    if (func_800F214C(sp4C, 1e-05f) == 0.0f) {
        ml_vec3f_clear(arg2);
        return;
    }
    sp50 = 1.0f / sp4C;
    sp48 = ((f32)w / (f32)h) / view_getAspectRatio(cam);
    arg2[2] = -view_getNear(cam) - arg1[2];
    arg2[1] = (arg1[1] - h * 0.5f) * arg2[2] * sp50;
    arg2[0] = (-(arg1[0] - w * 0.5f) * arg2[2] * sp50) / sp48;
    func_800F23D0(view_getMatrix(cam), arg2, arg2);
    view_getPosition_vec3f(cam, sp54);
    ml_vec3f_add(arg2, sp54);
}

void func_800C5008(s32 arg0, f32 arg1[2], f32 arg2[2]) {
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    func_800A8A04(arg0, &x, &y, &w, &h);
    arg2[0] = arg1[0] * (w / 304.0f);
    arg2[1] = arg1[1] * (h / 228.0f);
}

void func_800C5094(s32 arg0, f32 arg1) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    func_800A8A44(arg0, &sp34, &sp30, &sp2C, &sp28);
    func_800A8A04(arg0, &sp34, &sp30, &sp2C, &sp24);
    if (sp28 != sp24) {
        arg1 = ml_atan2_deg(sp24, sp28 / ml_tan_deg(arg1 * 0.5f));
        arg1 += arg1;
    }
    func_800A8A88(arg0, arg1);
}

void func_800C5148(s32 arg0, f32 arg1) {
    D_8012A9A0.unk50[arg0] = arg1;
    func_800C5094(arg0, arg1);
}

f32 func_800C517C(s32 arg0) {
    return D_8012A9A0.unk50[arg0];
}

f32 func_800C5190(s32 arg0) {
    return D_8012A9A0.unk64[arg0];
}

void func_800C51A4(s32 arg0, f32 arg1) {
    f32 angle;

    D_8012A9A0.unk64[arg0] = arg1;
    if (arg1 != 1.0f) {
        angle = ml_atan2_deg(ml_tan_deg(func_800C517C(arg0) * 0.5f), arg1);
        func_800C5094(arg0, angle + angle);
    } else {
        func_800C5094(arg0, func_800C517C(arg0));
    }
}

void func_800C524C(s32 arg0, s32 arg1) {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 pad[2];
    Viewport *vp;
    View *cam;

    vp = func_800A89A0(arg0);
    cam = func_800A8984(arg0);
    func_800A8A44(arg0, &x, &y, &w, &h);
    func_80015B34(vp, x, y + arg1, w, h - arg1 * 2);
    func_80015CE8(vp, cam);
    func_800C5148(arg0, D_8012A9A0.unk50[arg0]);
}

s32 func_800C52F4(s32 arg0, s32 arg1) {
    Unk8012A9A0Entry* entry;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 height;

    entry = &D_8012A9A0.unk0[arg0];
    if (entry->unkC == 1 || entry->unkC == 2) {
        return 0;
    }
    entry->unkC = 1;
    entry->unk0 = 0;
    entry->unk4 = arg1;
    func_800A8A44(arg0, &x, &y, &w, &h);
    height = w * 0.5625f;
    if (height & 1) {
        height++;
    }
    entry->unk8 = (h - height) / 2;
    if (arg1 == 0) {
        entry->unk0 = entry->unk8;
        entry->unkC = 2;
        func_800C524C(arg0, entry->unk8);
    }
    return 1;
}

s32 func_800C53EC(s32 arg0, s32 arg1) {
    Unk8012A9A0Entry* entry;

    entry = &D_8012A9A0.unk0[arg0];
    if (entry->unkC == 0 || entry->unkC == 3) {
        return 0;
    }
    entry->unkC = 3;
    entry->unk4 = arg1;
    func_800C524C(arg0, 0);
    if (arg1 == 0) {
        entry->unk0 = 0;
    }
    return 1;
}

void func_800C5464(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        func_800C54CC(i, 40.0f, 1.0f);
    }
}

void func_800C54CC(s32 arg0, f32 arg1, f32 arg2) {
    D_8012A9A0.unk50[arg0] = arg1;
    D_8012A9A0.unk64[arg0] = arg2;
}

// Per-frame update: advances the letterbox bars, then applies FOV and aspect including the
// accumulated shake offsets.
void func_800C54F0(s32 arg0) {
    f32 aspect;
    Viewport *vp;
    View *cam;
    Unk8012A9A0Entry* entry;
    f32 fov, aspect_fov, final_fov;

#ifdef AVOID_UB
    vp = func_800A89A0(arg0);
#else
    // Matching: the argument (arg0, still in its register) is not written out.
    vp = func_800A89A0_noarg();
#endif
    cam = func_800A8984(arg0);
    entry = &D_8012A9A0.unk0[arg0];
    switch (entry->unkC) {
        case 1:
            entry->unk0 += entry->unk4;
            if (entry->unk0 >= entry->unk8) {
                entry->unk0 = entry->unk8;
                entry->unkC = 2;
                func_800C524C(arg0, entry->unk0);
            }
            break;
        case 3:
            entry->unk0 -= entry->unk4;
            if (entry->unk0 < 0) {
                entry->unk0 = 0;
                entry->unkC = 0;
            }
    }
    if (vp && cam) {
        func_80015CE8(vp, cam);
        // Matching: D_8012A9A0.unk64 read through D_8012AA04.
        func_800CA6F0(cam, D_8012AA04[arg0]);
        fov = func_800A8AD4(arg0);
        aspect = view_getAspectRatio(cam);
        final_fov = fov + D_8012A9A0.unk7C;
        aspect_fov = aspect * fov + D_8012A9A0.unk78;
        view_setFOVy(cam, final_fov);
        view_setAspectRatio(cam, aspect_fov / final_fov);
        view_update(cam);
    }
    D_8012A9A0.unk7C = 0.0f;
    D_8012A9A0.unk78 = D_8012A9A0.unk7C;
}

void func_800C5668(s32 arg0, Gfx** gfx) {
    Unk8012A9A0Entry* entry;
    f32 ratio;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 sp34;
    s32 alpha;

    entry = &D_8012A9A0.unk0[arg0];
    if (entry->unkC == 3 || entry->unkC == 1) {
        func_800A8A04(arg0, &x, &y, &w, &h);
        sp34 = entry->unk0;
        ratio = (f32)entry->unk0 / (f32)entry->unk8;
        alpha = ratio * 255.0f;
        func_800B9A24(gfx, alpha, D_8011A880, x, y, w, sp34);
        func_800B9A24(gfx, alpha, D_8011A880, x, y + h - sp34, w, sp34);
    }
}
