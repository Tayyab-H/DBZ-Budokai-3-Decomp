#include "m2c_prelude.h"

extern s32 D_004B41F0[];

void set_character_resource_pool_mode_flags(s32 arg0, s32 arg1)
{
    s32 *ptr;
    s32 end;
    if (arg0 == -1) {
        arg0 = 0;
        end = 7;
        goto setup;
    } else {
        end = arg0 + 1;
        goto setup;
    }
    while (arg0 < end) {
loop:
        *ptr = arg1;
        ptr++;
        arg0++;
check:;
    }
    goto done;
setup:
    ptr = &D_004B41F0[arg0];
    goto check;
done:
    return;
}
