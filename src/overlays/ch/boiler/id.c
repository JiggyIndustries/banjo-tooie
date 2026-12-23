#include "ch/boiler/id.h"

typedef struct {
    /* 0x00 */ MlWave wave0;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ MlWave wave1;
    /* 0x3C */ MlWave wave2;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 map;
    /* 0x60 */ BaddieLink link;
} BoilerIdMem;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
} BoilerIdConfig;

void func_80800418_chboilerid(Actor* arg0);
void func_80800440_chboilerid(Actor* arg0);
void func_80800468_chboilerid(Actor* arg0);
void func_80800700_chboilerid(Vtx* src, Vtx* dst, BoilerIdMem* mem);
void func_8080079C_chboilerid(Vtx* src, Vtx* dst, BoilerIdMem* mem);
void func_8080084C_chboilerid(BoilerIdMem* mem, Vtx* vtx, f32 scroll[2]);
void func_80800918_chboilerid(Vtx* src, Vtx* dst, BoilerIdMem* mem);
void func_80800998_chboilerid(Actor* arg0);
s32 func_80800C48_chboilerid(Actor* arg0);
s32 func_80800CB0_chboilerid(BoilerIdMem* mem);

void func_80800128_chboilerid(Actor* arg0);
void func_808003EC_chboilerid(Actor* arg0);
void func_8080000C_chboilerid(Actor* arg0);
s32 func_808003AC_chboilerid(Actor* arg0, s32 msg, s32 arg2);

BoilerIdConfig D_80800D00_chboilerid[3] = {{300, 100, 550, 250, 100, 40, 300, 150, 200, 40, 500, 250, 25, 64, 15}, {300, 100,
    550, 250, 80, 40, 150, 150, 200, 40, 500, 250, 25, 64, 50}, {300, 100, 550, 250,
    100, 40, 300, 150, 200, 40, 500, 250, 25, 64, 20}};
ActorData D_80800D5C_chboilerid = {MARKER_1AE_BOILER_ID, PROP_321_BOILER_ID, 0, 1, NULL, func_80800128_chboilerid, func_80102EC0, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 0}}, func_808003EC_chboilerid, NULL, 0x68, 0, func_8080000C_chboilerid,
    actor_new, {{-32768, 1538}}, func_808003AC_chboilerid, NULL};
s16 D_80800DA4_chboilerid[6] = {19, SFX_486_BOILING_AND_BUBBLING, 10, 64, 20, 0};
s16 D_80800DB0_chboilerid[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 32, -19276, -19264, 43, 256, 307, 34, 51, 76, 384, 512, 21, 0, 128, 25, 0, 7, 44, 0,
    100, 0, 0, 200, 0, 0, 0
};
s16 D_80800DE8_chboilerid[10] = {19, SFX_4DC_SIZZLING_NOISE, 13, 179, 204, 21, 25, 128, 25, 0};
u8 D_80800DFC_chboilerid[4] = {0xFF, 0xAA, 0, 0};

ActorData* chboilerid_entrypoint_0(void)
{
    return &D_80800D5C_chboilerid;
}
void func_8080000C_chboilerid(Actor* arg0)
{
    BoilerIdMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->map = map_getCurrent();
    _subaddielink_entrypoint_0(&mem->link);
    func_80800C48_chboilerid(arg0);
    mem->unk1C = 0.0f;
    i = func_80800CB0_chboilerid(mem);
    _mlwave_entrypoint_0(&mem->wave0, 500.0f, D_80800D00_chboilerid[i].unk0);
    _mlwave_entrypoint_0(&mem->wave2, 200.0f, D_80800D00_chboilerid[i].unk8);
    _mlwave_entrypoint_0(&mem->wave1, 300.0f, D_80800D00_chboilerid[i].unk10);
    mem->unk58 = D_80800D00_chboilerid[i].unk1A;
    mem->unk5A = D_80800D00_chboilerid[i].unk18;
    mem->unk5C = D_80800D00_chboilerid[i].unk1C;
    flag_setValueFalse(FLAG2_66F_GGM_CHUFFY_BOILER_STOKED);
}

