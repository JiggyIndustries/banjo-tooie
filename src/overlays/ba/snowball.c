#include "ba/snowball.h"

#define SB (*(SnowballRoll **) ((u8 *) this + 0x110))
typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[0x10];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    u8 unk28;
} SnowballRoll;

f32 func_80800084_basnowball(s32 arg0);
void func_808000C0_basnowball(PlayerState* self);
void func_80800110_basnowball(PlayerState* self);

f32 D_80801020_basnowball[6] = {1.0f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f};
f32 D_80801038_basnowball[6][2] = {{83.0f, 46.0f}, {83.0f, 46.0f}, {114.0f, 66.0f}, {1.5e+02f, 88.0f}, {1.9e+02f, 105.0f},
    {2.3e+02f, 125.0f}};
f32 D_80801068_basnowball[6][2] = {{1.0f, 1.0f}, {1.0f, 1.0f}, {1.2f, 1.05f}, {1.4f, 1.1f}, {1.6f, 1.15f}, {1.8f, 1.2f}};
s32 D_80801098_basnowball[10] = {0x34001D, 0x9C90020, 0xE6E6FFFF, 0x2CFFD8, 0x32FFD8, 0x280064, 0x280015, 0x140066, 0x161000, 0};
f32 D_808010C0_basnowball[4][3] = {{-44.0f, 0.0f, 0.0f}, {44.0f, 0.0f, 9e+01f}, {0.0f, -44.0f, 1.8e+02f}, {0.0f, 44.0f, 2.7e+02f}};
s32 D_808010F0_basnowball[6] = {0x1D09E5, 0x150019, 0x4C0025, 0x70007, 0x2B0033, 0x33011A};
static u32 D_808010F0_basnowball_rest[1] = {0x0};
s32 D_8080110C_basnowball[13] = {0x1D09C9, 0x20E6E6, 0xFFFF0015, 0x19004C, 0x1BFB50, 0xFB500024, 0x4C0066, 0x2B0059,
    0x61011A, 0, 0, 0, 0};

s32 basnowball_entrypoint_0() 
{
    return 0x30;
}

void func_80800008_basnowball(PlayerState* self, s32 arg1)
{
    if (self->snowball->unk2D == 2) {
        baflag_clear(self, 0x3C);
        func_800FC74C(0x1C);
    }
    self->snowball->unk2D = arg1;
    if (arg1 == 2) {
        baflag_set(self, 0x3C);
        func_800FC660(0x1C);
    }
}

f32 func_80800084_basnowball(s32 arg0)
{
    return D_80801020_basnowball[arg0];
}

void func_80800098_basnowball(PlayerState* self, s32 arg1, f32* arg2, f32* arg3)
{
    *arg2 = D_80801038_basnowball[arg1][0];
    *arg3 = D_80801038_basnowball[arg1][1];
}

void func_808000C0_basnowball(PlayerState* self)
{
    f32 sp24;
    f32 sp20;

    func_80800098_basnowball(self, player_getCurrentHealth(self), &sp24, &sp20);
    func_800959C8(self, sp24, sp20);
    func_8009590C(self, sp24);
}

void func_80800110_basnowball(PlayerState* self)
{
    s32 health = player_getCurrentHealth(self);

    func_800A4D6C(self, D_80801068_basnowball[health][0], D_80801068_basnowball[health][1]);
}

void func_80800150_basnowball(PlayerState* self, s32 arg1)
{
    if (arg1 != self->snowball->unk14) {
        switch (arg1) {
            case 1:
                break;
            case 2:
                self->snowball->unk10 = ml_max_f(self->snowball->unkC, 300.0f);
                break;
        }
        self->snowball->unk14 = arg1;
    }
}

void func_808001B8_basnowball(this, state) PlayerState *this;
s32 state;
{
    f32 pitch;

    switch (SB->unk28) {
        case 0:
            SB->unk24 = func_80800084_basnowball(player_getCurrentHealth(this));
            break;
        case 2:
            _bawobble_entrypoint_7(this);
            func_8009E55C(this, 0, SB->unk1C * 50.0f);
            SB->unk0 = 0.0f;
            SB->unk4 = 7.5f;
    }
    SB->unk28 = state;
    switch (state) {
        case 1:
            SB->unk1C = SB->unk24;
            break;
        case 2:
            SB->unk18 = 1.0f;
            SB->unk20 = SB->unk1C;
            SB->unk24 = func_80800084_basnowball(player_getCurrentHealth(this));
            _bawobble_entrypoint_1(this);
            _bawobble_entrypoint_4(this, 0.2f, 0.2f);
            pitch = ml_map_f(SB->unk24, 1.0, 3.0f, 0.0f, -0.5f) + 1.2f;
            if (SB->unk20 < SB->unk24) {
                _bawobble_entrypoint_5(this, 1.0, 1.2);
                func_8009DB04(this, 0x65A, pitch, 14000);
            } else {
                _bawobble_entrypoint_5(this, 1.0, 0.8f);
                func_8009DB04(this, 0x65B, pitch, 14000);
            }
            _bawobble_entrypoint_6(this);
            func_808000C0_basnowball(this);
            func_80800110_basnowball(this);
    }
}

