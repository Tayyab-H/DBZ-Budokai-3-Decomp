#include "m2c_prelude.h"
M2C_UNK memset_001258f8();
extern s32 D_00470674, D_00470678, D_0047067C;
extern char D_0058A8E0[], D_0058A900[], D_0058A920[];
extern char *D_0058A8FC, *D_0058A918;
extern char *D_0058AB20[];
void initialize_animation_event_subscription_registry(void)
{
    int i;
    memset_001258f8(D_0058A8E0, 0, 0x20);
    memset_001258f8(D_0058A900, 0, 0x20);
    memset_001258f8(D_0058A920, 0, 0x200);
    memset_001258f8(D_0058AB20, 0, 0x40);
    *(char **)(D_0058A8E0 + 0x1c) = D_0058A900;
    *(char **)(D_0058A900 + 0x18) = D_0058A8E0;
    for (i = 15; i >= 0; i--)
        D_0058AB20[i] = D_0058A920 + i * 0x20;
    D_00470674 = 0;
    D_00470678 = 0;
    D_0047067C = 0;
}
