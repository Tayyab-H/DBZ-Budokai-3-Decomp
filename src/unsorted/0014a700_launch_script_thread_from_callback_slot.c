#include "m2c_prelude.h"

s32 create_script_vm_thread();
extern s32 D_004704D4;
typedef void (*SlotCallback)(u8 *, u32);

void launch_script_thread_from_callback_slot(s32 arg0, u32 arg1)
{
  M2C_UNK (*temp_v1)(s32, M2C_UNK);
  s32 temp_v0;
  u8 *new_var;
  u8 *temp_s0;
  temp_s0 = (unsigned char *) (D_004704D4 + (arg0 * 0x5C));
  if (*(SlotCallback volatile *)(temp_s0 + 0x48) != 0)
  {
    SlotCallback callback = *(SlotCallback volatile *)(temp_s0 + 0x48);
    callback(temp_s0, arg1);
  }
  temp_v0 = create_script_vm_thread(temp_s0, (*((s32 *) (((s8 *) temp_s0) + 8))) + (*((s32 *) (((s8 *) ((arg1 * 4) + (*((s32 *) (((s8 *) (new_var = temp_s0)) + 4))))) + 0x20))), 0);
  temp_v1 = *((M2C_UNK (**)(s32, M2C_UNK)) (((s8 *) temp_s0) + 0x50));
  if (temp_v1 != ((void *) 0))
  {
    temp_v1(temp_v0 + 0x30, 0);
  }
  *((s32 *) (((s8 *) temp_s0) + 0xC)) = 2;
}

