#include "m2c_prelude.h"

void FUN_0013ee90(s32,volatile s32 *,s32 *);
s32 enqueue_dma_transfer(u32,u32,u32,u32,u64,u32,u32,u32);
void save_vu_matrix_and_load_optional(const void *);
extern M2C_UNK D_00459390[];

static inline void send(u32 a) { enqueue_dma_transfer(0, 1, 1, 1, (u64)a & 0x0FFFFFFF, 0, 0, 0); }
void FUN_0013dfe0(s32 arg0)
{
  volatile s32 sp2C;
  s32 sp28;
  sp2C = 0;
  sp28 = 0;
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
  FUN_0013ee90(arg0, &sp2C, &sp28);
  if (sp2C != 0)
  {
    send(sp2C);
  }
}