void basnowball_entrypoint_1(PlayerState* self)
{
    func_80800008_basnowball(self, 0);
    func_8009E474(self);
    baflag_clear(self, 0x3C);
    func_80093230(self, 1.0f);
    func_80095A40(self);
    func_8009590C(self, 0.0f);
    _bawobble_entrypoint_2(self);
    func_800A4D6C(self, 1.0f, 1.0f);
}

void basnowball_entrypoint_2(PlayerState* self)
{
    _bawobble_entrypoint_3(self);
    self->snowball->unk0 = 0.0f;
    self->snowball->unk4 = 7.5f;
    self->snowball->unk2D = 0;
    self->snowball->unk2C = 0;
    func_80800008_basnowball(self, 1);
    self->snowball->unkC = 0.0f;
    self->snowball->unk8 = 0.0f;
    self->snowball->unk14 = 0;
    func_80800150_basnowball(self, 2);
    self->snowball->unk28 = 0;
    func_808001B8_basnowball(self, 1);
    func_80093230(self, self->snowball->unk1C);
    func_8009E4AC(self);
    func_8009E55C(self, 0, self->snowball->unk1C * 50.0f);
    func_8009E55C(self, 1, 0.0f);
    func_808000C0_basnowball(self);
    func_80800110_basnowball(self);
}

f32 basnowball_entrypoint_3(PlayerState* self)
{
    return self->snowball->unk8;
}

f32 basnowball_entrypoint_4(PlayerState* self)
{
    return self->snowball->unk1C;
}

f32 basnowball_entrypoint_5(PlayerState* self)
{
    return ml_map_f(player_getCurrentHealth(self), 1.0f, 5.0f, 0.0f, 1.0f);
}

s32 basnowball_entrypoint_6(PlayerState* self)
{
    return player_getCurrentHealth(self) >= 5;
}

void basnowball_entrypoint_7(PlayerState* self)
{
    self->snowball->unk2C = 1;
}

void basnowball_entrypoint_8(PlayerState* self, s32 arg1)
{
    if (arg1) {
        func_80800150_basnowball(self, 2);
    } else {
        func_80800150_basnowball(self, 1);
    }
}

void basnowball_entrypoint_9(PlayerState* self, f32 arg1)
{
    self->snowball->unkC = arg1;
}

void basnowball_entrypoint_10(PlayerState* self)
{
    s32 id;
    unkStruct800BA198* particle;
    f32 scale;
    s32 i;
    f32 sp5C[3];
    f32 sp50[3];
    s32 pad[2];

    id = func_800B5BE4(7);
    scale = self->snowball->unk1C;
    player_getCoords(self, sp5C);
    sp5C[1] += 50.0f * scale;
    particle = (unkStruct800BA198*)func_800BABB8(id, sp5C, NULL, 1.0f, D_80801098_basnowball);
    func_800BA7C4(particle, 0.5f * scale, 0.5f * scale);
    func_800BA7FC(particle, 1.1f * scale, 1.1f * scale);
    func_800BA8F8(particle, 0.175f * scale + 0.6f, 0.175f * scale + 0.6f);
    for (i = 0; i < 4; i++) {
        ml_vec3f_copy(sp50, sp5C);
        sp50[0] += D_808010C0_basnowball[i][0] * scale;
        sp50[2] += D_808010C0_basnowball[i][1] * scale;
        func_800BA75C((s32)particle, sp50);
        func_800BA77C((s32)particle, 0, 0, D_808010C0_basnowball[i][2]);
        func_800BA22C((s32)particle, 1);
    }
}

void func_808007CC_basnowball(PlayerState* self)
{
    unkStruct800BA198* particle;
    f32 yaw;
    f32 count;
    f32 dist;
    f32 pitch;
    f32 sp88[3];
    f32 sp7C[3];
    s32 i;

    particle = (unkStruct800BA198*)func_800B5BE4(9);
    player_getCoords(self, sp7C);
    dist = self->snowball->unk1C * 58.0f;
    sp7C[1] += dist;
    func_800BA7C4(particle, self->snowball->unk1C * 0.15f + 0.3f, self->snowball->unk1C * 0.15f + 0.3f);
    yaw = yaw_get(self) + 90.0f;
    count = player_getCurrentHealth(self) + 1;
    for (i = 0; i < count; i++) {
        ml_vec3f_copy(sp88, sp7C);
        pitch = rand_fBounded(0, 90);
        ml_translateAngleDist_3D(sp88, pitch, ml_normalizeAngle_f(rand_fBounded(0, 180) + yaw), dist);
        func_800BABB8((s32)particle, sp88, NULL, 1.0f, D_808010F0_basnowball);
    }
}

