#include "ch/octopus.h"

#define OCTOPUS_DATA(a) ((OctopusData*)(a)->actorData)

void func_80800230_choctopus(Actor* arg0, s32 arg1);
void func_80800428_choctopus(Actor* arg0, s32 arg1);
void func_80800790_choctopus(Actor* arg0);
void func_808007E4_choctopus(Actor* arg0);

void func_80800054_choctopus(Actor* arg0);
void func_80800210_choctopus(Actor* arg0);
void func_8080000C_choctopus(Actor* arg0);
s32 func_80800348_choctopus(Actor* arg0, s32 msg, s32 arg2);
s32 func_80800540_choctopus(Unk80132ED0* marker, f32* position, s32 radius, f32* normal, s32 flags);

s32 D_808008C0_choctopus[3] = {0x13052B, 0x20018, 0};
u32 D_808008CC_choctopus[2] = {0x0, 0x0};
f32 D_808008D4_choctopus = 1.0f;
static u32 D_808008D4_choctopus_rest[7] = {0x1720001, 0x3F800000, 0x1720001, 0x3F800000,
                                           0x1720020, 0x3F800000, 0x1720001};
ActorData D_808008F4_choctopus = {753, 862, 0x6D0, 1, D_808008CC_choctopus, func_80800054_choctopus, func_80105834,
    func_801018A4, 0, 0x157C, 0.0f, 0, 0, {{0, 1320}}, func_80800210_choctopus, func_80108ED0,
    0, 0, func_8080000C_choctopus, func_80107C2C, {{-32720, 9218}}, func_80800348_choctopus,
    0, 0};
s32 D_8080093C_choctopus[5] = {0x13062C, 0xA0066, 0x167530, 0x105DC, 0x11940000};
s32 D_80800950_choctopus[4][3] = {{52, 131, 66}, {59, 178, 158}, {76, 125, 150}, {113, 117, 122}};
s32 D_80800980_choctopus[3] = {32, 128, 255};
s32 D_8080098C_choctopus[3] = {0x1304A4, 0x2000A, 0xCC0000};
void* D_80800998_choctopus[6] = {NULL, NULL, NULL, func_80800540_choctopus, NULL, NULL};

ActorData* choctopus_entrypoint_0()
{
    return &D_808008F4_choctopus;
}

void func_8080000C_choctopus(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.8f);
    OCTOPUS_DATA(arg0)->unk18 = _subaddiesect_entrypoint_1(arg0);
}

void func_80800054_choctopus(Actor* arg0)
{
    void* expression;
    s32 pad;

    expression = actor_getAdditionalMem(arg0, 1);
    _subaddiesect_entrypoint_0(arg0, OCTOPUS_DATA(arg0)->unk18, 2);
    if (expression)
    {
        _suexpression_entrypoint_10(expression, arg0->unk0, 0);
    }
    _subaddieaudioloop_entrypoint_5(arg0, arg0->position, arg0->unk70_10 == 1, 0x1194, D_8080093C_choctopus);
    switch (arg0->unk70_10)
    {
        case 1:
            break;

        case 2:
            func_80101CDC(arg0, ml_map_f(arg0->unk58, 0.0f, 1.25f, 30.0f, D_808008D4_choctopus));
            if (timer_reachedZero(&arg0->unk58))
            {
                func_80102424(arg0, 3);
                arg0->unk58 = 8.0f;
            }
            break;

        case 3:
            if (timer_reachedZero(&arg0->unk58))
            {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008C0_choctopus);
                func_80102424(arg0, 4);
                func_80101CDC(arg0, 30.0f);
                arg0->unk58 = 3.75f;
            }
            break;

        case 4:
            func_80101CDC(arg0, ml_map_f(arg0->unk58, 0.0f, 3.75f, D_808008D4_choctopus, 30.0f));
            if (timer_reachedZero(&arg0->unk58))
            {
                func_80102424(arg0, 1);
                if (expression)
                {
                    _suexpression_entrypoint_18((s32)expression, 0);
                }
                _subaddieDll_entrypoint_4(arg0, 0);
            }
            break;
    }
}

void func_80800210_choctopus(Actor* arg0)
{
    func_808007E4_choctopus(arg0);
}

