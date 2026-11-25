#include "gl/savegame.h"

// Cached slot images, logical file -> physical slot map (3 files plus the spare slot),
// cache-enabled flag. SaveGameState without its first member, which is the pointer of su/quiz.
typedef struct {
    /* 0x00 */ u8 *buffers[3];
    /* 0x0C */ s8 slot[3];
    /* 0x0F */ s8 spare;
    /* 0x10 */ u8 enabled;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ s8 unk12;
} SaveGameSlots;

extern SaveGameSlots D_80127618;

void* func_80800000_glsavegame(void)
{
    return heap_alloc(0x1C0);
}

s32 func_80800020_glsavegame(s32 slot, u8* buffer)
{
    s32 tries = 3;
    s32 ret;

    do {
        ret = _glgamestore_entrypoint_0(slot, buffer);
        if (ret == 0) {
            break;
        }
    } while (--tries != 0);
    if (ret == 0 && _glgamedata_entrypoint_5(buffer) == 2) {
        ret = 3;
    }
    if (ret == 0 && !_glgamedata_entrypoint_4(buffer)) {
        ret = 3;
    }
    if (ret != 0) {
        _glgamedata_entrypoint_6(buffer);
    }
    return ret;
}

s32 func_808000CC_glsavegame(u8* buffer)
{
    s32 offset;
    u32 size;

    if (_glgamedata_entrypoint_3(buffer, 2, &offset, &size)) {
        return buffer[offset] - 1;
    }
    return -1;
}

// Scans the four physical slots, caches each valid image under its file and
// builds the file -> slot map. The slot that fails to load becomes the spare.
s32 glsavegame_entrypoint_0(void)
{
    s32 slot;
    s32 file;
    s32 used[4];
    s32 ret;
    u8 *buf;
    D_80127618.unk12 = -1;
    D_80127618.spare = -1;
    used[3] = 0;
    for (slot = 0; slot < 3; slot++) {
        D_80127618.slot[slot] = -1;
        used[slot] = 0;
        D_80127618.buffers[slot] = func_80800000_glsavegame();
        _glgamedata_entrypoint_6(D_80127618.buffers[slot]);
    }
    buf = func_80800000_glsavegame();
    for (slot = 0; slot != 4; slot++) {
        ret = func_80800020_glsavegame(slot, buf);
        if (!ret) {
            file = func_808000CC_glsavegame(buf);
            if (D_80127618.slot[file] == -1) {
                D_80127618.slot[file] = slot;
                used[slot] = 1;
                aligned4_memcpy(D_80127618.buffers[file], buf, 0x1C0);
            } else {
                ret = 2;
            }
        }
        if (ret) {
            D_80127618.spare = slot;
        }
    }
    heap_free(buf);
    used[D_80127618.spare] = 1;
    for (file = 0; file < 3; file++) {
        for (slot = 0; slot < 4 && D_80127618.slot[file] == -1; slot++) {
            if (!used[slot]) {
                used[slot] = 1;
                D_80127618.slot[file] = slot;
            }
        }
    }
    D_80127618.enabled = 1;
    D_80127618.unk11 = 1;
}

s32 func_808002E0_glsavegame(s32 slot, u8* buffer)
{
    s32 tries = 3;
    u8* tmp = func_80800000_glsavegame();
    s32 ret;

    do {
        ret = _glgamestore_entrypoint_2(slot, buffer);
        if (ret == 0) {
            func_80800020_glsavegame(slot, tmp);
        }
    } while (ret != 0 && --tries != 0);
    heap_free(tmp);
    return ret;
}

s32 func_8080036C_glsavegame(s32 slot)
{
    s32 tries = 3;
    s32 ret;

    do {
        ret = _glgamestore_entrypoint_4(slot);
        if (ret == 0) {
            break;
        }
    } while (--tries != 0);
    return ret;
}

