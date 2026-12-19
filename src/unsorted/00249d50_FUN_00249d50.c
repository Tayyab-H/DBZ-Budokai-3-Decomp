#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;
extern void FUN_00249b00(tcb_record *);
extern char D_0046ADD0[];
extern u8 *D_0046FE54;
tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
void *memset_001258f8(void *, s32, u32);
void FUN_0020d400(void *, const void *, u32);

void FUN_00249d50(u8 *arg0, s32 arg1)
{
  s32 index;
  tcb_record *handle;
  u32 row;
  u32 col;
  u8 *entry;
  u8 *new_var;
  u8 *dst;
  u8 *src;
  u8 *p;
  index = *((s32 *) ((*((u8 **) (arg0 + 8))) + 0x1350));
  handle = register_tcb(FUN_00249b00, 0, 0x3710, 0x400, 0x800002, D_0046ADD0);
  row = (u32)index * 16u;
  col = (u32)arg1 * 4u;
  *(tcb_record **)(col + (row + (u32)D_0046FE54) + 0x14) = handle;
  p = (u8 *)(col + (row + (u32)D_0046FE54));
  new_var = *((u8 **) (p + 0x14));
  *((s32 *) (p + 0x34)) = 1;
  entry = new_var + 0x30;
  memset_001258f8(entry, 0, 0x40);
  *(u8 **)(entry + 0xC) = *(u8 **)(arg0 + 0xC);
  *(u8 **)(entry + 8) = *(u8 **)(arg0 + 8);
  *((s32 *) (entry + 0x18)) = arg1;
  *((u8 **) (entry + 0x10)) = arg0;
  FUN_0020d400(entry + 0x20, *((void **) (arg0 + 8)), *((s32 *) ((*((u8 **) (arg0 + 0xC))) + 0x2C)));
  dst = entry + 0x30;
  src = arg0 + 0x30;
  /* VU0 macro code */
  asm volatile {
    lqc2 vf1, 0(src)
    sqc2 vf1, 0(dst)
  }
  *((s16 *) (entry + 4)) |= 0x1C00;
  switch (arg1)
  {
    case 0:
      *((s32 *) (entry + 0x14)) = 1;
      *((s16 *) (entry + 6)) = (s16) (0.1f * ((f32) (*((s16 *) (arg0 + 6)))));
      *((s16 *) (entry + 4)) |= 0x200;
      break;

    case 1:
      *((s32 *) (entry + 0x14)) = 1;
      *((s16 *) (entry + 6)) = (s16) (0.1f * ((f32) (*((s16 *) (arg0 + 6)))));
      *((s16 *) (entry + 4)) |= 0x200;
      break;

    case 2:
      *((s32 *) (entry + 0x14)) = 2;
      *((s16 *) (entry + 6)) = *((s16 *) (arg0 + 6));
      break;

    case 3:
      *((s32 *) (entry + 0x14)) = 3;
      *((s16 *) (entry + 6)) = (s16) (0.1f * ((f32) (*((s16 *) (arg0 + 6)))));
      *((s16 *) (entry + 4)) |= 0x200;
      break;

  }

}
