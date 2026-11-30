// A C version of the hand-written asm segment core2/1E88110.s and its data: a
// skeleton's bone matrices from its bone transforms, in three passes over the bones.
// The asm's passes and hooks pass state in registers (s0-s2, t7-t9, f0-f21) and set
// Status.FR for the odd float registers; here the passes are plain functions and the
// registers that carry over from one bone to the next are locals.

#include "common.h"
#include "core2/1E88110.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

// Defined in core2/anim/boneoverride.c, which has no header entry for them.
void func_800E0CB4(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2[4]);
void func_800E0E94(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2[3]);
void func_800E0FE8(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2[3]);

// .data
// Where the hooks save all 32 float registers around their call; C does not need it.
f32 D_8011A4A0[64];
// What the hooks hand their callee, and take back from it.
f32 D_8011A5A0[4];

typedef union {
    u32 w;
    f32 f;
} AsmF32;

static u32 bits(f32 x) {
    AsmF32 v;

    v.f = x;
    return v.w;
}

// Pass 1 stores a pointer to the bone's translation in the out matrix's m[3][0], which
// pass 3 reads back and overwrites. Where a pointer is 8 bytes it takes
// m[3][1] too, which pass 3 also overwrites; the N64 leaves m[3][1] stale until then.
static void stash(MtxF* m, f32* p) {
    u8* d = (u8*) &m->m[3][0];
    const u8* s = (const u8*) &p;
    u32 i;

    for (i = 0; i < (u32) sizeof(p); i++) {
        d[i] = s[i];
    }
}

static f32* unstash(MtxF* m) {
    f32* p;
    u8* d = (u8*) &p;
    const u8* s = (const u8*) &m->m[3][0];
    u32 i;

    for (i = 0; i < (u32) sizeof(p); i++) {
        d[i] = s[i];
    }
    return p;
}

static s32 hooked(Unkfunc_800E0960_1* hooks, u16 bone) {
    return ((u32) hooks->unk10[bone >> 5] & (1u << (bone & 0x1F))) != 0;
}

// The hooks hand func_800E0CB4 and the others the whole bone id; their prototypes take a
// u8, and the bone lists hold 0x6D bones.
static void func_800AEDA0(Unkfunc_800E0960_1* hooks, u16 bone, f32 rotation[4]) {
    s32 i;

    if (hooked(hooks, bone)) {
        for (i = 0; i < 4; i++) {
            D_8011A5A0[i] = rotation[i];
        }
        func_800E0CB4(hooks, (u8) bone, D_8011A5A0);
        for (i = 0; i < 4; i++) {
            rotation[i] = D_8011A5A0[i];
        }
    }
}

static void func_800AF04C(Unkfunc_800E0960_1* hooks, u16 bone, f32 scale[3]) {
    s32 i;

    if (hooked(hooks, bone)) {
        for (i = 0; i < 3; i++) {
            D_8011A5A0[i] = scale[i];
        }
        func_800E0E94(hooks, (u8) bone, D_8011A5A0);
        for (i = 0; i < 3; i++) {
            scale[i] = D_8011A5A0[i];
        }
    }
}

static void func_800AF2F0(Unkfunc_800E0960_1* hooks, u16 bone, f32 translation[3]) {
    s32 i;

    if (hooked(hooks, bone)) {
        for (i = 0; i < 3; i++) {
            D_8011A5A0[i] = translation[i];
        }
        func_800E0FE8(hooks, (u8) bone, D_8011A5A0);
        for (i = 0; i < 3; i++) {
            translation[i] = D_8011A5A0[i];
        }
    }
}

