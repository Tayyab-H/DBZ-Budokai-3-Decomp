#include "m2c_prelude.h"

s32 character_cloth_component_is_ready(s32);
s32 character_resource_buffer_is_ready(s32);
s32 is_character_file_resource_ready(s32);

typedef struct {
  s32 buf[8];
  s32 file[2];
  s32 cloth[1];
  s8 nbuf;
  s8 nfile;
  s8 ncloth;
} Res;

s32 are_character_auxiliary_resources_ready(Res *r)
{
  s32 i;
  if (r == 0) return 1;
  for (i = 0; i < r->nbuf; i++) {
    if (character_resource_buffer_is_ready(r->buf[i]) == 0) return 0;
  }
  for (i = 0; i < r->nfile; i++) {
    if (is_character_file_resource_ready(r->file[i]) == 0) return 0;
  }
  for (i = 0; i < r->ncloth; i++) {
    if (character_cloth_component_is_ready(r->cloth[i]) == 0) return 0;
  }
  return 1;
}