void func_80800230_choctopus(Actor* arg0, s32 arg1)
{
    s32 alpha;
    s32 color[3];

    func_801015D0(arg0);
    switch (arg0->unk70_10)
    {
        case 2:
            alpha = ml_map_f(arg0->unk58, 0.0f, 1.25f, 255, 0);
            break;

        case 3:
            alpha = 0xFF;
            break;

        case 4:
            alpha = ml_map_f(arg0->unk58, 0.0f, 3.75f, 0, 255);
            break;

        default:
            alpha = 0;
            break;
    }
    func_800F3214(color, D_80800950_choctopus[arg0->unk74_7 - 0x32], D_80800980_choctopus, alpha / 255.0f);
    func_800DF5D8(color[0], color[1], color[2], 0xFF);
}

s32 func_80800348_choctopus(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
        case 0x40:
            func_80800428_choctopus(arg0, *(s32*)&arg2);
            break;

        case EVENT_1F_ACTOR_ONSCREEN:
            func_80800230_choctopus(arg0, *(s32*)&arg2);
            break;

        case 0x29:
            func_80800790_choctopus(arg0);
            break;

        case 0x2A:
            func_808007E4_choctopus(arg0);
            break;

        case 0x1C:
            if (arg0->unk70_10 == 1)
            {
                return 2;
            }
            return TRUE;

        case 0x95:
            _subaddiecustomhits_entrypoint_0(arg0, _choctopus_entrypoint_1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800428_choctopus(Actor* arg0, s32 arg1)
{
    s32 hit;
    s32 squashed;
    void* expression;

    hit = arg0->unk6C_0 == 1;
    squashed = func_800CB854(NULL) == 5;
    if (hit || squashed)
    {
        expression = actor_getAdditionalMem(arg0, 1);
        switch (arg0->unk70_10)
        {
            case 1:
                func_80102424(arg0, 2);
                _subaddieDll_entrypoint_4(arg0, 1);
                arg0->unk58 = 1.25f;
                if (expression)
                {
                    _suexpression_entrypoint_18((s32)expression, 2);
                }
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008C0_choctopus);
                if (!squashed)
                {
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080098C_choctopus);
                }
                break;

            case 3:
                arg0->unk58 = 8.0f;
                break;
        }
    }
}

s32 func_80800540_choctopus(Unk80132ED0* marker, f32* position, s32 radius, f32* normal, s32 flags)
{
    Actor* actor;
    s32 sp78;
    s32 result;
    f32 center[3];
    f32 dist;
    f32 center2[3];
    f32 absAngle;
    f32 angle;
    f32 size;
    void* asset;

    actor = func_80106790(marker);
    if (_subaddiecustomhits_entrypoint_3(actor, position, *(f32*)&radius))
    {
        return 0;
    }
    switch (func_800CB854(&sp78))
    {
        case 2:
            size = func_80103F38(actor, center);
            return position_isWithinRangeOf(center, *(f32*)&radius + size * 0.8f, position);

        case 5:
            size = func_80103F38(actor, center2);
            result = position_isWithinRangeOf(center2, *(f32*)&radius + size * 0.8f, position);
            break;

        default:
            asset = func_80103D98(marker);
            if (asset == NULL)
            {
                return 0;
            }
            angle = func_800F1DCC(actor->rotation[1], func_800F1DF4(actor->position, position));
            absAngle = mlAbsF(angle);
            flags = 0;
            if (absAngle < 90.0f)
            {
                flags = 8;
            }
            if (35.0f < absAngle)
            {
                flags |= 2;
            }
            if (angle < 35.0f)
            {
                flags |= 0x10;
            }
            if (-35.0f < angle)
            {
                flags |= 4;
            }
            dist = func_800EFC7C(actor->position, position);
            if (actor->scale * 800.0f * (actor->scale * 800.0f) < dist)
            {
                flags |= 0x201;
            }
            result = func_800B1F8C(asset, actor->position, actor->rotation, actor->scale, 0, func_801040A8(actor), position, *(f32*)&radius, normal, flags);
            break;
    }
    if (result)
    {
        actor->unk6C_0 = result;
    }
    return result;
}

void** choctopus_entrypoint_1(void)
{
    return D_80800998_choctopus;
}

void func_80800790_choctopus(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1))
    {
        _suexpression_entrypoint_7(arg0, 1, 0xB6);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 80.0f, 30.0f);
    }
}

void func_808007E4_choctopus(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
