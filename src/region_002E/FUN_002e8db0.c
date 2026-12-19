#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
extern s64 D_004B4BE0[];

void FUN_002e8db0(u8 *arg0)
{
    s32 var_s2;
    s64 *base;
    s8 *temp_s3;
    s8 *var_s1;
    u8 *var_s0;

    base = D_004B4BE0 - 0x14;
    if (*(s16 *)arg0 != 0)
    {
        if (*(s64 *)(arg0 + 0x10) != *(s64 *)((u8 *)base + 0x80) ||
            *(s64 *)(arg0 + 0x18) != *(s64 *)((u8 *)base + 0x88) ||
            *(s64 *)(arg0 + 0x20) != *(s64 *)((u8 *)base + 0x90) ||
            *(s64 *)(arg0 + 0x28) != *(s64 *)((u8 *)base + 0x98) ||
            *(s32 *)(arg0 + 0x30) != *(s32 *)((u8 *)base + 0xA0))
        {
            return;
        }

        *(s16 *)(arg0 + 0x42) = 0;
        var_s2 = 0;
        var_s1 = (s8 *)base;
        var_s0 = arg0;
        do
        {
            memcpy_00125740(var_s1 + 0x1330, var_s0 + 0x44, 0xE);
            var_s2++;
            var_s1 += 0x1210;
            var_s0 += 0xE;
        }
        while (var_s2 < 0x26);

        var_s2 = 0;
        var_s1 = (s8 *)base;
        var_s0 = arg0;
        do
        {
            temp_s3 = var_s1 + 0x140;
            *(s8 *)(var_s1 + 0x1327) = *(s8 *)(var_s0 + 0x258);
            memcpy_00125740(temp_s3 + 0x11E8, var_s0 + 0x259, 7);
            *(s32 *)(temp_s3 + 0x1200) = *(s32 *)(var_s0 + 0x260);
            var_s2++;
            var_s1 += 0x1210;
            var_s0 += 0xC;
        }
        while (var_s2 < 0x26);

        memcpy_00125740((s8 *)base + 0x2AFD9, arg0 + 0x446, 0x260);
    }
}
