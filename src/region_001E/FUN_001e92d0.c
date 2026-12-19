#include "m2c_prelude.h"

s32 FUN_00235d90(void *);
s32 lookup_animation_hyper_mode_mask(void);
extern void *D_00470570;

s32 FUN_001e92d0(void *arg0)
{
    s32 flags;
    s32 result;
    if (*(s8 *)((s8 *)arg0 + 0x1FF8) < 2)
        return 0;
    if (D_00470570 != 0)
        flags = *(s32 *)((s8 *)D_00470570 + 0x8AA8) & 0x1000;
    else
        flags = 0;
    if (flags != 0)
        return 0;
    switch (*(s16 *)((s8 *)D_00470570 + 0x7E2)) {
    case 3:
        if (*(s8 *)((s8 *)D_00470570 + 0x8977) != 3) {
            return *(s8 *)((s8 *)D_00470570 + 0x897B) == 1 ? 0x23 : -1;
        }
        break;
    case 4:
        if (lookup_animation_hyper_mode_mask() & 0x10000)
            return 0x23;
        break;
    }
    result = FUN_00235d90(arg0);
    if (result == 0x24 || result == 0x25) {
        if (D_00470570 != 0)
            flags = *(s32 *)((s8 *)D_00470570 + 0x8AA8) & 0x2000;
        else
            flags = 0;
        if (flags != 0)
            result = 0x23;
    }
    return result;
}
