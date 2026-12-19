#include "m2c_prelude.h"

void FUN_002a8f00(void);
void FUN_002bfc50(void);
extern u8 * volatile D_005AA5A0[];
extern u8 * volatile D_005AA604[];
extern s32 D_005AA620[];
extern u8 * volatile D_005AA638[];
extern s32 D_005AA63C[];
extern s32 D_005AA640[];
extern s32 D_005AA644[];
extern s32 D_005AA664[];
extern s32 D_005AA66C[];
extern void advance_hyper_control_scene_transition(void);

void FUN_002918a0(void)
{
    *D_005AA620 = 0;
    *D_005AA664 = 0;
    *D_005AA66C = 0;
    *D_005AA640 = 0;
    *D_005AA63C = 0;
    *(s32 *)(*D_005AA604 + 0x11D4) = -1;
    *(s32 *)(*D_005AA604 + 0x11D8) = -1;
    *D_005AA644 = 0;
    {
        u8 *source = *D_005AA638;
        if (source != 0) {
        *(f32 *)(*D_005AA604 + 0x11C0) = *(f32 *)(source + 0x10);
        *(f32 *)(*D_005AA604 + 0x11C8) = *(f32 *)(*D_005AA638 + 0x18);
        }
    }
    FUN_002bfc50();
    FUN_002a8f00();
    {
        u8 *p = *D_005AA5A0;
        void (*fn)(void) = advance_hyper_control_scene_transition;
        if (fn == 0) fn = 0;
        *(void (**)(void))(p + 0x1C) = fn;
    }
}
