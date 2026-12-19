#include "m2c_prelude.h"

s32 FUN_0022bf80(s32);
void advance_render_animation_node(s32, float);
void set_resource_translation_context(s32, s32);
extern void (*D_004573F0[])(void);
extern void (*D_004573F4[])(void);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_00470958;

void FUN_002ea6c0(void)
{
    s8 *p;
    s8 *base;
    s32 index;
    s32 resource;
    s8 kind;
    p = D_00470958;
    resource = *(s32 *)(p + 0x54);
    D_00470704 = resource;
    D_0047070C = 0x05000000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x05000000);
    D_00470238 = 0;
    advance_render_animation_node(*(s32 *)(p + 4), 1.0f);
    if (FUN_0022bf80(*(s32 *)(p + 4)) == 0xFF) {
        *(s32 *)(p + 0xC) = -1;
        if (*(s8 **)(p + 0x18) && (**(s8 **)(p + 0x18) & 1)) {
            base = *(s8 **)(p + 0x58);
            index = *(s32 *)(p + 0x48);
            *(s8 **)(p + 0x4C) = base + *(s32 *)(*(s32 *)(base + 0x14) + (s32)base + (index - *(s32 *)(base + 0x18)) * 4);
            kind = (*(s8 **)(p + 0x18))[2];
            if (kind == 0 || kind == 2) {
                D_004573F0[0]();
            } else {
                D_004573F4[0]();
            }
        }
    }
}
