#include "m2c_prelude.h"

M2C_UNK release_character_component_container();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();

void release_character_model_resource(void *arg0)
{
  s8 *new_var;
  s32 temp_a0;
  s32 temp_v1;
  void *temp_v0;
  void *temp_v1_2;
  void *temp_v1_3;
  if (arg0 != ((void *) 0))
  {
    temp_v1 = (*((s32 *) (((s8 *) arg0) + 0x7C))) - 1;
    *((s32 *) (((s8 *) arg0) + 0x7C)) = temp_v1;
    if (temp_v1 <= 0)
    {
      release_character_component_container(*((s32 *) (((s8 *) arg0) + 0x58)));
      if ((*((s32 *) (((s8 *) arg0) + 0x64))) != 0)
      {
        release_file_work_reference(*((s32 *) (((s8 *) arg0) + 0x6C)));
      }
      else
      {
        temp_a0 = *((s32 *) (((s8 *) arg0) + 0x6C));
        if (temp_a0 != 0)
        {
          release_file_request(temp_a0, 0);
        }
      }
      temp_v1_2 = *((void **) (((s8 *) arg0) + 0x80));
      new_var = (s8 *) arg0;
      if (temp_v1_2 != ((void *) 0))
      {
        *((void **) (((s8 *) temp_v1_2) + 0x84)) = (void *) (*((void **) (((s8 *) arg0) + 0x84)));
      }
      temp_v1_3 = *((void **) (((s8 *) arg0) + 0x84));
      if (temp_v1_3 != ((void *) 0))
      {
        *((void **) (((s8 *) temp_v1_3) + 0x80)) = (void *) (*((void **) (new_var + 0x80)));
      }
      temp_v0 = *((void **) (((s8 *) arg0) + 0x54));
      if (arg0 == (*((void **) (((s8 *) temp_v0) + 8))))
      {
        *((void **) (((s8 *) temp_v0) + 8)) = (void *) (*((void **) (new_var + 0x84)));
      }
      release_pool_block(arg0);
    }
  }
}

