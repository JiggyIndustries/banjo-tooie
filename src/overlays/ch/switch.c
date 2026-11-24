#include "ch/switch.h"

s32 func_8080093C_chswitch(Actor*);

extern void func_80108F08();

void func_80800694_chswitch(Actor* this);
s32 chswitch_entrypoint_10(Actor *actor, s32 msg, s32 arg);
void func_80800024_chswitch(Unk80132ED0* marker, s32 arg1);
void func_808000B8_chswitch(Unk80132ED0* marker, s32 arg1);
void func_808002B4_chswitch(Unk80132ED0* marker, Unk80132ED0* other);
void func_8080012C_chswitch(Unk80132ED0* marker, Unk80132ED0* other);

s32 D_80800DB0_chswitch = (s32)func_80800024_chswitch;
s32 D_80800DB4_chswitch[4] = {0, (s32)func_808000B8_chswitch, (s32)func_80108F08, 0};
s32 D_80800DC4_chswitch = (s32)func_808002B4_chswitch;
static u32 D_80800DC4_chswitch_rest[4] = {0x0, 0x0, 0x0, 0x0};
s32 D_80800DD8_chswitch = (s32)func_8080012C_chswitch;
static u32 D_80800DD8_chswitch_rest[5] = {0x0, 0x0, 0x0, 0x0, 0x0};

s32* chswitch_entrypoint_0(void)
{
    return &D_80800DB0_chswitch;
}

s32* chswitch_entrypoint_1(void) 
{
    return &D_80800DC4_chswitch;
}

s32* chswitch_entrypoint_2(void)
{
    return &D_80800DD8_chswitch;
}

void func_80800024_chswitch(Unk80132ED0* marker, s32 arg1)
{
    Actor* actor;

    actor = func_80106790(marker);
    if (!(0.0f < actor->unk58) && func_8008FCC8((s32)marker) == 2)
    {
        actor->unk64_20 = (s32)actor->unk64_20 ^ 1;
        actor->unk58 = 2.0f;
        func_80103110(actor, 1);
    }
}

void func_808000B8_chswitch(Unk80132ED0* marker, s32 arg1)
{
    Actor* actor;

    actor = func_80106790(marker);
    if (!(0.0f < actor->unk58))
    {
        actor->unk64_20 = (s32)actor->unk64_20 ^ 1;
        actor->unk58 = 2.0f;
        func_80103110(actor, 1);
    }
}

void func_8080012C_chswitch(Unk80132ED0* marker, Unk80132ED0* other)
{
    Actor* actor;

    actor = func_80106790(marker);
    if (func_8008FCC8((s32)marker) == 1 && (s32)actor->unk70_10 == 1)
    {
        _gcaudiolist_entrypoint_0(0);
        func_80102424(actor, 2);
        actor->actorData[4] = other->unk18_5;
        func_800F7F98(actor->actorData[4], 1);
    }
}

s32 chswitch_entrypoint_3(Actor* arg0, enum flag_e arg1)
{
    s32 temp_v0;

    temp_v0 = flag_getValue(arg1);
    arg0->actorData[7] = arg1;
    func_80103110(arg0, 0U);
    arg0->unk54 = 0.75f;
    func_80102E08(arg0);
    return temp_v0;
}

void chswitch_entrypoint_4(Actor* arg0)
{
    if (arg0->unk70_10 == 2 && func_80101DDC(arg0) != 0 && !(arg0->unk64_20) && (timer_reachedZero(&arg0->unk54) != 0))
    {
        arg0->unk64_20 = 1;
        func_80102424(arg0, 3);
        func_80103110(arg0, 0U);
        func_800F7F98(arg0->actorData[4], 0);
        flag_setValueTrue((enum flag_e)arg0->actorData[7]);
        event_sendToActor(arg0, 7, 0);
    }
}

void func_808002B4_chswitch(Unk80132ED0* marker, Unk80132ED0* other)
{
    Actor* actor;

    actor = func_80106790(marker);
    if (func_8008FCF4((s32)marker) == 1)
    {
        _gcaudiolist_entrypoint_0(0);
        func_80102424(actor, 2);
        actor_disableCollision(actor);
        func_80103110(actor, 1);
        actor->actorData[4] = other->unk18_5;
        func_800F7F98(actor->actorData[4], 1);
    }
}

