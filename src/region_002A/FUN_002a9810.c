#include "m2c_prelude.h"

void release_file_work_reference(s32);
typedef struct { s32 pad[3]; s32 a; s32 b; s32 c; s32 pad2[3]; } Ent;
extern Ent D_005BC560[][16];

void FUN_002a9810(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  Ent *e = &D_005BC560[arg0][arg1];
  s32 *p = &e->a;
  if (e->a != 0)
  {
    release_file_work_reference(e->a);
  }
  p[0] = arg2;
  p[1] = arg3;
  p[2] = arg4;
}
