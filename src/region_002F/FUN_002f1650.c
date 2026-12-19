#include "m2c_prelude.h"

void FUN_00133b50(s32, s32);
void FUN_002f0bc0(void *);
s16 FUN_002f4a80(s32);
void FUN_002f4a90(s32);
void append_render_queue_record(s32);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_0047096C;
extern void FUN_002f1770();

typedef struct {
  u8 pad0[4];
  s32 recs[0x43];
  s32 f110;
  u8 pad114[0x14];
  u16 ids[0x24];
  u8 f170;
} Obj;

void FUN_002f1650(void *arg0)
{
  Obj *o = *((Obj **) (((s8 *) arg0) + 0x30));
  void *s0 = D_0047096C;
  s32 i;
  s32 a;
  void *v;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  a = *((s32 *) (((s8 *) s0) + 0x10));
  D_00470704 = a;
  D_0047070C = 0x5000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x5000);
  D_00470238 = 0;
  FUN_002f0bc0(o);
  if (o->f170 < 5)
  {
    for (i = 0; i < 0x24; i++)
    {
      if (o->ids[i] != 0xFFFF)
      {
        append_render_queue_record(o->recs[i]);
      }
    }

  }
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  if (FUN_002f4a80(o->f110) == 4)
  {
    FUN_002f4a90(o->f110);
    v = (void *) FUN_002f1770;
    o->f110 = 0;
    v = (v == 0) ? 0 : v;
    *((void **) (((s8 *) arg0) + 0x1C)) = v;
  }
}

