#include "m2c_prelude.h"

void relocate_resource_graph(void *);

void FUN_002a09c0(void *arg0)
{
  if (((u32) (*((u32 *) (((s8 *) arg0) + 0x14)))) <= ((u32) arg0))
  {
    relocate_resource_graph(arg0);
  }
}

