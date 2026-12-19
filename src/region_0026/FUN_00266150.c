#include "m2c_prelude.h"

#include "selection_menu_task.h"
extern f32 D_004703BC;
extern void FUN_00266070();

void FUN_00266150(void *arg0)
{
  s8 *s0;
  f32 f;
  void *v;
  v = 0;
  s0 = *((s8 **) (((s8 *) arg0) + 0x34));
  FUN_00265800((SelectionMenuState *)s0);
  f = (*((f32 *) (s0 + 0x34))) - D_004703BC;
  *((f32 *) (s0 + 0x34)) = f;
  if (f <= 0.0f)
  {
    v = FUN_00266070;
    *((u16 *) (s0 + 0x32)) |= 0x100;
    *((f32 *) (s0 + 0x34)) = 45.0f;
    *((void (**)()) (((s8 *) arg0) + 0x1C)) = FUN_00266070 == 0 ? 0 : FUN_00266070;
  }
}
