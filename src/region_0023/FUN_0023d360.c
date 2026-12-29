#include "m2c_prelude.h"
typedef union {
    u128 alignment;
    struct { u32 kind, flags; u8 body[0x58]; } render;
} MeterRecord;
typedef struct { u8 pad[0x1c]; void **tracks; } MeterArchive;
typedef struct { u8 pad[0xe84]; const void *resource; MeterArchive *archive; } MeterRuntime;
extern MeterRuntime *D_0046FDFC;
extern const void *D_00470704;
extern u32 D_00470708,D_0047070C,D_00470238;
extern void FUN_0023ce80(s32,s32,s32);
extern void set_render_dispatch_mode(s32);
extern void set_resource_translation_context(const void *,s32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *,void *,f32);
extern void render_record_if_active(void *);
void FUN_0023d360(s32 side,s32 value,s32 change,s32 limit)
{
    s32 segment_length;
    MeterRuntime *runtime=D_0046FDFC;
    s32 segment_index;
    if (value != 0) {
        s32 filled=value/1000;
        s32 remainder=value%1000;
        s32 overflow;
        s32 extra;
        s32 trailing;
        MeterRecord record;
        s32 i;
        if (remainder != 0) ++filled;
        trailing = remainder;
        trailing = change - (1000 - trailing);
        overflow=trailing>0;
        if (remainder==0) remainder=1000;
        set_render_dispatch_mode(1);
        i=0;
        extra=remainder+change;
        do {
            switch (i) {
            case 0:
                if(filled==1) {segment_length=0;}
                else {
                    segment_index=filled-1;
                    segment_length=990;
                    segment_index+=7;
                }
                break;
            case 1:
                if(change==0) segment_length=0;
                else {
                    if(overflow) segment_length=1000;
                    else segment_length=extra;
                    segment_index=0;
                }
                break;
            case 2:
                segment_length=remainder;
                segment_index=filled;
                break;
            }
            /* Retail leaves S3 unchanged on the first zero-length path. The callee
               computes its slot pointer but exits on zero length before dereferencing it. */
            FUN_0023ce80(side,segment_length,segment_index);
            ++i;
        } while(i<3);
        if (trailing>0) {
            i=trailing/1000;
            do {
                s32 length=i>0?1000:trailing;
                FUN_0023ce80(side,length,0);
                trailing-=1000;
                --i;
            } while(trailing>0);
        }
        {
            const void *resource=runtime->resource;
            D_00470704=resource;
            D_0047070C=0x04010000;
            D_00470708=0;
            set_resource_translation_context(resource,0x04010000);
        }
        {
            s32 count=limit/1000;
            s32 first,second;
            u32 *flags;
            s32 rest = limit % 1000;
            D_00470238=0;
            if(rest) ++count;
            i=0;
            if(i<count) {
                second=(side&1)*7+6;
                first=side*7+20;
                flags=&record.render.flags;
                do {
                    push_render_state_record(0);
                    build_render_record_from_timeline(runtime->archive->tracks[(u32)second],&record,0.0f);
                    pop_render_state_record();
                    *flags |= 0x18;
                    render_record_if_active(&record);
                    segment_index = (u32)first;
                    if(i<filled) {
                        push_render_state_record(0);
                        build_render_record_from_timeline(runtime->archive->tracks[segment_index],&record,0.0f);
                        pop_render_state_record();
                        *flags |= 0x18;
                        render_record_if_active(&record);
                    }
                    ++i;
                    ++second;
                    ++first;
                } while(i<count);
            }
        }
        set_render_dispatch_mode(0);
    }
}
