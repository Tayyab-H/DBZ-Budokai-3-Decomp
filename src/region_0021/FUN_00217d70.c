#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
typedef struct {
    u32 x[11];
} S217D70;
extern M2C_UNK (*D_00469CB0[])(S217D70 *);

s32 FUN_00217d70(void)
{
    S217D70 sp40;
    S217D70 sp10;
    memset_001258f8(&sp40, 0, 0x2C);
    sp10 = sp40;
    D_00469CB0[0](&sp10);
    return 1;
}
