#include "m2c_prelude.h"

extern s32 FUN_00243dc0(s32 bank);
extern s32 FUN_00246ca0(s32 bank, s32 variant);
extern u8 *D_0058D3BC[];
extern u8 *D_0058CA08[];
extern u8 **D_0046FDD0;

u8 *FUN_0020b020(s32 bank, s32 kind, s32 index)
{
    u8 *descriptor;
    u8 *result;

    /* The retail dispatcher only supplies a pointer for kinds 0 through 8. */
    switch ((u32)kind) {
    case 0:
        descriptor = (u8 *)FUN_00246ca0(bank, -1);
        result = ((u8 **)(descriptor + 0x20))[*(s32 *)(descriptor + 0x0C) + index];
        break;
    case 1:
        result = bank == -1 ? D_0058D3BC[index] :
            (descriptor = (u8 *)FUN_00246ca0(bank, -1),
             ((u8 **)(descriptor + 0x18))[*(s32 *)(descriptor + 0x10) + index]);
        break;
    case 2:
        descriptor = (u8 *)FUN_00246ca0(bank, -1);
        result = ((u8 **)(descriptor + 0x20))[*(s32 *)(descriptor + 0x08) + index];
        break;
    case 3:
        result = D_0058D3BC[index];
        break;
    case 4:
        result = D_0058CA08[index];
        break;
    case 5:
        descriptor = (u8 *)FUN_00243dc0(bank);
        result = ((u8 **)(descriptor + 0x14))[*(s32 *)(descriptor + 0x0C) + index];
        break;
    case 6:
        descriptor = (u8 *)FUN_00243dc0(bank);
        result = ((u8 **)(descriptor + 0x14))[*(s32 *)(descriptor + 0x08) + index];
        break;
    case 7:
        result = D_0046FDD0[index];
        break;
    case 8:
        if (bank == -1) {
            result = D_0058D3BC[index];
        } else {
            descriptor = (u8 *)FUN_00246ca0(bank, 1);
            result = ((u8 **)(descriptor + 0x18))[*(s32 *)(descriptor + 0x10) + index];
        }
        break;
    }
    return result;
}
