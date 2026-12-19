typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef struct tcb_record tcb_record;
typedef void (*Frame)(tcb_record *);

typedef struct FileHandle FileHandle;
typedef struct FileRequest {
    s8 kind, owns_buffer;
    u8 pad02[2];
    s16 state;
    char path[0x3A];
    s32 work_option;
    u8 pad44[0x10];
    void *destination;
    struct FileRequest *newer, *older;
    u32 reserved60;
} FileRequest;
typedef char FileRequestSize[(sizeof(FileRequest) == 0x64) ? 1 : -1];

typedef struct {
  FileRequest *graph;
  FileRequest *format;
  tcb_record *owner;
} Pending;

typedef struct {
  void *graph;
  void *format;
  tcb_record *render;
  tcb_record *movie;
  tcb_record *panel;
  u8 unused[8];
  u8 active;
  u8 any_seen;
  u8 all_seen;
  u8 padding;
} Scene;

typedef struct { s16 ids[11]; } ItemTable;

extern Pending *D_00470998;
extern const ItemTable D_004590B0;
extern const char D_0046FBC8[], D_0046FBD8[], D_0046FBE8[];
extern void FUN_0030e5b0(tcb_record *);
extern void FUN_0030e290(tcb_record *);
extern void FUN_0030dc00(tcb_record *);
extern void FUN_0030eae0(tcb_record *);
extern tcb_record *register_tcb(Frame, Frame, u32, u32, u32, const char *);
extern void release_file_request(FileRequest *, s32);
extern void relocate_resource_graph(void *);
extern s32 dispatch_registered_resource_format(u8 *);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern u32 FUN_002a8c50(s32);
extern void FUN_002a8a60(void);

typedef struct {
  u8 head[0x1c];
  Frame callback;
  u8 scheduler_links[0x10];
  Scene *scene;
} Parent;

typedef struct {
  u8 head[0x30];
  void *graph, *format;
  u32 node, state;
} RenderTask;

typedef struct {
  u8 head[0x30];
  s32 slot, pending_slot;
  u32 state;
} MovieTask;

typedef struct {
  u8 head[0x30];
  void *graph, *format;
  u8 local_values[12];
  u32 state;
} PanelTask;

void FUN_0030eda0(tcb_record *record)
{
  Parent *parent = (Parent *)record;
  Scene *s = parent->scene;
  Pending *q = D_00470998;
  RenderTask *render;
  MovieTask *movie;
  PanelTask *panel;
  ItemTable table;
  s32 i;
  if (q->format->state != 3) return;

  s->graph = q->graph->destination;
  q->graph->destination = 0;
  release_file_request(q->graph, 0);
  q->graph = 0;
  s->format = q->format->destination;
  q->format->destination = 0;
  release_file_request(q->format, 0);
  q->format = 0;
  relocate_resource_graph(s->graph);
  dispatch_registered_resource_format(s->format);

  s->render = register_tcb(FUN_0030e5b0, 0, 0x2200, 8, 2, D_0046FBC8);
  render = (RenderTask *)s->render;
  render->graph = s->graph;
  render->format = s->format;
  render->node = 0;
  render->state = 0;

  s->movie = register_tcb(FUN_0030e290, 0, 0x2100, 8, 2, D_0046FBD8);
  movie = (MovieTask *)s->movie;
  movie->state = 0;
  movie->slot = -1;
  movie->pending_slot = -1;

  s->panel = register_tcb(FUN_0030dc00, 0, 0x2300, 8, 2, D_0046FBE8);
  panel = (PanelTask *)s->panel;
  panel->graph = s->graph;
  panel->format = s->format;
  panel->state = 0;
  s->active = 1;

  {
    s16 *base = table.ids;
    s16 *cursor;
    table = D_004590B0;
    i = 0;
    cursor = base;
    do {
      s32 missing = FUN_002a8c50(*cursor) ? 0 : 1;
      if (!missing) {
        s->any_seen = 1;
        break;
      }
      ++i;
      ++cursor;
    } while (i < 11);
    s->all_seen = 1;
    i = 0;
    do {
      if (FUN_002a8c50(*base) == 0) {
        s->all_seen = 0;
        break;
      }
      ++i;
      ++base;
    } while (i < 11);
  }
  begin_fade_decrement_with_callbacks(-1, 0, 0);
  parent->callback = FUN_0030eae0 == 0 ? (Frame)0 : FUN_0030eae0;
  FUN_002a8a60();
}
