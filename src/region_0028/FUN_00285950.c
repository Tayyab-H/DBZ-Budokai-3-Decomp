#include "m2c_prelude.h"

typedef struct { s32 x, y, z; float w; } Quad;
extern Quad D_00453510, D_00453520, D_00453530;
extern u8 D_0046B841[];
void set_resource_translation_context(s32, s32);
void FUN_00134690(s32, s32, Quad *, s32, s32, s32);
void FUN_00135f10(const void *, const void *);
void flush_render_packet_batch(void);

void FUN_00285950(u8 *arg0, s16 arg1)
{
  Quad pos = D_00453510;
  Quad uv = D_00453520;
  Quad param = D_00453530;
  u8 *p;
  s32 v;
  param.w = *(float *)(arg0 + 0x284);
  set_resource_translation_context(*(s32 *)(arg0 + 4), 0x7000);
  v = arg1;
  p = D_0046B841 + v * 2;
  FUN_00134690(1, 0x101924, &param, *p, 0x44, 5);
  pos.x = 0x437A0000;
  pos.y = 0x437A0000;
  uv.x = 0x3BC00000;
  uv.y = 0x3BC00000;
  FUN_00135f10(&pos, &uv);
  pos.x = 0xC37A0000;
  uv.x = 0x3F160000;
  FUN_00135f10(&pos, &uv);
  pos.x = 0x437A0000;
  pos.y = 0xC37A0000;
  uv.x = 0x3BC00000;
  uv.y = 0x3F160000;
  FUN_00135f10(&pos, &uv);
  pos.x = 0xC37A0000;
  uv.x = 0x3F160000;
  FUN_00135f10(&pos, &uv);
  flush_render_packet_batch();
}
