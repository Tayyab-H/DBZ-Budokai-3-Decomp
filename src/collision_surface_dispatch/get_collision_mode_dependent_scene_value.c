typedef unsigned int u32;
typedef unsigned short u16;
extern u16 D_0051CD7E[];
extern int D_0051CD20[];
extern u32 D_0051CD0C[];
typedef struct { int pad[0x36]; int *q; } Obj;
typedef struct { int a; Obj *o; int pad[7]; } Ent2;
extern Ent2 *D_0051CD14[];
extern u32 get_resource_header_entry(u32 ctx, u32 key);

u32 get_collision_mode_dependent_scene_value(void)
{
  if (D_0051CD7E[0] & 1)
    return get_resource_header_entry(D_0051CD0C[0], D_0051CD20[0] * 0x80 + 0x7E);
  { int i = D_0051CD20[0]; return *(*(Obj **)((char *)D_0051CD14[0] + i * 36 + 4))->q; }
}
