#include "m2c_prelude.h"

typedef struct Rec { u8 pad[0x48]; struct Rec *volatile prev; struct Rec *volatile next; } Rec;

extern s32 D_004702A8;
extern Rec *D_004702AC;
extern Rec *D_004702B0;
extern Rec *D_0047D4E0[];

void release_transform_record(Rec *arg0)
{
  D_004702A8 -= 1;
  if (arg0->next != 0)
    arg0->next->prev = arg0->prev;
  else
    D_004702B0 = arg0->prev;
  if (arg0->prev != 0)
    arg0->prev->next = arg0->next;
  else
    D_004702AC = arg0->next;
  D_0047D4E0[D_004702A8] = arg0;
}
