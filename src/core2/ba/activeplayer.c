#include "ba/activeplayer.h"

void func_8008F8B0(void)
{
    func_800F497C(character_getActiveIndex());
}

void func_8008F8D8(s32 arg0)
{
    func_800F49A8(character_getActiveIndex(),arg0);
}

void func_8008F904(s32 (*arg0)(),ActorMarker *arg1)
{
    func_800F49D4(character_getActiveIndex(),arg0,arg1);
}

void func_8008F938(s32 arg0)
{
    func_800F4A00(character_getActiveIndex(),arg0);
}

void func_8008F964(f32* arg0)
{
    func_800F4A2C(character_getActiveIndex(),arg0);
}

void func_8008F990(void *arg0,f32 arg1)
{
    func_800F4A58(character_getActiveIndex(),arg0,arg1);
}

void func_8008F9C4(f32 *arg0,f32 arg1)
{
    func_800F4A8C(character_getActiveIndex(),arg0,arg1);
}

void func_8008F9F8(f32* arg0,f32 arg1)
{
    func_800F4AC0(character_getActiveIndex(),arg0,arg1);
}

s32 func_8008FA2C(s32 arg0,s32 arg1)
{
    return func_800F4B8C(character_getActiveIndex(),arg0,arg1);
}

s32 func_8008FA60(s32 arg0,s32 arg1)
{
    return func_800F4BB8(character_getActiveIndex(),arg0,arg1);
}

void func_8008FA94(f32 arg0[3], f32 arg1[3])
{
    func_800F4D18(character_getActiveIndex(),arg0,arg1);
}

void func_8008FAC8(f32 arg0[3], f32 arg1, f32 arg2, f32 arg3)
{
    func_800F4D74(character_getActiveIndex(), arg0, arg1, arg2, arg3);
}

s32 func_8008FB10(f32* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    return func_800F4EC8(character_getActiveIndex(), arg0, arg1, arg2, arg3);
}

s32 func_8008FB58(f32* arg0, f32 arg1, f32 arg2)
{
    return func_800F4F34(character_getActiveIndex(), arg0, arg1, arg2);
}

void activePlayer_affectCurrentHealth(s32 arg0)
{
    character_affectCurrentHealth(character_getActiveIndex(),arg0);
}

// func_8008FBC0
void activePlayer_decrementCurrentHealth(void)
{
    activePlayer_affectCurrentHealth(-1);
}

void func_8008FBE0(u32 arg0)
{
    func_800A1624(arg0);
}

s32 activePlayer_getCurrentHealth(void)
{
    return character_getCurrentHealth(character_getActiveIndex());
}

s32 activePlayer_getMaxHealth(void)
{
    return character_getMaxHealth(character_getActiveIndex());
}

void activePlayer_incrementCurrentHealth(void)
{
    activePlayer_affectCurrentHealth(0x1);
}

void func_8008FC70(s32 arg0)
{
    func_800F81A8(character_getActiveIndex(),arg0);
}

void func_8008FC9C(s32 arg0)
{
    func_800F521C(character_getActiveIndex(),arg0);
}

s32 func_8008FCC8(ActorMarker *arg0)
{
    return func_800F52B8(character_getActiveIndex(),arg0);
}

s32 func_8008FCF4(ActorMarker *arg0)
{
    return func_800F52E4(character_getActiveIndex(),arg0);
}

AnimCtrl* func_8008FD20(void)
{
    return func_800F5378(character_getActiveIndex());
}

//Get Transformation state of active character
TransformationId activePlayer_getTransformation(void)
{
    return character_getTransform(character_getActiveIndex());
}

//Return the bit mask for the Allow transformation value for the active character
s32 activePlayer_getTransformationBit(void)
{
    return character_getTransformBit(character_getActiveIndex());
}

void activePlayer_statetimer_get(s32 arg0)
{
    character_statetimer_get(character_getActiveIndex(),arg0);
}

s32 activePlayer_getFloorProperties(void)
{
    return character_getFloorProperties(character_getActiveIndex());
}

// func_8008FDEC
ActorMarker* activePlayer_getHeldMarker(void)
{
    return character_getHeldMarker(character_getActiveIndex());
}

// func_8008FE14
s32 activePlayer_getHeldProp(void)
{
    return character_getHeldProp(character_getActiveIndex());
}

f32 func_8008FE3C(f32 *arg0)
{
    return func_800F57F0(character_getActiveIndex(),arg0);
}

void activePlayer_getCoords(f32* arg0)
{
    character_getCoords(character_getActiveIndex(),arg0);
}

void func_8008FE94(s32 arg0,f32* arg1)
{
    func_800F5A2C(character_getActiveIndex(),arg0,arg1);
}

void func_8008FEC8(void)
{
    func_800F58A0(character_getActiveIndex());
}

f32 func_8008FEF0(void)
{
    return func_800F5AE0(character_getActiveIndex());
}

s32 func_8008FF18(void)
{
    return func_800F5B0C(character_getActiveIndex());
}

// func_8008FF40
void activePlayer_getRotation(f32* arg0)
{
    character_getRotation(character_getActiveIndex(),arg0);
}

// Returns the active character's movement group (player_movementGroup).
s32 func_8008FF6C(void)
{
    return func_800F5C94(character_getActiveIndex());
}

s32 func_8008FF94(void)
{
    return func_800F5D18(character_getActiveIndex());
}

void activePlayer_get_velocity_vec3f(f32* arg0)
{
    character_get_velocity_vec3f(character_getActiveIndex(),arg0);
}

Unk8010FB34 *func_8008FFE8(void)
{
    return character_getCamera(character_getActiveIndex());
}

f32 activePlayer_getYaw(void)
{
    return character_getYaw(character_getActiveIndex());
}

