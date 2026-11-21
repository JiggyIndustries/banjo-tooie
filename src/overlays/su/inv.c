// Spend-item helper for player moves (eggs, feathers, ...): subtracts the amount if the player
// has enough, otherwise gives feedback and fails.
#include "su/inv.h"

// Spends amount_to_remove of item_type and sets the success state; otherwise plays the
// "not enough" jingle, flashes the counter and sets the failure state (-1 = leave unchanged).
void suinv_entrypoint_0(s32 *state, s32 failure, s32 success, s32 item_type, s32 amount_to_remove)
{
    // Not enough of the item (negative count or amount too large)
    if ((inventory_hasZeroItems(item_type) != 0) || ((inventory_getValue(item_type) - amount_to_remove) < 0)) {
        inventory_showValue(item_type);
        func_800FC63C(0xF, 0x55F0);
        if (failure != -1) {
            *state = failure;
        }
    } else {
        if (amount_to_remove != 0) {
            inventory_addValue(item_type, -amount_to_remove);
        }
        if (success != -1) {
            *state = success;
        }
    }
}
