#include "m2c_prelude.h"

typedef struct PadPacket {
    u8 data[0x20];
} PadPacket;

typedef struct MtapRecord {
    s32 status;
    s32 mode;
    s16 pressure_enabled;
    s16 actuator_count;
    u8 remaining[0xa8];
    s32 field_b4;
} MtapRecord;

typedef struct PadRuntime {
    s32 port;
    s32 slot;
    s32 open_result;
    s32 next_state;
    s32 main_requested;
    s32 actuator_count;
    u8 align[8];
    u8 direct[8];
    u8 *dma_buffer;
} PadRuntime;

typedef char PadPacketSize[(sizeof(PadPacket) == 0x20) ? 1 : -1];
typedef char MtapRecordSize[(sizeof(MtapRecord) == 0xb8) ? 1 : -1];
typedef char PadRuntimeSize[(sizeof(PadRuntime) == 0x2c) ? 1 : -1];

extern PadPacket D_00492EC0[];
extern MtapRecord D_00492FC0[];
extern PadRuntime D_00493580[];
extern u8 D_00493700[], D_00493B00[];

extern s32 scePadPortOpen_00116978(s32, s32, void *);
extern s32 scePadGetState_00116e40(s32, s32);
extern s32 scePadInfoMode_00117268(s32, s32, s32, s32);
extern s32 scePadSetMainMode_001173a0(s32, s32, s32, s32);
extern s32 scePadInfoAct_00117038(s32, s32, s32, s32);
extern s32 scePadSetActAlign_00117520(s32, s32, const u8 *);
extern s32 scePadInfoPressMode_00117758(s32, s32);
extern s32 scePadEnterPressMode_001177b8(s32, s32);
extern s32 scePadRead_00116dc8(s32, s32, void *);
extern void clear_mtap_record_preserving_fields(MtapRecord *);
extern void *memset_001258f8(void *, s32, u32);

s32 FUN_001a3940(s32 index)
{
    PadPacket *packet = &D_00492EC0[index];
    MtapRecord *record = &D_00492FC0[index];
    PadRuntime *pad = &D_00493580[index];
    s32 mode;
    s32 extended_mode;

    if (pad->open_result == 0) {
        u8 *buffer;
        if (index == 0)
            buffer = D_00493700;
        else
            buffer = D_00493B00;
        pad->open_result = scePadPortOpen_00116978(pad->port, pad->slot, buffer);
        if (pad->open_result != 0)
            return 0;
    }

    switch (scePadGetState_00116e40(pad->port, pad->slot)) {
    case 0:
        record->status = 0;
        record->mode = 0;
        record->pressure_enabled = 0;
        pad->main_requested = 0;
        pad->next_state = 0;
        clear_mtap_record_preserving_fields(record);
        memset_001258f8(packet, 0, sizeof(*packet));
        return 0;
    case 7:
        record->status = 1;
        record->mode = 0;
        record->pressure_enabled = 0;
        pad->next_state = 0;
        clear_mtap_record_preserving_fields(record);
        memset_001258f8(packet, 0, sizeof(*packet));
        return 0;
    case 5:
        record->status = 2;
        clear_mtap_record_preserving_fields(record);
        memset_001258f8(packet, 0, sizeof(*packet));
        return 0;
    default:
        break;
    }

    mode = scePadInfoMode_00117268(pad->port, pad->slot, 1, 0);
    extended_mode = scePadInfoMode_00117268(pad->port, pad->slot, 2, 0);
    if (extended_mode > 0)
        mode = extended_mode;

    switch (pad->next_state) {
    case 0:
        record->mode = mode;
        if (record->mode != 0) {
            switch (record->mode) {
            case 4:
                if (pad->main_requested == 0)
                    pad->next_state = 1;
                else
                    pad->next_state = 3;
                break;
            default:
                pad->next_state = 3;
                break;
            }
        }
        break;
    case 1:
        if (scePadInfoMode_00117268(pad->port, pad->slot, 4, -1) <= 0) {
            pad->next_state = 3;
        } else if (scePadSetMainMode_001173a0(pad->port, pad->slot, 1, 0) == 1) {
            pad->main_requested = 1;
            pad->next_state = 0;
        }
        break;
    case 3: {
        s32 count = scePadInfoAct_00117038(pad->port, pad->slot, -1, 0);
        s32 i;
        if (count > 6) {
            count = 6;
        }
        pad->actuator_count = count;
        record->actuator_count = (s16)pad->actuator_count;
        if (pad->actuator_count == 0) {
            pad->next_state = 2;
            break;
        }
        for (i = 0; i < 8; i++) {
            if (i < pad->actuator_count)
                pad->align[i] = (u8)i;
            else
                pad->align[i] = 0xffu;
        }
        if (scePadSetActAlign_00117520(pad->port, pad->slot, pad->align) == 1)
            pad->next_state = 2;
        break;
    }
    case 2:
        if (scePadInfoPressMode_00117758(pad->port, pad->slot) != 1)
            pad->next_state = 4;
        if (scePadEnterPressMode_001177b8(pad->port, pad->slot) == 1) {
            record->pressure_enabled = 1;
            pad->next_state = 4;
        }
        break;
    case 4:
        if (record->mode != mode) {
            record->mode = 0;
            record->pressure_enabled = 0;
            pad->next_state = 0;
        } else if (scePadRead_00116dc8(pad->port, pad->slot, packet) == 0) {
            record->mode = 0;
            record->pressure_enabled = 0;
            pad->next_state = 0;
        } else if (packet->data[0] != 0) {
            record->mode = 0;
            record->pressure_enabled = 0;
            pad->next_state = 0;
        } else {
            record->status = 3;
            return 1;
        }
        break;
    default:
        break;
    }

    record->status = 2;
    clear_mtap_record_preserving_fields(record);
    memset_001258f8(packet, 0, sizeof(*packet));
    return 0;
}
