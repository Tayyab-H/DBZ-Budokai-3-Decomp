#include "m2c_prelude.h"

void *register_tcb();
void set_global_flag_004705F8();
void update_gs_display_mode();
extern void *D_004707D4;
extern void FUN_00264c20();
extern u8 D_0046B390[];

void FUN_00264ee0(s16 arg0)
{
  u8 *temp_s0;
  u8 *temp_v0;
  u8 *temp_s0_2;

  temp_s0 = (u8 *)D_004707D4;
  temp_v0 = register_tcb(FUN_00264c20, 0, 0x1001, 8, 2, D_0046B390);
  *(void **)(temp_s0 + 8) = temp_v0;
  *(s32 *)(temp_v0 + 0x30) = 0;
  *(s32 *)(temp_v0 + 0x34) = 0;
  *(s32 *)(temp_v0 + 0x38) = 0;
  temp_s0_2 = temp_v0 + 0x30;
  *(s32 *)(temp_v0 + 0x3C) = 0;
  *(s32 *)(temp_v0 + 0x40) = 0;
  *(s32 *)(temp_v0 + 0x44) = 0x453B8000;
  *(s16 *)(temp_v0 + 0x48) = 0;
  *(s16 *)(temp_v0 + 0x4A) = 0xA;
  update_gs_display_mode(0, 0x453B8000);
  switch (arg0) {
    case 0:
      break;
    case 1:
      *(u16 *)(temp_s0_2 + 0x18) = *(u16 *)(temp_s0_2 + 0x18) | 1;
      break;
  }
  set_global_flag_004705F8();
}
