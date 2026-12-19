#include "m2c_prelude.h"
#include "transform_bounds.h"

s32 FUN_00133dd0(const f32 position[4], f32 *, f32 *, f32 *);
s32 FUN_0021c660(s32);
void FUN_00226030(s32, s32);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void transform_vectors_with_vu_matrix(const f32 matrix[4][4]);
extern u8 D_003F0800[];
extern u8 *D_00470570;

void FUN_001d5b30(u8 *arg0)
{
  u8 *temp_s1;
  s32 var_s0 = 1;
  u8 *src;
  union { s128 alignment; struct { s32 character; s32 visible; } values; } data;
  src = (u8 *)(u32)FUN_0021c660(*((s32 *) (arg0 + 0x1350)));
  temp_s1 = src + 0x100;
  src = arg0 + 0x7E0;
  /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(temp_s1)
}
  *((float *) (temp_s1 + 4)) += 2.5f;
  push_vu_register_state(D_003F0800);
  transform_vectors_with_vu_matrix((const f32 (*)[4])(D_00470570 + 0x60));
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_s1)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddaz.xyzw ACC, vf30, vf1z
vmaddw.xyzw vf1, vf31, vf0w
sqc2 vf1, 0(temp_s1)
}
  pop_vu_register_states(1);
  *((float *) (temp_s1 + 4)) = -(*((float *) (temp_s1 + 4)));
  *((float *) (temp_s1 + 8)) = -(*((float *) (temp_s1 + 8)));
  if (is_transform_position_rejected_by_bounds(0, (const f32 *)temp_s1, 0.0f))
  {
    var_s0 = 0;
  }
  FUN_00133dd0((const f32 *)temp_s1, (f32 *)temp_s1, (f32 *)(temp_s1 + 4), (f32 *)(temp_s1 + 8));
  {
    float *screen_y = (float *)(temp_s1 + 4);
    float y = *screen_y;
    s32 kind = 0x33;
    s32 address = (s32)(u32)&data;
    *screen_y = y - 16.0f;
    data.values.character = *((s32 *)(arg0 + 0x1350));
    data.values.visible = var_s0;
    FUN_00226030(kind, address);
  }
}
