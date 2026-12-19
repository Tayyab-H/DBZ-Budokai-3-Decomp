#include "m2c_prelude.h"

typedef struct { u8 pad[0x30]; s16 a; u16 b; } Rec;
typedef struct { u8 pad[8]; Rec *rec; u8 pad2[0x90 - 12]; } Ent;
Rec *allocate_transform_record(void);
void release_transform_record(Rec *);
extern s32 FUN_002ac710();
extern Ent D_005BC440[];

typedef struct { s32 *idx; u8 pad[0x10]; void *cb; } Obj;
s32 FUN_002ac790(Obj *arg0, u8 *arg1)
{
  Ent *e = &D_005BC440[*arg0->idx];
  if (**(s32 **)(arg1 + 0x2C) == 0)
  {
    if (arg0->cb == (void *)FUN_002ac710)
      arg0->cb = 0;
    if (e->rec != 0)
    {
      release_transform_record(e->rec);
      e->rec = 0;
    }
  }
  else
  {
    arg0->cb = (void *)FUN_002ac710;
    if (e->rec == 0)
      e->rec = allocate_transform_record();
    e->rec->a = 0;
    e->rec->b |= 3;
  }
  return 1;
}
