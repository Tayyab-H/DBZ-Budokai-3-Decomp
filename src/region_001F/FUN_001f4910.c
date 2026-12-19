#include "m2c_prelude.h"
s32 create_ordered_resource_record_with_children();
s32 get_resource_header_entry();
s32 initialize_resource_descriptor();
M2C_UNK memset_001258f8();
u8 *register_priority_ordered_record();
M2C_UNK set_descriptor_context_pointer();
extern M2C_UNK D_004697D8[];
extern s32 D_00470570;
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];
extern M2C_UNK D_0051CD46[];
extern void FUN_001f1ab0();
extern void FUN_001f1c30();

void FUN_001f4910(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s16 *flag;
  u8 *base;
  u8 *context;
  s32 resource;
  s32 header;
  s32 descriptor;
  s32 index;
  u8 *node;
  u8 *data;
  flag = (s16 *) (((u8 *) D_0051CD46) + (arg0 * 16));
  if ((*flag) == 0)
  {
    base = (u8 *) (D_00470570 + (arg0 * 0x2020));
    context = base + 0x830;
    if (((*((f32 *) (base + 0x874))) - (*((f32 *) ((*((u8 **) (base + 0x13E4))) + 0xC)))) <= (5.0f + (*((f32 *) (base + 0x2074)))))
    {
      resource = *D_0051CD0C;
      arg1 = 6;
      if (arg3 & 4)
      {
        arg1 += 0x100;
      }
      header = get_resource_header_entry(resource, arg1 + ((*D_0051CD20) << 7));
      descriptor = get_resource_header_entry(resource, 0x204);
      if ((header != 0) && (descriptor != 0))
      {
        node = register_priority_ordered_record(0x85000000, D_004697D8, 0, FUN_001f1ab0, FUN_001f1c30);
        *((u32 *) (node + 0x20)) &= ~0x1800;
        *((u32 *) (node + 0x20)) |= 0x1800;
        memset_001258f8(node + 0x30, 0, 0x80);
        data = node + 0x30;
        *((s32 *) (data + 8)) = get_resource_header_entry(resource, 0x280);
        *((s32 *) (data + 0xC)) = initialize_resource_descriptor(descriptor, 0);
        set_descriptor_context_pointer(*((s32 *) (data + 0xC)));
        *((s32 *) (data + 0x10)) = create_ordered_resource_record_with_children(header, (1 << arg0) | 0x02000008, 0);
        *((u8 **) (data + 4)) = context + 0xC0;
        *((s32 *) (data + 0)) = arg3 & 2;
        *((s16 *) (((u8 *) D_0051CD46) + (arg0 * 16))) = 1;
      }
    }
  }
}

