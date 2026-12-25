#include "m2c_prelude.h"
extern u8 D_0058F680[], D_0058F6B0[];

void FUN_001f0790(void);
void FUN_001f07a0(void);
s32 FUN_0028dfc0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
void FUN_002e35a0(u8 *);
void FUN_002e36b0(u8 *);
void FUN_002e37c0();
void FUN_002e3980();

void FUN_002e3a50(u8 *arg0) {
    u32 temp_v1;
    void (*var_v1_10)(void *);
    void (*var_v1_2)(void *);
    void (*var_v1_4)(void *);
    void (*var_v1_6)(void *);
    void (*var_v1_8)(void *);
    u8 *temp_s0;

    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    temp_s0 = arg0 + 0x30;
    if (M2C_FIELD(arg0, s32 *, 0x5C) != 0) {
        temp_v1 = M2C_FIELD(temp_s0, u32 *, 0x1C);
        switch (temp_v1) {
        case 0:
            FUN_001f0790();
            if (FUN_0028dfc0(0, M2C_FIELD(temp_s0, s32 *, 0xC), 0, 0, M2C_FIELD(temp_s0, s32 *, 0x10), M2C_FIELD(temp_s0, s32 *, 0x14), 0, 0, 0x1F) != 0) {
                M2C_FIELD(arg0, void (**)(void *), 0x1C) = FUN_002e3980 == NULL ? NULL : FUN_002e3980;
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            FUN_001f07a0();
            var_v1_2 = FUN_002e3a50;
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            if (FUN_002e3a50 == NULL) {
                var_v1_2 = NULL;
            }
            M2C_FIELD(arg0, void (**)(void *), 0x1C) = var_v1_2;
            return;
        case 1:
            FUN_001f0790();
            if (FUN_0028dfc0(3, M2C_FIELD(temp_s0, s32 *, 0xC), 0, 0, 0, 0, 0, 0, 0x1F) != 0) {
                M2C_FIELD(arg0, void (**)(void *), 0x1C) = FUN_002e3980 == NULL ? NULL : FUN_002e3980;
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            FUN_001f07a0();
            var_v1_4 = FUN_002e3a50;
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            if (FUN_002e3a50 == NULL) {
                var_v1_4 = NULL;
            }
            M2C_FIELD(arg0, void (**)(void *), 0x1C) = var_v1_4;
            return;
        case 4:
            FUN_001f0790();
            if (FUN_0028dfc0(5, M2C_FIELD(temp_s0, s32 *, 0xC), M2C_FIELD(temp_s0, s32 *, 0x20), M2C_FIELD(temp_s0, s32 *, 0x28), 0, 0, 0, (void *)((u32)D_0058F680 + (u32)M2C_FIELD(temp_s0, s32 *, 0x20) * 0xD680U + 0x30U), 0x1D) == 1) {
                M2C_FIELD(arg0, void (**)(void *), 0x1C) = FUN_002e3980 == NULL ? NULL : FUN_002e3980;
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            FUN_001f07a0();
            var_v1_6 = FUN_002e3a50;
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            if (FUN_002e3a50 == NULL) {
                var_v1_6 = NULL;
            }
            M2C_FIELD(arg0, void (**)(void *), 0x1C) = var_v1_6;
            return;
        case 5:
            FUN_001f0790();
            if (FUN_0028dfc0(8, M2C_FIELD(temp_s0, s32 *, 0xC), 0, M2C_FIELD(temp_s0, s32 *, 0x28), 0, 0, 0, D_0058F6B0, 0x1E) == 1) {
                M2C_FIELD(arg0, void (**)(void *), 0x1C) = FUN_002e37c0 == NULL ? NULL : FUN_002e37c0;
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            FUN_001f07a0();
            var_v1_8 = FUN_002e3a50;
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            if (FUN_002e3a50 == NULL) {
                var_v1_8 = NULL;
            }
            M2C_FIELD(arg0, void (**)(void *), 0x1C) = var_v1_8;
            return;
        case 2:
            FUN_002e36b0(arg0);
            return;
        case 3:
            FUN_001f0790();
            if (FUN_0028dfc0(3, M2C_FIELD(temp_s0, s32 *, 0xC), 0, 0, 0, 0, 0, 0, 0x1F) != 0) {
                M2C_FIELD(arg0, void (**)(void *), 0x1C) = FUN_002e3980 == NULL ? NULL : FUN_002e3980;
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            FUN_001f07a0();
            var_v1_10 = FUN_002e3a50;
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            if (FUN_002e3a50 == NULL) {
                var_v1_10 = NULL;
            }
            M2C_FIELD(arg0, void (**)(void *), 0x1C) = var_v1_10;
            return;
        case 6:
            FUN_002e35a0(arg0);
            return;
        case 7:
            FUN_001f0790();
            if (FUN_0028dfc0(7, M2C_FIELD(temp_s0, s32 *, 0xC), 0, 0, 0, 0, 0, 0, 0x1F) != 0) {
                M2C_FIELD(arg0, void (**)(void *), 0x1C) = FUN_002e3980 == NULL ? NULL : FUN_002e3980;
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            M2C_FIELD(arg0, void (**)(void *), 0x1C) = FUN_002e3a50 == NULL ? NULL : FUN_002e3a50;
            FUN_001f07a0();
            break;
        }
    }
}
