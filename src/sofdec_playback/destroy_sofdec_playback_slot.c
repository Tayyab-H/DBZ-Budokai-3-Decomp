#include "m2c_prelude.h"

typedef struct Obj Obj;
typedef struct ObjVt {
  u8 pad[0x14];
  void (*f14)(Obj *);
  u8 pad2[4];
  void (*f1C)(Obj *);
} ObjVt;
struct Obj {
  ObjVt *vt;
};

typedef struct Slot {
  Obj *obj;
  s32 a;
  s32 b;
  u8 pad[9];
  s8 c;
  u8 pad2[0x108 - 0x16];
} Slot;

void release_pool_block(s32);
void reset_sofdec_playback_slots(void);
extern u8 D_00470318[4];
extern s32 D_0047031C;
extern volatile Slot D_0047E0A0[];

void destroy_sofdec_playback_slot(int arg0)
{
  volatile Slot *s;
  if (arg0 == (-1))
  {
    reset_sofdec_playback_slots();
    return;
  }
  s = &D_0047E0A0[arg0];
  if (s->obj != 0)
  {
    s->obj->vt->f1C(s->obj);
    s->obj->vt->f14(s->obj);
    release_pool_block(s->a);
    if ((s->b != 0) && (s->c != 0))
    {
      release_pool_block(s->b);
    }
    s->obj = 0;
    D_00470318[D_0047031C] = arg0;
    D_0047031C++;
  }
}








