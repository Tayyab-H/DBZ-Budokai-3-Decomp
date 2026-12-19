#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;
typedef struct FileHandle FileHandle;
typedef struct FileRequest {
    s8 kind, owns_buffer;
    u8 pad02[2];
    s16 state;
    char path[0x3A];
    s32 work_option;
    u8 pad44[0x10];
    void *destination;
    struct FileRequest *newer, *older;
    u32 reserved60;
} FileRequest;
typedef char FileRequestSize[(sizeof(FileRequest) == 0x64) ? 1 : -1];

typedef struct {
  FileRequest *graph;
  FileRequest *format;
  tcb_record *owner;
} Pending;



u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
void *queue_file_read_by_id(u32, void *, s32);
extern M2C_UNK D_0046FC00[];
extern Pending *D_00470998;
extern void FUN_0030eda0(tcb_record *);

void FUN_0030eff0(tcb_record *record)
{
  u8 *arg0 = (u8 *)record;
  void (*var_v1)(tcb_record *);
  s16 temp_v1;
  u8 *temp_v0;
  u8 *temp_v0_2;
  temp_v1 = *((s16 *) (((s8 *) arg0) + 0x34));
  temp_v0_2 = ((s8 *) arg0) + 0x30;
  if (temp_v1 == 0)
  {
    *((s16 *) (((s8 *) temp_v0_2) + 4)) = (s16) (temp_v1 + 1);
    return;
  }
  temp_v0_2 = (u8 *)(D_00470998 = (Pending *)allocate_pool_block(0xC, 0, &(*D_0046FC00), 0xD4));
  temp_v0 = temp_v0_2;
  ((Pending *)temp_v0)->graph = queue_file_read_by_id(0x1082E, 0, 0);
  ((Pending *)temp_v0)->format = queue_file_read_by_id(0x1082F, 0, 0);
  ((Pending *)temp_v0)->owner = record;
  temp_v0_2 = allocate_pool_block(0x20, 0, &(*D_0046FC00), 0xE3);
  *((u8 **) (((s8 *) arg0) + 0x30)) = temp_v0_2;
  memset_001258f8(temp_v0_2, 0, 0x20);
  var_v1 = &FUN_0030eda0;
  if ((&FUN_0030eda0) == 0)
  {
    var_v1 = 0;
  }
  *((void (**)(tcb_record *))(arg0 + 0x1C)) = var_v1;
}
