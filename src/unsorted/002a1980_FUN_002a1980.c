#include "m2c_prelude.h"
typedef void (*TaskCallback)(u8 *);
extern u8 *D_004708D0;
extern void FUN_002a18a0(u8 *);
void FUN_002a1980(void *task)
{
    if (*(s32 *)(D_004708D0 + 0x64) == 1) {
        *(TaskCallback *)((u8 *)task + 0x1C) =
            FUN_002a18a0 == 0 ? (TaskCallback)0 : FUN_002a18a0;
    }
}
