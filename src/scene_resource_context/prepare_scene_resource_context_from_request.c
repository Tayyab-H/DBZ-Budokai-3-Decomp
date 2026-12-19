#include "m2c_prelude.h"

s32 get_resource_header_entry();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_header_contents();

void prepare_scene_resource_context_from_request(void *arg0)
{
  s8 *new_var;
  new_var = (s8 *) arg0;
  *((s32 *) (new_var + 0x1C)) = (s32) (*((s32 *) (((s8 *) (*((void **) (new_var + 0x14)))) + 0x54)));
  *((s32 *) (((s8 *) (*((void **) (new_var + 0x14)))) + 0x54)) = 0;
  release_file_request(*((void **) (new_var + 0x14)), 0);
  *((void **) (new_var + 0x14)) = (void *) 0;
  relocate_resource_header_contents(*((s32 *) (new_var + 0x1C)));
  *((s32 *) (new_var + 0x20)) = get_resource_header_entry(*((s32 *) (new_var + 0x1C)), 0);
  *((s32 *) (new_var + 0x24)) = get_resource_header_entry(*((s32 *) (new_var + 0x1C)), 1);
  *((s32 *) (new_var + 0x28)) = get_resource_header_entry(*((s32 *) (new_var + 0x1C)), 2);
  *((s32 *) (new_var + 0x30)) = get_resource_header_entry(*((s32 *) (new_var + 0x1C)), 3);
  *((s32 *) (new_var + 0x2C)) = get_resource_header_entry(*((s32 *) (new_var + 0x1C)), 4);
  *((s32 *) (new_var + 0x18)) = 0;
}

