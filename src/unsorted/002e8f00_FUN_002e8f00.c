#include "m2c_prelude.h"

extern void FUN_002e8db0(u8 *record);

void FUN_002e8f00(void *record, s32 selector, s32 command)
{
    switch ((s16)selector) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        switch ((s16)command) {
        case 1:
        case 2:
            FUN_002e8db0(record);
            break;
        case 0:
        case 3:
            break;
        }
        break;
    }
}