void func_80090038(Prop *arg0, ActorMarker* arg1)
{
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, arg0->position);
    func_800F7CF4(arg1->unk18_5, 0x58, sp1C);
}

s32 func_80090080(void)
{
    return func_800F5FA8(character_getActiveIndex());
}

void func_800900A8(void)
{
    func_800F6018(character_getActiveIndex());
}

void func_800900D0(PropId arg0)
{
    func_800F63B4(character_getActiveIndex(),arg0);
}

// func_800900FC
void activePlayer_getInventByProp(PropId arg0)
{
    character_getInventByProp(character_getActiveIndex(),arg0);
}

// activePlayer_exists?
s32 func_80090128(void)
{
    return func_800F6438(character_getActiveIndex());
}

s32 func_80090150(void)
{
    return func_800F6478(character_getActiveIndex());
}

s32 activePlayer_includedInTransformMask(s32 arg0)
{
    return character_includedInTransformMask(character_getActiveIndex(),arg0);
}

void func_800901A4(void)
{
    func_800F6634(character_getActiveIndex());
}

s32 func_800901CC(f32* arg0,f32 arg1)
{
    return func_800F66BC(character_getActiveIndex(),arg0,arg1);
}

s32 func_80090200(void)
{
	return character_getCount();
}

void func_80090220(void)
{
    func_800F6C1C(character_getActiveIndex());
}

s32 activePlayer_isStable(void)
{
    return character_isStable(character_getActiveIndex());
}

s32 func_80090270(void)
{
    return func_800F6CC8(character_getActiveIndex());
}

s32 func_80090298(void)
{
    return func_8008FF18() != 0;
}

void func_800902BC(void)
{
    func_800F70EC(character_getActiveIndex());
}

s32 func_800902E4(f32* arg0, f32 arg1, PropId arg2, Actor** arg3)
{
    return func_800F7200(character_getActiveIndex(), arg0, arg1, arg2, arg3);
}

void func_8009032C(s32 arg0)
{
    func_800F739C(character_getActiveIndex(),arg0);
}

void func_80090358(f32* arg0, f32 arg1, void* arg2, ActorMarker *arg3)
{
    func_8008F8B0();
    func_8008F904(arg2, arg3);
    func_8008F9C4(arg0, arg1);
}

void func_8009039C(s32 arg0,f32 *arg1)
{
    func_800F7700(character_getActiveIndex(),arg0,arg1);
}

s32 func_800903D0(f32 arg0[3])
{
    return func_800903F8(arg0, 840.0f, -1500.0f);
}

s32 func_800903F8(f32* arg0, f32 arg1, f32 arg2)
{
    return func_800F7844(character_getActiveIndex(), arg0, arg1, arg2);
}

void func_80090434(s32 arg0)
{
    func_800F796C(character_getActiveIndex(),arg0);
}

void func_80090460(s32 arg0,ActorMarker *arg1)
{
    func_800F79DC(character_getActiveIndex(),arg0,arg1);
}

void func_80090494(s32 arg0, f32 arg1[3])
{
    func_800F7A2C(character_getActiveIndex(),arg0,arg1);
}

void func_800904C8(s32 arg0)
{
    func_800F7B9C(character_getActiveIndex(),arg0);
}

void func_800904F4(s32 arg0, ActorMarker* arg1)
{
    func_800F7BC8(character_getActiveIndex(),arg0,arg1);
}

void func_80090528(s32 arg0,f32 arg1)
{
    func_800F7C0C(character_getActiveIndex(),arg0,arg1);
}

s32 func_8009055C(s32 arg0,s32 arg1)
{
    return func_800F7C58(character_getActiveIndex(),arg0,arg1);
}

void func_80090590(s32 arg0,f32* arg1)
{
    func_800F7CF4(character_getActiveIndex(),arg0,arg1);
}

s32 func_800905C4(ActorMarker *arg0,s32 arg1)
{
    return func_800F7DE8(character_getActiveIndex(),arg0,arg1);
}

void func_800905F8(TransformationId arg0)
{
    func_800F7E64(character_getActiveIndex(),arg0);
}

void activePlayer_statetimer_set(s32 arg0, f32 arg1)
{
    character_statetimer_set(character_getActiveIndex(),arg0,arg1);
}

void func_80090658(s32 arg0)
{
    func_800F7F98(character_getActiveIndex(),arg0);
}

void func_80090684(s32 arg0)
{
    func_800F8200(character_getActiveIndex(),arg0);
}

void func_800906B0(f32 *arg0)
{
    func_800F8294(character_getActiveIndex(),arg0);
}

// func_800906DC
void activePlayer_setRotation(f32* arg0)
{
    character_setRotation(character_getActiveIndex(),arg0);
}

void func_80090708(s32 arg0)
{
    func_800F82D4(character_getActiveIndex(),arg0);
}

void func_80090734(s32 arg0,f32* arg1)
{
    func_800F8300(character_getActiveIndex(),arg0,arg1);
}

void func_80090768(void* arg0)
{
    func_800F83B8(character_getActiveIndex(),arg0);
}

void func_80090794(f32* arg0)
{
    func_800F5D9C(character_getActiveIndex(),arg0);
}

void func_800907C0(f32* arg0)
{
    func_800F8418(character_getActiveIndex(),arg0);
}

void func_800907EC(TransformationId arg0)
{
    func_800F8730(character_getActiveIndex(),arg0);
}

s32 func_80090818(void)
{
    return func_800F87A4(character_getActiveIndex());
}

void func_80090840(f32 *arg0)
{
    func_800F8804(character_getActiveIndex(),arg0);
}

void func_8009086C(s32 arg0)
{
    func_800F8150(character_getActiveIndex(), arg0);
}
