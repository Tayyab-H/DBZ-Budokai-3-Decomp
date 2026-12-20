#include "m2c_prelude.h"

extern s32 FUN_00243dc0(s32 bank);
extern s32 FUN_00246ca0(s32 bank, s32 variant);
extern u8 *D_0058D3FC[];
extern u8 *D_0058CA48[];
extern u8 *D_0046FDD0;

u8 *FUN_0020ae80(s32 bank, s32 kind, s32 index)
{
    u8 *descriptor;
    u8 *result;

    /* The native selector defines the lookup result for modes 0 through 8. */
    switch ((u32)kind) {
    case 0:
        descriptor = (u8 *)FUN_00246ca0(bank, -1);
        result = ((u8 **)(descriptor + 0x120))[*(s32 *)(descriptor + 0x0C) + index];
        break;
    case 1:
        result = bank == -1 ? D_0058D3FC[index] :
            (descriptor = (u8 *)FUN_00246ca0(bank, -1),
             ((u8 **)(descriptor + 0x118))[*(s32 *)(descriptor + 0x10) + index]);
        break;
    case 2:
        descriptor = (u8 *)FUN_00246ca0(bank, -1);
        result = ((u8 **)(descriptor + 0x120))[*(s32 *)(descriptor + 0x08) + index];
        break;
    case 3:
        result = D_0058D3FC[index];
        break;
    case 4:
        result = D_0058CA48[index];
        break;
    case 5:
        descriptor = (u8 *)FUN_00243dc0(bank);
        result = ((u8 **)(descriptor + 0xD4))[*(s32 *)(descriptor + 0x0C) + index];
        break;
    case 6:
        descriptor = (u8 *)FUN_00243dc0(bank);
        result = ((u8 **)(descriptor + 0xD4))[*(s32 *)(descriptor + 0x08) + index];
        break;
    case 7:
        result = ((u8 **)(D_0046FDD0 + 0xC0))[index];
        break;
    case 8:
        if (bank == -1) {
            result = D_0058D3FC[index];
        } else {
            descriptor = (u8 *)FUN_00246ca0(bank, 1);
            result = ((u8 **)(descriptor + 0x118))[*(s32 *)(descriptor + 0x10) + index];
        }
        break;
    }
    return result;
}
