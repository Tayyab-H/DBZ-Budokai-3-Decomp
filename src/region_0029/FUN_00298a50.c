#include "m2c_prelude.h"
extern s32 *D_005AA604[];
void FUN_00298a50(s32 arg0, s32 arg1)
{
    s8 *p = (s8 *)*D_005AA604 + 0x80;
    s32 i = 0;
    for (;;) {
        if (*(s32 *)p == arg0) {
            if (p) { break; } else { break; }
        }
        i++;
        p += 0x40;
        if (i >= 0x40) { p = 0; break; }
    }
    if (p) *(s32 *)(p + 0x30) = arg1;
}
