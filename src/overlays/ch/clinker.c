#include "ch/clinker.h"

typedef struct {
    /* 0x00 */ Unk80132ED0* ctrl;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} ClinkerMem;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ f32 time;
    /* 0x08 */ Unk80132ED0* marker[2];
    /* 0x10 */ f32 unk10[2];
    /* 0x18 */ s32 unk18;
} ClinkerCtrlMem;

void func_808000F4_chclinker(Actor* arg0);
void func_80800304_chclinker(Actor* arg0, s32 state);
void func_808003A8_chclinker(Actor* arg0);
s32 func_8080045C_chclinker(Actor** arg0);
void func_80800598_chclinker(Actor* arg0);
void func_808005BC_chclinker(Unk80132ED0* ctrl, Actor* clinker);
void func_808006A4_chclinker(Actor* arg0);
void func_808008E0_chclinker(Actor* arg0, s32 state);
s32 func_80800BDC_chclinker(Actor* arg0, s32 textId);
s32 func_80800C9C_chclinker(Actor* arg0, s32 textId, s32 arg2);
void func_80800D24_chclinker(Actor* arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 unk0;
} ClinkerLocal;
typedef union {
    s32 w;
    struct {
        s16 a;
        s16 b;
    } h;
} ClinkerArg;

void func_8080100C_chclinker();
s32 func_80800E1C_chclinker(Actor *this, s32 msg, ClinkerArg arg);
void func_80800088_chclinker(Actor* arg0);
void func_80800368_chclinker(Actor* arg0, GraphicsBuffers* arg1);
void func_80800000_chclinker(Actor* arg0);
s32 func_808002B0_chclinker(Actor* arg0, s32 msg, s32 arg2);
void func_808007BC_chclinker(Actor* arg0);
void func_808008C0_chclinker(Actor* arg0);
void func_80800574_chclinker(Actor* arg0);
void func_8080112C_chclinker(Actor* arg0);
void func_80801004_chclinker(s32 arg0);
void func_80800FFC_chclinker(s32 arg0);
s32 func_808011A8_chclinker(Actor* arg0, s32 msg, s32 arg2);
void _capod_entrypoint_13_raw(void *, s32, s32, s32);
s32 * actor_getAdditionalMem_raw();
s32 collectable_isSpawned_raw(s32, s32);
void func_800FC63C_raw(s32, s32);
Unk80132ED0 ** func_801084B0_raw(s32, Actor **);
s32 func_8080045C_chclinker_raw();
s32 func_80800598_chclinker_raw();
void func_808008E0_chclinker_raw();
s32 func_80800C9C_chclinker_raw();
s32 func_80800D24_chclinker_raw();

u32 D_808013F0_chclinker[6] = {0x0, 0x0, 0x3FA66666, 0x31B0000, 0x3FA66666, 0x31B0000};
s32 D_80801408_chclinker[4] = {0x13063D, 0x1012C, 0x7D00016, 0x6D600000};
s32 D_80801418_chclinker[11] = {0x1D09C9, 0x1F8040, 24, 0, 0xF000F00, 0x160010, 0x2501C0, 0x1C0002B, 0x1330135, 0x150000, 0x660000};
s32 D_80801444_chclinker[18] = {0x810001D, 0x84E0001, 65386, 0, 0xFED40000, 0xB0001, 0x1001E, 0xFFE20016, 0x4000027,
    0xFE0CFE0C, 0x1F401F4, 0x240100, 0x2000015, 194, 0x2B00C2, 0x1400004, 0x660007,
    0x20000};
s32 D_8080148C_chclinker[18] = {0x410001D, 0x84E0001, 65336, 0, 0xFE700000, 0xB0001, 0x1001E, 0xFFE20016, 0x4000027,
    0xFF06FF06, 0xFA00FA, 0x240080, 0xC00015, 194, 0x2B0100, 0x1820004, 0x660007,
    0x20000};
ActorData D_808014D4_chclinker = {364, 705, 0x84D, 1, D_808013F0_chclinker, func_80800088_chclinker, func_80105834,
    func_80800368_chclinker, 0x5DC, 0, 0.0f, 0, 0, {{0, 256}}, NULL, func_80108ED0,
    0xC, 0, func_80800000_chclinker, func_80107C2C, {{-32768, 9216}}, func_808002B0_chclinker,
    0, 0};
