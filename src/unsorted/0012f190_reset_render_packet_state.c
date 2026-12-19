#include "m2c_prelude.h"

M2C_UNK FUN_00145b40();
extern M2C_UNK D_00459200[];
extern s32 D_00470220;
extern s32 D_00470224;
extern s32 D_00470228;
extern s32 D_0047022C;
extern s32 D_00470230;
extern s32 D_00470238;
extern volatile s32 D_00470240;
extern volatile s32 D_00470244;
extern volatile s32 D_00470248;
extern volatile s32 D_0047024C;
extern volatile s32 D_00470270;
extern s32 D_00470288;
extern s32 D_0047028C;
extern s32 D_0047C8C0[];
extern M2C_UNK *D_0047C8C4[];
extern s64 D_0047C8C8[];

void reset_render_packet_state(void)
{
  unsigned short new_var;
  D_00470228 = D_00470220;
  D_0047022C = D_00470224;
  D_00470230 = 0;
  D_00470240 = -1;
  D_00470244 = -1;
  D_00470270 = -1;
  D_00470288 = 0;
  D_0047028C = 0;
  D_00470238 = 0;
  D_00470248 = -1;
  D_0047024C = -1;
  *D_0047C8C0 = 0x3000001E;
  *D_0047C8C4 = D_00459200;
  *D_0047C8C8 = 0;
  FUN_00145b40(2);
}




