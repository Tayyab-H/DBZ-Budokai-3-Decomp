#include "m2c_prelude.h"

void FUN_0020ef80(s32, s32);
void FUN_0020f200(s32, f32);
void FUN_0020f300(s32, s32, s32);
extern s8 D_004703F4;
extern u8 *D_00470570;
extern void FUN_0025f160();

s32 FUN_0025f230(u8 *arg0, u8 *arg1)
{
  u8 *params;
  s32 value;
  s32 mode;
  s32 state;
  f32 speed;
  f32 updated;
  params = *((u8 **) (arg1 + 0x2C));
  mode = *((s32 *) (params + 4));
  value = *((s32 *) (params + 0));
  *((s8 *) (arg0 + 0x2A)) = *((s32 *) (params + 8));
  if (D_00470570 != 0)
  {
    speed = *((f32 *) (D_00470570 + 0x88F0));
  }
  else
  {
    speed = (D_004703F4 != 3) ? (1.0f) : (1.2f);
  }
  *((f32 *) (arg0 + 0x2C)) = -speed;
  *((f32 *) (arg0 + 0x30)) = (f32) value;
  *((void (**)(void)) (arg0 + 0x10)) = FUN_0025f160;
  FUN_0020f300(*((s8 *) (arg0 + 0x2A)), mode, value);
  FUN_0020f200(*((s8 *) (arg0 + 0x2A)), 0.0f);
  state = (D_00470570 != 0) ? (*((s32 *) (D_00470570 + 0x88EC))) : (0);
  if (state == 0)
  {
    if ((*((f32 *) (arg0 + 0x30))) != (-1.0f))
    {
      speed = (D_00470570 != 0) ? (*((f32 *) (D_00470570 + 0x88F0))) : ((D_004703F4 != 3) ? (1.0f) : (1.2f));
      updated = (*((f32 *) (arg0 + 0x2C)) = (*((f32 *) (arg0 + 0x2C))) + speed);
      if (!(updated < (*((f32 *) (arg0 + 0x30)))))
      {
        *((void **) (arg0 + 0x10)) = 0;
        return 1;
      }
    }
    FUN_0020ef80(*((s8 *) (arg0 + 0x2A)), 1);
  }
  return 3;
}

