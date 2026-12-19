#include "m2c_prelude.h"

void func_002AA980(void *arg0, void *arg1);
extern f32 D_004708F0[2];
extern u8 D_005BC9E0[];

typedef struct Owner {
    s32 *index;
    u8 pad[12];
    void (*callback)(void *, void *);
} Owner;

void FUN_002aab40(Owner *arg0, u8 *arg1)
{
    u8 *temp_t2;
    u8 *temp_v1;
    u8 *temp_v0;
    s32 value;
    s32 *temp_a2;
    f32 source_value;
    temp_t2 = *(u8 **)(arg1 + 0x2C);
    temp_v1 = D_005BC9E0 + *arg0->index * 0x1A0 + *(s32 *)(temp_t2 + 0x10) * 0xD0;
    *(f32 *)(temp_v1 + 0x20) = *(f32 *)(temp_t2 + 0xC);
    *(f32 *)(temp_v1 + 0xB0) = *(f32 *)(temp_t2 + 8);
    *(f32 *)(temp_v1 + 0xB4) = *(f32 *)(temp_t2 + 4);
    *(f32 *)(temp_v1 + 0xB8) = *(f32 *)(temp_t2 + 0);
    *(f32 *)(temp_v1 + 0xBC) = 1.0f;
    source_value = *(f32 *)(temp_v1 + 0x20);
    temp_v0 = *(u8 **)(arg1 + 0x38);
    temp_a2 = (s32 *)(temp_v0 + 0x68);
    value = (s32)source_value;
    if (*(s32 *)(temp_v0 + 0x6C) == 0) {
        *temp_a2 = value + (s32)D_004708F0[*arg0->index];
    } else {
        *temp_a2 += value;
    }
    temp_a2[1] = 1;
    arg0->callback = func_002AA980;
    func_002AA980(arg0, arg1);
}
