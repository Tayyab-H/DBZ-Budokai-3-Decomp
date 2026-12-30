#include "m2c_prelude.h"
typedef struct MotionCacheEntry {u8 pad[0x30];s32 first,second,third;u8 tail[4];} MotionCacheEntry;
typedef struct MotionCache {u32 mode;u8 pad4[4];f32 elapsed,previous;MotionCacheEntry *entries;} MotionCache;
typedef struct MotionResourceEntry {s32 name;s32 value;} MotionResourceEntry;
typedef struct MotionObject {MotionResourceEntry *resource;u8 pad4[0x410];u32 flags;s32 count;MotionCache cache;} MotionObject;
typedef struct MotionDriver {
    u8 **resource;u8 pad4[0x25C];MotionObject *motion;
    void *events;u32 mode,secondary_mode;
    f32 frame[2]; s32 duration[2];
    f32 blend,blend_rate;u8 pad288[8];s32 enabled;u8 pad294[0x26];s8 wrap;
} MotionDriver;
extern void update_character_animation_event_records(void *,void *,f32);
extern void update_motion_parameter_sets(MotionObject *,u32);
extern void apply_motion_object_blend(MotionObject *,f32,f32);
extern s8 D_004703F4;
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
#define I(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define B(p,o) (*(s8 *)((u8 *)(p)+(o)))
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))
static inline void set_cache_mode(MotionObject *motion,u32 mode)
{
    MotionCache *cache=&motion->cache;
    if(cache->mode!=mode) {
        s32 i;
        u32 index=0;
        if(0<(s64)motion->count) {
        i=0;
        do {
            ++i;
            (&cache->entries[index])->first=-1;
            (&cache->entries[index])->second=-1;
            (&cache->entries[index])->third=-1;
            index++;
        } while(i<motion->count);
        }
        cache->previous=-1.0f;
    }
    cache->mode=mode;
}
void FUN_0029dd30(MotionDriver *driver,f32 rate)
{
    MotionObject *motion;
    f32 step;
    s32 third;
    if(driver==0) goto invalid_driver;
    motion=driver->motion;
    if(motion!=0) goto valid_driver;
invalid_driver:
    return;
valid_driver:
    if(driver->enabled!=0) {
        u8 *descriptor=*driver->resource;
        u8 *event_state=(u8 *)driver+0x10;
        void *events=driver->events;
        f32 blend;
        s32 count;
        s32 i;
        f32 delta;
        if(D_004703F4!=3) step=1.0f;
        else step=1.2f;
        rate *= F(event_state,0x1B4)*step;
        delta=rate;
        count=driver->secondary_mode!=0?2:1;
        for(i=0;i<count;i++) {
            f32 limit;
            f32 frame;
            driver->frame[i]+=delta;
            limit=(f32)(driver->duration[i]-1);
            frame=driver->frame[i];
            if(!(frame<limit)) {
                if(driver->wrap) driver->frame[i]=frame-limit;
                else driver->frame[i]=limit;
            }
        }
        driver->blend=driver->blend+driver->blend_rate*delta;
        blend=driver->blend;
        if(blend>1.0f) blend=1.0f;
        else blend = blend<0.0f ? 0.0f : blend;
        driver->blend=blend;
        if(events!=0) {
            s32 second;
            s32 first;
            MotionResourceEntry *resource;
            s32 maximum;
            s16 index;
            update_character_animation_event_records(event_state,events,driver->frame[0]);
            resource=motion->resource;
            second = *((s8 *) (((u8 *) event_state) + 0x1AE));
            third=B(event_state,0x1B0);
            first=B(event_state,0x1AF);
            maximum=I(P(resource,0),0x20);
            if(third>=maximum) third=0;
            if(second>=maximum) second=0;
            if(first>=maximum) first=0;
            index=H(descriptor,0x26);
            if(index>=0) resource[index+1].name=third;
            index=H(descriptor,0x14);
            if(index>=0) motion->resource[index+1].name=second;
            index=H(descriptor,0x16);
            if(index>=0) motion->resource[index+1].name=first;
        }
    } else {
        f32 limit;
        f32 frame;
        if(D_004703F4!=3) step=1.0f;
        else step=1.2f;
        driver->frame[0]+=step;
        limit=(f32)(driver->duration[0]-1);
        frame=driver->frame[0];
        if(!(frame<limit)) {
            if(driver->wrap) driver->frame[0]=frame-limit;
            else driver->frame[0]=limit;
        }
    }
    motion->flags &= ~0xCu;
    {
        s16 all_bits = -1;
        motion->flags = ((u32)(s32)motion->flags) & all_bits;
    }
    motion->flags |= 4u;
    set_cache_mode(motion,driver->mode);
    motion->cache.elapsed=driver->frame[0];
    update_motion_parameter_sets(motion,0);
    if(driver->secondary_mode!=0) {
        set_cache_mode(motion,driver->secondary_mode);
        motion->cache.elapsed=driver->frame[1];
        update_motion_parameter_sets(motion,1);
    }
    apply_motion_object_blend(motion,0.0f,driver->blend);
done:
    return;
}
