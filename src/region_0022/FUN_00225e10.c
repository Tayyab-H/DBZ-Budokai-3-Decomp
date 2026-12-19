#include "m2c_prelude.h"

void * FUN_0021c430();
void * FUN_0021c620();
void * FUN_0021c660();

void FUN_00225e10(void *arg0)
{
  void *temp_s0;
  void *temp_s1;
  s32 new_var;
  void *temp_v0;
  temp_s0 = FUN_0021c660(*((s32 *) (((s8 *) arg0) + 0)));
  temp_s1 = temp_s0;
  temp_s0 = FUN_0021c430(*((s32 *) (((s8 *) arg0) + 0)));
  temp_v0 = FUN_0021c620(*((s32 *) (((s8 *) arg0) + 0)));
  *((s32 *) (((s8 *) temp_v0) + 0)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0))) | 0x10);
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = (s32) (*((s16 *) (((s8 *) temp_s0) + 2)));
  *((s16 *) (((s8 *) temp_s1) + 2)) = (s16) (new_var = *((s32 *) (((s8 *) arg0) + 4)));
}


