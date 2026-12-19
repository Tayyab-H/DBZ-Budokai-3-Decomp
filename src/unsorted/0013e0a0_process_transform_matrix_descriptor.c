#include "m2c_prelude.h"

void FUN_0013f2a0(s32, u8 **, volatile s32 *, s32 *);
s32 enqueue_dma_transfer(u32,u32,u32,u32,u64,u32,u32,u32);
void save_vu_matrix_and_load_optional(const void *);
extern M2C_UNK D_00459390[];

static inline void kick(s32 b, s32 c, s32 d, u32 n) { enqueue_dma_transfer(0, b, c, d, (u64)n & 0xFFFFFFF, 0, 0, 0); }
void process_transform_matrix_descriptor(u8 **arg0)
{
  u8 *sp2C;
  volatile int sp28;
  s32 sp24;
  sp2C = (u8 *)arg0 + 8;
  sp28 = 0;
  sp24 = 0;
  save_vu_matrix_and_load_optional(&(*D_00459390));
  /* VU0 macro code */
asm {
vmove.xyzw vf1, vf28
vmove.xyzw vf2, vf29
vmove.xyzw vf3, vf30
vmove.xyzw vf4, vf31
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
vmove.xyzw vf24, vf1
vmove.xyzw vf25, vf2
vmove.xyzw vf26, vf3
vmove.xyzw vf27, vf4
}
  FUN_0013f2a0(*((s32 *) (((s8 *) (*arg0)) + 0x14)), &sp2C, &sp28, &sp24);
  if (sp28 != 0)
  {
    kick(1, 1, 1, sp28);
  }
}
