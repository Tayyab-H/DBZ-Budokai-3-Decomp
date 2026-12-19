#include "m2c_prelude.h"
typedef struct Node { s32 pad; s32 flags; u8 gap[8]; f32 value; u8 gap2[20]; struct Node *next, *child; } Node;
s32 func_22C7D0(f32, void *, s32);
void set_render_record_value(Node *arg0, s32 arg1, f32 fparg0)
{
Node *p1, *p2, *p3, *p4;
do {
if (arg0->flags & 1) {
arg0->value=fparg0;
arg0->flags = arg0->flags | 2;
}
if (arg1 != 0) {
p1=arg0->child;
if (p1 != 0) {
do {
if (p1->flags & 1) {
p1->value=fparg0;
p1->flags = p1->flags | 2;
}
if (arg1 != 0) {
p2=p1->child;
if (p2 != 0) {
do {
if (p2->flags & 1) {
p2->value=fparg0;
p2->flags = p2->flags | 2;
}
if (arg1 != 0) {
p3=p2->child;
if (p3 != 0) {
do {
if (p3->flags & 1) {
p3->value=fparg0;
p3->flags = p3->flags | 2;
}
if (arg1 != 0) {
p4=p3->child;
if (p4 != 0) {
do {
if (p4->flags & 1) {
p4->value=fparg0;
p4->flags = p4->flags | 2;
}
if (arg1 != 0) {
void *child=p4->child;
if (child != 0) func_22C7D0(fparg0,child,arg1);
p4=p4->next;
} else { break; }
} while (p4 != 0);
}
p3=p3->next;
} else { break; }
} while (p3 != 0);
}
p2=p2->next;
} else { break; }
} while (p2 != 0);
}
p1=p1->next;
} else { break; }
} while (p1 != 0);
}
arg0=arg0->next;
} else { break; }
} while (arg0 != 0);
}
