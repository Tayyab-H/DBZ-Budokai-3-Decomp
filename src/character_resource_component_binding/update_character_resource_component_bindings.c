#include "m2c_prelude.h"
extern void FUN_001a5620(s32,s32);
extern void FUN_001a5630(s32,s32,s32);
extern void populate_object_resource_match_indices(void *,u32,void *);
extern u32 touch_collision_resource_key_7f(void);
extern u8 *D_00470570;
#define I(p,o) (*(s32 *)((p)+(o)))
#define P(p,o) (*(u8 **)((p)+(o)))
void update_character_resource_component_bindings(u8 *actor,s32 index,u8 *other) {
    u8 *scene=D_00470570;
    s32 first,end;
    u8 *cursor;
    u8 *entry;
    u8 *match;
    void *resource;
    u8 *object;
    if(index>=0) {first=index;end=index+1;}
    else {first=0;end=8;}
    if(!other) goto setup;
    {
        if(first<end) {
            actor+=first*4;
            do {
                entry=P(actor,0x1db8);
                if(entry) {
                    object=P(entry,0);
                    if(object) {
                        match=P(object,0x4c);
                        if(match) {
                            I(match,0x474)=0;
                            I(match,0x48c)=0;
                            I(match,0x490)=0;
                            I(match,0x494)=0;
                            I(match,0x498)=0;
                            resource=(void *)touch_collision_resource_key_7f();
                            if(resource) populate_object_resource_match_indices(match,2,resource);
                            resource=P(P(other,0xb88),0x478);
                            if(resource) populate_object_resource_match_indices(match,8,resource);
                            resource=P(P(other,0xb88),0x47c);
                            if(resource) populate_object_resource_match_indices(match,9,resource);
                            resource=P(P(other,0xb88),0x480);
                            if(resource) populate_object_resource_match_indices(match,10,resource);
                            resource=P(P(other,0xb88),0x484);
                            if(resource) populate_object_resource_match_indices(match,11,resource);
                        }
                    }
                }
                ++first;
                actor+=4;
            } while(first<end);
        }
    }
    goto done;
body:
    {
            entry=P(cursor,0x1db8);
            if(entry) {
                object=P(entry,0);
                if(object) {
                    match=P(object,0x4c);
                    if(match) {
                        I(match,0x46c)=0;
                        I(match,0x470)=0;
                        I(match,0x478)=0;
                        I(match,0x47c)=0;
                        I(match,0x480)=0;
                        I(match,0x484)=0;
                        I(match,0x488)=0;
                        populate_object_resource_match_indices(match,0,P(scene,0x814));
                        populate_object_resource_match_indices(match,1,P(scene,0x818));
                        populate_object_resource_match_indices(match,3,P(actor,0x1e00));
                        populate_object_resource_match_indices(match,4,P(actor,0x1e04));
                        populate_object_resource_match_indices(match,7,P(actor,0x1e08));
                        resource=P(other,0x1e00);
                        if(resource) populate_object_resource_match_indices(match,5,resource);
                        resource=P(other,0x1e04);
                        if(resource) populate_object_resource_match_indices(match,6,resource);
                        entry=P(P(cursor,0x1db8),4);
                        if(entry) {
                            u8 *callback_data=entry+0x20;
                            FUN_001a5620((s32)callback_data,0);
                            FUN_001a5630((s32)callback_data,0,I(actor,0x1ef0));
                        }
                    }
                }
            }
            cursor+=4;
            other+=0x1c;
            ++first;
    }
test:
    if(first>=end) goto done;
    goto body;
done:
    return;
setup:
    cursor=actor+first*4;
    other=actor+first*0x1c;
    goto test;
}
