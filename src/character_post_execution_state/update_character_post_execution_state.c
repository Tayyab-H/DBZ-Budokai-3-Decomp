#include "m2c_prelude.h"
typedef struct {u8 *actor;s32 mode;s16 selector;u8 padA[2];f32 surface_weight;} CollisionHeightQueryContext;
typedef struct {f32 weight;u32 flags,extra0,extra1;} StateRecord;
extern f32 query_collision_height(f32,f32,CollisionHeightQueryContext*);
extern s32 read_character_light_mode_entry(s32);
extern void insert_character_state_record_by_unsigned_key(unsigned char*,unsigned char*);
extern void dispatch_character_directional_operation(s32,u8*);
extern u8 *D_00470570;
void update_character_post_execution_state(u8 *actor)
{
 CollisionHeightQueryContext query;
 StateRecord record;
 f32 new_var;
    f32 new_var3;
    f32 new_var2;
    f32 new_var4;
 f32 weight;
 f32 delta;
 f32 old;
 f32 unit;
 f32 surface;
 f32 rate;
 s32 mode;
 query.mode=0;query.selector=-1;query.actor=actor;
 *(f32 *)(actor+0x1844)=query_collision_height(*(f32 *)(actor+0x650),*(f32 *)(actor+0x658),&query);
 mode=read_character_light_mode_entry(*(s32 *)(actor+0xb7c));
 surface=query.surface_weight;
 unit=1.0f;rate=0.05f;
 old=*(f32 *)(actor+0x1890);
 new_var = surface;
 delta = new_var;
 delta = (float) delta;
 new_var2 = unit;
 delta = delta;
 delta = delta;
 delta = delta;
 new_var2 = unit;
 delta = delta;
 delta = delta;
 delta = delta;
 delta = delta;
 delta = delta;
 weight = (float) new_var2;
 delta = delta;
 delta = delta;
 delta = weight - delta;
 delta = delta;
 new_var3 = old;
 delta = (delta = delta);
 delta = delta;
 delta = delta - new_var3;
 weight=rate*delta;
 weight=old+*(f32 *)(D_00470570+0x88f0)*weight;
 *((f32 *) (0x1890 + actor)) = weight;
 new_var4 = unit;
 if (weight > unit) weight = unit; else weight = weight < 0.0f ? 0.0f : weight;
 *(f32 *)(actor+0x1890)=weight;
 if(mode!=3&&mode!=4){
   record.weight=*(f32 *)(actor+0x1890);record.flags=0x5000;record.extra0=0;record.extra1=0;
   insert_character_state_record_by_unsigned_key(actor,(u8*)&record);
 }
 *(s8 *)(actor+0xcbf)=0;
 {s32 count=*(s32 *)(actor+0xb2c); if(count!=0){s32 i;u8 *cursor;if(0<count){i=0;cursor=actor;do{dispatch_character_directional_operation(*(s32 *)(cursor+0xb30),actor);i++;cursor+=4;}while(i<*(s32 *)(actor+0xb2c));}}}
}
