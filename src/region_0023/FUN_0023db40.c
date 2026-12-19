#include "m2c_prelude.h"

s32 FUN_0021c3d0(s32);
u8 *FUN_0021c430(s32);
u8 *FUN_0021c660(s32);
void set_render_record_value(s32, s32, float);
void set_resource_translation_context(s32, s32);
void update_render_animation_node(s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 D_0058BF70[];

void FUN_0023db40(s32 arg0)
{
    u8 *context;
    s32 obj;
    u8 *first;
    u8 *second;
    s32 value;
    u8 *entry;
    s32 resource;
    context = D_0046FDFC;
    obj = FUN_0021c3d0(arg0);
    first = FUN_0021c660(obj);
    second = FUN_0021c430(obj);
    value = *(s16 *)(first + 0x42);
    entry = D_0058BF70 + arg0 * 0x64 + 0x210;
    if (*(s16 *)(second + 0x42) != value) {
        if (value > 999) value = 999;
        resource = *(s32 *)(context + 0xE84);
        D_00470704 = resource;
        D_0047070C = 0x04010000;
        D_00470708 = 0;
        set_resource_translation_context(resource, 0x04010000);
        D_00470238 = 0;
        if (*(s32 *)(entry + 0xC)) {
            set_render_record_value(*(s32 *)(entry + 0xC), 1, (float)value);
            update_render_animation_node(*(s32 *)(entry + 0xC));
        }
    }
}
