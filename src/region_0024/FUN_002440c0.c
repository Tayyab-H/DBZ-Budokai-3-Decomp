#include "m2c_prelude.h"

void FUN_002420f0(void);
void FUN_00242290(void);
void initialize_async_read_runtime_config_defaults(void);
void register_tcb(void *fn, s32 a, s32 size, s32 b, s32 c, void *d);
extern u8 *D_0046FE48;
extern u8 D_0046ACE0[];
extern u8 D_0046ACF0[];
extern void FUN_00242e10();
extern void FUN_00243020();

void FUN_002440c0(void)
{
  initialize_async_read_runtime_config_defaults();
  register_tcb(FUN_00243020, 0, 0x5800, 0x400, 0x20000, D_0046ACE0);
  register_tcb(FUN_00242e10, 0, 0x3700, 0x400, 0x20000, D_0046ACF0);
  if (*(s16 *)(D_0046FE48 + 0x3D0) == 0)
  {
    FUN_00242290();
  }
  FUN_002420f0();
}
