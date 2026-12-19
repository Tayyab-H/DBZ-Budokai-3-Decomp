#include "m2c_prelude.h"
struct Copy { s128 data[10]; };
typedef struct { s32 action, trigger, next, value; } Rule;
extern Rule D_00431340[10];
extern u8 *D_00470570;
void apply_character_action_transition_rules(u8 *arg0)
{
  Rule rules[10];
  Rule *r;
  s32 i;
  *((struct Copy *) rules) = *((struct Copy *) D_00431340);
  r = rules;
  if (((*((s16 *) (D_00470570 + 0x7E2))) != 0) && ((*((s16 *) (D_00470570 + 0x7E2))) != 2))
  {
    switch (*((s16 *) (arg0 + 0x10)))
    {
      case 0x2A:

      case 0x2B:
        if ((*((s16 *) (arg0 + 0x1E))) == 1)
      {
        *((s16 *) (arg0 + 0x1E)) = (*((s32 *) (arg0 + 0x24))) / 1000;
        if ((*((s16 *) (arg0 + 0x1E))) < 0)
        {
          *((s16 *) (arg0 + 0x1E)) = 1;
        }
        else
        {
          *((s32 *) (arg0 + 0x24)) -= ((*((s16 *) (arg0 + 0x1E))) - 1) * 1000;
        }
        *((s32 *) (arg0 + 0x28)) = 1000;
      }

    }

  }
  scan:
  for (; r->action != (-1); r++)
  {
    if (r->action == (*((s16 *) (arg0 + 0x10))))
    {
      s16 count = *((s16 *) (arg0 + 0x34));
      s32 positive = 0 < count;
      i = 0;
      if (positive)
      {
        u8 *p = arg0;
        s32 trigger = r->trigger;
        do
        {
          if ((*((s16 *) (p + 0x36))) == trigger)
          {
            *((s16 *) (arg0 + 0x34)) = 1;
            *((s16 *) (arg0 + 0x36)) = r->trigger;
            *((s16 *) (arg0 + 0x10)) = r->next;
            *((s16 *) (arg0 + 0x14)) = r->value;
            *((s16 *) (arg0 + 0x16)) = r->value;
            *((s16 *) (arg0 + 0x38)) = 0;
            *((s16 *) (arg0 + 0x3A)) = 0;
            *((s16 *) (arg0 + 0x3C)) = 0;
            *((s16 *) (arg0 + 0x3E)) = 0;
            *((s16 *) (arg0 + 0x40)) = 0;
            *((s16 *) (arg0 + 0x42)) = 0;
            return;
          }
          i++;
          p += 2;
        }
        while (i < count);
      }
    }
  }


}

