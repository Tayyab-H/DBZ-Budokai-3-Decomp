#include "m2c_prelude.h"
typedef void (*ShotDispatch)(void *request);
extern ShotDispatch D_00469CC4[];
extern void FUN_0020d780(void *destination);

void FUN_00217b20(void *request)
{
    u8 *p = (u8 *)request;
    s128 vector;
    FUN_0020d780(&vector);
    *(s128 **)(p + 4) = &vector;
    *(s16 *)(p + 0x20) = 7;
    *(s16 *)(p + 0x22) = 0;
    *(s16 *)(p + 0x24) = 0;
    D_00469CC4[0](p);
}
