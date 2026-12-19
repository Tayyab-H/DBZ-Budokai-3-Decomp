#include "m2c_prelude.h"

M2C_UNK retire_tcb_records_by_masks();
extern s32 D_004704D4;

void retire_tcb_records_for_callback_slot(s32 arg0) {
    u8 *temp_a1;

    temp_a1 = (unsigned char *) (D_004704D4 + (arg0 * 0x5C));
    if (M2C_FIELD(temp_a1, s32 *, 0xC) != 0) {
        retire_tcb_records_by_masks(M2C_FIELD(temp_a1, s32 *, 0x14), M2C_FIELD(temp_a1, s32 *, 0x18), 1);
    }
}
