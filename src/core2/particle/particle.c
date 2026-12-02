#include "core2/particle/particle.h"

s32 ml_normalizeAngle_i(s32);
int ml_vec3s_is_equal(s16 *, s16 *);
void func_800B4790(Emitter *);
void func_800BA894(Emitter *param_0, f32 param_1, f32 param_2);

void func_800BA4C4(Emitter* arg0, f32 arg1);
void func_800BA574(Emitter *param_0, s16* param_1);
void func_800BAA9C(Emitter *param_0, f32 param_1);
void func_800BAAE4(Emitter *param_0, f32 param_1, f32 param_2, f32 param_3);
void func_800BAB1C(Emitter *param_0, f32 param_1, f32 param_2, f32 param_3);
void func_800BAB54(Emitter *param_0, f32 param_1);
void func_800BBD18(Emitter *param_0, f32 *param_1, f32 *param_2, f32 param_3, s16 *param_4);
void func_800BA54C(Emitter* arg0, s32 arg1);
void func_800BA554(Emitter* arg0, f32 arg1, f32 arg2);

// Initializes one particle from the emitter's spawn ranges.
// Matching: the line breaks in this function are needed for the match.
void func_800B9B50(Emitter *emitter, Particle *particle)
{
    s32 unk_0;
    f32 pos_min[3];
    f32 pos_max[3];
    f32 pos_offset[3];
    f32 sphere_pos[3];
    f32 cylinder_pos[3];
    f32 vec[3];
    f32 dir[3];
    s32 unk_1;
    f32 angle_b;
    f32 angle_a;
    s32 i;
    for (i = 0; i < 3; i++) {
        particle->unk0[i] = rand_iBounded(emitter->unk34[i], emitter->unk3A[i]);
    }

    particle->unk38 = emitter->unkA8;
    if (emitter->unk18 == 0) {
        particle->unkC = 1.0f;
    } else {
        particle->unkC = 0.0f;
    }
    particle->unk2C = rand_fBounded((f32) emitter->unk84, (f32) emitter->unk86) * 256.0f;
    particle->unk2E = rand_fBounded(emitter->unk78, emitter->unk7C) * 256.0f;
    switch (emitter->unk5) // spawn shape: 0 box, 1 sphere, 2 cylinder
    {
        case 0:
            if (emitter->flags & 0x40) {
                ml_vec3s_to_vec3f(pos_min, emitter->unk28);
                ml_vec3s_to_vec3f(pos_max, emitter->unk2E);
                ml_vec3f_interpolate(pos_offset, pos_min, pos_max, rand_f());
                ml_vec3f_to_vec3s(particle->unk6, pos_offset);
            } else {
                for (i = 0; i < 3; i++) {
                    particle->unk6[i] = emitter->unk12[i] + rand_iBounded(emitter->unk28[i], emitter->unk2E[i]);
                }
            }
            break;
        case 1:
            ml_vec3s_to_vec3f(sphere_pos, emitter->unk12);
            angle_a = rand_fBounded(0.0f, 359.0f); angle_b = rand_fBounded(0.0f, 359.0f);
            ml_translateAngleDist_3D(sphere_pos, angle_a, angle_b, (f32) rand_iBounded(emitter->unk28[0], emitter->unk28[1]));
            ml_vec3f_to_vec3s(particle->unk6, sphere_pos);
            break;
        case 2:
            ml_vec3s_to_vec3f(cylinder_pos, emitter->unk12);
            angle_b = rand_fBounded(0.0f, 359.9f);
            ml_translateAngleDist(cylinder_pos, angle_b, (f32) rand_iBounded(emitter->unk28[0], emitter->unk28[1]));
            ml_vec3f_to_vec3s(particle->unk6, cylinder_pos);
            particle->unk6[1] = rand_iBounded(emitter->unk2E[0], emitter->unk28[2]) + particle->unk6[1];
            break;
    }

    particle->unk30 = rand_iBounded(emitter->unk9A, emitter->unk9C);
    particle->unk32 = particle->unk30;
    if ((emitter->unk9E == 0) && (emitter->unkA0 == 0)) {
        particle->unk34 = 0;
    } else {
        particle->unk34 = rand_iBounded(emitter->unk9E, emitter->unkA0) - particle->unk32;
    }
    if (emitter->flags & 0x400) {
        for (i = 0; i < 3; i++) {
            particle->unk10[i] = rand_fBounded(0.0, 360.0f);
        }

    } else {
        ml_vec3f_assign_value(particle->unk10, (f32) emitter->unk4C[0], (f32) emitter->unk4C[1], (f32) emitter->unk4C[2]);
    }
    for (i = 0; i < 3; i++) {
        particle->unk20[i] = rand_iBounded(emitter->unk40[i], emitter->unk46[i]);
    }

    particle->unk1C = 0.0f;
    particle->unk36 = rand_iBounded(emitter->unkA2, emitter->unkA4) + 1;
    switch (emitter->unk4) {
        case 0:
            for (i = 0; i < 3; i++) {
                particle->unk26[i] = rand_iBounded(emitter->unkC4[i], emitter->unkCA[i]);
            }

            break;

        case 1: {
            s32 angle_c;
            s32 angle_d;
            angle_c = ml_normalizeAngle_i(emitter->unkC4[2] + rand_iBounded(0, ml_normalizeAngle_i(emitter->unkCA[0] - emitter->unkC4[2])));
            angle_d = ml_normalizeAngle_i(emitter->unkC4[0] + rand_iBounded(0, ml_normalizeAngle_i(emitter->unkC4[1] - emitter->unkC4[0])));
            func_800EF4E4(vec, (f32) angle_c, (f32) angle_d, 0.0f, 0.0f, (f32) rand_iBounded(emitter->unkCA[1], emitter->unkCA[2]));
            ml_vec3f_to_vec3s(particle->unk26, vec);
        } break;

        case 2:
            if (ml_vec3s_is_equal(particle->unk6, &emitter->unkC4[2]) == 0) {
                if (emitter->flags & 0x8000) {
                    dir[0] = (f32) (emitter->unkC4[2] - particle->unk6[0]);
                    dir[1] = (f32) (emitter->unkCA[0] - particle->unk6[1]);
                    dir[2] = (f32) (emitter->unkCA[1] - particle->unk6[2]);
                } else {
                    dir[0] = (f32) (particle->unk6[0] - emitter->unkC4[2]);
                    dir[1] = (f32) (particle->unk6[1] - emitter->unkCA[0]);
                    dir[2] = (f32) (particle->unk6[2] - emitter->unkCA[1]);
                }
                ml_vec3f_set_length(dir, rand_fBounded((f32) emitter->unkC4[0], (f32) emitter->unkC4[1]));
                ml_vec3f_to_vec3s(particle->unk26, dir);
            } else {
                particle->unk26[2] = 0;
                particle->unk26[0] = particle->unk26[2];
                particle->unk26[1] = rand_iBounded(emitter->unkC4[0], emitter->unkC4[1]);
            }
    }

    particle->active = 1;
    if (emitter->flags & 8) {
        emitter->unk52 = 0;
    }
    if (emitter->flags & 0x10) {
        emitter->unk53 = 0;
    }
}

