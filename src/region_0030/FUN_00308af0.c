#include "dialog_tcb.h"
#include "chooser_tcb.h"
#include "dialog_tables.h"

M2C_UNK FUN_0027d3b0();
s16 FUN_0030d160(void *);
void FUN_0030d240(void *);
extern s8 D_0058F66A[];
extern void FUN_00309000(tcb_record *);

typedef struct {
  u8 *h0;
  void *h4;
  u8 pad8[5];
  u8 hD;
  u8 padE;
  u8 hF;
  u8 h10;
} S0;

void FUN_00308af0(void *arg0)
{
  S0 *s;
  ChooserFrame v;
  s16 r;
  s16 h;
  u8 a;
  unsigned short new_var;
  u8 b;
  u8 new_var2;
  s = (S0 *) (((s8 *) arg0) + 0x30);
  r = (s16) FUN_0030d160(s->h4);
  ;
  if (r != 7)
  {
    return;
  }
  FUN_0030d240(s->h4);
  s->h4 = 0;
  new_var2 = s->hD;
  h = D_005C4126[s->hD];
  D_0058F66A[s->hD] = s->hD;
  a = s->hD;
  b = (u8) ((s16) FUN_0027d3b0(s->hD, 0, new_var2));
  s->h0 = FUN_0027e2d0(5, s->hF, s->h10, -1, (u8) h, b, 0, 3);
  v = FUN_00309000;
  if (v == 0)
  {
    v = 0;
  }
  ((tcb_record *)arg0)->frame_callback = v;
}
