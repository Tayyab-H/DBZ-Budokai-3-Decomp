#include "m2c_prelude.h"

M2C_UNK FUN_00143870();
M2C_UNK FUN_001439c0();
M2C_UNK FUN_00143b50();
M2C_UNK release_file_request();
M2C_UNK retire_tcb_record();
extern s32 D_004701D8;
extern s32 D_00470328;

typedef struct {
  u8 *p[3];
  s16 state;
} State;

void FUN_00310450(u8 *arg0)
{
  State *s = (State *) (arg0 + 0x30);

  switch (s->state)
  {
    case 0:
      if (*((s16 *) (s->p[2] + 4)) == 3)
      {
        s32 b[5];
        b[0] = 1;
        b[2] = *((s32 *) (s->p[0] + 0x48));
        b[4] = *((s32 *) (s->p[0] + 0x54));
        b[1] = *((s32 *) (s->p[1] + 0x48));
        b[3] = *((s32 *) (s->p[1] + 0x54));
        FUN_001439c0(b);
        s->state++;
      }
      break;

    case 1:
      if (D_00470328 == 0)
      {
        s32 a[4];
        a[0] = 1;
        a[1] = *((s32 *) (s->p[2] + 0x48));
        a[2] = *((s32 *) (s->p[2] + 0x54));
        FUN_00143870(a);
        s->state++;
      }
      break;

    case 2:
      if (D_00470328 == 0)
      {
        FUN_00143b50(0xA, 1);
        release_file_request(s->p[0], 0);
        release_file_request(s->p[1], 0);
        release_file_request(s->p[2], 0);
        s->state++;
      }
      break;

    case 3:
      D_004701D8 = 1;
      retire_tcb_record();
      break;
  }
}
