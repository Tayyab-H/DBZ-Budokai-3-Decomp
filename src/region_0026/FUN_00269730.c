#include "m2c_prelude.h"

void FUN_00268a80(void *);
void FUN_0028df20(void);
void FUN_002b5ef0(void);
void FUN_002c04b0(s32);
void release_file_request(void *, s32);
void release_pool_block(void *);
void retire_tcb_record(void *);

typedef struct {
  void *f0;
  void *f4;
  void *f8;
  void *fC;
  void *f10;
} Obj;

extern Obj *D_004707DC;

void FUN_00269730(void)
{
  Obj *o = D_004707DC;
  void *v;
  void *s;
  if (o != 0)
  {
    v = o->f10;
    if (v != 0)
    {
      s = *(void **)((s8 *)v + 0x30);
      FUN_002c04b0(*(s32 *)((s8 *)s + 0x44));
      FUN_00268a80(s);
      release_pool_block(s);
      retire_tcb_record(o->f10);
    }
    if (o->f8 != 0)
      release_pool_block(o->f8);
    else if (o->f0 != 0)
      release_file_request(o->f0, 0);
    if (o->fC != 0)
      release_pool_block(o->fC);
    else if (o->f4 != 0)
      release_file_request(o->f4, 0);
    release_pool_block(o);
    D_004707DC = 0;
    FUN_002b5ef0();
    FUN_0028df20();
  }
}
