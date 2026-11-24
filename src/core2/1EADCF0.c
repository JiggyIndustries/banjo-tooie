#include "core2/1EADCF0.h"

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u32 flags;
} Unk800D4584Tri;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ f32 unk34[3];
    /* 0x40 */ s32 unk40;
    /* 0x44 */ f32 unk44[3];
    /* 0x50 */ u8 pad50[0x18];
    /* 0x68 */ f32 unk68[3][3];
    /* 0x8C */ s32 unk8C;
} Unk800D4584Entry;

void func_800D4400(ba_unknown_94_s* arg0, f32* arg1, f32* arg2)
{
	f32 sp2C[3];
	f32 sp28;
	f32 temp_f0;
	u8 temp_v0;

	func_800D4D5C(arg1, arg0);
	sp28 = func_800C6784(arg0->unk0);
	func_800C675C(arg0->unk0, sp2C);
	temp_v0 = arg0->unk56;
	arg0->unk56 = 0;
	if (!(sp2C[1] < 0.432f))
	{
		temp_f0 = arg1[1];
		if (temp_f0 <= sp28)
		{
			arg1[1] = sp28;
			arg0->unk56 = 1;
			return;
		}
		if ((temp_v0 != 0) && (arg2[1] < 0.0f))
		{
			if (sp2C[1] < 0.9f)
			{
				if (temp_f0 < (sp28 + 30.0f))
				{
					arg1[1] = sp28;
					arg0->unk56 = 1;
				}
			}
			else if (temp_f0 < (sp28 + 5.0f))
			{
				arg1[1] = sp28;
				arg0->unk56 = 1;
			}
		}
	}
}

s32 func_800D4534(f32 arg0[3][3], s32 arg1)
{
    if (arg1 == 0) {
        return FALSE;
    }
    func_800AAD28(arg0);
    return TRUE;
}

void func_800D4564(f32 arg0[3][3])
{
    func_800AAD28(arg0);
}

