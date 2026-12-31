#include "m2c_prelude.h"
typedef struct Node { u8 pad[0x2c]; struct Node *child; } Node;
typedef struct Descriptor { u8 pad[8]; f32 value; } Descriptor;
typedef struct Owner { Descriptor *desc; Node *nodes[3]; Node *final; } Owner;
typedef struct Data { u8 pad[0xc8]; s32 index; u8 pad_cc[4]; s32 a,b,c,d; f32 denominator,numerator; } Data;
typedef struct Row { f32 value; s32 extra,metric; } Row;
extern s32 D_0046EFF0[][4];
extern Row D_0046F0D0[];
extern u8 *D_0046FDFC;
extern u8 *D_00470704;
extern s32 D_0047070C,D_00470708,D_00470238;
extern void set_resource_translation_context(const void*,u32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void set_render_record_value(Node*,s32,f32);
extern void update_render_animation_node(Node*);
void FUN_002cc840(Owner *owner,Data *data,u32 mode)
{
 Descriptor *desc;
 Node *first_child;
 s32 index;
 u8 *header;
 u32 code;
 u8 *cursor;
 s32 i;
 s32 *codes;
 desc=owner->desc;
 header=*(u8 **)(D_0046FDFC+0xe84);
 index=data->index;
 D_00470704=header;
 D_0047070C=0x04010000;
 D_00470708=0;
 set_resource_translation_context(header,0x04010000);
 cursor=(u8 *)owner;
 D_00470238=0;
 i=0;
 codes=D_0046EFF0[index];
 do {
   Node *node=*(Node **)(cursor+4);
   if(node) {
      Row *row;
      code=codes[1];
      push_render_state_record(0);
      set_render_record_value(node,0,(f32)i);
      first_child=node->child; node=first_child;
      if(mode!=2) {
         set_render_record_value(node,0,desc->value);
         node=node->child;
      }
      if(code==12) {
         set_render_record_value(node,0,desc->value);
         set_render_record_value(node->child,0,desc->value);
         node=node->child;
      } else {
         set_render_record_value(node,0,D_0046F0D0[code].value);
      }
      row=&D_0046F0D0[code];
      node=node->child;
      if(row->extra!=-1) {
         set_render_record_value(node,0,mode==2?desc->value:0.0f);
         node=node->child;
      }
      if(row->metric!=-1) {
        f32 value;
        s32 n;
        switch(code) {
        case 0:case 1: n=data->a; if(n<0)n=(s32)(0u-(u32)n);value=(f32)n;break;
        case 2:case 3:case 4: n=data->b;if(n<0)n=(s32)(0u-(u32)n);value=(f32)n;break;
        case 6:case 7: n=data->c;if(n<0)n=(s32)(0u-(u32)n);value=(f32)n;break;
        case 8:case 9: n=data->d;if(n<0)n=(s32)(0u-(u32)n);value=(f32)n;break;
        default:value=0.0f;break;
        }
        set_render_record_value(node,1,value);
      }
      update_render_animation_node(*(Node **)(cursor+4));
      pop_render_state_record();
   }
   i++;
   cursor+=4;
   codes++;
 } while(i<3);
 {
 Node *final_root=owner->final;
 if(final_root) {
   Node *node;
   f32 den,ratio;
   if(mode!=2) {
      set_render_record_value(final_root,0,desc->value);
      node=owner->final->child;
   } else {
      node=final_root;
   }
   den=data->denominator;
   if(den>0.0f) ratio=100.0f*(data->numerator/den);
   else ratio=100.0f;
   set_render_record_value(node,1,ratio);
   update_render_animation_node(owner->final);
 }
 }
}
