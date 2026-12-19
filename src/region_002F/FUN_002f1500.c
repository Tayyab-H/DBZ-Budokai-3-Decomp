#include "m2c_prelude.h"

void FUN_00133b50(s32, s32);
void FUN_002f0bc0(u8 *);
s32 FUN_002f4b20(s32);
void append_render_queue_record(s32);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470910;
extern u8 *D_0047096C;
extern u16 D_00492FCE[];
extern s8 D_004B4B63[];
extern void FUN_002f1300();

void FUN_002f1500(u8 *arg0)
{
  u8 *s3;
  u8 *g;
  s32 i;
  u8 *p1;
  u8 *p0;
  s32 a;
  s3 = *((u8 **) (arg0 + 0x30));
  g = D_0047096C;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  a = *((s32 *) (g + 0x10));
  D_00470704 = a;
  D_0047070C = 0x5000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x5000);
  D_00470238 = 0;
  FUN_002f0bc0(s3);
  i = 0;
  if (s3[0x170] < 5)
  {
    p1 = s3;
    p0 = s3;
    do
    {
      if ((*((u16 *) (p1 + 0x128))) != 0xFFFF)
      {
        append_render_queue_record(*((s32 *) (p0 + 4)));
      }
      p1 += 2;
      p0 += 4;
      i++;
    }
    while (i < 0x24);
  }
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  if (((*((s32 *) (D_00470910 + 0x27C))) == 2) && (D_00492FCE[(*D_004B4B63) * 0x5C] & 0x4000))
  {
    goto L;
  }
  return;
  L:
  *((s32 *) (s3 + 0x110)) = FUN_002f4b20(4);

  {
    s32 v = (s32) FUN_002f1300;
    v = (v == 0) ? 0 : v;
    *((s32 *) (arg0 + 0x1C)) = v;
  }
}


