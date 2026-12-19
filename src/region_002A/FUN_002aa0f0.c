#include "m2c_prelude.h"

s32 allocate_transform_record(void);
void dispatch_registered_resource_format(s32);
void release_file_work_reference(s32);
void release_transform_record(s32);
extern f32 D_004708F8;

typedef struct {
  s32 a, b, c, d, e;
  f32 f;
  s32 g;
  s32 pad[5];
} Ent;

typedef struct {
  Ent e[3];
} Grp;

extern Grp D_005BC440[];

void FUN_002aa0f0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  Ent *p = &D_005BC440[arg0].e[arg1 + 1];
  if (p->a != 0)
    release_file_work_reference(p->a);
  if (p->c != 0)
    release_transform_record(p->c);
  p->a = arg2;
  p->b = arg3;
  dispatch_registered_resource_format(p->b);
  p->c = allocate_transform_record();
  p->d = 0;
  p->e = 0;
  p->f = D_004708F8;
  p->g = 0;
}