void func_8080099C_basnowball(PlayerState* self)
{
    unkStruct800BA198* particle;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp3C[3];

    particle = (unkStruct800BA198*)func_800B5BE4(7);
    player_getCoords(self, sp3C);
    sp50 = self->snowball->unk1C * 30.0f + 5.0f;
    sp48 = self->snowball->unk1C * 100.0f + 200.0f;
    sp4C = self->snowball->unk1C * 0.5f + 0.6f;
    func_800BA730(particle, sp50, sp50 + 10.0f, 0x41, 0x3C);
    func_800BA930(particle, -10, sp48, -10, 10, sp48 + 50.0f, 10);
    func_800BA7FC(particle, sp4C, sp4C);
    func_800BA77C((s32)particle, 0, 0, rand_fBounded(0.0f, 359.0f));
    func_800BABB8((s32)particle, sp3C, NULL, 1.0f, D_8080110C_basnowball);
}

void basnowball_entrypoint_11(s32 arg0)
{
    func_800F796C(arg0, 0x3);
}

void basnowball_entrypoint_12(PlayerState* self)
{
    f32 dt;
    Unkfunc_800E0960_1* sp68;
    s32 health;
    f32 sp58[3];
    f32 sp54;
    s32 sp50;
    f32 sp4C;
    f32 sp48;
    s32 sp44;
    f32 sp40;
    f32 step;
    s32 pad;

    dt = time_getDelta();
    if (func_800EA068(1) && !func_8009E674(self, 0x10)) {
        health = player_getCurrentHealth(self);
        if (health > 0 && self->snowball->unk28 == 1) {
            self->snowball->unk4 -= dt;
            if (self->snowball->unk4 < 0.0f) {
                if (health == 1) {
                    func_8009919C(self, &_basnowball_entrypoint_11, self->unk184);
                } else {
                    self->snowball->unk4 = 7.5f;
                    player_affectCurrentHealth(self, -1);
                }
            }
        }
    } else if (func_8008DE50(self) && player_isStable(self) && (100.0f < self->snowball->unkC)) {
        func_8080099C_basnowball(self);
        if (player_getCurrentHealth(self) < player_getMaxHealth(self) && self->snowball->unk28 == 1) {
            func_80096394(self, sp58);
            self->snowball->unk0 += ml_vec3f_magnitude(sp58);
            if (1000.0f < self->snowball->unk0) {
                self->snowball->unk0 = 0.0f;
                player_affectCurrentHealth(self, 1);
                func_800FC660(8);
            }
        }
    }
    switch (self->snowball->unk28) {
        case 1:
            sp50 = player_getCurrentHealth(self);
            sp54 = func_80800084_basnowball(sp50);
            if (sp54 != self->snowball->unk1C) {
                func_80800098_basnowball(self, sp50, &sp4C, &sp48);
                sp44 = FALSE;
                if (sp54 < self->snowball->unk1C) {
                    sp44 = TRUE;
                } else if (!func_800958A4(self, sp4C, sp48)) {
                    sp44 = TRUE;
                }
                if (sp44) {
                    func_808001B8_basnowball(self, 2);
                }
            }
            break;
        case 2:
            self->snowball->unk1C = ml_map_f(self->snowball->unk18, 0.0f, 1.0f, self->snowball->unk24, self->snowball->unk20);
            func_8009E55C(self, 0, self->snowball->unk1C * 50.0f);
            if (timer_reachedZero(&self->snowball->unk18)) {
                func_808001B8_basnowball(self, 1);
            }
            break;
    }
    switch (self->snowball->unk14) {
        case 1:
            self->snowball->unk8 = ml_normalizeAngle_f(self->snowball->unk8 + (self->snowball->unkC / self->snowball->unk1C) * dt);
            break;
        case 2:
            sp40 = self->snowball->unk8;
            if (self->snowball->unk8 != 0.0f) {
                step = ml_max_f(ml_min_f(self->snowball->unk10 / self->snowball->unk1C, (360.0f - sp40) * 7.0f) * dt, 1.5f);
                self->snowball->unk8 = ml_normalizeAngle_f(self->snowball->unk8 + step);
                if (self->snowball->unk8 < sp40) {
                    self->snowball->unk8 = 0.0f;
                }
            }
            break;
    }
    sp68 = func_80092AD8(self);
    func_800E0AF0(sp68, 1.0f);
    func_800E0AFC(sp68, 0x43, 1.0f, self->snowball->unk8, 0.0f, 0.0f);
    func_80093230(self, self->snowball->unk1C);
    _bawobble_entrypoint_8(self);
    if (self->snowball->unk2D == 2) {
        if (self->snowball->unk2C == 0) {
            func_80800008_basnowball(self, 1);
        } else {
            func_808007CC_basnowball(self);
            self->snowball->unk2C = 0;
        }
    } else if (self->snowball->unk2C) {
        func_80800008_basnowball(self, 2);
        self->snowball->unk2C = 0;
    }
}
