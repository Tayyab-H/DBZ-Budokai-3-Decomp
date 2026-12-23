#include "m2c_prelude.h"
#include <stdint.h>
typedef void (*MenuCallback)(u8 *);
typedef struct S0 {
    u8 pad0[0xE30];
    s32 fE30;
    u8 pad1[0xE];
    s16 fE42;
    s16 fE44;
} S0;  /* temp_s2 */
struct S5;
typedef struct S1 {
    struct S5 *child;
    s32 f4;
    s16 f8;
    s16 fA;
    u8 pad1[0x10];
    f32 f1C;
    f32 f20;
    u8 pad2[0x4];
    s32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
} S1;  /* temp_s1 */
typedef struct S2 {
    u8 pad0[0xE30];
    s32 fE30;
} S2;  /* D_0046FDFC */
typedef struct S3 {
    u8 pad0[0x1C];
    MenuCallback f1C;
    u8 pad1[0x10];
    u8 * f30;
} S3;  /* arg0 */
typedef struct S4 {
    u8 pad0[0x4E];
    s16 f4E;
} S4;  /* temp_s0 */
typedef struct S5 {
    u8 pad0[0x1C];
    MenuCallback f1C;
} S5;  /* ((S3 *) (arg0))->f30 */

extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 FUN_00143f20(s32, s32, f32);
s32 FUN_0021c620(u32);
s32 FUN_00221e10(u8 *);
extern void FUN_00224680(void *);
extern u32 FUN_002249b0(void);
extern void FUN_00224bb0(void *);
extern S2 *D_0046FDFC;
extern f32 D_00470710;
extern f32 D_004E0614[];
extern s8 D_0058BB30[];
extern s8 D_0058BB32[];
extern s8 D_0058BB33[];
extern s8 D_0058BB36[];
extern s32 D_0058BB38[];
extern s32 D_0058BB40[];
extern void FUN_0021f3a0(u8 *);
extern void FUN_00222280(u8 *);
extern void FUN_00222a90(u8 *);

