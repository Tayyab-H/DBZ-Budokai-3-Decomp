#include "m2c_prelude.h"

typedef struct { f32 values[6]; } Table;
extern Table D_00456B80;
extern s8 D_004703F4;
extern void *D_00470934;
void FUN_002ddad0(void);

void FUN_002ddca0(void)
{
  void *p = D_00470934;
  s32 index = *((s32 *) (((s8 *) p) + 0x378));
  Table table = D_00456B80;
  f32 increment;
  s8 *new_var;
  f32 value;
  if (D_004703F4 != 3)
  {
    increment = 1.0f;
  }
  else
  {
    increment = 1.2f;
  }
  value = (*((f32 *) (((s8 *) p) + 0x388)) = (*((f32 *) (((s8 *) p) + 0x388))) + increment);
  if (value >= table.values[index])
  {
    *((f32 *) ((new_var = (s8 *) p) + 0x388)) = 0.0f;
    FUN_002ddad0();
  }
}

