#include "m2c_prelude.h"

typedef void (*ShotDispatch)(u8 *request);
extern ShotDispatch D_0046A414[];

void FUN_0021aba0(u8 *request)
{
    *(s16 *)(request + 0x16) = 5;
    *(s16 *)(request + 0x14) = 0;
    (*D_0046A414)(request);
}