void func_80800128_chboilerid(Actor* arg0)
{
    f32 pos[3];
    BoilerIdMem* mem;
    f32 dt;
    s32 play;
    s32 character;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    func_8010D254(pos);
    play = arg0->unk70_10 != 1;
    if (play || (!play && arg0->unk5F)) {
        _subaddieaudioloop_entrypoint_4(arg0, NULL, play, D_80800DA4_chboilerid);
    }
    switch (arg0->unk70_10) {
        case 2:
            mem->unk1C += dt;
            if (mem->unk1C >= 1.5f) {
                mem->unk1C = 1.5f;
                func_80101FDC(arg0, 3);
            }
            break;

        case 3:
            character = character_getActiveIndex();
            if (timer_reachedZero(&arg0->unk58)) {
                chboilerid_entrypoint_5(arg0);
            }
            if (character_isStable(character) && func_800F6478(character)
                && character_includedInTransformMask(character, ALLOW_KAZOOIE | ALLOW_BANJO | ALLOW_BK)
                && (character_getFloorProperties(character) & 0x08000000) && func_800F7B9C(character, 0x51) == 2) {
                func_800BBCB8(pos, NULL, 1.0f, 1, D_80800DB0_chboilerid);
                sfx_playCommandList(pos, D_80800DE8_chboilerid);
            }
            break;

        case 4:
            if (timer_reachedZero(&mem->unk1C)) {
                mem->unk1C = 0.0f;
                func_80101FDC(arg0, 1);
                flag_setValue(FLAG2_66F_GGM_CHUFFY_BOILER_STOKED, FALSE);
                hudtimer_popWaterType();
            }
            break;
    }
    func_80800418_chboilerid(arg0);
    func_80800440_chboilerid(arg0);
    func_80800468_chboilerid(arg0);
    func_80800998_chboilerid(arg0);
    _glid_entrypoint_0(func_800BEA88(0), 0x3C, (GlIdRunFunc) _chboilerid_entrypoint_1, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x3D, (GlIdRunFunc) _chboilerid_entrypoint_2, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x3E, (GlIdRunFunc) _chboilerid_entrypoint_3, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x3F, (GlIdRunFunc) _chboilerid_entrypoint_4, arg0->unk0);
}

s32 func_808003AC_chboilerid(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        _subaddielink_entrypoint_3(&((BoilerIdMem*)actor_getAdditionalMem(arg0, 0))->link);
        return TRUE;
    }
    return FALSE;
}

void func_808003EC_chboilerid(Actor* arg0)
{
    flag_setValueFalse(FLAG2_66F_GGM_CHUFFY_BOILER_STOKED);
    hudtimer_popWaterType();
}

void func_80800418_chboilerid(Actor* arg0)
{
    BoilerIdMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _mlwave_entrypoint_1(&mem->wave0);
}

void func_80800440_chboilerid(Actor* arg0)
{
    BoilerIdMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _mlwave_entrypoint_1(&mem->wave1);
}

void func_80800468_chboilerid(Actor* arg0)
{
    BoilerIdMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _mlwave_entrypoint_1(&mem->wave2);
}

void chboilerid_entrypoint_1(s32 id, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* marker)
{
    BoilerIdMem* mem;
    Vtx* end;

    mem = actor_getAdditionalMem(actorList_getFromMarker(marker), 0);
    for (end = dst + count; dst < end; src++, dst++) {
        func_80800700_chboilerid(src, dst, mem);
    }
}

void chboilerid_entrypoint_2(s32 id, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* marker)
{
    BoilerIdMem* mem;
    Vtx* end;

    mem = actor_getAdditionalMem(actorList_getFromMarker(marker), 0);
    for (end = dst + count; dst < end; src++, dst++) {
        func_80800700_chboilerid(src, dst, mem);
        func_8080079C_chboilerid(src, dst, mem);
    }
}

void chboilerid_entrypoint_3(s32 id, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* marker)
{
    BoilerIdMem* mem;
    Vtx* end;

    mem = actor_getAdditionalMem(actorList_getFromMarker(marker), 0);
    for (end = dst + count; dst < end; src++, dst++) {
        func_8080079C_chboilerid(src, dst, mem);
    }
}

void chboilerid_entrypoint_4(s32 id, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* marker)
{
    BoilerIdMem* mem;
    Vtx* end;

    mem = actor_getAdditionalMem(actorList_getFromMarker(marker), 0);
    for (end = dst + count; dst < end; src++, dst++) {
        func_80800700_chboilerid(src, dst, mem);
        func_8080079C_chboilerid(src, dst, mem);
        func_80800918_chboilerid(src, dst, mem);
    }
}

void func_80800700_chboilerid(Vtx* src, Vtx* dst, BoilerIdMem* mem)
{
    f32 pos[3];
    u8 color[4];
    f32 shade;

    ml_vec3s_to_vec3f(pos, src->v.ob);
    shade = _mlwave_entrypoint_4(&mem->wave0, ml_vec3f_magnitude(pos), 0.6f, 1.0f);
    func_800F3320(color, src->v.cn, D_80800DFC_chboilerid, mem->unk1C * 0.6666667f);
    func_800F2FD0(dst->v.cn, color, shade);
}

