#include "ch/fantasy/lakebits.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 offsetY;
    /* 0x10 */ f32 playerPos[3];
    /* 0x1C */ f32 timer;
} LakeBitsData;

#define LAKEBITS_DATA(a) ((LakeBitsData*)(a)->actorData)

void func_80800300_chfantasylakebits(Actor* arg0, s16 offset);
void func_80800344_chfantasylakebits(Actor* arg0, s32 state);

void func_8080007C_chfantasylakebits(Actor* arg0);
s32 func_80800570_chfantasylakebits(Actor* arg0, s32 msg, s32 arg2);
void func_808006F4_chfantasylakebits(Actor* arg0);
s32 func_8080073C_chfantasylakebits(Actor *actor, s32 message, s32 arg);

u32 D_80800920_chfantasylakebits[2] = {0x20013, 0x56A0000};
u32 D_80800928_chfantasylakebits[3] = {0x20013, 0x3EC0016, 0x7D000000};
f32 D_80800934_chfantasylakebits[3] = {-1.25e+04f, -4e+03f, 6e+03f};
s32 D_80800940_chfantasylakebits[16] = {0x1D09CB, 0x161210, 0x1B012C, 0x258002C, 0xFF6A0000, 0xFF6A0096, 150, 0xE0064, 0x640022,
    0x190033, 0x26004C, 0x1500B3, 0xE6002B, 0x330066, 0x70001, 0};
s32 D_80800980_chfantasylakebits[14] = {0x1D09F3, 0x20FFFF, 0xFEB40022, 0x660080, 0x33004C, 0x1BF254, 0xF2540007, 0x1002B,
    0xA000A00, 0x160200, 0xE004B, 0x4B001E, 0xC800C8, 0};
f32 D_808009B8_chfantasylakebits[3] = {-1.252e+04f, -4.5e+03f, 6.08e+03f};
f32 D_808009C4_chfantasylakebits[3] = {-1.252e+04f, -3e+03f, 6.08e+03f};
f32 D_808009D0_chfantasylakebits[3] = {-1.252e+04f, -5e+03f, 6.08e+03f};
s32 D_808009DC_chfantasylakebits[21] = {0x1D09DD, 0x161210, 0x180000, 0x70F00, 0x1E00001B, 0xFDA8FE70, 0x2CFF6A, 65386,
    0x960000, 0x96000E, 0x640064, 0x220080, 0x800180, 0x3000015, 0x330080, 0x2B00CC,
    0x133002F, 0x350066, 0x350000, 0, 0xCC0000};
