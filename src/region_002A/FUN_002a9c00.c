#include "m2c_prelude.h"

s32 create_motion_object(s32, s32, s32);
void dispatch_registered_resource_format(s32);
struct MotionFactoryDescriptor;
struct MotionObject;
void *initialize_motion_object(struct MotionFactoryDescriptor *, u32, struct MotionObject *);
void populate_object_resource_match_indices(s32, s32, s32);
void release_file_work_reference(s32);
typedef struct Slot { s32 head[3]; s32 work[7]; s32 fmt[4]; s32 rest; s32 motion; u8 pad[0x20E0 - 0x40]; } Slot;
typedef struct Group { Slot s[4]; } Group;
extern Group D_005ABA80[];

void FUN_002a9c00(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  Slot *slot = &D_005ABA80[arg0].s[arg1];
  u8 *s = (u8 *)slot;
  s32 off = arg2 * 4;
  s32 *p = (s32 *)(off + (u8 *)slot->work);
  s32 *fmt;
  if (*p != 0)
    release_file_work_reference(*p);
  *p = arg3;
  fmt = (s32 *)(off + (u8 *)slot->fmt);
  *fmt = arg4;
  dispatch_registered_resource_format(arg4);
  if (*(s32 *)(s + 0x3C) == 0) {
    if (*(s32 *)(s + 0x38) != 0) {
      *(s32 *)(s + 0x3C) = create_motion_object(*(s32 *)(s + 0x38), 0, 0);
    } else if (*(s32 *)(s + 4) != 0) {
      *(s32 *)(s + 0x3C) = (s32)initialize_motion_object((struct MotionFactoryDescriptor *)*(s32 *)(s + 0x20), 0, 0);
    }
  }
  if (*(s32 *)(s + 0x3C) != 0)
    populate_object_resource_match_indices(*(s32 *)(s + 0x3C), arg2, *fmt);
  *(s8 *)(s + 0x20A0) = 0;
  *(s32 *)(s + 0x2094) = 0;
  *(s32 *)(s + 0x208C) = 0;
}
