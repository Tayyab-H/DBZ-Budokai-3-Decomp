#include "m2c_prelude.h"
typedef void (*ShotDispatch)(void *request);
extern ShotDispatch D_00469CC4[];

void FUN_00217b00(void *request)
{
    u8 *p = (u8 *)request;
    *(s16 *)(p + 0x20) = 8;
    *(s16 *)(p + 0x22) = 0;
    *(s16 *)(p + 0x24) = 0;
    D_00469CC4[0](p);
}