// Frees the cached slot images.
void glsavegame_entrypoint_1(void)
{
    u8 **p;
    u8 **end;

    for (p = D_80127618.buffers,
        end = D_80127618.buffers + 3;
         p != end; p++) {
        if (*p != NULL) {
            heap_free(*p);
            *p = NULL;
        }
    }
    D_80127618.enabled = 0;
}

s32 glsavegame_entrypoint_2(s32 file)
{
    return D_80127618.buffers[file][0] != 0;
}

s32 glsavegame_entrypoint_3(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (glsavegame_entrypoint_2(i)) {
            return TRUE;
        }
    }
    return FALSE;
}

u8* glsavegame_entrypoint_4(s32 file)
{
    return D_80127618.buffers[file];
}

s32 glsavegame_entrypoint_5() 
{
    return 0x1;
}

void glsavegame_entrypoint_6(s8* arg0)
{
    *arg0 = D_80127618.unk12 + 1;
}

void func_808004B8_glsavegame(s32 file)
{
    D_80127618.unk12 = file;
}

void func_808004C4_glsavegame(void)
{
    D_80127618.unk12 = -1;
}

// Saves the current game to a file: writes the spare slot, erases the old slot,
// then swaps them in the map so a crash never loses the old copy.
s32 glsavegame_entrypoint_7(s32 file)
{
    s32 ret;
    s32 old_slot;
    s32 spare;
    u8 *buf;
    buf = func_80800000_glsavegame();

    old_slot = D_80127618.slot[file];
    spare = D_80127618.spare;
    func_808004B8_glsavegame(file);
    _glgamedata_entrypoint_1(buf);
    func_808004C4_glsavegame();
    ret = func_808002E0_glsavegame(spare, buf);
    if (!ret)
        ret = func_8080036C_glsavegame(old_slot);
    if (!ret) {
        D_80127618.slot[file] = spare;
        D_80127618.spare = old_slot;
    }
    heap_free(buf);
    return ret;
}

s32 glsavegame_entrypoint_8(s32 file)
{
    s32 ret;
    s32 slot;
    u8* buffer;

    buffer = func_80800000_glsavegame();
    slot = D_80127618.slot[file];
    ret = func_80800020_glsavegame(slot, buffer);
    if (ret == 0) {
        _glgamedata_entrypoint_2(buffer);
    }
    heap_free(buffer);
    return ret;
}

// Erases a file: erases its slot, which becomes the spare, and clears the cache.
int glsavegame_entrypoint_9(s32 file)
{
    int ret;
    s32 old_slot;
    s32 spare;

    old_slot =
        D_80127618.slot[file];
    spare = D_80127618.spare;
    ret = func_8080036C_glsavegame(old_slot);
    if (ret == 0) {
        D_80127618.slot[file] =
            spare;
        D_80127618.spare = old_slot;
        if (D_80127618.enabled)
            _glgamedata_entrypoint_6(
                D_80127618.buffers[file]);
    }
    return ret;
}

// Copies file src over file dst via the spare slot.
s32 glsavegame_entrypoint_10(s32 dst, s32 src)
{
    u8 *buf;
    s32 ret;
    s32 dst_old;
    s32 spare;
    s8 *dst_slot;
    buf = func_80800000_glsavegame();
    ret = D_80127618.slot[src];
    dst_slot = &D_80127618.slot[dst];
    dst_old = *dst_slot;
    spare = D_80127618.spare;
    ret = func_80800020_glsavegame(ret, buf);
    _glgamedata_entrypoint_2(buf);
    func_808004B8_glsavegame(dst);
    _glgamedata_entrypoint_1(buf);
    func_808004C4_glsavegame();
    if (ret == 0) {
        ret = func_808002E0_glsavegame(spare, buf);
    }
    if (ret == 0) {
        ret = func_8080036C_glsavegame(dst_old);
    }
    if (ret == 0) {
        *dst_slot = spare;
        D_80127618.spare = dst_old;
        if (D_80127618.enabled != 0) {
            aligned4_memcpy(D_80127618.buffers[dst], D_80127618.buffers[src], 0x1C0);
        }
    }
    heap_free(buf);
    return ret;
}
