#include "dialog_tcb.h"

void FUN_0026d610(s32);
void FUN_0027d820(s32);
s32 FUN_0027e000(void);
s32 FUN_002b4c80(s32);
s32 FUN_003105a0(void);
void dispatch_registered_resource_format(s32);
void release_file_request(void *, s32);
extern u8 *D_004707F4;
extern void FUN_0026ed60();

typedef struct { u8 pad[0x40]; s32 x40; u8 pad2[0xC]; s32 x50; } Obj;
typedef struct { Obj *o[2]; Obj *p[2]; u8 pad[4]; u8 *x14; s32 x18; s32 x1c; } G;

void FUN_0026ef00(u8 *arg0)
{
  s32 i;
  s32 off;
  void *f;
  if ((*((s16 *) ((*((u8 **) (D_004707F4 + 4))) + 4))) != 3)
  {
    return;
  }
  if (FUN_0027e000() == 0)
  {
    return;
  }
  if (FUN_002b4c80(0) != 1)
  {
    return;
  }
  if (FUN_003105a0() != 1)
  {
    return;
  }
  FUN_0027d820(0);
  ((G *) D_004707F4)->x14 = FUN_0027e2d0(6, 6, 1, -1, 0, 0, 0, 3);
  for (i = 0, off = 0; i < 2; i++, off += 4)
  {
    G *g = (G *) (D_004707F4 + off);
    g->p[0] = (Obj *) g->o[0]->x40;
    ((G *) (D_004707F4 + off))->o[0]->x40 = 0;
    release_file_request(((G *) (D_004707F4 + off))->o[0], 0);
    ((G *) (D_004707F4 + off))->o[0] = 0;
    dispatch_registered_resource_format(((G *) (D_004707F4 + off))->p[0]->x50);
    FUN_0026d610((s32) ((G *) (D_004707F4 + off))->p[0]);
  }

  f = (void *) FUN_0026ed60;
  ((G *) D_004707F4)->x18 = ((G *) D_004707F4)->p[0]->x50;
  ((G *) D_004707F4)->x1c = ((G *) D_004707F4)->p[1]->x50;
  *((void **) (arg0 + 0x1C)) = (FUN_0026ed60 == 0) ? 0 : FUN_0026ed60;
}


