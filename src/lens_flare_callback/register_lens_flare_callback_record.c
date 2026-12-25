#include "m2c_prelude.h"

s32 get_resource_header_entry(u8 *, s32);
void *memset_001258f8(void *, s32, u32);
typedef struct Record Record;
Record *register_priority_ordered_record(u32, const char *, s32, void (*)(u8 *), void (*)(u8 *));
extern u8 D_0044A880[];
extern u8 D_0044AE50[];
extern u8 D_00469898[];
extern s32 D_0051CCE0[];
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];
extern void FUN_001f0a50(u8 *);
extern void FUN_001f0e20(u8 *);

typedef struct {
  u8 pad0[0x10];
  f32 v[4];
  u8 *p20;
  u8 pad2[4];
  s32 i28;
  u8 payload_tail[0x54];
} Rec;

void register_lens_flare_callback_record(void)
{
  Rec *rec;
  u8 *p;
  u8 *q;
  u8 *outer;
  s32 flags;
  q = D_0044AE50 + ((*D_0051CCE0) * 0x5C);
  p = (q + ((*D_0051CD20) << 5)) + 0x1C;
  if ((*((s32 *) (p + 8))) >= 0)
  {
    outer = (u8 *)register_priority_ordered_record(0x86000000u, (const char *)D_00469898, 0, FUN_001f0a50, FUN_001f0e20);
    flags=0x2800; rec=(Rec *)(outer+0x30); *((s32 *)(outer+0x20))=flags;
    memset_001258f8(rec, 0, 0x80);
    rec->i28 = get_resource_header_entry((u8 *)*D_0051CD0C, 0x280);
    rec->p20 = D_0044A880 + ((*((s32 *) (p + 8))) * 0x10);
    {
      u8 *vu_ptr0 = (u8 *) rec->v;
      /* VU0 macro code */
asm volatile {
sqc2 vf0, 0(vu_ptr0)
}
    }
    rec->v[2] = -1.0f;
  }
}