// Pass 1: each bone's rotation, the parent's times the bone's (func_800D9470), in m[0],
// and its scale, the parent's times the bone's, in m[1][0..2].
// A bone whose parent is the bone before it reuses that bone's values from registers
// rather than loading them; the values are the same. The one case where they are
// not is bone 0 with parent 0, where the asm uses whatever its caller left in f0-f6;
// that starts at 0 here.
// The skip test is (w - 0x00800000) | x | y | z == 0, a quaternion of (0, 0, 0, FLT_MIN):
// it was presumably meant for the identity, (0, 0, 0, 1). Kept.
static void func_800AE8A8(BoneTransformList* list, DbSkeleton* skeleton, MtxF* out, Unkfunc_800E0960_1* hooks) {
    BoneTransform* transforms = list->ptr;
    DbSkeletonBone* bone = skeleton->bones;
    s32 count = skeleton->count;
    s32 prev = 0;
    s32 i = 0;
    f32 q0 = 0.0f;
    f32 q1 = 0.0f;
    f32 q2 = 0.0f;
    f32 q3 = 0.0f;
    f32 s0 = 0.0f;
    f32 s1 = 0.0f;
    f32 s2 = 0.0f;

    do {
        s32 parent = bone->parent;
        u16 id = (u16) bone->id;
        BoneTransform* transform = &transforms[id];
        MtxF* m = &out[i];
        f32 c[4];
        f32 scale[3];

        if (parent != prev) {
            if (parent == -1) {
                q0 = q1 = q2 = 0.0f;
                q3 = 1.0f;
                s0 = s1 = s2 = 1.0f;
            } else {
                MtxF* p = &out[parent];

                q0 = p->m[0][0];
                q1 = p->m[0][1];
                q2 = p->m[0][2];
                q3 = p->m[0][3];
                s0 = p->m[1][0];
                s1 = p->m[1][1];
                s2 = p->m[1][2];
            }
        }

        c[0] = transform->rotation[0];
        c[1] = transform->rotation[1];
        c[2] = transform->rotation[2];
        c[3] = transform->rotation[3];
        if (hooks != NULL && hooks->unk8 != 0) {
            func_800AEDA0(hooks, id, c);
        }
        if (((bits(c[3]) + 0xFF800000) | bits(c[2]) | bits(c[1]) | bits(c[0])) != 0) {
            f32 n0 = q0 * c[3] + q1 * c[2] - q2 * c[1] + q3 * c[0];
            f32 n1 = q1 * c[3] - q0 * c[2] + q2 * c[0] + q3 * c[1];
            f32 n2 = q0 * c[1] - q1 * c[0] + q2 * c[3] + q3 * c[2];
            f32 n3 = q3 * c[3] - (q0 * c[0] + q1 * c[1] + q2 * c[2]);

            q0 = n0;
            q1 = n1;
            q2 = n2;
            q3 = n3;
        }

        scale[0] = transform->scale[0];
        scale[1] = transform->scale[1];
        scale[2] = transform->scale[2];
        if (hooks != NULL && hooks->unk9 != 0) {
            func_800AF04C(hooks, id, scale);
        }
        s0 *= scale[0];
        s1 *= scale[1];
        s2 *= scale[2];

        m->m[0][0] = q0;
        m->m[0][1] = q1;
        m->m[0][2] = q2;
        m->m[0][3] = q3;
        m->m[1][0] = s0;
        m->m[1][1] = s1;
        m->m[1][2] = s2;
        stash(m, transform->translation);

        prev = i;
        i++;
        bone++;
    } while (i != count);
}

// Pass 2: each rotation and scale becomes the upper 3x3, rows scaled; column 3 becomes
// (0, 0, 0, 1). m[3][0..2] (the stashed pointer) is left alone.
static void func_800AEAA0(DbSkeleton* skeleton, MtxF* out) {
    MtxF* m = out;
    MtxF* end = out + skeleton->count;

    do {
        f32 x = m->m[0][0];
        f32 y = m->m[0][1];
        f32 z = m->m[0][2];
        f32 w = m->m[0][3];
        f32 sx = m->m[1][0];
        f32 sy = m->m[1][1];
        f32 sz = m->m[1][2];
        f32 x2 = x + x;
        f32 y2 = y + y;
        f32 z2 = z + z;
        f32 xx = x * x2;
        f32 xy = x * y2;
        f32 xz = x * z2;
        f32 yy = y * y2;
        f32 yz = y * z2;
        f32 zz = z * z2;
        f32 wx = w * x2;
        f32 wy = w * y2;
        f32 wz = w * z2;

        m->m[0][3] = 0.0f;
        m->m[1][3] = 0.0f;
        m->m[2][3] = 0.0f;
        m->m[3][3] = 1.0f;
        m->m[0][0] = (1.0f - yy - zz) * sx;
        m->m[0][1] = (xy + wz) * sx;
        m->m[0][2] = (xz - wy) * sx;
        m->m[1][0] = (xy - wz) * sy;
        m->m[1][1] = (1.0f - xx - zz) * sy;
        m->m[1][2] = (yz + wx) * sy;
        m->m[2][0] = (xz + wy) * sz;
        m->m[2][1] = (yz - wx) * sz;
        m->m[2][2] = (1.0f - xx - yy) * sz;
        m++;
    } while (m != end);
}

