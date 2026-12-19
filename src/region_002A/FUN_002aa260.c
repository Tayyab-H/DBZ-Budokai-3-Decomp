#include "m2c_prelude.h"

void dispatch_registered_resource_format(s32);
void populate_resource_mapping_matches(void *, s32, s32);
void release_file_work_reference(s32);

typedef struct {
  u8 pad0[0x14];
  s32 work[7];
  s32 fmt[4];
  u8 rest[0x20E0 - 0x40];
} Slot;

typedef struct {
  Slot s[4];
  u8 pad[0x8380 - 4 * 0x20E0];
} Group;

extern Group D_005ABA80[];

void FUN_002aa260(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  Slot *s = &D_005ABA80[arg0].s[arg1];
  s32 off = arg2 * 4;
  s32 *p = (s32 *)(off + (u8 *)s->work);
  if (*p != 0)
    release_file_work_reference(*p);
  *p = arg3;
  *(s32 *)((u8 *)s->fmt + off) = arg4;
  dispatch_registered_resource_format(arg4);
  populate_resource_mapping_matches(s->rest, arg2, arg4);
}
