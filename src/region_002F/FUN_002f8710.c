#include "wheel_position.h"
typedef struct {s16 tag,active; s32 tick;} TrackTick;
/* The wheel owns the tick table at +0x47C. Use its stride-adjusted byte base
   for both fields, as in the accepted slot initializer. */
#define TRACK_AT(base) ((const TrackTick *)((base) + 0x47c))
extern f32 D_004703BC;
/* The wheel initializer sets the 0x1C-byte rows and 8-byte tick entries.
 * The input dispatcher uses this routine for one rotation direction. */
void FUN_002f8710(u8 *wheel) {
    WheelPosition *slot;
    s32 i;
    u8 *cursor;
    s32 count=*(s8 *)(wheel+0xc);
    i=0;
    if(i<count) {
        cursor=wheel;
        do {
            s32 old;
            s16 next;
            const u8 *end,*start;
            slot=(WheelPosition *)(cursor+0x38);
            old=slot->idx;
            if(old==0) next=(s16)(count-1); else next=(s16)(old-1);
            slot->idx=(s8)next;
            if(!slot->idx) *(WheelPosition **)(wheel+0x34)=slot;
            end=wheel+((s16)next*(s32)sizeof(TrackTick));
            if(!TRACK_AT(end)->active) {
                slot->enabled=0;
            } else {
                slot->enabled=1;
                start=wheel+((s16)old*(s32)sizeof(TrackTick));
                if(!TRACK_AT(start)->active) {
                    slot->val=TRACK_AT(end)->tick; slot->step=0;
                } else {
                    s32 from=TRACK_AT(start)->tick,to=TRACK_AT(end)->tick;
                    if(from<to) from=(s32)((u32)from+0x10000u);
                    slot->step=(s16)(D_004703BC*(f32)((s32)((u32)to-(u32)from)/12));
                }
            }
            count=*(s8 *)(wheel+0xc);
            ++i; cursor+=sizeof(WheelPosition);
        } while(i<count);
    }
    *(f32 *)(wheel+0x20)=12.0f;
}