void func_800D4584(ba_unknown_94_s* arg0, f32 arg1[3], f32 arg2[3], f32 arg3[3])
{
    f32 sp3F4[3];
    f32 temp_f0;
    f32 sp3E4[3];
    f32 y;
    f32 sp3D4[3];
    f32 sp3C8[3];
    s32 i;
    f32 sp3B8[3];
    Unk800D4584Entry* prev;
    Unk800D4584Entry entries[5];
    s32 temp_v0;
    Unk800D4584Entry* cur;
    f32 spD8;
    s32 var_s2;
    f32 spC8[3];
    f32 spBC[3];
    s32 pad[3];
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 temp_f0_2;

    if (flag_getValue(FLAG2_664_UNK)) {
        return;
    }
    temp_v0 = arg0->unk14;
    func_800FAE44(arg1, sp3E4, arg0->unk8, arg0->unk4, 1, temp_v0 | 0x20020);
    for (i = 0; i < 5; i++) {
        cur = &entries[i];
        prev = (i != 0) ? &entries[i - 1] : NULL;
        if (i != 0) {
            ml_vec3f_copy(cur->unk0, prev->unk0);
            ml_vec3f_copy(cur->unkC, prev->unkC);
        } else {
            ml_vec3f_copy(cur->unk0, arg2);
            ml_vec3f_copy(cur->unkC, arg1);
        }
        ml_vec3f_copy(sp3B8, cur->unk0);
        ml_getdiff_vec3f(sp3D4, cur->unk0, cur->unkC);
        if ((sp3D4[0] * sp3D4[0] + sp3D4[1] * sp3D4[1] + sp3D4[2] * sp3D4[2]) > 100.0f) {
            y = cur->unk0[1];
            cur->unk40 = func_800FABF4(cur->unkC, cur->unk0, cur->unk44, temp_v0 | 0x20020, arg0->unk8 - 1.0f, arg0->unk4);
            if (cur->unk40 != 0) {
                ml_vec3f_normalizeMagnitude(sp3D4);
                temp_f0 = sp3D4[0] * cur->unk44[0] + sp3D4[1] * cur->unk44[1] + sp3D4[2] * cur->unk44[2];
                if (temp_f0 > 0) {
                    cur->unk40 = 0;
                    ml_vec3f_copy(cur->unk0, sp3B8);
                }
            }
            if (cur->unk40 != 0) {
                if ((cur->unk44[1] >= 0) && (cur->unk44[1] < 0.02f)) {
                    if (arg0->unk0 != NULL) {
                        spD8 = func_800C673C(arg0->unk0) - 1.0f;
                        if (spD8 <= mlAbsF(y - cur->unk0[1])) {
                            cur->unk40 = func_800FABF4(cur->unkC, cur->unk0, cur->unk44, temp_v0 | 0x20020, arg0->unk8 - 1.0f, arg0->unk4);
                            y = cur->unk0[1];
                        }
                    }
                    cur->unk0[1] = y;
                }
            }
        } else {
            cur->unk40 = 0;
        }
        if (arg0->unk0 != NULL) {
            func_800D4400(arg0, cur->unk0, arg3);
        }
        cur->unk8C = arg0->unk56;
        cur->unk34[0] = cur->unkC[0];
        cur->unk34[1] = cur->unkC[1] + arg0->unk4;
        cur->unk34[2] = cur->unkC[2];
        cur->unk28[0] = cur->unk0[0];
        cur->unk28[1] = cur->unk0[1] + arg0->unk4;
        cur->unk28[2] = cur->unk0[2];
        cur->unk18 = func_800C6B78(cur->unk34, cur->unk28, arg0->unk8, (s32)cur->unk1C, 3, temp_v0 | 0x20020);
        if (cur->unk18 == 0) {
            break;
        }
        func_800D4564(arg0->unk20);
        arg0->unk55++;
        arg0->unk1C = cur->unk18;
        ml_vec3f_copy(arg0->unk44, cur->unk1C);
        if (i == 2) {
            if ((cur->unk18 == entries[0].unk18) && (cur->unk18 != prev->unk18)) {
                ml_vec3f_sum(sp3D4, cur->unk1C, prev->unk1C);
                ml_vec3f_normalizeMagnitude(sp3D4);
                ml_vec3f_copy(cur->unk1C, sp3D4);
            }
        }
        if (i == 2) {
            if (cur->unk18 == entries[0].unk18) {
                if ((cur->unk18 == prev->unk18) && func_800D4534(cur->unk68, cur->unk18)) {
                    func_800F0524(sp3D4, cur->unk68[0], cur->unk0);
                    ml_getdiff_vec3f(sp3F4, cur->unk0, sp3D4);
                    ml_vec3f_set_length(sp3F4, arg0->unk8 + 1);
                    sp3D4[0] += sp3F4[0];
                    sp3D4[1] += sp3F4[1];
                    sp3D4[2] += sp3F4[2];
                    if (!(((Unk800D4584Tri*)cur->unk18)->flags & 0x10000)) {
                        cur->unk18 = func_800FB434(sp3D4, cur->unk0, arg0->unk4, arg0->unk8, cur->unk1C, 3, temp_v0 | 0x20020);
                    } else {
                        ml_vec3f_copy(cur->unk0, sp3D4);
                    }
                }
            }
        }
        if ((cur->unk8C == 0) && (cur->unk18 != 0) && (arg3[1] < 0.0f)) {
            if ((mlAbsF(cur->unk1C[1]) < 0.01f) && func_800D4534(cur->unk68, cur->unk18)) {
                func_800F0524(sp3D4, cur->unk68[0], cur->unk0);
                ml_getScaledVec3f(sp3F4, cur->unk1C, arg0->unk8 + 1);
                ml_vec3f_sum(sp3C8, sp3D4, sp3F4);
                cur->unk18 = func_800FB434(sp3C8, sp3D4, arg0->unk4, arg0->unk8, cur->unk1C, 3, temp_v0 | 0x20020);
                cur->unk0[0] = sp3D4[0];
                cur->unk0[2] = sp3D4[2];
            }
        }
        if ((cur->unk1C[1] > 0.6f) && (arg0->unk8 != arg0->unk4) && func_800D4534(cur->unk68, cur->unk18)) {
            var_s2 = TRUE;
            ml_vec3f_copy(spC8, cur->unk0);
            ml_vec3f_assign_value(spBC, 0.0f, 1.0f, 0.0f);
            if (func_800F0CB4(spC8, spBC, cur->unk68[0], cur->unk1C) && (mlAbsF(cur->unk0[1] - spC8[1]) < 0.01f)) {
                var_s2 = FALSE;
            }
            if (var_s2) {
                ml_vec3f_copy(spA4, cur->unkC);
                func_800F0410(sp98, cur->unk68[0], cur->unk28);
                ml_getdiff_vec3f(sp8C, spA4, sp98);
                sp8C[1] = 0.0f;
                ml_vec3f_normalizeMagnitude(sp8C);
                if (ml_vec3f_is_not_zero(sp8C)) {
                    ml_vec3f_copy(cur->unk1C, sp8C);
                    ml_vec3f_copy(cur->unkC, arg1);
                    temp_f0_2 = i + 1;
                    ml_vec3f_set_length(sp8C, temp_f0_2 * temp_f0_2 * 2);
                    ml_vec3f_add(cur->unk0, sp8C);
                    ml_vec3f_add(cur->unk28, sp8C);
                }
            }
        }
        if (ml_vec3f_is_not_zero(cur->unk1C)) {
            func_800FAF78(cur->unkC, cur->unk0, cur->unk34, cur->unk28, cur->unk1C);
        }
    }
    if ((i == 5) && (arg0->unk56 == 0) && (arg0->unk1C != 0) && (arg2[1] < arg1[1])) {
        arg0->unk54 = TRUE;
    }
    if (i == 5) {
        ml_vec3f_copy(arg2, sp3E4);
    } else {
        ml_vec3f_copy(arg2, cur->unk0);
    }
}

void func_800D4D5C(f32* arg0, ba_unknown_94_s* arg1)
{
    func_800EA600((void (*)(Unk80132ED0*, Unk80132ED0*))arg1->unkC, (Unk80132ED0*)arg1);
    arg1->unk10(arg1);
    func_800C68AC(arg1->unk0, arg0);
    func_800C68CC(arg1->unk0, arg1->unk14);
    func_800C65E0(arg1->unk0);
    func_800EA614();
}
