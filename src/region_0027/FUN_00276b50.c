#include "m2c_prelude.h"

void FUN_002737c0(void);
void FUN_00284060(s32,s32);
void FUN_00284960(s32,s32,s32,s32);
u8 *allocate_pool_block(s32,u32,const char *,s32);
void *memset_001258f8(void *,int,unsigned);
u8 *queue_file_read_by_id(s32,s32,s32);
void release_pool_block(u8 *);
extern const char D_0046B520[];
typedef struct {s32 index;u8 pad[8];s32 flag;u8 tail[0x20];} MenuTrack;
typedef struct {u8 head[0x1cc];MenuTrack tracks[11];u8 tail[4];} MenuOwner;
extern u8 *D_00470808;
extern u8 D_0058F680[];
extern u8 D_0058F718[];

void FUN_00276b50(s32 arg0)
{
  s32 temp;
  s32 val;
  u8 *request;
  if (D_00470808 != ((void *) 0))
  {
    release_pool_block(D_00470808);
  }
  D_00470808 = allocate_pool_block(0x3E0, 0, &(*D_0046B520), 0x168);
  memset_001258f8(D_00470808, 0, 0x3E0);
  *((s32 *) (((s8 *) D_00470808) + 0x50)) = arg0;
  *((u8 **) (D_00470808 + 0)) = queue_file_read_by_id(0x107F7, 0, 1);
  *((u8 **) (D_00470808 + 4)) = queue_file_read_by_id(0x107F8, 0, 1);
  *((u8 **) (D_00470808 + 8)) = queue_file_read_by_id(0x10AB1, 0, 1);
  request = queue_file_read_by_id(0x10850, 0, 1);
  *((u8 **) (D_00470808 + 0xC)) = request;
  val = arg0 * 0xD680;
  *((u8 **) (((s8 *) D_00470808) + 0x54)) = (u8 *) ((((s8 *) D_0058F680) + val) + 0xD41D);
  *((s32 *) (((s8 *) D_00470808) + 0x70)) = *((s32 *) (((s8 *) D_0058F718) + val));
  FUN_00284960(0x3210, 1, 0x114012A0, 0);
  FUN_002737c0();
  temp = *((s32 *) (((s8 *) D_00470808) + 0x70));
  FUN_00284060(temp, temp);
  {
    s32 *field;
    field=&((MenuOwner *)D_00470808)->tracks[0].index;
    *field=0;
    field=&((MenuOwner *)D_00470808)->tracks[2].index;
    *field=0x16;
    field=&((MenuOwner *)D_00470808)->tracks[1].index;
    *field=0x13;
    field=&((MenuOwner *)D_00470808)->tracks[10].index;
    *field=0;
    field=&((MenuOwner *)D_00470808)->tracks[3].flag;
    *field=1;
    field=&((MenuOwner *)D_00470808)->tracks[4].flag;
    *field=1;
  }
}



