#include "m2c_prelude.h"

typedef struct ScriptVmContext ScriptVmContext;

extern u8 *D_0058D4F4[];

u32 FUN_0025b100(u32 *slot_address_field, ScriptVmContext *context)
{
    u8 *display = D_0058D4F4[0];
    if (display != 0) {
        *(s16 *)(display + 0x64) = 1;
    }
    return 1;
}
