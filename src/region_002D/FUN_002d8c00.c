#include "m2c_prelude.h"

extern void set_render_record_value(s32, s32, float);
extern s32 D_00470160;
extern void *D_00470934;
extern void FUN_002d8920(void);

void FUN_002d8c00(void)
{
    s8 *p = D_00470934;
    if (D_00470160 == 1)
        *(float *)(p + 0x3A4) = 25.0f;
    set_render_record_value(*(s32 *)(p + 0x6C), 1, 25.0f);
    set_render_record_value(*(s32 *)(p + 0x70), 1, 0.0f);
    set_render_record_value(*(s32 *)(p + 0x90), 1, 0.0f);
    set_render_record_value(*(s32 *)(p + 0x9C), 1, 0.0f);
    set_render_record_value(*(s32 *)(p + 0xAC), 1, 0.0f);
    if (D_00470160 == 1)
        set_render_record_value(*(s32 *)(p + 0xB0), 1, 0.0f);
    set_render_record_value(*(s32 *)(p + 0x274), 1, 0.0f);
    set_render_record_value(*(s32 *)(p + 0x288), 1, 0.0f);
    set_render_record_value(*(s32 *)(p + 0x2E0), 1, 0.0f);
    set_render_record_value(*(s32 *)(p + 0x314), 1, 0.0f);
    *(void **)(p + 0x36C) = (void *)FUN_002d8920;
}
