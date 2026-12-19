#include "m2c_prelude.h"
typedef struct Record {
    u8 pad[14];
    s16 count;
    u8 rest[48];
    u8 *entries[1];
} Record;
typedef struct Header {
    s32 unk;
    s32 count;
    Record *records;
} Header;
void FUN_001ac400(Header *arg0)
{
  Record *p;
  s32 i;
  s32 j;
  s32 n;
  u8 *next;
  arg0->records = (Record *) (((u8 *) arg0->records) + ((s32) arg0));
  p = arg0->records;
  for (i = 0; i < arg0->count; i++)
  {
    for (j = 0; j < (n = p->count); j++)
    {
      p->entries[j] = p->entries[j] + ((s32) arg0);
    }

    n = p->count;
    p = (Record *) (((s32) (p + 1)) + ((n - 1) * 4));
  }

}