// Pass 3: each bone's translation, times skeleton->translationScale plus its position, through
// the parent's matrix, less the bone's matrix applied to its position, in m[3].
// As in pass 1 a parent that is the bone before reuses its values from registers; for
// bone 0 with parent 0 the asm uses pass 2's leftovers, here zeroes. Only hooks->unkA
// enables the translation hook.
static void func_800AEBA8(DbSkeleton* skeleton, MtxF* out, Unkfunc_800E0960_1* hooks) {
    DbSkeletonBone* bone = skeleton->bones;
    f32 scale = skeleton->translationScale;
    s32 count = skeleton->count;
    s32 prev = 0;
    s32 i = 0;
    f32 p[12] = { 0.0f };

    if (hooks != NULL && hooks->unkA == 0) {
        hooks = NULL;
    }
    do {
        s32 parent = bone->parent;
        MtxF* m = &out[i];
        f32* translation;
        f32 t[3];
        f32 px;
        f32 py;
        f32 pz;
        f32 tx;
        f32 ty;
        f32 tz;
        f32 x;
        f32 y;
        f32 z;
        s32 k;

        if (parent != prev) {
            if (parent == -1) {
                for (k = 0; k < 12; k++) {
                    p[k] = (k == 0 || k == 4 || k == 8) ? 1.0f : 0.0f;
                }
            } else {
                MtxF* pm = &out[parent];

                for (k = 0; k < 4; k++) {
                    p[k * 3 + 0] = pm->m[k][0];
                    p[k * 3 + 1] = pm->m[k][1];
                    p[k * 3 + 2] = pm->m[k][2];
                }
            }
        }

        translation = unstash(m);
        px = bone->position[0];
        py = bone->position[1];
        pz = bone->position[2];
        t[0] = translation[0];
        t[1] = translation[1];
        t[2] = translation[2];
        if (hooks != NULL) {
            func_800AF2F0(hooks, (u16) bone->id, t);
        }
        tx = t[0] * scale + px;
        ty = t[1] * scale + py;
        tz = t[2] * scale + pz;
        x = p[9] + p[0] * tx + p[3] * ty + p[6] * tz;
        y = p[10] + p[1] * tx + p[4] * ty + p[7] * tz;
        z = p[11] + p[2] * tx + p[5] * ty + p[8] * tz;

        // This bone's matrix is the parent of the next one if that names it.
        for (k = 0; k < 3; k++) {
            p[k * 3 + 0] = m->m[k][0];
            p[k * 3 + 1] = m->m[k][1];
            p[k * 3 + 2] = m->m[k][2];
        }
        p[9] = x - p[0] * px - p[3] * py - p[6] * pz;
        p[10] = y - p[1] * px - p[4] * py - p[7] * pz;
        p[11] = z - p[2] * px - p[5] * py - p[8] * pz;
        m->m[3][0] = p[9];
        m->m[3][1] = p[10];
        m->m[3][2] = p[11];

        prev = i;
        i++;
        bone++;
    } while (i != count);
}

// Turns a BoneTransformList into the bone matrices (AnimMtxList) in three passes: rotations and scales down the
// hierarchy, expand to 3x3, translations.
// skeleton->count must be at least 1: each pass is a do-while that stops only on
// reaching it.
void func_800AE820(BoneTransformList* arg0, DbSkeleton* arg1, MtxF* arg2, Unkfunc_800E0960_1* arg3) {
    func_800AE8A8(arg0, arg1, arg2, arg3);
    func_800AEAA0(arg1, arg2);
    func_800AEBA8(arg1, arg2, arg3);
}

#endif