s32 func_800BA198(Emitter* arg0) {
    Particle *temp_v1;
    if (arg0 != NULL) {
        temp_v1 = arg0->unk90;
        if (temp_v1 != NULL) {
            return temp_v1 - arg0->unk8C;
        }
    }
    return 0;
}

void func_800BA1D0(Emitter *emitter, f32* pos_min, f32* pos_max, s32 count)
{
    emitter->flags |= 0x40;
    ml_vec3f_to_vec3s(emitter->unk28, pos_min);
    ml_vec3f_to_vec3s(emitter->unk2E, pos_max);
    emitter->unk5 = 0;
    func_800BA22C(emitter, count);
}

void func_800BA22C(Emitter *param_0, s32 param_1)
{
    while (param_1 > 0) {
        Particle *val = param_0->unk90;
        if (val < param_0->unk94) {
            param_0->unk90 = val + 1;
            func_800B9B50(param_0, val);
        }
        param_1--;
    }
}

int func_800BA28C(Emitter* arg0) {
    return arg0->unk90 - arg0->unk8C == 0 && arg0->unk7 == 2;
}

Emitter *func_800BA2C4(Emitter* arg0) {
    heap_free(arg0);
    return NULL;
}

// Allocates an emitter with room for count particles.
Emitter* func_800BA2E8(s32 count)
{
    Emitter *emitter;

    emitter = heap_alloc(count * sizeof(Particle) + sizeof(Emitter));
    rare_memset(emitter, 0, count * sizeof(Particle) + sizeof(Emitter));
    emitter->unk7 = 2;
    emitter->unk80[0] = emitter->unk80[1] = emitter->unk80[2] = emitter->unk80[3] = 0xFF;
    emitter->unk1C = 1.0f;
    func_800BA4D0(emitter, -0x8000);
    func_800BA568(emitter, 0x7FFF);
    func_800BA894(emitter, 0.0f, 5.0f);
    func_800BA8F8(emitter, 0.0f, 5.0f);
    func_800BA4C4(emitter, 0.9f);
    func_800BA554(emitter, 1.0f, 1.0f);
    func_800BA7C4(emitter, 1.0f, 1.0f);
    emitter->unk8C = (Particle *) (emitter + 1);
    emitter->unk90 = (Particle *) (emitter + 1);
    emitter->unk94 = emitter->unk8C + count;
    emitter->unk52 = 1;
    emitter->unk53 = 1;
    return emitter;
}

