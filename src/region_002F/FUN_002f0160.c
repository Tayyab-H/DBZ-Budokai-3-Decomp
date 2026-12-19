#include "m2c_prelude.h"

typedef struct { u8 pad[0x54]; s32 res; } FileReq;
typedef struct { FileReq *req[3]; } FileSet;
typedef struct {
  s16 state; s16 pad2; s16 f4; s16 pad6; s16 f8; s16 fA; s16 fC; s16 padE;
  s16 f10; s16 f12; s16 f14; s16 f16; s16 f18; s16 pad1A; f32 f1C;
  u8 pad20[0x23C - 0x20];
  s32 r0; s32 r1; u8 *r2;
} Work;

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32 a0, s32 a1, f32 f12);
void FUN_002edc50(Work *);
void FUN_002ede90(Work *);
void FUN_002ee4d0(Work *);
void FUN_002ee7a0(Work *, s32);
void FUN_002ee9f0(Work *);
void FUN_002eeb80(Work *);
void dispatch_registered_resource_format(s32);
void release_file_request(FileReq *, s32);
void relocate_resource_graph(s32);
extern FileSet *D_00470968;
extern f32 D_004E0614[];
extern s16 D_005C4122[];
extern s16 D_005C412E[];
extern s16 D_005C4130[];
extern s16 D_005C4132[];
extern s16 D_005C4134[];
extern void FUN_002f00e0();

void FUN_002f0160(u8 *arg0)
{
  Work *w = *((Work **) (arg0 + 0x30));
  FileSet *fs = D_00470968;
  u8 *p;
  s32 i;
  void (*fn)();
  if ((*((s16 *) (((u8 *) fs->req[2]) + 4))) == 3)
  {
    w->r0 = fs->req[0]->res;
    fs->req[0]->res = 0;
    release_file_request(fs->req[0], 0);
    fs->req[0] = 0;
    w->r1 = fs->req[1]->res;
    fs->req[1]->res = 0;
    release_file_request(fs->req[1], 0);
    fs->req[1] = 0;
    w->r2 = (u8 *) fs->req[2]->res;
    fs->req[2]->res = 0;
    release_file_request(fs->req[2], 0);
    fs->req[2] = 0;
    relocate_resource_graph(w->r0);
    dispatch_registered_resource_format(w->r1);
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 0x15, 0);
    }
    if ((*D_005C4122) != 0)
    {
      w->f8 = ((s16) ((s64) (*D_005C4122))) - 1;
    }
    else
    {
      w->f8 = 0;
    }
    *D_005C4122 = w->f8 + 1;
    w->f10 = *D_005C4132;
    w->f12 = *D_005C412E;
    w->f14 = *D_005C4134;
    w->f16 = *D_005C4130;
    FUN_002ee4d0(w);
    w->fC = 0x17C;
    p = w->r2 + 0xC8;
    for (i = 0; i < 0x17C; i++)
    {
      if (w->fA < p[(i * 0x20) + 2])
      {
        w->fC = i;
        break;
      }
    }

    if (w->f8 == 0)
    {
      FUN_002eeb80(w);
      FUN_002ede90(w);
      w->f18 = 4;
    }
    else
    {
      FUN_002ee7a0(w, 0);
      FUN_002ee9f0(w);
      FUN_002edc50(w);
      w->f18 = 4;
    }
    w->state = 2;
    w->f4 = 1;
    w->f1C = 30.0f;
    if (FUN_002f00e0 == 0)
    {
      fn = 0;
    }
    else
    {
      fn = (void (*)()) FUN_002f00e0;
    }
    ((void (**)()) arg0)[7] = fn;
  }
}