s16 D_8080151C_chclinker[12] = {19, 1659, 1, 300, 1000, 13, 243, 268, 22, 20000, 0, 0};
s16 D_80801534_chclinker[12] = {19, 1660, 1, 300, 1000, 13, 243, 268, 22, 20000, 0, 0};
u8 D_8080154C_chclinker[4] = {4, 5, 0, 0};
ActorData D_80801550_chclinker = {344, 703, 0, 1, NULL, func_808007BC_chclinker, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{0, 0}}, func_808008C0_chclinker, NULL, 0x1C, 0, func_80800574_chclinker,
    func_80107C2C, {{-32768, 1538}}, func_80800E1C_chclinker, 0, 0};
ActorData D_80801598_chclinker = {344, 704, 0, 1, NULL, func_8080112C_chclinker, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{0, 0}}, func_80801004_chclinker, NULL, 0, 0, func_80800FFC_chclinker,
    func_80107C2C, {{-32768, 514}}, func_808011A8_chclinker, 0, 0};

void func_80800000_chclinker(Actor* arg0)
{
    ClinkerMem* mem;
    s32 sp18;
    s32 notSpawned;

    mem = actor_getAdditionalMem(arg0, 0);
    func_808003A8_chclinker(arg0);
    sp18 = func_800D395C();
    notSpawned = !collectable_isSpawned(GI_CLINKERS_CAVERN, TYPE_1_JIGGY);
    if (sp18 || notSpawned) {
        mem->unk4 = 1;
    } else {
        mem->unk4 = 0;
        actor_disableCollision(arg0);
        func_80103110(arg0, 0);
    }
}

void func_80800088_chclinker(Actor* arg0)
{
    ClinkerMem* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 1:
            func_808005BC_chclinker(mem->ctrl, arg0);
            break;

        case 2:
            func_808000F4_chclinker(arg0);
            break;
    }
}

void func_808000F4_chclinker(Actor* arg0)
{
    ClinkerMem* mem;
    s32 emitter;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk8) {
        case 0:
            func_800C4AF0(arg0->position, D_80801408_chclinker);
            func_800BBCB8(arg0->position, NULL, 1.0f, 1, D_80801418_chclinker);
            emitter = func_800BABB8(0, arg0->position, NULL, 1.0f, D_80801444_chclinker);
            func_800BA994((unkStruct800BA198*)emitter, -30, arg0->rotation[1] - 45.0f, 450, 30, arg0->rotation[1] + 45.0f, 600);
            func_800BA22C(emitter, 8);
            emitter = func_800BABB8(0, arg0->position, NULL, 1.0f, D_8080148C_chclinker);
            func_800BA994((unkStruct800BA198*)emitter, -30, arg0->rotation[1] - 45.0f, 100, 30, arg0->rotation[1] + 45.0f, 200);
            func_800BA22C(emitter, 4);
            arg0->unk58 = 0.1f;
            mem->unk8 = 1;
            break;

        case 1:
            if (timer_reachedZero(&arg0->unk58)) {
                mem->unk4 = 0;
                func_80103110(arg0, 0);
            }
            break;
    }
}

