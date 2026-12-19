#include "m2c_prelude.h"

typedef void (*SofdecTaskCallback)(void *);

extern void FUN_002e8270(void *);

void FUN_002e8320(void *task)
{
    SofdecTaskCallback ready = FUN_002e8270;
    if (FUN_002e8270 == (void *)0) {
        ready = 0;
    }
    *(SofdecTaskCallback *)((u8 *)task + 0x1C) = ready;
}
