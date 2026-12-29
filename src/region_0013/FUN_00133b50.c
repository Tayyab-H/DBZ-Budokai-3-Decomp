#include "m2c_prelude.h"

u8 *allocate_16byte_aligned_block(s32);
void copy_render_resource_units(void *, const void *, s32);
s32 enqueue_dma_transfer(u32,u32,u32,u32,u64,u32,u32,u32);
s32 update_gs_display_mode(s32);
extern M2C_UNK D_0045ABC0[];
extern s32 D_004703DC;
extern f32 D_0047043C;
extern f32 D_00470440;
extern s32 D_00470498;
extern s32 D_0047049C;
extern f32 D_004704A0;
extern f32 D_004704A4;

void FUN_00133b50(f32 *arg0, s32 arg1)
{
  f32 local[4] = {0};
  u8 *obj;
  s32 mode;
  local[2] = D_0047043C;
  local[3] = D_00470440;
  mode = D_004703DC;
  if (arg0 == 0)
  {
    arg0 = local;
    update_gs_display_mode(mode & (~6));
  }
  obj = allocate_16byte_aligned_block(0x70);
  copy_render_resource_units(obj, D_0045ABC0, 7);
  *((s16 *) (obj + 0x50)) = (s16) (D_00470498 + ((s32) (arg0[0] * D_004704A0)));
  *((s16 *) (obj + 0x52)) = (s16) (D_0047049C + ((s32) (arg0[1] * D_004704A4)));
  *((s16 *) (obj + 0x60)) = (s16) (D_00470498 + ((s32) (arg0[2] * D_004704A0)));
  *((s16 *) (obj + 0x62)) = (s16) (D_0047049C + ((s32) (arg0[3] * D_004704A4)));
  *((s32 *) (obj + 0x64)) = arg1;
  *((s64 *) (obj + 0x68)) = 5;
  enqueue_dma_transfer(0, 1, 1, 1, (u64) (((u32) obj) & 0x0FFFFFFF), 0, 0, 0);
  update_gs_display_mode(mode);
}




