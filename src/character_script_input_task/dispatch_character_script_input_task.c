#include "m2c_prelude.h"

extern void *D_004693A0[];
extern u8 *D_00470570;

void dispatch_character_script_input_task(s32 arg0) {
    u8 *temp_a0;

    if (M2C_FIELD(D_00470570, s32 *, 0x88EC) == 0) {
        temp_a0 = (unsigned char *) (arg0 + 0x30);
        ((void (*)(u8 *))D_004693A0[M2C_FIELD(temp_a0, s32 *, 4)])(temp_a0);
    }
}
