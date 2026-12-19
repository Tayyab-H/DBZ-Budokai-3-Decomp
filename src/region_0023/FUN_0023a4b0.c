#include "m2c_prelude.h"

typedef struct { s32 pad[12]; float f30; s32 pad34; s32 i38; s32 pad3c; s32 i40; } Obj;
typedef struct { float f; s32 a; s32 b; } Sub;
void set_render_record_value(s32, s32, float);
extern s32 D_00470730;
extern Obj *D_0058BF1C[];
extern Obj *D_0058BF24[];

void FUN_0023a4b0(void)
{
  Obj *b;
  Obj *a;
  Sub *s;
  Sub *new_var2;
  Sub *new_var;
  a = D_0058BF1C[0];
  b = D_0058BF24[0];
  if (a)
  {
    a->f30 = 8.0f;
    s = (Sub *) (&a->f30);
    set_render_record_value(a->i40, 1, 8.0f);
    new_var2 = s;
    new_var2->b = 1;
  }
  if (b)
  {
    b->f30 = 8.0f;
    new_var = (Sub *) (&b->f30);
    s = new_var;
    set_render_record_value(b->i40, 1, 8.0f);
    s->b = 1;
  }
  if ((a == 0) && (b == 0))
  {
    D_00470730 = 1;
  }
}

