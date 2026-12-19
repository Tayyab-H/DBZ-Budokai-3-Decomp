#include "m2c_prelude.h"

typedef struct Node {
  struct Node *next;
  s32 pad;
  s32 flags;
} Node;

void FUN_00209390(Node *n);
extern Node *D_00568440[];
extern Node D_00568480;

void FUN_00209280(s32 arg0, s32 arg1)
{
  Node *n;
  s32 hi;
  s32 lo;

  hi = arg0 & 0xFFFF0000;
  lo = arg0 & 0xFFFF;
  if (hi == 0)
  {
    hi = 0xFFFF0000;
  }
  switch (arg1)
  {
    case 0:
      for (n = D_00568440[0]; n != &D_00568480; n = n->next)
      {
        if ((n->flags & hi) && (n->flags & lo))
        {
          FUN_00209390(n);
        }
      }
      break;
    case 1:
      for (n = D_00568440[0]; n != &D_00568480; n = n->next)
      {
        if ((n->flags & hi) && (lo == (lo & n->flags)))
        {
          FUN_00209390(n);
        }
      }
      break;
  }
}
