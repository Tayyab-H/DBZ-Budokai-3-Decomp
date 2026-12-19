#include "m2c_prelude.h"
extern void FUN_002d6f40(void);
extern void set_render_record_value(s32, s32, float);
extern void *D_00470934;
extern void FUN_002dd510(void);
extern void FUN_002d7dc0(void);
extern void FUN_002d7fc0(void);
extern void FUN_002dd2b0(void);
extern void FUN_002d79c0(void);
extern void FUN_002db600(void);
extern void FUN_002d4260(void);
extern void FUN_002da3c0(void);
extern void FUN_002d34e0(void);
extern void FUN_002d3650(void);
typedef struct State {
u8 p0[0x90]; s32 record; u8 p94[0x344-0x94];
void (*cb344)(void); u8 p348[0x18]; void (*cb360)(void);
u8 p364[4]; void (*cb368)(void); u8 p36c[12];
s32 mode; float field37c; u8 p380[8]; s32 field388;
} State;
void FUN_002ddad0(void)
{
  float new_var;
  s32 mode;
  State *p = D_00470934;
  mode = p->mode;
  p->field388 = 0;
  new_var = 0;
  p->field37c = new_var;
  switch (mode)
  {
    new_var = new_var;
    case 0:
    {
      State *q = D_00470934;
      q->cb344 = FUN_002dd510;
      q->cb368 = FUN_002d7dc0;
      q->cb360 = FUN_002d7fc0;
      set_render_record_value(q->record, 1, new_var);
      break;
    }

    case 1:
    {
      State *q = D_00470934;
      q->cb344 = FUN_002dd2b0;
      q->cb368 = 0;
      q->cb360 = FUN_002d79c0;
      break;
    }

    case 2:
      FUN_002d6f40();
      break;

    case 3:
    {
      State *q = D_00470934;
      q->cb344 = FUN_002db600;
      q->cb368 = 0;
      q->cb360 = FUN_002d4260;
      break;
    }

    case 4:
    {
      State *q = D_00470934;
      q->cb344 = FUN_002da3c0;
      q->cb368 = FUN_002d34e0;
      q->cb360 = FUN_002d3650;
      break;
    }

    default:
    {
      State *q = D_00470934;
      q->cb344 = FUN_002dd510;
      q->cb368 = FUN_002d7dc0;
      q->cb360 = FUN_002d7fc0;
      set_render_record_value(q->record, 1, new_var);
      break;
    }

  }

}


