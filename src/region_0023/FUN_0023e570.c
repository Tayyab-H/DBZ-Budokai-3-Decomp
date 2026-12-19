#include "m2c_prelude.h"
s32 FUN_0021c3d0(s32);
void FUN_0021c400(s32);
void FUN_0021c430(s32);
u8 *FUN_0021c620(s32);
u8 *FUN_0021c660(s32);
void build_render_record_from_timeline(s32, s32, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_resource_translation_context(s32,s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern f32 D_00470710;
extern u8 D_0058BF70[], D_0058C190[];
void FUN_0023e570(s32 arg0)
{
  u8 *s3;
  s32 obj;
  u8 *s2;
  u8 *s1;
  unsigned int offset;
  s32 current;
  s32 maximum;
  s32 i;
  f32 *fp;
  u8 *p;
  s3 = D_0046FDFC;
  obj = FUN_0021c3d0(arg0);
  s2 = FUN_0021c660(obj);
  FUN_0021c430(obj);
  s1 = FUN_0021c620(obj);
  FUN_0021c400(obj);
  obj = *((s32 *) (s3 + 0xE84));
  D_00470704 = obj;
  D_0047070C = 0x04010000;
  D_00470708 = 0;
  set_resource_translation_context(obj, 0x04010000);
  D_00470238 = 0;
  current = (*((s32 *) (s2 + 0x10))) / 1000;
  maximum = (*((s32 *) (s2 + 0x14))) / 1000;
  i = 0;
  offset = arg0 * 100;
  p = D_0058BF70 + offset;
  do
  {
    *((s32 *) (p + 0x240)) = i >= maximum;
    *((f32 *) (p + 0x224)) = 1000.0f;
    if (i == current)
    {
      *((f32 *) (p + 0x224)) = (f32) ((*((s32 *) (s2 + 0x10))) % 1000);
    }
    if (current < i)
    {
      *((f32 *) (p + 0x224)) = 0.0f;
    }
    i++;
    p += 4;
  }
  while (i < 7);
  if ((*((s32 *) s1)) & 0x200)
  {
    fp = ((f32 *) (D_0058C190 + offset)) + ((*((s32 *) (s2 + 0x10))) / 1000);
    *fp += *((f32 *) (s1 + 0x34));
  }
  if ((*((s32 *) s1)) & 0x400)
  {
    push_render_state_record(0);
    load_default_render_state_record(0);
    build_render_record_from_timeline(((s32 *)((*((u8 **) ((*((u8 **) (s3 + 0xE88))) + 0x1C))) + 0xA8))[arg0], *((s32 *) (D_0058C190 + offset)), *((f32 *) (s1 + 0x34)));
    pop_render_state_record();
  }
  if ((*((s32 *) (s2 + 0x10))) < 1000)
  {
    *((f32 *) (s1 + 0x38)) = (*((f32 *) (s1 + 0x38))) + D_00470710;
  }
}


