#include "m2c_prelude.h"

void FUN_002d3e50(void);
void FUN_002d5f30(void);
void FUN_002d7450(void);
void FUN_002d7bf0(void);
void FUN_002d84c0(void);
extern u8 *D_00470934;

void FUN_002d8890(void)
{
    switch (*(u32 *)(D_00470934 + 0x378)) {
    case 0: FUN_002d84c0(); break;
    case 1: FUN_002d7bf0(); break;
    case 2: FUN_002d7450(); break;
    case 3: FUN_002d5f30(); break;
    case 4: FUN_002d3e50(); break;
    case 5: break;
    }
}