void func_800BA3FC(Emitter *emitter, AssetId asset_id)
{
    if (emitter->unk2 != ((s32)asset_id)) {
        emitter->unk2 = ((s32)asset_id);
        emitter->unkA = func_800D738C((u16) ((s32)asset_id));
        emitter->unkB = func_800AF5A0(asset_load(emitter->unk2));
    }
}

void func_800BA450(Emitter *emitter, s16 min_x, s16 min_y, s16 min_z, s16 max_x, s16 max_y, s16 max_z)
{
    ml_vec3s_assign_value(emitter->unk34, min_x, min_y, min_z);
    ml_vec3s_assign_value(emitter->unk3A, max_x, max_y, max_z);
}

void func_800BA4B0(Emitter* arg0, s32 arg1) {
    arg0->unk80[3] = arg1;
}

void func_800BA4B8(Emitter* arg0, SfxId arg1, s32 arg2) {
    arg0->unkAA = arg1;
    arg0->unkBC = arg2;
}

void func_800BA4C4(Emitter* arg0, f32 arg1) {
    arg0->unkB0 = arg1;
}

// Sets the minimum Y, clamped to the plane height from func_800B5698.
void func_800BA4D0(Emitter *emitter, s16 min_y)
{
    s16 plane_y;

    if (func_800B5698(&plane_y) != 0) {
        if (min_y < plane_y) {
            min_y = plane_y;
        }
        if (emitter->unkA8 == 0) {
            func_800BA54C(emitter, 2);
        }
    }

    emitter->unkAC = min_y;
}

void func_800BA544(Emitter* arg0, void (*arg1)(Emitter *, f32 *)) {
    arg0->unkC0 = arg1;
}

void func_800BA54C(Emitter* arg0, s32 arg1) {
    arg0->unkA8 = arg1;
}

void func_800BA554(Emitter* arg0, f32 arg1, f32 arg2) {
    arg0->unkB4 = arg1;
    arg0->unkB8 = arg2;
}

void func_800BA568(Emitter* arg0, s16 arg1) {
    arg0->unkAE = arg1;
}

void func_800BA574(Emitter *param_0, s16* param_1)
{
    ml_vec3s_copy(param_0->unkC, param_1);
}

void func_800BA594(Emitter* arg0, f32 arg1, f32 arg2) {
    arg0->unk18 = arg1;
    arg0->unk1C = arg2;
}

void func_800BA5A8(Emitter *arg0, s32 arg1) {
    arg0->flags = arg1;
}

void func_800BA5B0(Emitter* arg0, s32 arg1, s32 arg2) {
    arg0->unk84 = arg1;
    arg0->unk86 = arg2;
}

void func_800BA5BC(Emitter* arg0, f32 arg1, f32 arg2) {
    arg0->unk78 = arg1;
    arg0->unk7C = arg2;
}

void func_800BA5D0(Emitter *arg0, s16 arg1)
{
    Particle *var_v0;
    var_v0 = arg0->unk8C; arg0->unk12[1] = arg1; if (var_v0 < arg0->unk90) {
        do
        {
            var_v0->unk6[1] = arg1;
            var_v0++;
        }
        while (var_v0 < arg0->unk90);
    }
}

void func_800BA610(Emitter *param_0, s16 param_1, s16 param_2)
{
    ml_vec3s_assign_value(param_0->unk34, 0, param_1, 0);
    ml_vec3s_assign_value(param_0->unk3A, 0, param_2, 0);
}

void func_800BA660(Emitter* arg0, struct IdWater *arg1, s16 arg2) {
    arg0->unk88 = arg1;
    arg0->unk98 = arg2;
}

void func_800BA670(Emitter* arg0, s32 arg1) {
    if (arg1 != arg0->unk2) {
        arg0->unk2 = arg1;
        arg0->unkA = func_800D738C(arg1 & 0xFFFF);
    }
}

void func_800BA6B0(Emitter *param_0, s16 param_1, s16 param_2, s16 param_3, s16 param_4, s16 param_5, s16 param_6)
{
    param_0->unk5 = 0;
    ml_vec3s_assign_value(param_0->unk28, param_1, param_2, param_3);
    ml_vec3s_assign_value(param_0->unk2E, param_4, param_5, param_6);
}

void func_800BA714(Emitter* arg0, s16 arg1, s16 arg2) {
    arg0->unk5 = 1;
    arg0->unk28[0] = arg1;
    arg0->unk28[1] = arg2;
}

void func_800BA730(Emitter* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    arg0->unk5 = 2;
    arg0->unk28[0] = arg1;
    arg0->unk28[1] = arg2;
    arg0->unk28[2] = arg3;
    arg0->unk2E[0] = arg4;
}

