#include "m2c_prelude.h"

typedef struct Node {
  f32 x;
  f32 pad4;
  f32 z;
  u8 pad[0x24 - 0xC];
  s32 a;
  s32 b;
  u8 pad2[0x38 - 0x2C];
  struct Node *left;
  struct Node *right;
} Node;

Node *find_collision_partition_leaf(Node *n, f32 x, f32 z)
{
  while (n != 0) {
    if (n->a == n->b) {
      if (!(x < n->x)) {
        if (n->left != 0) n = n->left; else return n;
      } else {
        if (n->right != 0) n = n->right; else return n;
      }
    } else {
      if (!(z < n->z)) {
        if (n->left != 0) n = n->left; else return n;
      } else {
        if (n->right != 0) n = n->right; else return n;
      }
    }
  }
  return 0;
}
