#include "m2c_prelude.h"

typedef struct { f32 b; f32 a; } FP;
void FUN_0021bea0(u8 *, s32);
void collect_and_render_records_for_node(u8 *);
void set_render_runtime_float_pair_00470718(f32, f32);
extern s32 D_00470680;
extern s32 D_00470684;
extern u8 *D_0047068C;
extern f32 D_00470690;
extern f32 D_00470694;

void FUN_0021b130(void)
{
  s32 m = D_00470684 & D_00470680;
  s32 ok;
  if ((m & 0x80000000) && ((m & 2) == 2))
  {
    ok = 1;
  }
  else
  {
    ok = 0;
  }
  if (ok && (D_0047068C != 0))
  {
    FP pair;
    pair.a=D_00470690; pair.b=D_00470694;
    set_render_runtime_float_pair_00470718(*(f32 *)((u8 *)&pair + 4),*(f32 *)((u8 *)&pair + 0));
    FUN_0021bea0(D_0047068C, 0x18);
    collect_and_render_records_for_node(D_0047068C);
    set_render_runtime_float_pair_00470718(0.0f, 0.0f);
  }
}


