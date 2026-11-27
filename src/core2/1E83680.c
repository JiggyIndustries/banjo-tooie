#include "core2/1E83680.h"
#include "core2/1E64F00.h"
#include "core2/1E80A70.h"
#include "core2/1E8EFC0.h"
#include "core2/1E993C0.h"
#include "core2/1EAED30.h"
#include "core2/1EAF950.h"
#include "core2/1ED8C80.h"
#include "core2/1ED9D70.h"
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
