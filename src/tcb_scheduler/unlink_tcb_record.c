#include "m2c_prelude.h"

extern s32 D_00470350;
extern s32 D_00470358;
extern s32 D_00470360;
extern s32 D_00470368;

void unlink_tcb_record(u8 *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x24), u8 **, 0x28) = (u8 *) M2C_FIELD(arg0, u8 **, 0x28);
    M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x28), u8 **, 0x24) = (u8 *) M2C_FIELD(arg0, u8 **, 0x24);
    *(s32 *)(D_00470368 + (D_00470358 * 4)) = (int) (arg0);
    D_00470358 = (D_00470358 + 1) & (D_00470360 - 1);
    D_00470350 -= 1;
}
