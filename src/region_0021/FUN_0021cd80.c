#include "m2c_prelude.h"
M2C_UNK FUN_0023a840(); M2C_UNK FUN_00240390(); M2C_UNK FUN_0025a0e0(); M2C_UNK FUN_002cd870(); M2C_UNK FUN_002e98e0();
s32 build_render_node_from_source(s32, f32);
M2C_UNK dispatch_registered_resource_format();
s32 get_resource_header_entry();
M2C_UNK load_default_render_state_record(); M2C_UNK memcpy_00125740(); M2C_UNK memset_001258f8(); M2C_UNK pop_render_state_record(); M2C_UNK push_render_state_record(); M2C_UNK release_file_request(); M2C_UNK set_resource_translation_context();
extern s32 D_0046A430[];
typedef struct { s32 id; s32 *dest; } Resource;
typedef struct { u8 pad[0xE58]; s32 header; } State;
typedef struct { s32 a,b; s32 *dest; } RequestDest;
extern RequestDest D_0046A470;
extern Resource D_0046A480[];
extern u8 *D_0046FDFC;
extern s32 D_00470238, D_00470680, D_00470684, D_0047068C;
extern f32 D_00470690, D_00470694;
extern u8 *D_00470698, *D_004706A0;
extern s32 D_00470704,D_00470708,D_0047070C;
extern s32 D_004E0600[],D_004E0604[];
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))
void FUN_0021cd80(void)
{
  s32 j;
  s32 off;
  State *state;
  u8 *base;
  s32 flag;
  u32 off2;
  s32 i;
  u8 *cur;
  u8 *sub;
  u8 *src;
  u8 *cursor;
  u8 **req;
  off2 = 0;
  off = 0;
  flag = 0;
  i = 0;
  state = (State *)D_0046FDFC;
  base = (u8 *)state;
  D_00470690 = (f32) (*D_004E0600);
  D_00470694 = (f32) (*D_004E0604);
  do
  {
    src = (D_0046FDFC + off) + 0xCB0;
    cursor = D_0046FDFC + off2;
    if (i == (-1))
    {
      sub = 0;
    }
    else
    {
      sub = cursor + 0x110;
    }
    base[0xCA0 + i] = i;
    memset_001258f8(cursor, 0, 0x190);
    j = 0;
    *((s16 *) (((u8 *) cursor) + 0)) = *((s16 *) (((u8 *) src) + 0x10));
    *((s32 *) (((u8 *) cursor) + 8)) = *((s32 *) (((u8 *) src) + 0x24));
    *((s32 *) (((u8 *) cursor) + 4)) = *((s32 *) (((u8 *) src) + 0x28));
    *((s32 *) (((u8 *) cursor) + 0x10)) = *((s32 *) (((u8 *) src) + 0x2C));
    *((s32 *) (((u8 *) cursor) + 0xC)) = *((s32 *) (((u8 *) src) + 0x30));
    *((s16 *) (((u8 *) cursor) + 2)) = *((s16 *) (((u8 *) src) + 0x14));
    *((s16 *) (((u8 *) cursor) + 0x1C)) = *((s16 *) (((u8 *) src) + 0x34));
    do
    {
      *((s16 *) (((u8 *) cursor) + 0x1E)) = *((s16 *) (((u8 *) src) + 0x36));
      if ((*((s16 *) (((u8 *) cursor) + 0x1E))) == 0x19C)
      {
        flag = 1;
      }
      ++j;
      src += 2;
      cursor += 4;
    }
    while (j < 7);
    *((s16 *) (((u8 *) sub) + 0x58)) = 100;
    *((s16 *) (((u8 *) sub) + 0x5A)) = 100;
    *((s16 *) (((u8 *) sub) + 0x4E)) = -2;
    ++i;
    off += 0x50;
    off2 += 0x190;
  }
  while (i < 4);
  {
    s32 offset;
    s32 k;
    u8 *p;
    k = 0;
    if (flag == 1)
    {
      offset = 0;
      do
      {
        p = D_0046FDFC;
        if (k == (-1))
        {
          p = 0;
        }
        else
        {
          p = (p + offset) + 0x110;
        }
        *((s32 *) (((u8 *) p) + 0)) |= 0x800;
        ++k;
        offset += 0x190;
      }
      while (k < 4);
    }
  }
  memcpy_00125740(base + 0x650, base, 0x650);
  {
    RequestDest *rd;
    u8 *request;
    request = *(req = &D_00470698);
    rd=&D_0046A470;
    if(request) {
      s32 value=W(request,0x54);
      *rd->dest=value;
      W(*req,0x54)=0;
      release_file_request(*req,0);
      *req=0;
      dispatch_registered_resource_format(*rd->dest);
    }
  }
  {s32 count;
   count=0; cursor=(u8 *)&D_0046A480;
   do {
      s32 value=get_resource_header_entry(state->header,((Resource *)cursor)->id);
      *((Resource *)cursor)->dest=value;
      dispatch_registered_resource_format(*((Resource *)cursor)->dest);
      ++count; cursor+=sizeof(Resource);
   } while(count<13); }
  cur = (u8 *) base;
  cur = cur + 0xE64;
  if (D_004706A0)
  {
    src = (u8 *) base;
    *((s32 *) (src + 0xE5C)) = *((s32 *) (((u8 *) D_004706A0) + 0x54));
    *((s32 *) (((u8 *) D_004706A0) + 0x54)) = 0;
    dispatch_registered_resource_format(*((s32 *) (src + 0xE5C)));
    *((s32 *) (src + 0xE6C)) = get_resource_header_entry(*((s32 *) (src + 0xE5C)), 0);
    *((s32 *) cur) = get_resource_header_entry(*((s32 *) (((u8 *) base) + 0xE5C)), 1);
    if (*((s32 *) (((u8 *) base) + 0xE6C)))
    {
      dispatch_registered_resource_format(*((s32 *) (((u8 *) base) + 0xE6C)));
    }
    if (*((s32 *) cur))
    {
      dispatch_registered_resource_format(*((s32 *) (((u8 *) base) + 0xE64)));
    }
    D_004706A0 = 0;
  }
  D_00470680 = 0x80000000;
  D_00470684 = D_0046A430[*((s16 *) (((u16 *) base) + 0x6F8))];
  cur = base + 0xDF0;
  push_render_state_record(0);
  load_default_render_state_record(0);
  *((f32 *) (((u8 *) D_0046FDFC) + 0x640)) = *((f32 *) (((u8 *) cur) + 4));
  cur = D_0046FDFC;
  if ((*((f32 *) (((u8 *) cur) + 0xDF4))) != (-2.0f))
  {
    j = *((s32 *) (((u8 *) cur) + 0xE60));
    D_00470704 = j;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(j, 0x04000000);
    D_00470238 = 0;
    if ((*((f32 *) (((u8 *) cur) + 0xDF4))) == (-1.0f))
    {
      D_0047068C = build_render_node_from_source(((s32 *) (*((s32 *) (((u8 *) ((u8 *) (*((s32 *) (((u8 *) cur) + 0xE68))))) + 0x14))))[(*((s16 *) (((u8 *) D_0046FDFC) + 0xDF0))) == 2], 1000.0f);
    }
    else
    {
      D_0047068C = build_render_node_from_source(((s32 *) (*((s32 *) (((u8 *) ((u8 *) (*((s32 *) (((u8 *) cur) + 0xE68))))) + 0x14))))[(*((s16 *) (((u8 *) D_0046FDFC) + 0xDF0))) == 2], 0.0f);
    }
  }
  FUN_0023a840();
  FUN_00240390();
  FUN_0025a0e0();
  FUN_002cd870();
  FUN_002e98e0();
  pop_render_state_record();
}








