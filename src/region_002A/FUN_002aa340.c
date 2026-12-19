#include "m2c_prelude.h"

void release_file_work_reference(s32);
typedef struct { s32 pad0[2]; s32 f8; s32 padc[6]; s32 f24; u8 rest[0x20E0 - 0x28]; } Ent;
extern Ent D_005ABA80[][4];

void FUN_002aa340(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  Ent *e = &D_005ABA80[arg0][arg1];
  if (e->f8 != 0)
  {
    release_file_work_reference(e->f8);
  }
  e->f8 = arg2;
  e->f24 = arg3;
}
