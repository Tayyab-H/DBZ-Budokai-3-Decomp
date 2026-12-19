#include "m2c_prelude.h"
typedef struct Obj Obj;
typedef struct Event Event;
typedef struct Node Node;
struct Node { Node *next; s32 pad; Obj *obj; };
struct Event { s32 pad; u32 code; s32 pad2[7]; Event *events; Event *next; };
struct Obj { Obj *next,*prev; u32 flags; s32 pad; s32 context; Event *desc; Obj *parent,*other; void *data; s32 pad24; Obj *children; s32 pad2c; s32 sentinel[3]; Obj *items; s32 pad40; s32 sentinel2[2]; s32 count; };
typedef struct Root { s32 pad[12]; Node *nodes; s32 pad34; s32 count; } Root;
typedef struct Entry { s32 a; s32 (*call)(); s32 c,d; } Entry;
extern Entry D_0044B7F0[],D_0044B860[];
extern void (*D_0044B8D0[])(s32,Event *,void *);
extern s32 D_0051D9A0[];
void recycle_descriptor_processing_record(Obj *);
void FUN_00208320(Root *,Node *);
void FUN_00208f70(Root *root)
{
  Node *node;
  Obj *new_var;
  Obj *obj;
  Obj *end;
  Obj *p;
  Event *desc;
  Event *event;
  Obj *item;
  u32 code;
  u32 kind;
  if ((*D_0051D9A0) && (root->count > 0))
  {
    node = root->nodes;
    if (node)
    {
      do
      {
        obj = node->obj;
        desc = obj->desc;
        code = desc->code;
        if ((obj->flags & 0x4000) && (obj->count == 0))
        {
          p = obj->other;
          if (p)
          {
            p->flags |= 0x4000;
          }
          obj->flags |= 0x8000;
        }
        else
        {
          switch (code & 0xffff0000)
          {
            case 0x10000:
              if (obj->data)
            {
              s32 (*fn)() = D_0044B7F0[code & 0xffff].call;
              if (obj->data)
              {
                if (fn(obj, obj->data, code))
                {
                  obj->flags |= 0x8000;
                  new_var = obj->children;
                  end = (Obj *) (&obj->sentinel);
                  p = new_var;
                  if (p != end)
                  {
                    do
                    {
                      p->flags |= 0x4000;
                      p = p->next;
                    }
                    while (p != end);
                  }
                  p = obj->parent;
                  if (p)
                  {
                    obj->prev->next = obj->next;
                    obj->next->prev = obj->prev;
                    p->count--;
                  }
                }
                else
                {
                  event = desc->events;
                  if (event)
                  {
                    do
                    {
                      kind = event->code;
                      if ((kind & 0xffff0000) == 0x30000)
                      {
                        D_0044B8D0[kind & 0xffff](obj->context, event, obj->data);
                      }
                      event = event->next;
                    }
                    while (event);
                  }
                }
              }
            }
              break;

            case 0x20000:
              D_0044B860[code & 0xffff].call(obj);
              item = obj->items;
              end = (Obj *) (&obj->sentinel2);
              if (item != end)
            {
              do
              {
                event = desc->events;
                if (event)
                {
                  do
                  {
                    kind = event->code;
                    if ((kind & 0xffff0000) == 0x30000)
                    {
                      D_0044B8D0[kind & 0xffff](obj->context, event, item);
                    }
                    event = event->next;
                  }
                  while (event);
                }
                item = item->next;
              }
              while (item != end);
            }
              break;

          }

        }
        node = node->next;
      }
      while (node);
    }
    node = root->nodes;
    if (node)
    {
      do
      {
        obj = node->obj;
        if (obj->flags & 0x8000)
        {
          recycle_descriptor_processing_record(obj);
          FUN_00208320(root, node);
        }
        node = node->next;
      }
      while (node);
    }
    if (root->count == 0)
    {
      root->count = -1;
    }
  }
}

