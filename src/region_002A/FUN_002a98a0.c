#include "m2c_prelude.h"

typedef struct { s32 a; s32 b; s32 c; s32 pad[6]; } Ent;
typedef struct { Ent e[16]; } Grp;
void release_file_work_reference(s32);
extern Grp D_005BC560[];

void FUN_002a98a0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  Ent *p = &D_005BC560[arg0].e[arg1 + 0xF];
  if (p->a != 0)
  {
    release_file_work_reference(p->a);
  }
  p->a = arg2;
  p->b = arg3;
  p->c = arg4;
}
