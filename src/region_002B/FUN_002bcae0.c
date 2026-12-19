#include "m2c_prelude.h"

typedef struct { s32 a[6]; } S24;
typedef struct { s32 a[4]; s32 b; s32 c; s32 d[6]; } Req;

s32 FUN_0022bf80(s32);
void FUN_0028ee90(void *, void *, void *, void *, void *, s32, s32, s32);
void FUN_002bfc00(Req *);
void collect_render_node_graph(s32, s32);
void retire_tcb_record(s32);
extern S24 D_00455DA0;
extern u8 *D_00470910;
extern void FUN_002bca30();

void FUN_002bcae0(void *arg0)
{
  S24 c;
  Req req;
  void *f;
  c = D_00455DA0;
  if (FUN_0022bf80(*((s32 *) (D_00470910 + 0x1D4))) != 0xFF)
  {
    return;
  }
  retire_tcb_record(*((s32 *) (D_00470910 + 0xB0)));
  *((s32 *) (D_00470910 + 0xB0)) = 0;
  if ((*((s32 *) (D_00470910 + 0x1D4))) != 0)
  {
    collect_render_node_graph(*((s32 *) (D_00470910 + 0x1D4)), 1);
    *((s32 *) (D_00470910 + 0x1D4)) = 0;
  }
  if ((*((s32 *) (D_00470910 + 0xC0))) != 0)
  {
    retire_tcb_record(*((s32 *) (D_00470910 + 0xC0)));
    *((s32 *) (D_00470910 + 0xC0)) = 0;
  }
  req.c = 1;
  req.b = 3;
  FUN_002bfc00(&req);
  FUN_0028ee90(D_00470910 + 0x38, D_00470910 + 0x14C, D_00470910 + 0x158, D_00470910 + 0x168, &c, *((s32 *) (D_00470910 + 0x274)), *((s32 *) (D_00470910 + 0x278)), 0x600000);
  if (FUN_002bca30 == 0)
  {
    f = 0;
  }
  else
  {
    f = (void *) FUN_002bca30;
  }
  *((void **) (((u8 *) arg0) + 0x1C)) = f;
}

