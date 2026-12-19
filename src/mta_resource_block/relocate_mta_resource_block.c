#include "m2c_prelude.h"

typedef struct { s32 a; s32 b; s32 p; s32 c; } Ent;
typedef struct { u8 tag; u8 pad[3]; s32 count; Ent (*data)[8]; } Hdr;

void relocate_mta_resource_block(Hdr *h)
{
  Ent (*row)[8];
  s32 i;
  s32 j;
  h->data = (Ent (*)[8]) (((s32) h->data) + ((s32) h));
  row = h->data;
  for (i = 0; i < h->count; i++)
  {
    for (j = 0; j < 6; j++)
    {
      if (row[i][j].p != 0)
      {
        row[i][j].p += (s32) h;
      }
    }

  }

  h->tag = 0x21;
}

