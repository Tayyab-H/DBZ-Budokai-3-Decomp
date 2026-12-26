#include "m2c_prelude.h"
typedef struct { s16 state,phase,subphase; u8 pad6[4]; s8 flags,side,setting,pending; u8 pad_e[0x1e]; s16 character; s8 pad2e; s8 selection,style0,style1,style2,style3,style4,style5; s16 skills[7]; u8 pad44[0x20]; void *graph; } Menu;
typedef struct Task Task;
struct Task { u8 pad[0x1c]; void (*callback)(Task *); u8 pad20[0x10]; Menu *menu; };
typedef struct { f32 x,y,z,w; s16 character,costume,mode,extra,kind,setting,style5,enabled,unknown; u8 pad22[2]; s32 points,initial_points,selection,max_points; s16 count,skills[7]; u16 style1,style2,style3,style0,style4; u8 pad4e[2]; } Slot;
extern u8 D_005C4140[];
extern s16 D_0046B560[];
extern u16 D_00458F50[], D_00458F80[],D_00458FB0[],D_00458FE0[],D_00459010[],D_00459040[],D_00459070[];
extern u16 D_00492FCE[],D_00492FD2[],D_00493032[],D_00493086[],D_0049308A[],D_004930EA[];
extern f32 D_004E0614[];
extern u8 *D_00470994,*D_00470704;
extern s32 D_00470238,D_00470708,D_0047070C;
extern void FUN_002b5fd0(u64,u8);
extern void FUN_00143f20(s32,s32,f32);
extern void FUN_00143d60(s32,s32,s32,s32*);
extern void FUN_0030bfc0(Menu*),FUN_0030b2e0(Menu*),FUN_0030c400(Menu*),FUN_0030c6f0(Menu*);
extern void FUN_0030c8f0(Task*);
extern void set_resource_translation_context(const void*,u32);
extern void collect_render_node_graph(void*,s32);
void FUN_0030c9c0(Task *task)
{
 u16 secondary=0,primary=0;
 Menu *menu=task->menu;
 s8 flags=menu->flags;
 u8 sides=0;
 if(flags&1) { sides|=1;primary|=D_00492FCE[0];secondary|=D_00492FD2[0]|D_00493032[0]; }
 if(flags&4) { sides|=2;primary|=D_00493086[0];secondary|=D_0049308A[0]|D_004930EA[0]; }
 if(primary&1){FUN_002b5fd0(0x0280004000040008ULL,sides);secondary=0;primary=0;}
 if(primary&0x4000) {
   if(menu->pending != 0) {
     s8 side;
     Slot *slot;
     s16 count;
     s32 i;
     u8 *src,*dst;
     Menu *q;
     u8 *resource;
     void (*callback)(Task *);
     FUN_00143f20(0,0,D_004E0614[0]);
     if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,3,0);
     side=menu->side;
     slot=(Slot *)(D_005C4140+(s32)side*0x50+0x5c50);
     {f32 position; if(side) position=15.0f; else position=-15.0f; slot->x=position;}
     slot->y=0.0f;slot->z=0.0f;slot->w=1.0f;
     slot->character=D_0046B560[menu->character];
     slot->costume=0;slot->mode=0;slot->extra=0;slot->kind=8;
     slot->setting=menu->setting;
     slot->style5=D_00459070[menu->style5];
     slot->enabled=1;slot->unknown=0;
     slot->points=D_00458F50[menu->selection]+3000;
     slot->initial_points=D_00458F50[menu->selection]+3000;
     slot->selection=-1;slot->max_points=7000;
     count=0;i=0;src=(u8*)menu;dst=(u8*)slot;
     do {
       s16 skill=*(s16*)(src+0x36);*(s16*)(dst+0x36)=skill;
       if(skill) count++;
       i++;src+=2;dst+=2;
     }while(i<7);
     slot->count=count;
     slot->style1=D_00458FB0[menu->style1];
     slot->style2=D_00458FE0[menu->style2];
     slot->style3=D_00459010[menu->style3];
     slot->style0=D_00458F80[menu->style0];
     slot->style4=D_00459040[menu->style4];
     q=task->menu;
     q->state=5;q->phase=1;q->subphase=3;
     resource=*(u8 **)(D_00470994+0xc);
     D_00470704=resource;D_0047070C=0x4000;D_00470708=0;
     set_resource_translation_context(resource,0x4000);
     D_00470238=0;
     if(q->graph){collect_render_node_graph(q->graph,1);q->graph=0;}
     callback=FUN_0030c8f0;
     task->callback=callback==0?0:callback;
   }
 } else if(secondary&0xf0) FUN_0030c400(menu);
 FUN_0030bfc0(menu);FUN_0030b2e0(menu);FUN_0030c6f0(menu);
}
