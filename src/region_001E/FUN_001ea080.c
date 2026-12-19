#include "m2c_prelude.h"

s32 * get_character_slot_resource_address_plus_0x24(s32);
s32 * get_scene_resource_file_id_for_row(s32);
s32 queue_file_read_by_id(s32, s32, s32);
void set_character_resource_file_mode(s32);
extern u8 *D_00470570;

typedef struct {
  s32 id;
  u8 pad[0x1C];
  s32 id2;
  u8 pad2[0xC];
  s32 handle;
  u8 pad3[0xCC - 0x34];
} Ent;

typedef struct { u8 pad[0x290]; Ent ents[4]; } Big;

s32 FUN_001ea080(u8 *arg0)
{
  u8 *base = D_00470570;
  Ent *e;
  s32 r;
  s32 i;
  set_character_resource_file_mode(1);
  e = (Ent *)(base + 0x290);
  e->handle = queue_file_read_by_id(*get_scene_resource_file_id_for_row(*(s16 *)(arg0 + 0x154)), 0, 1);
  e->id = 1;
  e->id2 = 1;
  e = (Ent *)(base + 0x35C);
  r = e->handle = queue_file_read_by_id(0x1001F, 0, 1);
  e->id = 2;
  e->id2 = 2;
  for (i = 0; i < *(s32 *)(base + 0x88D8); i++)
  {
    e = &((Big *)base)->ents[i + 2];
    r = e->handle = queue_file_read_by_id(*get_character_slot_resource_address_plus_0x24(i) | 0x10000, 0, 1);
    e->id = i + 3;
    e->id2 = i + 3;
  }
  set_character_resource_file_mode(0);
  return r;
}
