#include "m2c_prelude.h"

s32 get_resource_header_entry(u8 *arg0, s32 arg1)
{
  s32 *var_a2;
  s32 var_v0;
  var_v0 = 0;
  var_a2 = (void *) 0;
  if ((arg1 >= 0) && (arg1 < (*((s32 *) (((s8 *) arg0) + 0x10)))))
  {
    var_a2 = *((s32 **) (((s8 *) arg0) + 0x14));
    var_a2 += arg1 * 4;
  }
  if (var_a2 != ((void *) 0))
  {
    var_v0 = *var_a2;
  }
  return var_v0;
}