s32 func_808002B0_chclinker(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            event_sendToActorsOfType(0x2BF, 0x4F, 0);
            func_80800304_chclinker(arg0, 2);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800304_chclinker(Actor* arg0, s32 state)
{
    ClinkerMem* mem = actor_getAdditionalMem(arg0, 0);

    if (state == 2) {
        actor_disableCollision(arg0);
        _subaddieDll_entrypoint_4(arg0, 1);
        mem->unk8 = 0;
    }
    func_80101FDC(arg0, state);
}

void func_80800368_chclinker(Actor* arg0, GraphicsBuffers* arg1)
{
    func_800DF744(3, ((ClinkerMem*)actor_getAdditionalMem(arg0, 0))->unk4);
    func_80101870(arg0, arg1);
}

void func_808003A8_chclinker(Actor* arg0)
{
    f32 front[3];
    f32 back[3];
    f32 hit[3];

    ml_vec3f_copy(front, arg0->position);
    ml_translateAngleDist(front, arg0->rotation[1], 100.0f);
    ml_vec3f_copy(back, arg0->position);
    ml_translateAngleDist(back, arg0->rotation[1], -200.0f);
    if (func_800BEF00(front, back, hit, arg0->unk14)) {
        ml_vec3f_copy(arg0->position, back);
        ml_translateAngleDist(arg0->position, arg0->rotation[1], 5.0f);
        func_80103014(arg0);
        _subaddiezone_entrypoint_0(arg0);
    }
}

ActorData* chclinker_entrypoint_0()
{
    return &D_808014D4_chclinker;
}
s32 func_8080045C_chclinker(Actor** arg0)
{
    Actor* actor;
    Unk80132ED0* ctrl;
    Prop* props[0x28];
    ClinkerMem* mem;
    ClinkerCtrlMem* ctrlMem;
    s32 count;
    s32 i;

    actor = *arg0;
    ctrl = actor->unk0;
    count = _gccubesearch_entrypoint_9(0x2BA, props, 0x28);
    for (i = 0; i < count; i++) {
        actor = func_801085CC(0x2C1, props[i]->position, props[i]->FlagOrRotation);
        actor->scale = props[i]->unkC_0 * 0.01f;
        mem = actor_getAdditionalMem(actor, 0);
        mem->ctrl = ctrl;
    }
    actor = func_80106790(ctrl);
    ctrlMem = actor_getAdditionalMem(actor, 0);
    ctrlMem->count = count;
    *arg0 = actor;
    return count ? TRUE : FALSE;
}

void func_80800574_chclinker(Actor* arg0)
{
    _susubgame_entrypoint_11(0);
}

void func_80800598_chclinker(Actor* arg0)
{
    ((ClinkerCtrlMem*)actor_getAdditionalMem(arg0, 0))->unk18 = 0;
}

void func_808005BC_chclinker(Unk80132ED0* ctrl, Actor* clinker)
{
    s32 dist;
    ClinkerCtrlMem* mem;
    s32 idx;
    s32 i;

    mem = actor_getAdditionalMem(func_80106790(ctrl), 0);
    dist = func_8010C710(clinker);
    idx = 0;
    for (i = 0; i < mem->unk18; i++) {
        if (mem->unk10[i] < (f32)dist) {
            idx = i + 1;
        }
    }
    switch (idx) {
        case 0:
            mem->marker[1] = mem->marker[0];
            mem->unk10[1] = mem->unk10[0];
        case 1:
            mem->marker[idx] = clinker->unk0;
            mem->unk10[idx] = dist;
            mem->unk18++;
            if (mem->unk18 >= 3) {
                mem->unk18 = 2;
            }
            break;
    }
}

void func_808006A4_chclinker(Actor* arg0)
{
    ClinkerCtrlMem* mem;
    Actor* clinker;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < mem->unk18; i++) {
        clinker = func_80106790(mem->marker[i]);
        if (func_80101E14(clinker, 0.25f)) {
            func_8010D930(D_8080154C_chclinker[i], 0, clinker->position, D_8080151C_chclinker);
        }
        if (func_80101E14(clinker, 0.8f)) {
            func_8010D930(D_8080154C_chclinker[i], 0, clinker->position, D_80801534_chclinker);
        }
    }
    mem->unk18 = 0;
}

void func_808007BC_chclinker(Actor* arg0)
{
    ClinkerCtrlMem* mem = actor_getAdditionalMem(arg0, 0);

    func_808006A4_chclinker(arg0);
    switch (arg0->unk70_10) {
        case 2:
            func_800D24E8(0x103, mem->count, 0);
            if (func_800CEAD0(0)) {
                func_808008E0_chclinker(arg0, 3);
            }
            break;

        case 3:
            func_800D24E8(0x103, mem->count, 0);
            break;

        case 6:
            mem->time = ml_min_f(time_getDelta() + mem->time, 999.0f);
            func_800D24E8(0x103, mem->count, 0);
            func_800D2498(0xCC, mem->time, 0);
            break;

        case 7:
            break;
    }
}

void func_808008C0_chclinker(Actor* arg0)
{
    func_808008E0_chclinker(arg0,0x5);
}