ActorData D_80800A30_chfantasylakebits = {344, 1045, 0, 1, NULL, func_8080007C_chfantasylakebits, func_80105834, func_801018A4,
    0, 0x3A98, 0.0f, 0, 0, {{0, 4096}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C,
    {{-32768, 9218}}, func_80800570_chfantasylakebits, 0, 0};
s32 D_80800A78_chfantasylakebits[15] = {0x1D09DD, 0x2B0800, 0xA000022, 0x1800200, 0x4800600, 0x150000, 0x260019, 7, 0x2D0032,
    0x640020, 0xDEA771C0, 0xAFF9C, 0x19FF9C, 0x64004B, 0x640000};
s32 D_80800AB4_chfantasylakebits[10] = {0x1D092F, 0x14002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0xB300CC, 0xB300B3, 0x1E0032,
    0x32000D, 0x4B0000};
s32 D_80800ADC_chfantasylakebits[5] = {0x130413, 0xA00E6, 0x166D60, 0x2001B, 0};
ActorData D_80800AF0_chfantasylakebits = {267, 1044, 0x92A, 1, NULL, NULL, func_80105834, func_801018A4, 0, 0, 0.0f, 0, 0,
    {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_808006F4_chfantasylakebits, func_80107C2C,
    {{-32768, 11264}}, func_8080073C_chfantasylakebits, 0, 0};

// Vertex callback: tints the lake mesh yellow and offsets its height.
void chfantasylakebits_entrypoint_0(s32 unk_0, Vtx* src_vtx, Vtx* dst_vtx, s32 count, Unk80132ED0* handle)
{
    Actor *lake;
    Vtx *end;
    lake = func_80106790(handle);
    end = dst_vtx + count;
    for (; dst_vtx < end; dst_vtx++, src_vtx++) {
        dst_vtx->v.cn[0] = 0xFF;
        dst_vtx->v.cn[1] = 0xFF;
        dst_vtx->v.cn[2] = 0;
        dst_vtx->v.ob[1] = src_vtx->v.ob[1] + lake->actorData[3];
    }
}

void func_8080007C_chfantasylakebits(Actor* arg0)
{
    s16 offset;

    switch (arg0->unk70_10) {
        case 2:
            if (!func_800DB9B0()) {
                _capod_entrypoint_13(arg0->unk0, NULL, 0x23, 0x30);
            }
            timer_reachedValueInc(&arg0->unk58, 12.0f);
            func_80800300_chfantasylakebits(arg0, ml_map_f(arg0->unk58, 0.0f, 12.0f, 0, -3200.0f));
            _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800920_chfantasylakebits);
            break;

        case 3:
            if (arg0->unk58 < 6.0f) {
                func_800BBCB8(D_80800934_chfantasylakebits, D_80800934_chfantasylakebits, 1.0f, 2, D_80800940_chfantasylakebits);
            }
            timer_reachedValueInc(&arg0->unk58, 12.0f);
            offset = ml_map_f(arg0->unk58, 0.0f, 12.0f, 0, -3200.0f);
            _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800920_chfantasylakebits);
            func_80800300_chfantasylakebits(arg0, offset);
            break;

        case 4:
            func_800BBCB8(D_808009B8_chfantasylakebits, NULL, 1.0f, 2, D_80800980_chfantasylakebits);
            timer_reachedZero_dupe(&LAKEBITS_DATA(arg0)->timer);
            func_800EFE50(arg0->position, D_808009C4_chfantasylakebits, D_808009D0_chfantasylakebits, ml_map_f(LAKEBITS_DATA(arg0)->timer, 5.0f, 0.0f, 0.0f, 1.0f));
            arg0->unk54 = ml_map_f(LAKEBITS_DATA(arg0)->timer, 5.0f, 0.0f, 1.0f, 2.0f);
            _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800928_chfantasylakebits);
            _subaddieaudioloop_entrypoint_0(arg0, 1.0f);
            if (LAKEBITS_DATA(arg0)->timer > 2.0f) {
                func_800BBCB8(D_808009B8_chfantasylakebits, NULL, 1.0f, 1, D_808009DC_chfantasylakebits);
            }
            func_800F8418(character_getActiveIndex(), LAKEBITS_DATA(arg0)->playerPos);
            break;
    }
}

void func_80800300_chfantasylakebits(Actor* arg0, s16 offset)
{
    s32 wibble;

    wibble = _idworld_entrypoint_4(func_800BEA88(1), 1);
    if (wibble) {
        _idwibble_entrypoint_5(wibble, offset);
    }
}

void func_80800344_chfantasylakebits(Actor* arg0, s32 state)
{
    s32 id;
    s32 pad;
    s32 id2;

    switch (state) {
        case 1:
            id = func_800BEA88(1);
            arg0->unk58 = 0.0f;
            func_800BF744(1, 1);
            LAKEBITS_DATA(arg0)->offsetY = 0;
            _idworldmake_entrypoint_1(id, 0x654, 1, 1);
            _glid_entrypoint_0(id, 1, _chfantasylakebits_entrypoint_0, arg0->unk0);
            if (map_getCurrent() == MAP_13A_CCL_CENTRAL_CAVERN) {
                id = func_800BEA88(0);
                LAKEBITS_DATA(arg0)->offsetY = 0;
                _idworldmake_entrypoint_1(id, 0x59B, 2, 1);
            }
            arg0->unk64_16 = FALSE;
            func_80103110(arg0, 0);
            break;

        case 2:
            func_800F9C38();
            func_80103110(arg0, 1);
            arg0->unk58 = 0.0f;
            _subaddieDll_entrypoint_0(arg0);
            arg0->unk54 = 1.0f;
            func_80103140(arg0, 0x8DE, arg0->unk0->unk16);
            break;

        case 3:
            func_8010A800(arg0, 2);
            character_getCoords(character_getActiveIndex(), LAKEBITS_DATA(arg0)->playerPos);
            LAKEBITS_DATA(arg0)->playerPos[1] = character_getGroundHeight(character_getActiveIndex());
            break;

        case 4:
            func_800BF744(1, 0);
            arg0->unk64_16 = TRUE;
            LAKEBITS_DATA(arg0)->timer = 5.0f;
            _subaddieaudioloop_entrypoint_2(arg0);
            break;

        case 5:
            id2 = func_800BEA88(1);
            func_800BF744(1, 0);
            LAKEBITS_DATA(arg0)->offsetY = -0xC80;
            _glid_entrypoint_0(id2, 1, _chfantasylakebits_entrypoint_0, arg0->unk0);
            _idworldmake_entrypoint_1(id2, 0x654, 1, 1);
            flag_setValueTrue(FLAG_327_UNK);
            flag_setValueFalse(FLAG3_9FC_UNK);
            arg0->unk64_16 = FALSE;
            _subaddieaudioloop_entrypoint_2(arg0);
            actor_mark_delete(arg0);
            break;
    }
    func_80101FDC(arg0, state);
}

