#include "m2c_prelude.h"

extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];
extern u8 D_00469848[];
extern void FUN_001f2150(void);
extern void FUN_001f22a0(void);
extern s32 get_resource_header_entry(s32, s32);
extern s32 create_ordered_resource_record_with_children(s32, s32, s32);
extern void FUN_00209b50(s32, s32, s32);
extern u8 *register_priority_ordered_record(u32, void *, s32, void (*)(void), void (*)(void));
extern void memset_001258f8(void *, s32, s32);

void FUN_001f5540(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 resource;
    s32 saved_arg1;
    s32 header;
    s32 record;
    u8 *node;
    u8 *data;

    resource = *D_0051CD0C;
    saved_arg1 = arg1;
    arg1 = 3;
    if (arg3 & 4) {
        arg1 += 0x100;
    }
    record = 0;
    header = get_resource_header_entry(resource, arg1 + (*D_0051CD20 << 7));
    if (header != 0) {
        record = create_ordered_resource_record_with_children(header, 0x02000001, 0);
    }
    if (record != 0) {
        FUN_00209b50(record, saved_arg1, 0);
        node = register_priority_ordered_record(0x85000000, D_00469848, 0, FUN_001f2150, FUN_001f22a0);
        *(u32 *)(node + 0x20) &= ~0x800;
        *(u32 *)(node + 0x20) |= 0x800;
        memset_001258f8(node + 0x30, 0, 0x80);
        *(s32 *)(node + 0x38) = record;
        data = node + 0x30;
        *(s32 *)(data + 4) = get_resource_header_entry(resource, 0x280);
        *(s32 *)(data + 0) = arg3 & 2;
    }
}
