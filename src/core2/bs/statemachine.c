#include "core2/bs/statemachine.h"

// func_8009E5C0
s32 bs_getStructSize(void) 
{
    return sizeof(BanjoState);
}


void bs_setState(PlayerState *self, BanjoStateId nextState) {
    if (nextState != BS_STATE_0_INVALID) {
        self->state->next = nextState;
        if (bs_getStateEndFunc(self, self->state->current) != NULL) {
            bs_getStateEndFunc(self, self->state->current)(self);
        }
        self->state->previous = self->state->current;
        self->state->current = self->state->next;
        self->state->next = 0;
        if (bs_getStateInitFunc(self, self->state->current) != NULL) {
            bs_getStateInitFunc(self, self->state->current)(self);
        }
    }
}

// func_8009E674
s32 bs_currentStateHasFlag(PlayerState* arg0, s32 arg1) {
	return bs_stateHasFlag(arg0, arg0->state->current, arg1);
}

// func_8009E69C
s32 bs_nextStateHasFlag(PlayerState* arg0, s32 arg1) {
	return bs_stateHasFlag(arg0, arg0->state->next, arg1);
}

// func_8009E6C4
s32 bs_previousStateHasFlag(PlayerState* arg0, s32 arg1) {
	return bs_stateHasFlag(arg0, arg0->state->previous, arg1);
}

// func_8009E6EC
s16 bs_getInterruptType(PlayerState *self) {
    return self->state->interrupt;
}

BanjoStateId bs_getCurrentState(PlayerState *self) {
    return self->state->current;
}

BanjoStateId bs_getNextState(PlayerState *self) {
    return self->state->next;
}

BanjoStateId bs_getPreviousState(PlayerState *self) {
    return self->state->previous;
}

// func_8009E71C
s32 bs_matchesCurrentStateType(PlayerState* arg0, BanjoStateType arg1) {
	return bs_getStateType(arg0, arg0->state->current) == arg1;
}

// func_8009E74C
s32 bs_matchesNextStateType(PlayerState* arg0, BanjoStateType arg1) {
	return bs_getStateType(arg0, arg0->state->next) == arg1;
}

// func_8009E77C
s32 bs_matchesPreviousStateType(PlayerState* arg0, BanjoStateType arg1) {
	return bs_getStateType(arg0, arg0->state->previous) == arg1;
}

// func_8009E7AC
void bs_clearState(PlayerState* self) {
    self->state->previous = BS_STATE_0_INVALID;
    self->state->current = BS_STATE_0_INVALID;
    self->state->next = BS_STATE_0_INVALID;
}

// func_8009E7C8
s32 bs_checkInterrupt(PlayerState* arg0, s32 arg1) {
	arg0->state->interrupt = (s16)arg1;
	arg0->state->interruptResponse = 1;
	if (func_8009CB44(arg0, arg0->state->current) != NULL)
	{
		func_8009CB44(arg0, arg0->state->current)(arg0);
	}
	return arg0->state->interruptResponse;
}

// func_8009E830
void bs_setInterruptResponse(PlayerState* self, s32 arg1) {
    self->state->interruptResponse = arg1;
}

// func_8009E83C
void bs_stateUpdate(PlayerState* arg0)
{
	void (*temp_v0)(PlayerState*);

	temp_v0 = bs_getStateUpdateFunc(arg0, arg0->state->current);
	if (temp_v0 != NULL)
	{
		temp_v0(arg0);
	}
}
