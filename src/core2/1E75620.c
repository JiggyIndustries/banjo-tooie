#include "core2/1E75620.h"

s32 func_8009BD30(void) 
{
    return 0x1;
}

void func_8009BD38(PlayerState* self, s32 arg1)
{
    *self->unkD4 = arg1;
}

s32 func_8009BD44(PlayerState* self)
{
    return *self->unkD4;
}

void func_8009BD50(PlayerState* self)
{
    *self->unkD4 = 0;
    func_8009BD38(self, 1);
    bastatetimer_clear(self, BA_STATE_TIMER_ID_4_UNKNOWN);
}

void func_8009BD88(PlayerState* self)
{
    func_8009BDAC(self, 0.6f);
}

void func_8009BDAC(PlayerState* self, f32 arg1)
{
    bastatetimer_set(self, BA_STATE_TIMER_ID_4_UNKNOWN, arg1);
    func_8009BD38(self, 3);
}

void func_8009BDE4(PlayerState* self)
{
    if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_4_UNKNOWN)) {
        func_8009BD38(self, 1);
    }
}