void func_808008E0_chclinker(Actor* arg0, s32 state)
{
    ClinkerCtrlMem* mem;
    s32 player;
    s32 pad[2];
    s32 textId;

    mem = actor_getAdditionalMem(arg0, 0);
    if (state == arg0->unk70_10) {
        return;
    }
    switch (state) {
        case 2:
            _gcfrontend_entrypoint_9(0x6C);
            func_800D2498(0x103, mem->count, 0);
            func_800CE8D8(0, arg0->unk74_7, arg0->unk74_7);
            func_800CE88C(0, 1);
            break;

        case 4:
            func_800FC63C(0x10, -1);
            func_80800BDC_chclinker(arg0, 0x1372);
            if (func_800CEAA8(0)) {
                func_800CE88C(0, 0);
            }
            if (arg0->unk3C) {
                func_8010114C(arg0->unk3C, 0x4F, 0);
                arg0->unk3C = NULL;
            }
            break;

        case 5:
            func_800D284C(0x103);
            if (func_800D395C()) {
                func_800D284C(0xCC);
            } else {
                if (func_800CEAA8(0)) {
                    func_800CE88C(0, 0);
                }
                func_800D284C(0xCC);
            }
            break;

        case 3:
            func_80108B04(arg0, 0);
            func_80800BDC_chclinker(arg0, 0x1371);
            break;

        case 9:
            player = character_getActiveIndex();
            func_800F49D4(player, 0, 0);
            func_800F7B9C(player, 0x8F);
            func_800F7B9C(player, 0x62);
            func_800F7C58(player, 0x61, 0);
            func_80800BDC_chclinker(arg0, func_800D211C(0x94) ? 0x137C : 0xCEC);
            func_800F7F98(character_getActiveIndex(), 1);
            break;

        case 6:
            mem->time = 0.0f;
            func_800D2498(0x103, mem->count, 0);
            func_800D2498(0xCC, mem->time, 0);
            break;

        case 7:
            switch (func_800D2054(1, 0x94, mem->time)) {
                case -1:
                    textId = 0x137F;
                    break;

                case 0:
                    textId = 0x137E;
                    break;

                case 1:
                    textId = 0x137D;
                    break;
            }
            func_800FC63C(0x10, -1);
            func_80800BDC_chclinker(arg0, textId);
            break;

        case 8:
            func_80800BDC_chclinker(arg0, 0xCEB);
            break;
    }
    func_80101FDC(arg0, state);
}

s32 func_80800BDC_chclinker(Actor* arg0, s32 textId)
{
    s32 arg2;

    switch (textId) {
        case 0x1372:
        default:
            arg2 = 0x22;
            func_800F7F98(character_getActiveIndex(), 1);
            break;

        case 0x1371:
            arg2 = 0x23;
            break;

        case 0x1373:
            arg2 = 7;
            break;

        case 0xCEC:
        case 0x137C:
            arg2 = 0x23;
            break;

        case 0xCEB:
            arg2 = 0x144;
            break;
    }
    _chmrtannoy_entrypoint_0();
    _subaddiedialog_entrypoint_11(arg0->unk0, textId, arg2, arg0->position, 0xA3);
    return TRUE;
}

s32 func_80800C9C_chclinker(Actor* arg0, s32 textId, s32 arg2)
{
    ClinkerCtrlMem* mem = actor_getAdditionalMem(arg0, 0);

    switch (textId) {
        case 0x137C:
            return func_800D211C(0x94);

        case 0x137D:
        case 0x137E:
        case 0x137F:
            return mem->time;
    }
    return 0;
}

void func_80800D24_chclinker(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (func_800C064C()) {
        case 0x1371:
            break;

        case 0x1372:
            _glcutDll_entrypoint_6(0x187, 0x87);
            break;

        case 0x137C:
            func_80800BDC_chclinker(arg0, 0xCEC);
            break;

        case 0xCEC:
            func_800F7F98(character_getActiveIndex(), 0);
            func_808008E0_chclinker(arg0, 6);
            break;

        case 0x137D:
        case 0x137E:
        case 0x137F:
            func_808008E0_chclinker(arg0, 8);
            break;

        case 0xCEB:
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
            break;
    }
}

