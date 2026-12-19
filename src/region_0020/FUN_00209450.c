#include "m2c_prelude.h"

typedef struct Node { struct Node *next; s32 pad4; s32 flags; s32 pad[11]; s32 v38; } Node;
extern Node *D_00568440[];
extern Node D_00568480;

void FUN_00209450(s32 arg0, s32 arg1)
{
  s32 hi = arg0 & 0xFFFF0000;
  s32 lo = arg0 & 0xFFFF;
  Node *n;
  if (hi == 0) hi = 0xFFFF0000;
  switch (arg1)
  {
    case 0:
      for (n = D_00568440[0]; n != &D_00568480; n = n->next)
        if ((n->flags & hi) && (n->flags & lo)) n->v38 = -1;
      break;
    case 1:
      for (n = D_00568440[0]; n != &D_00568480; n = n->next)
        if ((n->flags & hi) && lo == (lo & n->flags)) n->v38 = -1;
      break;
  }
}
