#include "m2c_prelude.h"

M2C_UNK dispatch_collision_event_ordinal();
typedef struct { u8 pad[0x8934]; s32 object_base[4]; } CollisionGlobals;
extern u8 *D_00470570;

s32 FUN_00252d00(void *arg0, void *arg1)
{
  unsigned int temp_a0;
  void *temp_v1;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_a0 = *((s32 *) (((s8 *) temp_v1) + 8));
  dispatch_collision_event_ordinal(temp_a0, *((s32 *) (((s8 *) temp_v1) + 0)), (((s32 *)((u8 *)D_00470570 + 0x8934))[temp_a0] + ((*((s32 *) (((s8 *) temp_v1) + 4))) * 0x10)) + 0x650);
  return 1;
}