s32 func_80800570_chfantasylakebits(Actor* arg0, s32 msg, s32 arg2)
{
    f32 sp24[3];

    switch (msg) {
        case 0xB:
            if (arg2 == 0x23) {
                _capod_entrypoint_14();
                func_80800344_chfantasylakebits(arg0, 5);
                _glcutDll_entrypoint_6(0x112, 0x36);
                return 4;
            }
            return 3;

        case 0xC:
            if (arg0->unk70_10 == 2) {
                func_80800344_chfantasylakebits(arg0, 3);
                return 3;
            }
            if (arg0->unk70_10 == 3) {
                func_80800344_chfantasylakebits(arg0, 4);
            }
            return 3;

        case 0x36:
            func_80800344_chfantasylakebits(arg0, 2);
            return 1;

        case 0x1F:
            if (arg0->unk64_16) {
                func_801015D0(arg0);
                func_800E3980(sp24);
                arg0->rotation[1] = func_800F1DF4(arg0->position, sp24);
                func_800DF500(arg0->unk54, 4.0f, arg0->unk54);
            }
            return 1;

        case 0x95:
            if (flag_getValue(FLAG_327_UNK)) {
                func_80800344_chfantasylakebits(arg0, 5);
                return 1;
            }
            func_80800344_chfantasylakebits(arg0, 1);
            return 1;
    }
    return 0;
}

ActorData* chfantasylakebits_entrypoint_1()
{
    return &D_80800A30_chfantasylakebits;
}
void func_808006F4_chfantasylakebits(Actor* arg0)
{
    if (flag_getValue(FLAG_327_UNK) || flag_getValue(FLAG3_9FC_UNK)) {
        func_800FFA88(arg0->unk0);
    }
}

// Stopper: when hit by the right attack it explodes, releases bubbles and starts the draining.
s32 func_8080073C_chfantasylakebits(Actor *actor, s32 message, s32 arg)
{
    s32 bubbles;
    Actor *stopper;

    switch (message) {
        case 0x40:
            if (func_8008FCC8(actor->unk0) == 20) {
                bubbles = _fxairbub_entrypoint_1(actor->position, 200.0f,
                                                 actor->position[1] + 500.0f, 3.0f);
                func_800BA930(bubbles, -60, -250, -60, 60, 0, 60);
                func_800BA22C(bubbles, 10);
                func_800BBCB8(actor->position, actor->position, actor->scale, 3,
                              &D_80800A78_chfantasylakebits);
                func_800BBCB8(actor->position, actor->position, actor->scale, 8,
                              &D_80800AB4_chfantasylakebits);
                func_800C4AF0(actor->position, &D_80800ADC_chfantasylakebits);
                event_sendToActorsOfType(0x415, 0x36, 0);
                _chskeletonexplode_entrypoint_7(actor, actor->position);
                flag_setValueTrue(0x9FC);
                return 1;
            } else {
            }
            return 0;
        case 0x1F:
            func_801015D0(actor);
            func_800DF744(1, 1);
            func_800DF744(2, 1);
            return 1;
        case 0xF:
            stopper = (Actor *) func_80106790(func_80101080());
            _chskeletonexplode_entrypoint_3(stopper, 1, 2);
            _chskeletonexplode_entrypoint_3(stopper, 2, 1);
            _chskeletonexplode_entrypoint_4(stopper, 1);
            func_800FFA88(actor->unk0);
            return 1;
        default:
            return 0;
    }
}

ActorData* chfantasylakebits_entrypoint_2()
{
    return &D_80800AF0_chfantasylakebits;
}