s32 func_80800E1C_chclinker(Actor *this, s32 msg, ClinkerArg arg)
{
    ClinkerLocal *data;

    data = actor_getAdditionalMem_raw(this, 0);
    switch (msg) {
        case 0x49:
            if (func_8080045C_chclinker_raw(&this)) {
                data = actor_getAdditionalMem_raw(this, 0);
                func_80800598_chclinker_raw(this);
                if (func_800D395C()) {
                    func_808008E0_chclinker_raw(this, 9);
                } else if (!collectable_isSpawned_raw(0x35, 1)) {
                    func_808008E0_chclinker_raw(this, 2);
                }
            }

break;

case 0x4F:
    if (--data->unk0 != 0) {
        func_800FC63C_raw(0xE, -1);
    } else {

func_808008E0_chclinker_raw(this, func_800D395C() ? 7 : 4);
}
break;
case 0x3D:
    this->unk3C = *func_801084B0_raw(0x178, &this);
    break;
case 0x30:
    return func_80800C9C_chclinker_raw(this, arg.h.a, arg.h.b);
case 0x2E:
    func_80800D24_chclinker_raw(this, arg.h.a, arg.h.b);
    break;
case 0x9F:
    func_808008E0_chclinker_raw(this, 5);
    break;
case 0x96:
    if (!func_800D395C()) {
        return 0;
    }
    func_808008E0_chclinker_raw(this, 8);
    break;
default:
    return 0;
    }
    return 1;
    }

ActorData* chclinker_entrypoint_1()
{
    return &D_80801550_chclinker;
}
void func_80800FFC_chclinker(s32 arg0) 
{
}
void func_80801004_chclinker(s32 arg0) 
{
}
void func_8080100C_chclinker(param_0, param_1) Actor *param_0;
    s32 param_1;
    {
        if (_glcutDll_entrypoint_19(0x87)) {
            _capod_entrypoint_13_raw((*(Actor **) &param_0)->unk0, 0, 1, 0x900);
            func_80101FDC((*(Actor **) &param_0), 3);
            *(f32 *) ((u8 *) (*(Actor **) &param_0) + 0x58) = 0.15f;
            return;
        }
        switch (func_800EA090()) {
            case 1:
                if (ability_getValue(0x15) && character_getTransform(0) == 1 && !func_800DA9E4(0x6BA, 1)) {
                    func_80101FDC((*(Actor **) &param_0), 2);
                    _capod_entrypoint_13_raw((*(Actor **) &param_0)->unk0, 0, 5, 0x2020);
                    func_800F49D4(character_getActiveIndex(), &(*(s32 *)&_bsfirstp_entrypoint_18), 0);
                }
                break;
            case 2:
                func_80101FDC((*(Actor **) &param_0), 4);
                _capod_entrypoint_13_raw((*(Actor **) &param_0)->unk0, 0, 3, 0x2000);
        }
    }

void func_8080112C_chclinker(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 2:
            break;

        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                collectable_spawnItem(GI_CLINKERS_CAVERN, TYPE_1_JIGGY, NULL, 1, NULL);
                func_80101FDC(arg0, 1);
            }
            break;

        case 4:
            break;
    }
}

s32 func_808011A8_chclinker(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x49:
            func_8080100C_chclinker(arg0, arg2);
            return TRUE;

        case 0xB:
            if (arg0->unk70_10 == 4) {
                func_800F7F98(character_getActiveIndex(), 0);
                func_800F7B9C(character_getActiveIndex(), 0x73);
                func_80101FDC(arg0, 1);
                if (!collectable_isSpawned(GI_CLINKERS_CAVERN, TYPE_1_JIGGY)) {
                    func_80800BDC_chclinker(arg0, 0x1373);
                }
            }
            return 3;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_800F7F98(character_getActiveIndex(), 0);
            return TRUE;

        case 0x77:
            if (arg0->unk70_10 == 2) {
                func_800F7B9C(arg2, 0x73);
                func_80101FDC(arg0, 1);
                _capod_entrypoint_14();
                func_800F7B9C(character_getActiveIndex(), 0x99);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

ActorData* chclinker_entrypoint_2()
{
    return &D_80801598_chclinker;
}
