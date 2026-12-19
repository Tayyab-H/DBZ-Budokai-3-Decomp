#include "m2c_prelude.h"
extern void FUN_00262290(s32);
typedef void (*FadeDraw)(f32);
extern FadeDraw D_00452AF0[];
extern FadeDraw D_004707B8;
extern s32 D_00470774, D_004707A4, D_004707B0;
extern f32 D_004707A8;
void FUN_00263dc0(void)
{
    s32 mode, count;
    FadeDraw progress;
    if ((mode = D_004707A4) == 0) {
        if ((progress = D_004707B8) != 0)
            progress(D_004707A8);
    } else {
        D_00452AF0[mode](D_004707A8);
    }
    if (D_004707A8 == 1.0f) {
        if (D_00470774 != 0) {
            D_004707B0 += 1;
            if ((count = D_004707B0) >= 0x14)
                FUN_00262290(count - 0x14);
        } else {
            D_004707B0 = 0;
        }
    } else {
        D_004707B0 = 0;
    }
}
