#include <stdint.h>
extern void *memset_001258f8(void *, int, unsigned int);
typedef struct MtapRecord {
    int32_t field_00;
    int32_t field_04;
    int16_t field_08;
    int16_t field_0a;
    uint8_t padding[0xa8];
    int32_t field_b4;
} MtapRecord;
void clear_mtap_record_preserving_fields(MtapRecord *record)
{
  int32_t saved_00 = record->field_00;
  int32_t saved_04 = record->field_04;
  int16_t saved_08 = record->field_08;
  int16_t saved_0a = record->field_0a;
  int32_t saved_b4 = record->field_b4;
  memset_001258f8(record, 0, sizeof(*record));
  record->field_00 = saved_00;
  record->field_04 = saved_04;
  record->field_08 = saved_08;
  record->field_0a = saved_0a;
  record->field_b4 = saved_b4;
}