void FUN_00222440(u8 *task) {
    S3 *arg0 = (S3 *)task;
    f32 temp_f1;
    f32 temp_f1_2;
    s16 temp_a0;
    s32 temp_v0;
    s32 temp_a1;
    s32 var_a0;
    S0 *temp_s2;
    S1 *temp_s1;
    S4 *temp_s0;

    temp_s1 = (S1 *) (((u8 *) arg0) + 0x30);
    temp_s2 = (S0 *) (D_0046FDFC);
    FUN_00224680(temp_s1);
    if (temp_s2->fE30 & 2) {
        S2 *scene = D_0046FDFC;
        temp_a1 = temp_s1->f28;
        switch (temp_a1) {                          /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            temp_f1 = temp_s1->f2C + D_00470710;
            temp_s1->f2C = temp_f1;
            if (!(temp_f1 < 8.0f)) {
                temp_s1->f28 = 1;
            }
            break;
        case 1:
            break;
        case 2:                                     /* switch 1 */
            temp_f1_2 = temp_s1->f2C + D_00470710;
            temp_s1->f2C = temp_f1_2;
            if (!(temp_f1_2 < 8.0f)) {
                scene->fE30 &= ~2;
            }
            break;
        }
        temp_s1->f20 = (f32) (temp_s1->f20 + D_00470710);
        return;
    }
    FUN_00224bb0(&(*D_0058BB30));
    (*D_0058BB40) = FUN_002249b0();
    if ((*D_0058BB40) == 0) {
        if ((*D_0058BB36) != 0) {
            temp_s1->f20 = (f32) (temp_s1->f20 + D_00470710);
        } else {
            temp_s1->f20 = 0.0f;
        }
        if ((*D_0058BB38) != 0) {
            temp_a0 = temp_s1->f8;
            switch (temp_a0) {                      /* switch 2; irregular */
            case 9:
            case 10:
                if ((*D_0058BB32) != 0) {
                    if (temp_s1->fA == 0) {
                        var_a0 = 0;
                    } else {
                        var_a0 = 1;
                    }
                } else {
                    if ((*D_0058BB30) != 0) {
                        temp_s1->fA = (s16) (temp_s1->fA ^ 1);
                        FUN_00143f20(0, 0, (*D_004E0614));
                        if (!((*D_004E0614) <= 0.0f)) {
                            FUN_00143d60(0, 0, 2, 0);
                        }
                    }
                    if ((*D_0058BB33) != 0) {
                        var_a0 = 1;
                    } else {
                        var_a0 = -1;
                    }
                }
                if (var_a0 == 0)
                    goto open_menu;
                if (var_a0 == 1)
                    goto close_menu;
                if (var_a0 != -1)
                    return;
                goto done;
            close_menu:
                    temp_s1->f4 = 5;
                    temp_s2->fE44 = -1;
                    temp_s1->f1C = 0.0f;
                    arg0->f1C = FUN_00222280 == 0 ? (MenuCallback)0 : FUN_00222280;
                    FUN_00143f20(0, 0, (*D_004E0614));
                    if (!((*D_004E0614) <= 0.0f)) {
                        FUN_00143d60(0, 0, 5, 0);
                        return;
                    }
                    goto done;
            open_menu:
                    temp_s1->f4 = 2;
                    temp_s1->f1C = 0.0f;
                    arg0->f1C = FUN_00222a90 == 0 ? (MenuCallback)0 : FUN_00222a90;
                    {
                        S5 *child = temp_s1->child;
                        child->f1C = FUN_0021f3a0 == 0 ? (MenuCallback)0 : FUN_0021f3a0;
                    }
                    FUN_00143f20(0, 0, (*D_004E0614));
                    if (!((*D_004E0614) <= 0.0f)) {
                        FUN_00143d60(0, 0, 3, 0);
                        return;
                    }
                    goto done;
            case 8:                                 /* switch 2 */
                temp_s0 = (S4 *)(uintptr_t)(u32)FUN_0021c620((u32)temp_s2->fE42);
                temp_v0 = FUN_00221e10((u8 *)temp_s1);
                if (temp_v0 == -1) {
                    goto canceled;
                }
                switch (temp_v0) {
                    case -2:
                        goto done;
                    default:
                        goto selected;
                }
            canceled:
                    temp_s1->f4 = 5;
                    temp_s2->fE44 = -1;
                    temp_s1->f30 = 400.0f;
                    temp_s1->f34 = 340.0f;
                    temp_s1->f1C = 0.0f;
                    temp_s0->f4E = -2;
                    arg0->f1C = FUN_00222280 == 0 ? (MenuCallback)0 : FUN_00222280;
                    FUN_00143f20(0, 0, (*D_004E0614));
                    if (!((*D_004E0614) <= 0.0f)) {
                        FUN_00143d60(0, 0, 5, 0);
                        return;
                    }
                    goto done;
            selected:
                    temp_s0->f4E = temp_v0;
                    temp_s1->f4 = 2;
                    temp_s2->fE44 = 0;
                    temp_s1->f30 = 0;
                    temp_s1->f34 = 0;
                    temp_s1->f1C = 0.0f;
                    arg0->f1C = FUN_00222a90 == 0 ? (MenuCallback)0 : FUN_00222a90;
                    {
                        S5 *child = temp_s1->child;
                        child->f1C = FUN_0021f3a0 == 0 ? (MenuCallback)0 : FUN_0021f3a0;
                    }
                    FUN_00143f20(0, 0, (*D_004E0614));
                    if (!((*D_004E0614) <= 0.0f)) {
                        FUN_00143d60(0, 0, 3, 0);
                    }
                    goto done;
            }
        }
    } else {
    /* orphan label */;                                        /* switch 3 */
    /* orphan label */;                                        /* switch 4 */
    }
done:
    return;
}
