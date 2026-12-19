#include "m2c_prelude.h"
s32 FUN_001a2150(s32, s32, void *, void *, s32);
void FUN_00288870(s32);
extern void FUN_0028ddf0();
extern M2C_UNK D_0046B9A0[];
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_0047084C;
extern M2C_UNK *D_00470894;
extern M2C_UNK D_00492E44[];
extern M2C_UNK D_005AA3C0[];
extern void FUN_00289e80();
extern void FUN_0028a0a0();

void FUN_0028a300(u8 *arg0)
{
    void (*var_v1)();
    void (*var_v1_2)();
    void (*var_v1_3)();
    void (*var_v1_4)();
    switch (D_004704F8) {
    case 2:
        break;
    case 3:
        D_004704FC = -5;
        break;
    default:
        return;
    }
        switch (D_004704FC) {
        case 0:
        case -1:
        case -2:
            if (*(s32 *)((u8 *)D_00492E44 + (D_0047084C << 6)) != 0) {
                if (FUN_001a2150(D_0047084C, 0, D_0046B9A0, D_005AA3C0, 6) != 0) {
                    FUN_00288870(4);
                    var_v1 = &FUN_0028ddf0; var_v1 = var_v1 == 0 ? 0 : var_v1;
                    *(void (**)())(arg0 + 0x1C) = var_v1;
                    D_00470894 = &FUN_00289e80;
                    return;
                }
                {
                    var_v1_2 = &FUN_0028a0a0; var_v1_2 = var_v1_2 == 0 ? 0 : var_v1_2;
                    *(void (**)())(arg0 + 0x1C) = var_v1_2;
                }
                return;
            }
            FUN_00288870(0x19);
            var_v1_3 = &FUN_0028ddf0; var_v1_3 = var_v1_3 == 0 ? 0 : var_v1_3;
            *(void (**)())(arg0 + 0x1C) = var_v1_3;
            D_00470894 = &FUN_00289e80;
            return;
        case -5:
        default:
            FUN_00288870(4);
            var_v1_4 = &FUN_0028ddf0; var_v1_4 = var_v1_4 == 0 ? 0 : var_v1_4;
            *(void (**)())(arg0 + 0x1C) = var_v1_4;
            D_00470894 = &FUN_00289e80;
        }
}
