#include "gl/savegame.h"

extern SaveGameState D_80127614;

extern s8 D_80127618[];
// D_80127614 layout: cached slot images, logical file -> physical slot map
// (3 files plus the spare slot), cache-enabled flag.
typedef struct {
    s32 pad_0;
    void *buffers[3];
    s32 slot_map;
    u8 enabled;
} SaveGameBuffers_glsavegame_entrypoint_1;
typedef struct {
    void *buffers[3];
    s32 slot_map;
    u8 enabled;
} SaveGameBuffers_glsavegame_entrypoint_9;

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
    u32 used[4];
    s32 ret;
    s32 buf;
    D_80127618[0x12] = -1;
    D_80127618[0xF] = -1;
    used[3] = 0;
    for (slot = 0; slot < 3; slot++) {
        D_80127618[slot + 0xC] = -1;
        used[slot] = 0;
        ((s32 *) D_80127618)[slot] = func_80800000_glsavegame();
        _glgamedata_entrypoint_6(((s32 *) D_80127618)[slot]);
    }
    buf = func_80800000_glsavegame();
    for (slot = 0; slot != 4; slot++) {
        ret = func_80800020_glsavegame(slot, buf);
        if (!ret) {
            file = func_808000CC_glsavegame(buf);
            if (D_80127618[file + 0xC] == -1) {
                D_80127618[file + 0xC] = slot;
                used[slot] = 1;
                aligned4_memcpy(((s32 *) D_80127618)[file], buf, 0x1C0);
            } else {
                ret = 2;
            }
        }
        if (ret) {
            D_80127618[0xF] = slot;
        }
    }
    heap_free(buf);
    used[D_80127618[0xF]] = 1;
    for (file = 0; file < 3; file++) {
        for (slot = 0; slot < 4 && D_80127618[file + 0xC] == -1; slot++) {
            if (!used[slot]) {
                used[slot] = 1;
                D_80127618[file + 0xC] = slot;
            }
        }
    }
    D_80127618[0x10] = 1;
    D_80127618[0x11] = 1;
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
    void **p;
    void **end;

    for (p = (*(SaveGameBuffers_glsavegame_entrypoint_1 *) ((u8 *)&D_80127614)).buffers,
        end = (*(SaveGameBuffers_glsavegame_entrypoint_1 *) ((u8 *)&D_80127614)).buffers + 3;
         p != end; p++) {
        if (*p != NULL) {
            heap_free(*p);
            *p = NULL;
        }
    }
    (*(SaveGameBuffers_glsavegame_entrypoint_1 *) ((u8 *)&D_80127614)).enabled = 0;
}

s32 glsavegame_entrypoint_2(s32 file)
{
    return D_80127614.buffers[file][0] != 0;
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
    return D_80127614.buffers[file];
}

s32 glsavegame_entrypoint_5() 
{
    return 0x1;
}

void glsavegame_entrypoint_6(s8* arg0)
{
    *arg0 = D_80127614.unk16 + 1;
}

void func_808004B8_glsavegame(s32 file)
{
    D_80127614.unk16 = file;
}

void func_808004C4_glsavegame(void)
{
    D_80127614.unk16 = -1;
}

// Saves the current game to a file: writes the spare slot, erases the old slot,
// then swaps them in the map so a crash never loses the old copy.
s32 glsavegame_entrypoint_7(s32 file)
{
    s32 ret;
    s32 old_slot;
    s32 spare;
    void *buf;
    buf = func_80800000_glsavegame();

    old_slot = ((s8 *) D_80127618 + file)[0xC];
    spare = ((s8 *) D_80127618)[0xF];
    func_808004B8_glsavegame(file);
    _glgamedata_entrypoint_1(buf);
    func_808004C4_glsavegame();
    ret = func_808002E0_glsavegame(spare, buf);
    if (!ret)
        ret = func_8080036C_glsavegame(old_slot);
    if (!ret) {
        ((s8 *) D_80127618 + file)[0xC] = spare;
        ((s8 *) ((u8 *)&D_80127614))[0x13] = old_slot;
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
    slot = D_80127614.slot[file];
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
        ((s8 *) (*(SaveGameBuffers_glsavegame_entrypoint_9 *) D_80127618).buffers)[file + 12];
    spare = ((s8 *) (*(SaveGameBuffers_glsavegame_entrypoint_9 *) D_80127618).buffers)[15];
    ret = func_8080036C_glsavegame(old_slot);
    if (ret == 0) {
        ((s8 *) (*(SaveGameBuffers_glsavegame_entrypoint_9 *) D_80127618).buffers)[file + 12] =
            spare;
        ((s8 *) (*(SaveGameBuffers_glsavegame_entrypoint_9 *) D_80127618).buffers)[15] = old_slot;
        if ((*(SaveGameBuffers_glsavegame_entrypoint_9 *) D_80127618).enabled)
            _glgamedata_entrypoint_6(
                (*(SaveGameBuffers_glsavegame_entrypoint_9 *) D_80127618).buffers[file]);
    }
    return ret;
}

// Copies file src over file dst via the spare slot.
s32 glsavegame_entrypoint_10(s32 dst, s32 src)
{
    s32 buf;
    s32 ret;
    s32 dst_old;
    s32 spare;
    s8 *dst_base;
    buf = func_80800000_glsavegame();
    ret = D_80127618[src + 0xC];
    dst_base = D_80127618 + dst;
    dst_old = dst_base[0xC];
    spare = D_80127618[0xF];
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
        dst_base[0xC] = spare;
        D_80127618[0xF] = dst_old;
        if (*(u8 *) &D_80127618[0x10] != 0) {
            aligned4_memcpy(((s32 *) D_80127618)[dst], ((s32 *) D_80127618)[src], 0x1C0);
        }
    }
    heap_free(buf);
    return ret;
}
