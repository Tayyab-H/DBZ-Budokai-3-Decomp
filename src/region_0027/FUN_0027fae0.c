#include "m2c_prelude.h"

void FUN_0027e9c0(void *);
void FUN_0027ea60(void *);
void FUN_002800f0(void *);
void FUN_00287c30(void *, s32);
void FUN_00287c60(void);
extern s32 D_00470838[2];
extern s32 D_004B4B50[];
extern u8 D_0058F680[];
extern void FUN_0027f9f0(void);
extern void FUN_0027feb0(void);

void FUN_0027fae0(u8 *arg0)
{
    s32 i;
    s32 *p;
    u8 *q;
    u8 *s1;
    u8 *s0;
    void *callback;
    i = 0;
    p = D_00470838;
    q = D_0058F680;
    s1 = *(u8 **)(arg0 + 0x38);
    s0 = *(u8 **)(*(u8 **)(s1 + 8) + 0x30);
    do {
        if ((*p & 0x7FFF) == 4) {
            *D_004B4B50 |= *(u16 *)(q + 0xA4);
        }
        i++;
        q += 0xD680;
        p++;
    } while (i < 2);
    FUN_00287c30(*(void **)(s1 + 8), *D_004B4B50);
    FUN_0027ea60(s1);
    switch (s0[0x262]) {
        case 1: s1[0x3D] = 7; break;
        case 2:
        case 3: s1[0x3D] = 8; break;
        case 4: s1[0x3D] = 9; break;
        case 5: s1[0x3D] = 10; break;
    }
    switch (s1[0x3D]) {
        case 7:
        case 8: return;
        case 9:
            FUN_0027e9c0(s1);
            if (FUN_0027f9f0 == 0) callback = 0;
            else callback = (void *)FUN_0027f9f0;
            *(void **)(arg0 + 0x1C) = callback;
            break;
        case 10:
            if (*(void **)(s1 + 8) != 0) {
                FUN_00287c60();
                *(void **)(s1 + 8) = 0;
            }
            FUN_002800f0(arg0);
            if (FUN_0027feb0 == 0) callback = 0;
            else callback = (void *)FUN_0027feb0;
            *(void **)(arg0 + 0x1C) = callback;
            break;
    }
}