void func_800BA75C(Emitter *param_0, f32* param_1)
{
    ml_vec3f_to_vec3s(param_0->unk12, param_1);
}

void func_800BA77C(Emitter *param_0, s16 param_1, s16 param_2, s16 param_3)
{
    ml_vec3s_assign_value(param_0->unk4C, param_1, param_2, param_3);
}

void func_800BA7C4(Emitter* arg0, f32 arg1, f32 arg2) {
    arg0->unk9A = (s16) (s32) (arg1 * 256.0f);
    arg0->unk9C = (s16) (s32) (arg2 * 256.0f);
}

void func_800BA7FC(Emitter* arg0, f32 arg1, f32 arg2) {
    arg0->unk9E = (s16) (s32) (arg1 * 256.0f);
    arg0->unkA0 = (s16) (s32) (arg2 * 256.0f);
}

void func_800BA834(Emitter* param_0, s16 param_1, s16 param_2, s16 param_3, s16 param_4, s16 param_5, s16 param_6)
{
    ml_vec3s_assign_value(param_0->unk40, param_1, param_2, param_3);
    ml_vec3s_assign_value(param_0->unk46, param_4, param_5, param_6);
}

void func_800BA894(Emitter *param_0, f32 param_1, f32 param_2)
{
    f32 local_0;
    param_0->unk54 = param_1;
    param_0->unk58 = param_2;
    if ((0.0f == param_0->unk20) || (param_2 < param_0->unk20))
    {
        local_0 = rand_fBounded(param_0->unk54, param_0->unk58);
        param_0->unk20 = local_0;
    }
}

void func_800BA8F8(Emitter* param_0, f32 param_1, f32 param_2) {
    s16 local_0;
    s16 local_1;

    local_0 = param_1 * 256.0f;
    local_1 = param_2 * 256.0f;
    param_0->unkA2 = local_0;
    param_0->unkA4 = local_1;
}

void func_800BA930(Emitter* param_0, s16 param_1, s16 param_2, s16 param_3, s16 param_4, s16 param_5, s16 param_6)
{
    param_0->unk4 = 0;
    ml_vec3s_assign_value(param_0->unkC4, param_1, param_2, param_3);
    ml_vec3s_assign_value(param_0->unkCA, param_4, param_5, param_6);
}

void func_800BA994(Emitter* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    arg0->unk4 = 1;
    arg0->unkC4[0] = ml_normalizeAngle_f((f32)arg2);
    arg0->unkC4[1] = ml_normalizeAngle_f((f32)arg5);
    arg0->unkC4[2] = ml_normalizeAngle_f((f32)arg1);
    arg0->unkCA[0] = ml_normalizeAngle_f((f32)arg4);
    arg0->unkCA[1] = arg3;
    arg0->unkCA[2] = arg6;
}

void func_800BAA60(Emitter* arg0, f32* arg1, s16 arg2, s16 arg3)
{
    arg0->unk4 = 2;
    arg0->unkC4[0] = arg2;
    arg0->unkC4[1] = arg3;
    ml_vec3f_to_vec3s(&arg0->unkC4[2], arg1);
}

void func_800BAA9C(Emitter *param_0, f32 param_1)
{
    func_800BA7C4(param_0, param_1, param_1);
    func_800BA7FC(param_0, param_1, param_1);
}

void func_800BAAE4(Emitter *param_0, f32 param_1, f32 param_2, f32 param_3)
{
    ml_vec3f_assign_value(param_0->unk6C, param_1, param_2, param_3);
}

void func_800BAB1C(Emitter *param_0, f32 param_1, f32 param_2, f32 param_3) {
    ml_vec3f_assign_value(param_0->unk60, param_1, param_2, param_3);
}

void func_800BAB54(Emitter *param_0, f32 param_1)
{
    param_0->unk5C = param_1;
}

void func_800BAB60(Emitter *arg0, u8* arg1) {
    func_800F2EA0(arg0->unk80, arg1);
}

void func_800BAB80(Emitter *arg0, u8 *arg1) {
	func_800F2EBC(arg0->unk80, arg1);
}

void func_800BABA0(Emitter* arg0, f32 arg1) {
    arg0->unk7 = 0;
    arg0->unk24 = arg1;
}

