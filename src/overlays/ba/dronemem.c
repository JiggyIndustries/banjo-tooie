#include "ba/dronemem.h"

void badronemem_entrypoint_0(PlayerState* self, s32 size) {
    self->droneMem = heap_alloc(size);
}

void badronemem_entrypoint_1(PlayerState* self) {
    heap_free(self->droneMem);
    self->droneMem = NULL;
}

void badronemem_entrypoint_2(PlayerState *arg0) {}

void badronemem_entrypoint_3(PlayerState* self) {
    self->droneMem = NULL;
}
