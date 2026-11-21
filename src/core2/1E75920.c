// Player position block (PlayerState+0xE4): current, previous and two-frames-ago position
// plus a pending displacement applied once per frame, with getters and setters.

#include "core2/1E75920.h"

extern void ml_vec3f_clear();
// Position block at +0xE4: position, previous, two frames ago, pending delta (+0x24).
typedef struct {
    u8 pad_0[0xE4];
    s32 pos_block;
} ActorLocal_CC_510;
typedef struct {
    ActorLocal_CC_510 local;
} Actor_8009C08C;
typedef struct {
    u8 pad_0[0xE4];
    void *pos_block;
} Actor_8009C0BC;
extern void ml_vec3f_copy();

typedef struct {
    u8 pad_0[0xE4];
    void *pos_block;
} Actor_8009C0F8;
s32 func_8009C030()
{
    return 0x30;
}

void func_8009C038(void *player)
{
    ml_vec3f_clear(*(s32 *) ((char *) player + 0xe4) + 0x24);
    ml_vec3f_clear(*(s32 *) ((char *) player + 0xe4));
    ml_vec3f_clear(*(s32 *) ((char *) player + 0xe4) + 0xc);
    ml_vec3f_clear(*(s32 *) ((char *) player + 0xe4) + 0x18);
}

void func_8009C08C(Actor_8009C08C *player)
{
    ActorLocal_CC_510 *local;
    local = &player->local;
    func_8009C21C();
    ml_vec3f_clear((void *) (local->pos_block + 0x24));
}

void func_8009C0BC(Actor_8009C0BC *player, s32 pos)
{
    ml_vec3f_copy(player->pos_block);
    ml_vec3f_copy((void *) ((char *) player->pos_block + 0xC), pos);
}

void player_setCoords(Actor_8009C0F8 *player)
{
    ml_vec3f_copy(player->pos_block);
}

// Sets the Y coordinate of the position.
int player_setCoordVertical(s32 player, f32 y)
{
    // Matching: the do-while, the temporaries and the `^ 0` are needed for the match.
    int addr;
    unsigned int offset;
    int addr_copy;
    do {
        offset = 0xE4;
        addr = (player ^ 0) + offset;
        addr_copy = addr;
        *(f32 *) (*(s32 *) addr_copy + 4) = y;
        0;
    } while (0);
}

void player_getCoords(PlayerState *player, f32 pos[3])
{
    ml_vec3f_copy(pos, *(s32 *) ((char *) player + 0xE4));
}

f32 player_getCoordVertical(PlayerState *player)
{
    return *(f32 *) (*(s32 *) ((char *) player + 0xE4) + 0x4);
}

void func_8009C15C(PlayerState *player, f32 *out)
{
    char *ptr;
    // Matching: `if (1)` and the reused temporary are needed for the match.
    if (1) {
        ptr = out;
    }
    ml_vec3f_copy(ptr,
                  ptr = (char *) *(struct ba_unknown_C0_s **) ((char *) player + 0xE4) + 12);
}

s32 func_8009C188(s32 player, s32 out)
{
    ml_vec3f_copy(out, *(s32 *) (player + 228) + 0x18);
}

// Adds dy to the Y coordinate of the position.
void func_8009C1B4(s32 player, f32 dy)
{
    f32 *pos = *(f32 **) (player + 0xE4);
    pos[1] += dy;
}

int func_8009C1CC(s32 player, s32 out)
{
    ml_vec3f_copy(out, *(s32 *) (player + 228) + 0x24);
}

void func_8009C1F8(struct Actor *player)
{
    ml_vec3f_copy((void *) ((s32) (void *) *(s32 *) ((char *) player + 0xE4) + 0x24));
}

// Shifts position -> previous -> two frames ago.
// Old-style declaration and int return so it matches the implicit declaration
// of the earlier call (no arguments; s32 is long here).
int func_8009C21C(player)
s32 *player;
{
    s32 *block_ptr;
    s32 block;
    s32 block2;
    block_ptr = &player[57];
    block = *block_ptr;
    ml_vec3f_copy(block + 0x18, block + 0xC, block);
    block2 = player[57];
    ml_vec3f_copy(block2 + 0xC, block2 ^ 0, block2);
}

// Adds the pending displacement (+0x24) to the position, then clears it.
void func_8009C25C(u8 *player)
{
    s32 block;

    block = *(s32 *) ((s8 *) player + 0xE4);
    ml_vec3f_add(block, block + 0x24);
    ml_vec3f_clear(*(s32 *) ((s8 *) player + 0xE4) + 0x24);
}
