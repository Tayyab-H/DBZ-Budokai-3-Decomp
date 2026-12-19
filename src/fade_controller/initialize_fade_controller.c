#include "m2c_prelude.h"

s32 register_tcb(void *fn, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
extern M2C_UNK D_00264130[];
extern M2C_UNK D_0046B370[];
extern M2C_UNK D_0046B380[];
extern f32 D_004703BC;
extern s32 D_004707A0;
extern s32 D_004707A4;
extern s32 D_004707A8;
extern f32 D_004707AC;
extern s32 D_004707B0;
extern s32 D_004707B8;
extern s32 D_004707B4;
extern M2C_UNK FUN_00263cf0[];

void initialize_fade_controller(void)
{
  D_004707A4 = 0xA;
  D_004707A8 = 0;
  D_004707B4 = 0;
  D_004707B8 = 0;
  D_004707B0 = 0;
  D_004707AC = 0.01f * D_004703BC;
  D_004707A0 = register_tcb(D_00264130, 0, 0xFF00, 0, 1, D_0046B370);
  register_tcb(FUN_00263cf0, 0, 0xFF10, 0, 1, D_0046B380);
}
