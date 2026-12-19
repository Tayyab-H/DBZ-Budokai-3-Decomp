#include "m2c_prelude.h"
M2C_UNK FUN_00136e80();
M2C_UNK append_modulated_vu_render_record();
M2C_UNK flush_render_packet_batch();
extern f32 D_0047043C;
extern f32 D_00470440;
void FUN_002a21f0(f32 *arg0, f32 fparg0)
{
  f32 data[2][4];
  f32 pos[2][4];
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  s32 i;
  f32 (*new_var)[4];
  a = arg0[0];
  b = arg0[1];
  c = arg0[2];
  d = arg0[3];
  data[0][0] = 0;
  data[1][0] = D_0047043C;
  new_var = pos;
  data[0][1] = 0;
  data[1][1] = D_00470440;
  data[0][2] = fparg0;
  data[1][2] = fparg0;
  pos[0][0] = a;
  pos[1][0] = a;
  pos[0][1] = b;
  pos[1][1] = b;
  pos[0][2] = c;
  pos[1][2] = c;
  pos[0][3] = d;
  pos[1][3] = d;
  FUN_00136e80(0x20001800, 0, -1, 0x44, 0);
  for (i = 0; i < 2; i++)
  {
    append_modulated_vu_render_record(data[i], new_var[i]);
  }

  flush_render_packet_batch();
}