s32 chswitch_entrypoint_5(Actor* arg0, s32 arg1, u32 arg2)
{
    switch (arg1)
    {
    case 0x29:
        return func_8080093C_chswitch(arg0);
    case EVENT_91_ACTOR_STOOD_ON:
        if (arg0->unk70_10 == 1)
        {
            _gcaudiolist_entrypoint_0(0);
            func_80102424(arg0, 2);
            actor_disableCollision(arg0);
            func_80103110(arg0, 1U);
            arg0->actorData[4] = arg2;
            func_800F7F98(arg2, 1);
            break;
        }
        return 0;
    case EVENT_95_ACTOR_SPAWNED:
        if (flag_getValue(arg0->actorData[7]) != 0)
        {
            func_80102424(arg0, 3);
            arg0->unk64_20 = 1;
            actor_disableCollision(arg0);
        }
        else
        {
            func_80102424(arg0, 1);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void chswitch_entrypoint_6(Actor* arg0)
{
    s32 temp_v0;
    s32 temp;
    switch (arg0->unk70_10)
    {
    case 1:
        break;
    case 2:
        if (func_80101DDC(arg0) != 0)
        {
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        temp_v0 = _character_findCharOfTransform(*(s32*)&arg0->unk50);
        temp = temp_v0 + 1 == 0;
        if (!(arg0->unk64_20) && (temp == 0))
        {
            if (timer_reachedZero(&arg0->unk54) != 0)
            {
                func_800F7F98(temp_v0, 0);
                flag_setValueTrue((enum flag_e)arg0->actorData[7]);
                arg0->unk64_20 = 1;
                if (arg0->actorData[6] != 0)
                {
                    func_80103110(arg0, 0U);
                }
                event_sendToActor(arg0, 7, 0);
            }
        }
        else if (!arg0->unk6C_0 || temp != 0)
        {
            if (timer_reachedZero_dupe(&arg0->unk58) != 0)
            {
                _gcaudiolist_entrypoint_0(0U);
                func_80102424(arg0, 4);
                arg0->unk64_20 = 0;
                arg0->unk54 = 0.375f;
            }
        }
        else
        {
            arg0->unk58 = 0.15f;
        }
        break;
    case 4:
        if (func_80101DDC(arg0) != 0)
        {
            func_80103110(arg0, 0U);
            func_80102424(arg0, 1);
            flag_setValueFalse((enum flag_e)arg0->actorData[7]);
            (s32)arg0->unk50 = 0;
            event_sendToActor(arg0, 8, 0);
        }
        break;
    }
    arg0->unk6C_0 = 0;
}

s32 chswitch_entrypoint_7(Actor* arg0, enum flag_e arg1)
{
    s32 temp_v0;

    temp_v0 = flag_getValue(arg1);
    arg0->actorData[7] = arg1;
    if (temp_v0 != 0)
    {
        arg0->unk54 = 0.0f;
        func_80102424(arg0, 3);
    }
    else
    {
        arg0->unk54 = 0.375f;
        func_80102424(arg0, 1);
    }
    arg0->actorData[5] = -1U;
    (s32)arg0->unk50 = 0;
    arg0->actorData[6] = 0;

    func_80102E08(arg0);
    return temp_v0;
}

void chswitch_entrypoint_8(Actor* arg0, s32 arg1)
{
    arg0->actorData[5] = arg1;
}

void chswitch_entrypoint_9(Actor* arg0)
{
    arg0->actorData[6] = 1;
}

void func_80800694_chswitch(Actor* this)
{
    f32 position[3];
    s32 chr;
    s32 pad;

    if (flag_getValue(this->actorData[7]))
    {
        chr = _plsu_entrypoint_0(position, this->position);
        func_80103110(this, this->actorData[6] == 0);
        if (this->unk6C_0 == 0)
        {
            func_80102424(this, 3);
            if (this->actorData[6] == 0 && chr != -1)
            {
                this->unk64_20 = TRUE;
                (s32)this->unk50 = character_getTransform(chr);
                this->unk6C_0 = 1;
            }
        }
        else
        {
            (s32)this->unk50 = character_getTransform(chr);
        }
    }
}

s32 chswitch_entrypoint_10(Actor *actor, s32 msg, s32 arg)
{
    f32 unk_0[4];
    s32 other_on_pad;
    s32 unk_1;
    s32 i;

    switch (msg) {
        case 0x29:
            return func_8080093C_chswitch(actor);
        case 0x32:
            *(s32 *) &actor->unk50 = character_getTransform(arg);
            actor->unk58 = 0.15f;
            _gcaudiolist_entrypoint_0(0);
            actor->unk54 = 0.375f;
            func_80102424(actor, 2);
            func_80103110(actor, 1);
            func_800F7F98(arg, 1);
            break;
        case 0x91:
            unk_1 = func_800F55FC(arg) & 0x08000000;
            actor->unk6C_0 = flag_getValue(0x9D4);
            *(s32 *) &actor->unk50 = character_getTransform(arg);
            if (!unk_1 && actor->unk70_10 == 1 &&
                character_includedInTransformMask(arg, actor->actorData[5]) && flag_getValue(0x9D4)) {
                if (character_getActiveIndex() == arg) {
                    other_on_pad = 0;
                    for (i = 0; i != 8; i++) {
                        if (func_800F6438(i) && i != arg &&
                            character_isStable(i) && func_800F55D0(i) == actor->unk0) {
                            other_on_pad = 1;
                            break;
                        }
                    }
                    if (!other_on_pad) {
                        func_800F7874(arg, actor->unk0, actor->position);
                    }
                }
            }
            return 1;
        case 0x95:
            func_80800694_chswitch(actor);
            return 1;
        default:
            return 0;
    }
    return 1;
}

s32 func_8080093C_chswitch(Actor* this)
{
    s32 sp24;

    if (func_800CB854(&sp24) == 1) {
        func_80100120(this);
        if (!this->unk64_17 && flag_getValue(this->actorData[7])) {
            func_80102424(this, 3);
            func_80102204(this);
            this->unk64_20 = TRUE;
            this->unk6C_0 = 1;
        }
    }
    return TRUE;
}

void chswitch_entrypoint_11(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 2:
        if (func_80101DDC(arg0) != 0)
        {
            flag_setValueTrue((enum flag_e)arg0->actorData[7]);
            func_80102424(arg0, 3);
            func_800F7F98(arg0->actorData[4], 0);
            event_sendToActor(arg0, 7, 0);
            return;
        }
    case 1:
        return;
    case 3:
        if (flag_getValue((enum flag_e)arg0->actorData[5]) != 0)
        {
            flag_setValueFalse((enum flag_e)arg0->actorData[5]);
            _gcaudiolist_entrypoint_0(0);
            func_80102424(arg0, 4);
            return;
        }
        break;
    case 4:
        if (func_80101DDC(arg0) != 0)
        {
            flag_setValueFalse((enum flag_e)arg0->actorData[7]);
            func_80102424(arg0, 1);
            event_sendToActor(arg0, 8, 0);
        }
        break;
    }
}

void chswitch_entrypoint_12(Actor* arg0, enum flag_e arg1, enum flag_e arg2)
{
    s32 temp_v0;
    s32 var_a1;

    temp_v0 = flag_getValue(arg1);
    arg0->actorData[7] = arg1;
    arg0->actorData[5] = arg2;
    if (arg2 != -1)
    {
        flag_setValueFalse(arg2);
    }
    if (temp_v0 != 0)
    {
        var_a1 = 3;
    }
    else
    {
        var_a1 = 1;
    }
    func_80102424(arg0, var_a1);
    func_80102E08(arg0);
}

void chswitch_entrypoint_13(Actor* arg0)
{
    f32 sp24;
    f32 temp_f0;
    f32 temp_f0_2;

    sp24 = time_getDelta();
    switch (arg0->unk70_10)
    {
    case 1:
        if (arg0->unk64_20)
        {
            _gcaudiolist_entrypoint_0(0U);
            func_80102424(arg0, 2);
        }
        temp_f0 = arg0->unk58;
        if (temp_f0 <= 0.0f)
        {
            func_80103110(arg0, 0U);
            return;
        }
        arg0->unk58 = temp_f0 - sp24;
        return;
    case 2:
        if (func_80101E14(arg0, 0.5f) != 0)
        {
            func_80102424(arg0, 3);
            func_80101EE4(arg0, 0.5f);
            if (func_800F6CC8(character_getActiveIndex()) == 0)
            {
                flag_setValueTrue((enum flag_e)arg0->actorData[7]);
                event_sendToActor(arg0, 7, 0);
                return;
            }
        }
        return;
    case 3:
        if (!(arg0->unk64_20))
        {
            _gcaudiolist_entrypoint_0(0U);
            func_80102424(arg0, 4);
        }
        temp_f0_2 = arg0->unk58;
        if (temp_f0_2 <= 0.0f)
        {
            func_80103110(arg0, 0U);
            return;
        }
        arg0->unk58 = temp_f0_2 - sp24;
        return;
    case 4:
        if (func_80101DDC(arg0) != 0)
        {
            flag_setValueFalse((enum flag_e)arg0->actorData[7]);
            func_80102424(arg0, 1);
            event_sendToActor(arg0, 8, 0);
        }
        break;
    }
}

s32 chswitch_entrypoint_14(Actor* arg0, enum flag_e arg1)
{
    s32 temp_v0;

    temp_v0 = flag_getValue(arg1);
    arg0->actorData[7] = arg1;
    if (temp_v0 != 0)
    {
        func_80102424(arg0, 3);
        func_80101EE4(arg0, 0.5f);
    }
    else
    {
        func_80102424(arg0, 1);
    }
    arg0->unk64_20 = temp_v0;
    func_80103110(arg0, 0U);
    return temp_v0;
}
