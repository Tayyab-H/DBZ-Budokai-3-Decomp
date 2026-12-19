#include "m2c_prelude.h"

extern M2C_UNK D_00264130[];
extern f32 D_004703BC;
extern u8 *D_004707A0;
extern s32 D_004707A4;
extern s32 D_004707A8;
extern f32 D_004707AC;
extern s32 D_004707B0;
extern s32 D_004707B4;
extern s32 D_004707B8;

void reset_fade_controller(void)
{
  u8 *task = D_004707A0;
  void *callback;
  D_004707A4 = 0xA;
  D_004707A8 = 0;
  D_004707B4 = 0;
  D_004707B8 = 0;
  D_004707B0 = 0;
  D_004707AC = 0.01f * D_004703BC;
  if (task != 0) {
    callback = (D_00264130 == (void *)0) ? (void *)0 : (void *)D_00264130;
    *(void **)(task + 0x1C) = callback;
  }
}
