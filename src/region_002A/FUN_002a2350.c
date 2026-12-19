#include "m2c_prelude.h"

typedef struct { s32 words[2]; } Masks;
extern Masks D_004700D8;
extern u8 D_00492FCE[];
extern s8 D_004B4B63[];

s32 FUN_002a2350(void *arg0, u8 *arg1)
{
    Masks masks = D_004700D8;
    s32 index = **(s32 **)(arg1 + 0x2C);
    if (*(u16 *)(D_00492FCE + *D_004B4B63 * 0xB8) & masks.words[index]) {
        *(s32 *)arg1 = 1;
    } else {
        *(s32 *)arg1 = 0;
    }
    return 1;
}
