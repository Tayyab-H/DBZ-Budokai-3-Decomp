#include "m2c_prelude.h"

M2C_UNK dispatch_registered_resource_format();
void * get_resource_header_entry();
M2C_UNK release_file_request();

void FUN_00253490(void *arg0)
{
  s8 *new_var2;
  void *temp_a0;
  s8 *new_var;
  void *temp_a1;
  void *temp_s1;
  new_var = (s8 *) arg0;
  if ((*((s8 *) (new_var + 0x14))) == 0)
  {
    temp_s1 = *((void **) (new_var + 0x10));
    new_var2 = (s8 *) temp_s1;
    new_var2 = new_var2 + 0x40;
    if (temp_s1 != ((void *) 0))
    {
      *((void **) (new_var + 0x10)) = (void *) (*((void **) (((s8 *) temp_s1) + 0x40)));
      *((void **) (new_var + 0xC)) = (void *) (*((void **) (((s8 *) (*((void **) (new_var + 0x10)))) + 0x50)));
      dispatch_registered_resource_format(*((void **) (new_var + 0xC)));
      *((void **) new_var2) = (void *) 0;
      release_file_request(temp_s1, 0);
      *((void **) (new_var + 4)) = get_resource_header_entry(*((void **) (new_var + 0xC)), 0);
      temp_a0 = *((void **) (new_var + 4));
      if (temp_a0 != ((void *) 0))
      {
        dispatch_registered_resource_format(temp_a0);
      }
      *((void **) (new_var + 8)) = get_resource_header_entry(*((void **) (new_var + 0xC)), 1);
      temp_a1 = *((void **) (new_var + 8));
      if ((temp_a1 != ((void *) 0)) && ((*((s8 *) (((s8 *) temp_a1) + 0))) != 0x21))
      {
        *((s8 *) (((s8 *) temp_a1) + 0)) = 0x21;
        *((void **) (((s8 *) temp_a1) + 8)) = (void *) (((u8 *) temp_a1) + ((u32) (*((void **) (((s8 *) temp_a1) + 8)))));
      }
    }
    *((s8 *) (new_var + 0x14)) = 1;
  }
}