void func_800BABB0(s32 arg0) 
{
}
Emitter *func_800BABB8(Emitter *param_0, f32 *param_1, f32 *param_2, f32 param_3, s16 *param_4)
{
    f32 local_1;
    f32 local_2;
    s32 local_0;
    f32 local_3;
    f32 local_7;
    f32 local_10;
    f32 local_12;
    f32 local_13;
    f32 local_14;
    f32 local_16;
    f32 local_18;
    f32 local_9;
    f32 local_19;
    f32 local_20;
    f32 local_21;
    f32 local_22;
    s16 local_24;
    s16 local_25;
    s16 local_26;
    s16 local_27;
    s16 local_28;
    s16 local_29;
    s16 local_30;
    s16 local_31;
    s16 local_32;
    s16 local_33;
    s16 local_34;
    s16 local_35;
    s16 local_36;
    s16 local_37;
    s16 local_38;
    s16 local_39;
    s16 local_40;
    f32 local_42;
    f32 local_43;
    s16 local_44;
    s16 local_45;
    s16 local_46;
    f32 local_47;
    s16 local_48;
    f32 local_50;
    s16 local_51;
    s16 local_52;
    s16 local_53;
    f32 local_54;
    f32 local_55;
    s16 local_56;
    f32 local_57;
    f32 local_58;
    s16 local_59;
    f32 local_60;
    s16 local_61;
    f32 local_62;
    f32 local_63;
    f32 local_64;
    s16 local_65;
    s16 local_66;
    s16 local_67;
    s16 local_68;
    s16 local_69;
    s16 local_70;
    s16 local_71;
    s16 local_72;
    s16 local_73;
    s16 local_74;
    s16 local_75;
    s16 local_76;
    s16 local_78;
    s32 local_79;
    s32 local_80;
    f32 local_17;
    f32 local_15;
    s32 local_81;
    s32 local_82;
    s32 local_83;
    s32 local_84;
    s32 local_85;
    f32 local_4;
    f32 local_5;
    f32 local_6;
    f32 local_11;
    s32 local_86;
    s32 local_87;
    s16 *local_8;
    local_22 = 1.0f;
    local_0 = 0;
    if ((param_0 != 0) && (param_1 != NULL)) {
        ml_vec3f_to_vec3s(param_0->unk12, param_1);
    }
    if (param_4 == NULL) {
        return param_0;
    }
    local_78 = *param_4;
    param_4++;

    if (local_78 != 0) {
        do {
            local_85 = local_78 & 0xFF;
            switch (local_85) {
                case 0x1:
                    for (local_86 = 0; local_86 < 3; local_86++, param_4++) {
                        param_0->unk34[local_86] = (s16) (s32) ((f32) *param_4 * local_22);
                        param_0->unk3A[local_86] =
                            (s16) (s32) ((f32) param_4[3] * local_22);
                    }
                    param_4 += 3;
                    break;

                case 0x2:
                    param_0->unk80[3] = (s8) ((local_78 & 0xFF00) >> 8);
                    break;

                case 0x3:
                    param_0->unkAA = *param_4;
                    param_4 += 2;
                    param_0->unkBC = param_4[-1];
                    break;

                case 0x4:
                    local_62 = (f32) *param_4 * 0.00390625f;
                    param_4++;
                    param_0->unkB0 = local_62;
                    break;

                case 0x5:
                    local_68 = *param_4;
                    param_4++;
                    param_0->unkAC = local_68;
                    break;

                case 0x6:
                    local_69 = *param_4;
                    param_4++;
                    param_0->unkAC =
                        (s16) (s32) (param_1[1] + (f32) local_69);
                    break;

                case 0x7:
                    param_0->unkA8 = *param_4;
                    param_4++;
                    break;

                case 0x8:
                    local_42 = (f32) *param_4 * 0.00390625f;
                    local_47 = (f32) param_4[1] * 0.00390625f;
                    param_4 += 2;
                    param_0->unkB4 = local_42;
                    param_0->unkB8 = local_47;
                    break;

                case 0x9:
                    local_70 = *param_4;
                    param_4++;
                    param_0->unkAE = local_70;
                    break;

                case 0xA:
                    for (local_87 = 0; local_87 < 3; local_87++, param_4++) {
                        param_0->unk28[local_87] = (s16) (s32) ((f32) *param_4 * param_3);
                        param_0->unk2E[local_87] =
                            (s16) (s32) ((f32) param_4[3] * param_3);
                    }
                    param_0->unk5 = 0;
                    param_4 += 3;
                    break;

                case 0xB:
                    param_0->unk5 = 2;
                    param_0->unk28[0] = (s16) ((f32) *param_4 * param_3);
                    param_4 += 4;
                    param_0->unk28[1] = (s16) ((f32) param_4[-3] * param_3);
                    param_0->unk28[2] = (s16) ((f32) param_4[-2] * param_3);
                    param_0->unk2E[0] = (s16) ((f32) param_4[-1] * param_3);
                    break;

                case 0xC:
                    local_9 = (f32) *param_4;
                    param_0->unk5 = 0;
                    param_4++;
                    local_9 *= param_3;
                    local_81 = (s32) -local_9;
                    ml_vec3s_assign_value(param_0->unk28, (s16) local_81, (s16) local_81, (s16) local_81);
                    local_79 = (s32) local_9;
                    ml_vec3s_assign_value(param_0->unk2E, (s16) local_79, (s16) local_79, (s16) local_79);
                    break;

                case 0xD:
                    local_35 = *param_4;
                    param_4++;
                    param_0->unk5 = 0;
                    local_35 = (s32) ((f32) local_35 * param_3);
                    local_24 = -local_35;
                    ml_vec3s_assign_value(param_0->unk28, local_24, 0, local_24);
                    ml_vec3s_assign_value(param_0->unk2E, local_35, local_35, local_35);
                    break;

                case 0xE:
                    param_0->unk5 = 1;
                    param_0->unk28[0] = (s16) ((f32) *param_4 * param_3);
                    param_4 += 2;
                    param_0->unk28[1] = (s16) ((f32) param_4[-1] * param_3);
                    break;

                case 0xF:
                    param_0->unk7 = 1;
                    param_0->unk20 =
                        rand_fBounded(param_0->unk54, param_0->unk58);
                    break;

                case 0x10:
                    param_0 = func_800B53A4((local_78 & 0xFF00) >> 8);
                    if (param_1 != NULL) {
                        ml_vec3f_to_vec3s(param_0->unk12, param_1);
                    }
                    break;

                case 0x11:
                    local_84 = (local_78 & 0xFF00) >> 8;
                    local_0 = local_84;
                    param_0 = func_800B53A4(local_84);
                    if (param_1 != NULL) {
                        ml_vec3f_to_vec3s(param_0->unk12, param_1);
                    }
                    break;

                case 0x12:
                    local_25 = param_4[0];
                    local_26 = param_4[1];
                    local_27 = param_4[2];
                    param_4 += 3;
                    ml_vec3s_assign_value(param_0->unkC, local_25, local_26, local_27);
                    param_4 += 3;
                    break;

                case 0x13:
                    if (((local_78 & 0xFF00) >> 8) != 0) {
                        local_22 = param_3;
                    } else {
                        local_22 = 1.0f;
                    }
                    break;

                case 0x14:
                    param_0->flags = 0x586;
                    param_0->unkB0 = 0.4f;
                    param_0->unk18 = 0.0f;
                    param_0->unkA8 = 4;
                    param_0->unkA2 = 0x300;
                    param_0->unkA4 = 0x400;
                    param_0->unk1C = 0.8f;
                    local_8 = param_0->unk34;
                    ml_vec3s_assign_value(param_0->unk40, 0xC8, 0, 0xC8);
                    ml_vec3s_assign_value(param_0->unk46, 0x190, 0, 0x190);
                    ml_vec3s_assign_value(local_8, 0, -0x3E8, 0);
                    ml_vec3s_assign_value(param_0->unk3A, 0, -0x320, 0);
                    break;

                case 0x15:
                    local_63 = (f32) *param_4 * 0.00390625f;
                    local_64 = (f32) param_4[1] * 0.00390625f;
                    param_4 += 2;
                    param_0->unk18 = local_63;
                    param_0->unk1C = local_64;
                    break;

                case 0x16:
                    param_0->flags = *param_4;
                    param_4++;
                    break;

                case 0x17:
                    param_4++;
                    if (rand_percentChance((f32) param_4[-1] * 0.00390625f) != 0) {
                        param_0->flags |= 0x800;
                    }
                    break;

                case 0x18:
                    local_16 = (f32) param_4[2] * 0.00390625f;
                    local_18 = (f32) param_4[3] * 0.00390625f;
                    local_72 = *param_4;
                    local_73 = param_4[1];
                    param_0->unk86 = local_73;
                    param_4 += 4;
                    param_0->unk84 = local_72;
                    param_0->unk78 = local_16;
                    param_0->unk7C = local_18;
                    break;

                case 0x19:
                    local_72 = *param_4;
                    local_73 = param_4[1];
                    param_4 += 2;
                    param_0->unk86 = local_73;
                    param_0->unk84 = local_72;
                    break;

                case 0x1A:
                    func_800BA22C(param_0, (local_78 & 0xFF00) >> 8);
                    break;

                case 0x1B:
                    ml_vec3s_assign_value(param_0->unk34, 0, (s16) (s32) ((f32) *param_4 * local_22),
                                          0);
                    ml_vec3s_assign_value(param_0->unk3A, 0,
                                          (s16) (s32) ((f32) param_4[1] * local_22), 0);
                    param_4 += 2;
                    break;

                case 0x1C:
                    param_0 = func_800BA2E8((local_78 & 0xFF00) >> 8);
                    if (param_1 != NULL) {
                        ml_vec3f_to_vec3s(param_0->unk12, param_1);
                    }
                    break;

                case 0x1D:
                    local_65 = *param_4;
                    param_4++;
                    if (local_65 == param_0->unk2) {
                        break;
                    }
                    param_0->unk2 = (u16) local_65;
                    param_0->unkA = func_800D738C(local_65 & 0xFFFF);
                    if (param_0->unkA == 7) {
                        param_0->unkB =
                            func_800AF5A0(asset_load(param_0->unk2));
                    }
                    break;

                case 0x1E:
                    param_0->unk12[1] +=
                        (s16) (param_3 * rand_fBounded((f32) *param_4,
                                                       (f32) param_4[1]));
                    param_4 += 2;
                    break;

                case 0x1F:
                    local_66 = *param_4;
                    local_74 = param_4[1];
                    param_4 += 2;
                    func_800F31EC(param_0->unk80, (u32) (local_66 & 0xFF00) >> 8, local_66 & 0xFF,
                                  (u32) (local_74 & 0xFF00) >> 8);
                    break;

                case 0x20:
                    local_67 = *param_4;
                    local_75 = param_4[1];
                    param_4 += 2;
                    func_800F31FC(param_0->unk80, (u32) (local_67 & 0xFF00) >> 8, local_67 & 0xFF,
                                  (u32) (local_75 & 0xFF00) >> 8, local_75 & 0xFF);
                    break;

                case 0x21:
                    local_25 = *param_4;
                    local_26 = param_4[1];
                    local_27 = param_4[2];
                    param_4 += 3;
                    ml_vec3s_assign_value(param_0->unk4C, local_25, local_26, local_27);
                    break;

                case 0x22:
                    local_1 = (f32) *param_4 * 0.00390625f;
                    local_2 = (f32) param_4[1] * 0.00390625f;
                    local_3 = (f32) param_4[2] * 0.00390625f;
                    local_7 = (f32) param_4[3] * 0.00390625f;
                    param_4 += 4;
                    param_0->unk9A = (s16) (s32) ((local_1 * param_3) * 256.0f);
                    param_0->unk9C = (s16) (s32) ((local_2 * param_3) * 256.0f);
                    param_0->unk9E = (s16) (s32) ((local_3 * param_3) * 256.0f);
                    param_0->unkA0 = (s16) (s32) ((local_7 * param_3) * 256.0f);
                    break;

                case 0x23:
                    local_1 = (f32) *param_4 * 0.00390625f;
                    param_4++;
                    local_1 = (local_1 * param_3) * 256.0f;
                    local_83 = (s32) local_1;
                    param_0->unk9A = (s16) local_83;
                    param_0->unk9C = (s16) local_83;
                    param_0->unk9E = (s16) local_83;
                    param_0->unkA0 = (s16) local_83;
                    break;

                case 0x24:
                    local_1 = (f32) *param_4 * 0.00390625f;
                    local_2 = (f32) param_4[1] * 0.00390625f;
                    param_4 += 2;
                    param_0->unk9A = (s16) (s32) ((local_1 * param_3) * 256.0f);
                    param_0->unk9C = (s16) (s32) ((local_2 * param_3) * 256.0f);
                    break;

                case 0x25:
                    local_1 = (f32) *param_4 * 0.00390625f;
                    local_2 = (f32) param_4[1] * 0.00390625f;
                    param_4 += 2;
                    param_0->unk9E = (s16) (s32) ((local_1 * param_3) * 256.0f);
                    param_0->unkA0 = (s16) (s32) ((local_2 * param_3) * 256.0f);
                    break;

                case 0x26:
                    ml_vec3s_assign_value(param_0->unk40, *param_4, param_4[1],
                                          param_4[2]);
                    ml_vec3s_assign_value(param_0->unk46, param_4[3],
                                          param_4[4], param_4[5]);
                    param_4 += 6;
                    break;

                case 0x27:
                    ml_vec3s_assign_value(param_0->unk40, *param_4, 0, param_4[1]);
                    ml_vec3s_assign_value(param_0->unk46, param_4[2], 0,
                                          param_4[3]);
                    param_4 += 4;
                    break;

                case 0x28:
                    local_1 = (f32) *param_4 * 0.00390625f;
                    param_4++;
                    func_800BABA0(param_0, local_1);
                    break;

                case 0x29:
                    func_800B5534(param_0);
                    break;

                case 0x2A:
                    local_12 = (f32) *param_4 * 0.00390625f;
                    local_14 = (f32) param_4[1] * 0.00390625f;
                    local_17 = (f32) param_4[2] * 0.00390625f;
                    local_15 = (f32) param_4[3] * 0.00390625f;
                    param_4 += 4;
                    param_0->unk54 = local_12;
                    param_0->unk58 = local_14;
                    if (param_0->unk20 == 0.0f || local_14 < param_0->unk20) {
                        param_0->unk20 = rand_fBounded(local_12, local_14);
                    }
                    param_0->unkA2 = (s16) (s32) (local_17 * 256.0f);
                    param_0->unkA4 = (s16) (s32) (local_15 * 256.0f);
                    break;

                case 0x2B:
                    local_58 = (f32) *param_4 * 0.00390625f;
                    local_60 = (f32) param_4[1] * 0.00390625f;
                    param_4 += 2;
                    param_0->unkA2 = (s16) (s32) (local_58 * 256.0f);
                    param_0->unkA4 = (s16) (s32) (local_60 * 256.0f);
                    break;

                case 0x2C:
                    param_0->unk4 = 0;
                    param_0->unkC4[0] = (s16) (s32) ((f32) *param_4 * local_22);
                    param_4 += 6;
                    param_0->unkC4[1] =
                        (s16) (s32) ((f32) param_4[-5] * local_22);
                    param_0->unkC4[2] =
                        (s16) (s32) ((f32) param_4[-4] * local_22);
                    param_0->unkCA[0] =
                        (s16) (s32) ((f32) param_4[-3] * local_22);
                    param_0->unkCA[1] =
                        (s16) (s32) ((f32) param_4[-2] * local_22);
                    param_0->unkCA[2] =
                        (s16) (s32) ((f32) param_4[-1] * local_22);
                    break;

                case 0x2D:
                    param_0->unk4 = 2;
                    param_0->unkC4[0] = (s16) (s32) ((f32) *param_4 * local_22);
                    param_4 += 2;
                    param_0->unkC4[1] =
                        (s16) (s32) ((f32) param_4[-1] * local_22);
                    ml_vec3f_to_vec3s(&param_0->unkC4[2], param_2);
                    break;

                case 0x2E:
                    param_0->unk4 = 1;
                    param_0->unkC4[2] = *param_4;
                    param_4 += 6;
                    param_0->unkC4[0] = param_4[-5];
                    param_0->unkCA[1] =
                        (s16) (s32) ((f32) param_4[-4] * local_22);
                    param_0->unkCA[0] = param_4[-3];
                    param_0->unkC4[1] = param_4[-2];
                    param_0->unkCA[2] =
                        (s16) (s32) ((f32) param_4[-1] * local_22);
                    break;

                case 0x2F:
                    local_1 = (f32) *param_4 * 0.00390625f;
                    local_2 = (f32) param_4[1] * 0.00390625f;
                    local_3 = (f32) param_4[2] * 0.00390625f;
                    local_4 = (f32) param_4[3] * 0.00390625f;
                    local_5 = (f32) param_4[4] * 0.00390625f;
                    local_6 = (f32) param_4[5] * 0.00390625f;
                    local_11 = (f32) param_4[6] * 0.00390625f;
                    param_4 += 7;
                    ml_vec3f_assign_value(param_0->unk6C, local_1 * param_3, local_2 * param_3,
                                          local_3 * param_3);
                    ml_vec3f_assign_value(param_0->unk60, local_4 * param_3, local_5 * param_3,
                                          local_6 * param_3);
                    param_0->unk5C = local_11;
                    break;

                case 0x30:
                    local_54 = (f32) *param_4 * 0.00390625f;
                    param_4++;
                    param_0->unkD0 = local_54;
                    break;

                case 0x31:
                    local_80 = rand_iBounded(*param_4, param_4[1]);
                    param_4 += 2;
                    param_0->unkCA[0] += (s16) (param_3 * (f32) local_80);
                    break;

                case 0x32:
                    local_46 = *param_4;
                    param_4++;
                    param_0->unk52 = (s8) (local_46 & 0xFF);
                    break;

                case 0x33:
                    local_52 = *param_4;
                    param_4++;
                    param_0->unk53 = (s8) (local_52 & 0xFF);
                    break;

                case 0x34:
                    for (local_86 = 0; local_86 < 4; local_86++) {
                        param_0->unk80[local_86] = 255;
                    }
                    func_800BA930(param_0, 0, 0, 0, 0, 0, 0);
                    func_800BA450(param_0, 0, 0, 0, 0, 0, 0);
                    func_800BA834(param_0, 0, 0, 0, 0, 0, 0);
            }

            local_78 = *param_4;
            param_4++;
        } while (local_78 != 0);
    }

    if (local_0 != 0) {
        func_800BA22C(param_0, local_0);
    }
    return param_0;
}

Emitter *func_800BBCB8(f32* arg0, f32* arg1, f32 arg2, s32 arg3, s16* arg4)
{
    Emitter *temp_v0;

    temp_v0 = func_800B53A4(arg3);
    func_800BABB8(temp_v0, arg0, arg1, arg2, arg4);
    func_800BA22C(temp_v0, arg3);
    return temp_v0;
}

void func_800BBD18(Emitter *param_0, f32 *param_1, f32 *param_2, f32 param_3, s16 *param_4)
{
    if (param_0 != 0) {
        func_800BABB8(param_0, param_1, param_2, param_3, param_4);
        func_800B4790(param_0);
    }
}