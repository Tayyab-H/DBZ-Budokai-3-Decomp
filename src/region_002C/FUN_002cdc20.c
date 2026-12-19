#include "m2c_prelude.h"

void FUN_002cda90();
s32 create_ordered_resource_record_for_descriptor();
s32 get_resource_header_entry();
void memset_001258f8();
u8 *register_priority_ordered_record();
extern s32 D_00456680[];
extern s32 *D_004566A4[];
extern s32 D_004566D0[];
extern s32 *D_00456730[];
extern s32 *D_00456734[];
extern s32 D_00459390[];
extern s32 D_0046F228[];
extern s32 D_0047CA40[];
extern s32 D_0051CD0C[];
extern void FUN_002cdb80();
extern void FUN_002cdb70();

void FUN_002cdc20(void)
{
  s32 r;
  u8 *v;
  s32 *s;
  r = get_resource_header_entry(D_0051CD0C[0], 0x280);
  v = register_priority_ordered_record(0x85000000, D_0046F228, 0, FUN_002cdb80, FUN_002cdb70);
  s = (s32 *)(v + 0x30);
  *(s32 *)(v + 0x20) &= ~0x800;
  *(s32 *)(v + 0x20) |= 0x800;
  memset_001258f8(s, 0, 0x80);
  s[0] = r;
  D_004566A4[0] = D_004566D0;
  D_00456730[0] = D_0047CA40;
  D_00456734[0] = D_00459390;
  s[1] = create_ordered_resource_record_for_descriptor(D_00456680, 0x02000004, 0);
  FUN_002cda90();
}
