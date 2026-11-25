#include "su/fade.h"

typedef struct {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 alpha;
} FadeFlash;

extern Vector* D_80127EF4;

void sufade_entrypoint_0(s32 alpha, s32 *color);
void sufade_entrypoint_1(GraphicsBuffers *unk_0);
s32 vector_new_3arg();

// TU-NOTE: this .bss object is defined here, ahead of its first use; IDO places .bss objects used before their definition first.
s32 B_80800160_sufade[3];

// Queues a full-screen flash: color points to r, g, b (s32 each).
void sufade_entrypoint_0(s32 alpha, s32 *color)
{
    FadeFlash *entry;
    if (D_80127EF4 == NULL) {
        D_80127EF4 = vector_new_3arg(sizeof(FadeFlash), 1, color);
    }
    entry = vector_push_back(&D_80127EF4);
    entry->r = color[0];
    entry->g = color[1];
    entry->b = color[2];
    entry->alpha = alpha;
    // Matching: empty blocks needed for the match.
    if (!D_80127EF4) {
    }
    if (0) {
    }
}

// Draws every queued flash, then clears the queue.
void sufade_entrypoint_1(GraphicsBuffers *unk_0)
{
    FadeFlash *end;
    FadeFlash *cur;

    cur = vector_begin(D_80127EF4);
    end = vector_end(D_80127EF4);
    if (cur < end) {
        do {
            B_80800160_sufade[0] = cur->r;
            B_80800160_sufade[1] = cur->g;
            B_80800160_sufade[2] = cur->b;
            func_800B99CC(unk_0, cur->alpha, B_80800160_sufade);
            cur++;
        } while (cur < end);
    }
    vector_clear(D_80127EF4);
}

void sufade_entrypoint_2(void) {
    if (D_80127EF4 != NULL) {
        vector_free(D_80127EF4);
        D_80127EF4 = NULL;
    }
}
