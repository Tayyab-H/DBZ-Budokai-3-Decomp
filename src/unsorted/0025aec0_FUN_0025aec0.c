#include "m2c_prelude.h"

typedef struct PanelCoordinates {
    u8 unknown_00[0x3c];
    f32 y, x;
} PanelCoordinates;

extern void *D_00470570;
extern u8 *D_0058D4E8[];
extern s32 FUN_0025aa20(u32);

s32 FUN_0025aec0(void *unused, u8 *message)
{
    const s32 *packet = *(const s32 **)(message + 0x2c);
    s32 x;
    s32 y;
    const u8 *work = *(const u8 **)((const u8 *)D_00470570 + 0x8934);
    PanelCoordinates *panel;
    x = packet[0];
    y = packet[1];
    FUN_0025aa20(*(const u32 *)(work + 0x1350));
    panel = (PanelCoordinates *)D_0058D4E8[0];
    if (panel != 0) {
        panel->y = (f32)y;
        panel->x = (f32)x;
    }
    return 1;
}