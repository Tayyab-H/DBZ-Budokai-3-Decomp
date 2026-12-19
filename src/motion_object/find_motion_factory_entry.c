#include <stdint.h>
#include "motion_object.h"
#include "string_match.h"

typedef struct { char name[32]; } FEnt;
typedef struct { char pad[0x10]; int32_t count; char pad2[8]; FEnt *table; } FDesc;

int32_t find_motion_factory_entry(const MotionFactoryDescriptor *factory, const char *name)
{
  const char *n = name;
  const FDesc *f = (0, (const FDesc *) factory);
  int32_t index;
  if (f->table == 0)
  {
    return -1;
  }
  for (index = 0; index < ((0, (const FDesc *) factory))->count; index++)
  {
    if (strings_match_at_underscore_boundary((void *) ((0, (const FDesc *) factory))->table[index].name, n))
    {
      return index;
    }
  }

  return -1;
}

