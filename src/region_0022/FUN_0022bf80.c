#include "m2c_prelude.h"
typedef struct Obj_0022BF80_a0 Obj_0022BF80_a0;
typedef struct QueryRenderAnimation QueryRenderAnimation;

/* 0x14 bytes; used by 1 functions; e.g. arg:0022BF80:arg0 */
struct Obj_0022BF80_a0 {
    QueryRenderAnimation * unk_0; /* 0x0 */
    u8 pad_4[0x8];
    s32 unk_C; /* 0xc */
    f32 unk_10; /* 0x10 */
};
typedef char dbz_size_check_Obj_0022BF80_a0[1 - 2 * (sizeof(Obj_0022BF80_a0) != 0x14)];

/* 0x1c bytes; used by 3 functions; e.g. arg:0022BC30:arg0, arg:0022BF80:arg0>0x0, arg:0022C060:arg0>0x0 */
struct QueryRenderAnimation {
    u8 pad_0[0x10];
    QueryRenderAnimation * unk_10; /* 0x10 */
    u8 pad_14[0x4];
    s8 * unk_18; /* 0x18 */
};
typedef char dbz_size_check_QueryRenderAnimation[1 - 2 * (sizeof(QueryRenderAnimation) != 0x1c)];


s32 query_render_animation_mask(void *arg0, void *arg1, f32 arg2);

s32 FUN_0022bf80(Obj_0022BF80_a0 *arg0, s32 arg1)
{
  s32 temp_v1;
  s32 var_v0;
  temp_v1 = arg0->unk_C;
  if (temp_v1 & 1)
  {
    return query_render_animation_mask(arg0->unk_0, arg0, arg0->unk_10);
  }
  if (temp_v1 & 2)
  {
    return query_render_animation_mask(arg0->unk_0->unk_10, arg0, arg0->unk_10);
  }
  return -1;
}

