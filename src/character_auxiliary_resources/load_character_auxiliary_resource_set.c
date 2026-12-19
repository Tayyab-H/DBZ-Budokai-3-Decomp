#include "m2c_prelude.h"
typedef struct Aux { s8 n0; s8 n1; s8 n2; s8 pad; s32 a[8]; s32 b[2]; s32 c[4]; } Aux;
typedef struct Res { s32 a[8]; s32 b[2]; s32 c[1]; s8 n0; s8 n1; s8 n2; s8 pad; s32 pad2[2]; Aux *src; s32 v3c; s8 f40; } Res;

Res *allocate_pool_block(s32, s32, void *, s32);
s32 create_character_cloth_component(s32);
s32 create_character_file_resource_record(s32);
s32 create_character_resource_buffer(s32);
void memset_001258f8(void *, s32, s32);
extern s32 D_00469390[];

Res *load_character_auxiliary_resource_set(Aux *arg0)
{
  Res *r;
  s32 i;
  if (arg0 == 0) return 0;
  r = allocate_pool_block(0x44, 1, D_00469390, 0x86);
  memset_001258f8(r, 0, 0x44);
  r->src = arg0;
  r->n0 = arg0->n0;
  r->n1 = arg0->n1;
  r->n2 = arg0->n2;
  r->f40 = 0;
  r->v3c = 0;
  for (i = 0; i < arg0->n0; i++)
    r->a[i] = create_character_resource_buffer(arg0->a[i]);
  for (i = 0; i < arg0->n1; i++) {
    s32 v;
    r->b[i] = create_character_file_resource_record(arg0->b[i]);
    v = r->b[i];
    if (v != 0) {
      v = *(s32 *)((u8 *)v + 0x2C);
      if (v != 0) r->v3c = v;
    }
  }
  for (i = 0; i < arg0->n2; i++)
    r->c[i] = create_character_cloth_component(arg0->c[i]);
  return r;
}
