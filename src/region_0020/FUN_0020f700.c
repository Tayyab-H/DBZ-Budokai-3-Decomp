#include "m2c_prelude.h"

M2C_UNK FUN_0020a7f0();
M2C_UNK FUN_0020cb90();
M2C_UNK FUN_00218440();
M2C_UNK memset_001258f8();
M2C_UNK release_pool_block();
M2C_UNK set_record_word_0x38_to_minus_one();
extern M2C_UNK D_00568C10[];
extern s32 D_00572140[];

typedef struct Node {
  struct Node *next;
  s32 pad4;
  s32 state;
  s32 fn;
  u8 pad10[0xE];
  s16 flags;
} Node;

typedef struct Slot {
  u8 pad0[0x9C];
  s32 pool;
  u8 padA0[0x20E8 - 0xA0];
  s32 rec;
  u8 pad20EC[0x2140 - 0x20EC];
} Slot;

extern Slot D_00568C90[];
extern struct { Node *head; u8 pad[0x7C]; } D_00568B90;

void FUN_0020f700(s32 arg0)
{
  u8 buf[0x2C];
  Slot *slot;
  Node *node;
  s32 i;
  s32 fn;

  for (i = 0; i < 0x10; i++)
  {
    if (arg0 == -1 || arg0 == i)
    {
      slot = &D_00568C90[i];
      if (slot->pool != 0)
      {
        release_pool_block(slot->pool);
        slot->pool = 0;
      }
      if (slot->rec != 0)
      {
        set_record_word_0x38_to_minus_one(slot->rec);
        slot->rec = 0;
      }
    }
  }
  if (arg0 == -1)
  {
    for (node = D_00568B90.head; node != (Node *) D_00568C10; node = node->next)
    {
      if (node->flags & ~0x800)
      {
        node->state = -1;
        fn = node->fn;
        if (fn > 0)
        {
          ((void (*)(Node *)) fn)(node);
        }
      }
    }
    for (node = D_00568B90.head; node != (Node *) D_00568C10; node = node->next)
    {
      if (node->state == -1)
      {
        FUN_0020cb90(node);
      }
    }
    memset_001258f8(buf, 0, 0x2C);
    FUN_00218440(0x10, buf);
    FUN_0020a7f0(-1);
  }
}
















