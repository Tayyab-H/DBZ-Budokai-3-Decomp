#include "m2c_prelude.h"
void prepare_dual_context_records(s32);
extern u32 D_004703A4, D_004703A8;
typedef struct Context {
 s8 current; volatile s8 desired;
 s16 count, capacity;
 u8 pad06[12];
 s16 index;
 u8 pad14[16];
 u8 *records;
 u8 pad28[24];
} Context;
extern Context D_0047E4C0[2];
void FUN_00145b40(s32 arg0)
{
  unsigned int new_var2;
  s32 mask;
  s32 i;
  Context *ctx;
  mask = arg0;
  mask = mask + 1;
  ctx = D_0047E4C0;
  for (i = 0; i < 2; i++, mask >>= 1, ctx++)
  {
    ;
    if (mask & 1)
    {
      s32 n;
      s32 last;
      s32 index;
      s32 mode;
      u8 *record;
      mode = ctx->current;
      if (mode != ctx->desired)
      {
        u32 *flags;
        u32 value;
        if (i != 0)
        {
          flags = &D_004703A8;
        }
        else
        {
          flags = &D_004703A4;
        }
        value = *flags;
        switch (ctx->desired)
        {
          case 0:
            value |= 0x20000000;
            break;

          case 2:
            value &= 0x0FFFFFFF;
            break;

        }

        *flags = value;
        prepare_dual_context_records(i);
        ctx->current = ctx->desired;
      }
      else
      {
        if (mode != 0)
        {
          index = ctx->index;
          record = ctx->records + (index << 6);
          last = ctx->capacity - 1;
          for (n = 0; n < ctx->count; n++)
          {
            *((s32 *) (record + 0x14)) = 0;
            *((s32 *) (record + 0x18)) = 0;
            *((s32 *) (record + 0x28)) = 0;
            if (mode == 1)
            {
              *((s32 *) (record + 8)) = 0;
            }
            if (index != last)
            {
              index++;
              record += 0x40;
            }
            else
            {
              index = 0;
              record = ctx->records;
            }
          }

        }
      }
    }
  }

}

