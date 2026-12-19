#include "m2c_prelude.h"
s32 FUN_0021c3d0(s32);
void *FUN_0021c400();
M2C_UNK FUN_0021c430();
s32 FUN_0023f3f0();
M2C_UNK FUN_00253ba0();
M2C_UNK memset_001258f8();
extern s32 D_0046FDFC;

typedef struct { float x, y, z; float a,b,c,d,e; s32 pad[4]; s32 flags; s32 tail[3]; } Params;
void FUN_0023b3c0(s32 arg0)
{
  Params p;
  s32 index;
  s32 base;
  s32 new_var2;
  s32 *slot;
  void *obj;
  s32 new_var;
  float x;
  base = D_0046FDFC;
  new_var2 = FUN_0021c3d0(arg0);
  index = new_var2;
  obj = FUN_0021c400(index);
  new_var = base;
  FUN_0021c430(index);
  memset_001258f8(&p, 0, 0x40);
  slot = (s32 *) (index * 4); slot = (s32 *) ((u8 *) slot + new_var + 0xEC0);
  if (FUN_0023f3f0(&p, arg0, *slot, *((s16 *) (((u8 *) obj) + 0x4E))))
  {
    if (arg0 & 1)
    {
      x = 323.0f;
    }
    else
    {
      x = 23.0f;
    }
    p.y = 404.0f;
    p.x = x;
    p.z = 0;
    p.b = (p.a = 1.0f);
    p.flags = 0x10000;
    p.c = 1.0f;
    p.d = 1.0f;
    p.e = 1.0f;
    FUN_00253ba0(*slot, &p);
  }
}


