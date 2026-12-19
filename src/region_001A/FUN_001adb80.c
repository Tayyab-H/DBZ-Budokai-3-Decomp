#include "m2c_prelude.h"

void FUN_001b0d60(void);
extern M2C_UNK (*D_004682F8[])();
extern M2C_UNK (*D_00468300[])();
extern void *D_00470570;
extern s32 D_00470574;

void FUN_001adb80(void)
{
    void *base = D_00470570;
    s32 a, b;
    *((f32 *) ((s8 *) D_00470570 + 0x8910)) = *((f32 *) ((s8 *) D_00470570 + 0x890C));
    *((f32 *) ((s8 *) D_00470570 + 0x890C)) = *((f32 *) ((s8 *) D_00470570 + 0x88F0)) + *((f32 *) ((s8 *) D_00470570 + 0x890C));
    if (!(*((f32 *) ((s8 *) D_00470570 + 0x890C)) <= 100000000.0f)) {
        *((f32 *) ((s8 *) D_00470570 + 0x8910)) = 0.0f;
        *((f32 *) ((s8 *) D_00470570 + 0x890C)) = *((f32 *) ((s8 *) D_00470570 + 0x88F0));
    }
    if (!(*((f32 *) ((s8 *) base + 0x890C)) < 180.0f) &&
        *((s16 *) ((s8 *) base + 0x8944)) == 0 &&
        (a = *((s16 *) ((s8 *) base + 0x14DC))) != 0x1B &&
        (b = *((s16 *) ((s8 *) base + 0x34FC))) != 0x1B) {
        if (a == 0x1D && b == 0x1D) return;
        switch (*((s16 *) ((s8 *) base + 0x7E2))) {
        case 3:
        case 6:
            FUN_001b0d60();
            break;
        case 0:
            if (*((s32 *) ((s8 *) base + 0x8904)) >= 0) {
                D_00470574 = -1;
                goto call_second;
            }
            if (*((s32 *) ((s8 *) base + 0x8900)) < 0) {
                D_00470574 = 0;
            } else {
                D_00470574 = 1;
            }
            if (*((s16 *) ((s8 *) base + 0x800)) != 0) {
                D_004682F8[0](b, a, base);
            } else {
call_second:
                D_00468300[0](b, a, base);
            }
            break;
        case 4:
            D_00470574 = -1;
            D_00468300[0](b, a, base);
            break;
        default:
            D_004682F8[0](b, a, base);
            break;
        }
    }
}
