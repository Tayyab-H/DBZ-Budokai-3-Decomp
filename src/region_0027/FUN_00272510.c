#include "m2c_prelude.h"

void FUN_0026d610(s32);
void dispatch_registered_resource_format(s32);
void release_file_request(s32, s32);
extern u8 *D_004707FC;
extern void FUN_00271580();
extern void FUN_00272440();

void FUN_00272510(u8 *arg0)
{
  s32 *p30;
  s32 i;
  s32 off;
  void (*f)();
  p30 = (s32 *)(arg0 + 0x30);
  if (*(s16 *)(*(u8 **)(D_004707FC + 8) + 4) == 3)
  {
    for (i = 0, off = 0; i < 3; i++, off += 4)
    {
      *(s32 *)(D_004707FC + off + 0xC) = *(s32 *)(*(u8 **)(D_004707FC + off) + 0x40);
      *(s32 *)(*(u8 **)(D_004707FC + off) + 0x40) = 0;
      release_file_request(*(s32 *)(D_004707FC + off), 0);
      *(s32 *)(D_004707FC + off) = 0;
      dispatch_registered_resource_format(*(s32 *)(*(u8 **)(D_004707FC + off + 0xC) + 0x50));
      FUN_0026d610(*(s32 *)(D_004707FC + off + 0xC));
    }
    *(s32 *)(D_004707FC + 0x20) = *(s32 *)(*(u8 **)(D_004707FC + 0xC) + 0x50);
    *(s32 *)(D_004707FC + 0x24) = *(s32 *)(*(u8 **)(D_004707FC + 0x10) + 0x50);
    *(s32 *)(D_004707FC + 0x28) = *(s32 *)(*(u8 **)(D_004707FC + 0x14) + 0x50);
    *p30 = 0x3C;
    *(void **)(arg0 + 0x1C) = (FUN_00272440 == 0) ? 0 : FUN_00272440;
    p30 = *(s32 **)(D_004707FC + 0x1C);
    *(void **)((u8 *)p30 + 0x1C) = (FUN_00271580 == 0) ? 0 : FUN_00271580;
  }
}
