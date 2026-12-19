#include "m2c_prelude.h"

void reset_render_packet_state(void);
extern void FUN_00139610();
extern volatile s32 D_00470220;
extern volatile s32 D_00470224;
extern s32 D_00470228;
extern s32 D_0047022C;
extern s32 D_0047CAA0[];
extern void *D_0047CAAC[4];

void initialize_render_packet_arena(s32 arg0, s32 arg1)
{
  s32 i;
  D_00470220 = arg0 | 0x30000000;
  D_00470228 = D_00470220;
  D_00470224 = D_00470220 + arg1;
  D_0047022C = D_00470224;
  for (i = 0; i < 10; i++)
  {
    D_0047CAA0[i] = 0;
  }
  D_0047CAAC[0] = FUN_00139610;
  reset_render_packet_state();
}
