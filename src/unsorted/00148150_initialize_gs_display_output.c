#include "m2c_prelude.h"

M2C_UNK initialize_gs_output_configuration();
M2C_UNK sceGsSetHalfOffset_00101230();
M2C_UNK sceGsSwapDBuffDc_00101808();
M2C_UNK sceGsSyncPath_00100e78();
M2C_UNK sceGsSyncV_00100de0();
M2C_UNK set_centered_gs_xyoffset();
extern s32 D_004703AC;
extern s32 D_004703B0;
extern s32 D_004703D0;
extern s32 D_004703D4;
extern s8 D_004703F8;
extern M2C_UNK D_0047E540[];
extern u64 D_12001000[];

void initialize_gs_display_output(void)
{
  s32 temp_s0;
  D_004703D0 = 0x3F800000;
  D_004703D4 = 0;
  initialize_gs_output_configuration();
  temp_s0 = ((s32) (&(*D_0047E540))) | 0x20000000;
  D_004703AC = (s32) (((s64) (((((u64) (*D_12001000)) >> 0xD) & 1) << 0x20)) >> 0x20);
  D_004703B0 = 0;
  if (D_004703F8 != 0)
  {
    s16 field_offset = (s16)D_004703AC;
    sceGsSetHalfOffset_00101230(temp_s0 + 0x60, 0x800, 0x800, field_offset);
    field_offset = (s16)D_004703AC;
    set_centered_gs_xyoffset(temp_s0 + 0xE0, 0x800, 0x800, field_offset);
  }
  else
  {
    sceGsSetHalfOffset_00101230(temp_s0 + 0x60, 0x800, 0x800, 0);
    set_centered_gs_xyoffset(temp_s0 + 0xE0, 0x800, 0x800, 0);
  }
  sceGsSwapDBuffDc_00101808(temp_s0, D_004703AC ^ 1);
  sceGsSwapDBuffDc_00101808(temp_s0, D_004703AC);
  sceGsSyncPath_00100e78(0, 0);
  sceGsSyncV_00100de0(0);
}

