#include "m2c_prelude.h"

struct Node;
struct RenderRecordNode;
void advance_render_animation_node(struct RenderRecordNode *node, f32 delta);
void collect_render_queue_records(u8 *node);
void pop_render_state_record(void);
typedef struct RenderStateRecord RenderStateRecord;
void push_render_state_record(const RenderStateRecord *source);
void set_render_record_value(struct Node *node, s32 propagate, f32 value);
void set_resource_translation_context(u8 *resource, s32 base);
extern s8 D_00456B10[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470934;
extern u16 D_00492FCC[];
extern u16 D_00492FCE[];
extern u16 D_0049302E[];
extern u8 D_004B4B40[];

static inline s32 cfg_value_index(s8 value)
{
    s32 i=0;
    do {
        if(D_00456B10[i]==value) return i;
        ++i;
    } while(i<10);
    return 0;
}

#define ADJUST(p, off, delta) do { \
  u32 row_offset=((u32)(p)*5u)<<1; \
  s8 *row=(s8 *)D_004B4B40+row_offset; \
  s8 *cfg=(s8 *)D_004B4B40+row_offset+0x2BA86; \
  s8 value = cfg[off]; \
  s32 i = cfg_value_index(value); \
  i += (delta); \
  if ((delta) < 0) { if (i < 0) i = 9; } \
  else { if (i >= 10) i = 0; } \
  cfg[off] = D_00456B10[i]; \
  row[0x2BAA2 + (off)] = cfg[off]; \
} while (0)
#define SELECT(mask,off,node,p) if (held & (mask)) { \
  if (transition & 0x80) { ADJUST(p, off, -1); } \
  else if (transition & 0x20) { ADJUST(p, off, 1); } \
  selected_node = *(u8 **)(state + node); \
}
void FUN_002dbfe0(void) {
  u8 *selected_node = 0;
  u8 *state = D_00470934;
  u32 transition,held;
  s32 port=*(s32 *)(state+0x380);
  s32 offset=port*0xB8;
  transition=*(u16 *)((u8 *)D_00492FCE+offset)|*(u16 *)((u8 *)D_0049302E+offset);
  held=*(u16 *)((u8 *)D_00492FCC+offset);
  SELECT(0x400,4,0xD8,port)
  else SELECT(0x100,2,0xD4,port)
  else SELECT(0x800,5,0xE0,port)
  else SELECT(0x200,3,0xDC,port)
  SELECT(0x8000,9,0xF0,*(s32 *)(D_00470934+0x380))
  else SELECT(0x1000,6,0xE4,*(s32 *)(D_00470934+0x380))
  else SELECT(0x2000,7,0xE8,*(s32 *)(D_00470934+0x380))
  else SELECT(0x4000,8,0xEC,*(s32 *)(D_00470934+0x380))
  if (selected_node != 0) {
    s32 context;
    set_render_record_value((struct Node *)selected_node, 1, 0.0f);
    push_render_state_record(0);
    push_render_state_record(0);
    context = *(s32 *)(state + 0xC);
    D_00470704 = context;
    D_00470708 = 0;
    D_0047070C = 0;
    set_resource_translation_context((u8 *)(u32)context, 0);
    D_00470238 = 0;
    advance_render_animation_node((struct RenderRecordNode *)selected_node, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(selected_node);
    pop_render_state_record();
  }
}