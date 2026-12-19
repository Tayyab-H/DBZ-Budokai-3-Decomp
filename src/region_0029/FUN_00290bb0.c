#include "m2c_prelude.h"

typedef struct { s32 a; s32 b; s32 c; f32 d; f32 e; } Ent;
void FUN_00133d10(s32);
void FUN_00133d20(f32, f32);
void FUN_00133d50(f32, f32);
void FUN_0028f090(void);
void FUN_0028f720(void);
void FUN_0028f930(void);
void set_render_control_flag_0x80(s32);
extern Ent D_00453770[];
extern u8 *D_004708A4;

void FUN_00290bb0(void)
{
  Ent *e;
  s32 st = *(s32 *)(D_004708A4 + 0x1AB0);
  switch (st)
  {
    case 0:
      if (*(s16 *)(*(u8 **)(D_004708A4 + *(s8 *)(D_004708A4 + 0x1AB5) * 4) + 4) != 3)
        return;
      FUN_0028f930();
    case 1:
      *(s32 *)(D_004708A4 + 0x1AB0) = 2;
    case 2:
    default:
      break;
  }
  e = &D_00453770[*(s8 *)(D_004708A4 + 0x1AB4)];
  set_render_control_flag_0x80(1);
  FUN_00133d10(e->a);
  FUN_00133d50((f32)e->b, (f32)e->c);
  FUN_00133d20(e->d, e->e);
  FUN_0028f720();
  FUN_0028f090();
}
