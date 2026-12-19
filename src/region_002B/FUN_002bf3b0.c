#include "m2c_prelude.h"
void *FUN_00240ef0();
void *FUN_00240f40();
extern void *D_0046FE44;
typedef struct { f32 f0; f32 f4; f32 f8; f32 f0xc; f32 f0x10; f32 f0x14; f32 f0x18; f32 f0x1c; f32 f0x20; f32 f0x24; f32 f0x28; f32 f0x2c; f32 f0x30; f32 f0x34; f32 f0x38; f32 f0x3c; f32 f0x40; f32 f0x44; f32 f0x48; f32 f0x4c; f32 f0x50; f32 f0x54; f32 f0x58; f32 f0x5c; f32 f0x60; f32 f0x64; f32 f0x68; f32 f0x6c; f32 f0x70; f32 f0x74; f32 f0x78; f32 f0x7c; f32 f0x80; f32 f0x84; f32 f0x88; f32 f0x8c; f32 f0x90; f32 f0x94; f32 f0x98; f32 f0x9c; f32 f0xa0; f32 f0xa4; f32 f0xa8; f32 f0xac; f32 f0xb0; f32 f0xb4; f32 f0xb8; f32 f0xbc; f32 f0xc0; f32 f0xc4; f32 f0xc8; f32 f0xcc; f32 f0xd0; f32 f0xd4; f32 f0xd8; f32 f0xdc; f32 f0xe0; f32 f0xe4; f32 f0xe8; f32 f0xec; f32 f0xf0; f32 f0xf4; f32 f0xf8; f32 f0xfc; f32 f0x100; } Obj;
#define F(p,o) (((Obj *)(p))->f##o)
#define P(p,o) (*(void **)((s8 *)(p)+(o)))
void FUN_002bf3b0(void)
{
  void *temp_s0;
  void *new_var[2];
  void *temp_s3;
  Obj *new_var2;
  void *temp_s4;
  void *v;
  Obj *new_var4;
  int flags;
  Obj *new_var3;
  temp_s4 = (temp_s0 = D_0046FE44);
  if ((*((s16 *) (((s8 *) temp_s0) + 0x100))) == 1)
  {
    new_var4 = (Obj *) temp_s4;
    temp_s3 = FUN_00240f40(0, 0);
    new_var[1] = FUN_00240f40(0, 1);
    temp_s0 = *((void **) (((s8 *) new_var[1]) + 0x24));
    new_var2 = (Obj *) temp_s3;
    new_var[0] = *((void **) (((s8 *) temp_s3) + 0x24));
    v = FUN_00240ef0(*((s8 *) (((s8 *) temp_s4) + 0x3a)));
    *((void **) (((s8 *) new_var[1]) + 0x68)) = temp_s4;
    *((void **) (((s8 *) temp_s3) + 0x68)) = temp_s4;
    new_var3 = (Obj *) new_var[1];
    if (!(((Obj *) temp_s4)->f0x24 <= 0.0f))
    {
      new_var2->f0x60 = ((Obj *) v)->f0 + (((Obj *) v)->f4 * new_var4->f0x24);
      new_var3->f0x60 = ((Obj *) v)->f0x1c + (((Obj *) v)->f0x20 * new_var4->f0x24);
    }
    else
    {
      new_var2->f0x60 = 0.0f;
      new_var3->f0x60 = 0.0f;
    }
    flags = *((s32 *) (((s8 *) temp_s4) + 0x2c));
    if (flags & 2)
    {
      new_var2->f0x54 = 4.0f;
      new_var2->f0x5c = ((Obj *) v)->f0xc;
      new_var2->f0x60 = ((Obj *) v)->f0x10;
      ((Obj *) new_var[0])->f0x60 = ((Obj *) v)->f0x14;
      new_var3->f0x54 = 4.0f;
      new_var3->f0x5c = ((Obj *) v)->f0x28;
      ;
      new_var3->f0x60 = ((Obj *) v)->f0x2c;
      ((Obj *) temp_s0)->f0x60 = ((Obj *) v)->f0x30;
    }
    else
    {
      if (flags & 0x20)
      {
        ((Obj *) temp_s3)->f0x60 = 0.0f;
        new_var3->f0x60 = 0.0f;
      }
      else
      {
        ((Obj *) temp_s3)->f0x54 = -3.0f;
        ((Obj *) temp_s3)->f0x5c = ((Obj *) v)->f8;
        ((Obj *) new_var[0])->f0x60 = ((Obj *) v)->f0x18;
        new_var3->f0x54 = -3.0f;
        new_var3->f0x5c = ((Obj *) v)->f0x24;
        ((Obj *) temp_s0)->f0x60 = ((Obj *) v)->f0x34;
      }
    }
  }
}





