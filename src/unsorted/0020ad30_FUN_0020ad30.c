#include "m2c_prelude.h"

s32 FUN_0020ad30(s32 bank, s32 kind, s32 index)
{
    u32 token;

    /* The native dispatch defines a resource token for kinds 0 through 8. */
    switch ((u32)kind) {
    case 0:
        token = 0x03015000u + ((u32)bank << 11) + ((u32)index << 5);
        break;
    case 1:
        token = 0x03019000u + ((u32)bank << 11) + ((u32)index << 5);
        break;
    case 2:
        token = 0x03011000u + ((u32)bank << 11) + ((u32)index << 5);
        break;
    case 3:
        token = 0x03010000u + ((u32)index << 5);
        break;
    case 4:
        token = 0x03002000u + (u32)index * 48u;
        break;
    case 5:
        token = 0x03006000u + (u32)bank * 1536u + (u32)index * 48u;
        break;
    case 6:
        token = 0x03004000u + (u32)bank * 1536u + (u32)index * 48u;
        break;
    case 7:
        token = 0x03001000u + ((u32)index << 5);
        break;
    case 8:
        token = 0x03035000u + ((u32)bank << 11) + ((u32)index << 5);
        break;
    }
    return (s32)token;
}
