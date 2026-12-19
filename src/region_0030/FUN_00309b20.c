#include "m2c_prelude.h"

void FUN_0027e070(void);
void FUN_0027e120(void *);
void FUN_0030d190(void);
void FUN_0030d240(void *);
void collect_render_node_graph(void *, s32);
void release_file_request(void *, s32);
void release_pool_block(void *);
void retire_tcb_record(void *);
extern u8 *D_0047098C;

typedef struct Res {
  void *a;
  void *b;
} Res;

typedef struct Task {
  u8 pad[0x30];
  Res res;
} Task;

typedef struct Scene {
  void *p0;
  void *p4;
  Task *t8;
  Task *tC;
  u8 pad[4];
  void *n14;
} Scene;

typedef struct Holder {
  u8 pad[0x30];
  Scene *scene;
} Holder;

typedef struct Ctx {
  void *f0;
  void *f4;
  Holder *h8;
  void *tC;
  void *t10;
} Ctx;

static inline void free_task(Task *t)
{
  Res *r;
  if (t != NULL)
  {
    r = &t->res;
    if (r->a != NULL)
    {
      FUN_0027e120(r->a);
    }
    if (r->b != NULL)
    {
      FUN_0030d240(r->b);
    }
    retire_tcb_record(t);
  }
}

void FUN_00309b20(void)
{
  Ctx *ctx;
  Scene **sp;
  Scene *s;
  Res *r;
  Task *t;
  Res *r2;
  Task *t2;
  ctx = (Ctx *) D_0047098C;
  if (ctx != ((void *) 0))
  {
    sp = &ctx->h8->scene;
    s = *sp;
    t = s->t8;
    if (t != NULL)
    {
      r = &t->res;
      if (r->a != NULL)
      {
        FUN_0027e120(r->a);
      }
      if (r->b != NULL)
      {
        FUN_0030d240(r->b);
      }
      retire_tcb_record(t);
    }
    t2 = s->tC;
    if (t2 != NULL)
    {
      r2 = &t2->res;
      if (r2->a != NULL)
      {
        FUN_0027e120(r2->a);
      }
      if (r2->b != NULL)
      {
        FUN_0030d240(r2->b);
      }
      retire_tcb_record(t2);
    }
    FUN_0027e070();
    FUN_0030d190();
    if ((*sp)->n14 != ((void *) 0))
    {
      collect_render_node_graph((*sp)->n14, 1);
    }
    if (s->p0 != ((void *) 0))
    {
      release_pool_block(s->p0);
    }
    if (s->p4 != ((void *) 0))
    {
      release_pool_block(s->p4);
    }
    release_pool_block(s);
    if (ctx->tC != ((void *) 0))
    {
      retire_tcb_record(ctx->tC);
    }
    if (ctx->t10 != ((void *) 0))
    {
      retire_tcb_record(ctx->t10);
    }
    retire_tcb_record(ctx->h8);
    if (ctx->f0 != ((void *) 0))
    {
      release_file_request(ctx->f0, 0);
    }
    if (ctx->f4 != ((void *) 0))
    {
      release_file_request(ctx->f4, 0);
    }
    release_pool_block(ctx);
    D_0047098C = (void *) 0;
  }
}