void func_8080079C_chboilerid(Vtx* src, Vtx* dst, BoilerIdMem* mem)
{
    f32 scroll[2];

    func_8080084C_chboilerid(mem, src, scroll);
    dst->v.tc[0] = src->v.tc[0] + scroll[0] * mem->unk58;
    dst->v.tc[1] = src->v.tc[1] + scroll[1] * mem->unk58;
}

void func_8080084C_chboilerid(BoilerIdMem* mem, Vtx* vtx, f32 scroll[2])
{
    f32 dist;
    f32 s;
    f32 pos[3];
    f32 t;

    ml_vec3s_to_vec3f(pos, vtx->v.ob);
    dist = ml_vec3f_magnitude(pos);
    s = ml_cos_rad(ml_normalizeAngleRad_f(mem->wave1.unk4 * (dist - mem->wave1.unk0))) * mem->unk5A * mem->wave1.unk4;
    if (dist != 0.0f) {
        t = s / dist;
        scroll[0] = pos[0] * t;
        scroll[1] = pos[2] * t;
    } else {
        scroll[0] = pos[0] * s;
        scroll[1] = pos[2] * s;
    }
}

void func_80800918_chboilerid(Vtx* src, Vtx* dst, BoilerIdMem* mem)
{
    f32 pos[3];
    f32 dist;
    f32 h;

    ml_vec3s_to_vec3f(pos, src->v.ob);
    dist = ml_vec3f_magnitude(pos);
    h = _mlwave_entrypoint_4(&mem->wave2, dist, 0.0f, mem->unk5C);
    dst->v.ob[1] = src->v.ob[1] + (s16)h;
}

void func_80800998_chboilerid(Actor* arg0)
{
}
void chboilerid_entrypoint_5(Actor* arg0)
{
    BoilerIdMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk70_10 == 1 || arg0->unk70_10 == 4) {
        return;
    }
    i = func_80800CB0_chboilerid(mem);
    _mlwave_entrypoint_3(&mem->wave0, D_80800D00_chboilerid[i].unk0, D_80800D00_chboilerid[i].unk2);
    _mlwave_entrypoint_3(&mem->wave2, D_80800D00_chboilerid[i].unk8, D_80800D00_chboilerid[i].unkA);
    _mlwave_entrypoint_3(&mem->wave1, D_80800D00_chboilerid[i].unk10, D_80800D00_chboilerid[i].unk12);
    mem->unk58 = D_80800D00_chboilerid[i].unk1A;
    mem->unk5A = D_80800D00_chboilerid[i].unk18;
    mem->unk5C = D_80800D00_chboilerid[i].unk1C;
    func_80101FDC(arg0, 4);
}

void chboilerid_entrypoint_6(Actor* arg0, f32 time)
{
    BoilerIdMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk58 = time;
    if (arg0->unk70_10 == 3 || arg0->unk70_10 == 2) {
        return;
    }
    i = func_80800CB0_chboilerid(mem);
    _mlwave_entrypoint_3(&mem->wave0, D_80800D00_chboilerid[i].unk4, D_80800D00_chboilerid[i].unk6);
    _mlwave_entrypoint_3(&mem->wave2, D_80800D00_chboilerid[i].unkC, D_80800D00_chboilerid[i].unkE);
    _mlwave_entrypoint_3(&mem->wave1, D_80800D00_chboilerid[i].unk14, D_80800D00_chboilerid[i].unk16);
    mem->unk58 = D_80800D00_chboilerid[i].unk1A;
    mem->unk5A = D_80800D00_chboilerid[i].unk18;
    mem->unk5C = D_80800D00_chboilerid[i].unk1C;
    func_80101FDC(arg0, 2);
    flag_setValue(FLAG2_66F_GGM_CHUFFY_BOILER_STOKED, TRUE);
    hudtimer_pushWaterType(3);
}

s32 func_80800C48_chboilerid(Actor* arg0)
{
    BoilerIdMem* mem;
    Actor* other;

    mem = actor_getAdditionalMem(arg0, 0);
    other = _subaddiefind_entrypoint_0(arg0->position, PROP_118_OLD_KING_COAL, -1, 0);
    if (other != NULL) {
        _subaddielink_entrypoint_1(&mem->link, other->unk0);
        return TRUE;
    }
    _subaddielink_entrypoint_0(&mem->link);
    return FALSE;
}

s32 func_80800CB0_chboilerid(BoilerIdMem* mem)
{
    switch (mem->map) {
        case MAP_D1_GGM_INSIDE_CHUFFY_BOILER:
            return 0;
        case MAP_E7_WW_INFERNO:
            return 1;
    }
    return 2;
}
