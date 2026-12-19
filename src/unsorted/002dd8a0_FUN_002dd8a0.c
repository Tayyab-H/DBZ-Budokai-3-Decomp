#include "m2c_prelude.h"

typedef struct Node Node;
typedef void (*MenuHook)(void);
typedef struct { u8 prefix[0x1C]; MenuHook callback; } MenuTask;
extern void *D_00470934;
void set_render_record_value(Node *, s32, f32);
void FUN_002db3b0(void), FUN_002d5720(void);
void FUN_002db0e0(void), FUN_002d5090(void);
void FUN_002d5e50(void), FUN_002df6e0(void);
void FUN_002d4340(void), FUN_002d9c20(void), FUN_002da310(void);
void FUN_002d8920(void), FUN_002d8d00(void), FUN_002d92c0(void);
void FUN_002d96d0(void), FUN_002d9f80(void);

#define RESET(offset) set_render_record_value(*(Node **)(menu + (offset)), 1, 0.0f)
#define HOOK(offset) (*(MenuHook *)(menu + (offset)))

void FUN_002dd8a0(void)
{
    MenuHook mode = 0;
    MenuHook input = 0;
    u8 *menu = D_00470934;
    s32 selected = *(s32 *)(menu + 0x37C);
    *(f32 *)(menu + 0x388) = 0.0f;
    switch (selected) {
        case 0:
            mode = FUN_002db3b0;
            input = FUN_002d5720;
            RESET(0x2A4);
            RESET(0x2A8);
            break;
        case 1:
            mode = FUN_002db0e0;
            input = FUN_002d5090;
            RESET(0x2AC);
            RESET(0x2B0);
            RESET(0x2B4);
            RESET(0x2B8);
            RESET(0x2BC);
            RESET(0x2C0);
            RESET(0x2C4);
            break;
    }
    if (mode != 0) {
        s32 i;
        HOOK(0x344) = mode;
        HOOK(0x370) = FUN_002d5e50;
        HOOK(0x374) = input;
        { void *ptr = *(void **)(menu + 0x320);
          void *val = (void *)&FUN_002df6e0;
          if (&FUN_002df6e0 == 0) val = (void *)0;
          else val = (void *)&FUN_002df6e0;
          ((MenuTask *)ptr)->callback = (MenuHook)val;
        }
        HOOK(0x360) = FUN_002d4340;
        HOOK(0x350) = FUN_002d9c20;
        HOOK(0x348) = FUN_002da310;
        HOOK(0x36C) = FUN_002d8920;
        HOOK(0x364) = FUN_002d8d00;
        HOOK(0x35C) = FUN_002d92c0;
        HOOK(0x354) = FUN_002d96d0;
        HOOK(0x34C) = FUN_002d9f80;
        RESET(0x68);
        RESET(0x4C);
        RESET(0x50);
        RESET(0x58);
        RESET(0x5C);
        RESET(0x60);
        RESET(0x64);
        for (i = 0; i < 6; i++, menu += 4)
            RESET(0x18);
    }
}
