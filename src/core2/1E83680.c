#include "core2/1E83680.h"
#include "core2/anim/animcache.h"
#include "core2/gameloop.h"
#include "core2/particle/particleemittermanager.h"
#include "core2/propModelList.h"
#include "core2/assetcache.h"
#include "core2/asset.h"
#include "core2/actor_array.h"
#include "core2/vtxcache.h"
#include "overlays.h"

// func_800A9D90
s32 heap_freeCaches(s32 size) 
{
    if (has_free_block_after(size) == 0) {
        func_8008160C(2);
    }
    if (has_free_block_after(size) == 0) {
        func_800BFCC4(2);
        func_800D6E54(2);
    }
    if (has_free_block_after(size) == 0) {
        animCache_flushStale();
    }
    if (has_free_block_after(size) == 0) {
        func_800FFD10(2);
    }
    if (has_free_block_after(size) == 0) {
        func_80100670();
    }
    if (has_free_block_after(size) != 0) {
        return 1;
    }
    // Waits for the RCP and freezes the frame first, since the next round may free data being drawn?
    func_800D58CC();
    game_skipFrameSubmit();
    if (has_free_block_after(size) == 0) {
        func_800BFCC4(3);
        func_800D6E54(3);
    }
    if (has_free_block_after(size) == 0) {
        func_800FFD10(2);
    }
    if (has_free_block_after(size) == 0) {
        pem_freeEmitters();
    }
    if (has_free_block_after(size) != 0) {
        return 1;
    }
    return 0;
}
