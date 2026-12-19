#ifndef DBZ3_ADXT_START_H
#define DBZ3_ADXT_START_H

#include <stdint.h>

typedef struct ADX_TALK ADX_TALK;
typedef ADX_TALK *ADXT;

#ifndef SJ_DEFINED
#define SJ_DEFINED
typedef struct SJ_OBJ SJ_OBJ;
typedef SJ_OBJ *SJ;
#endif

void ADXT_StartFname(ADXT adxt, const char *fname);
void ADXT_StartAfs(ADXT adxt, int32_t patid, int32_t fid);
void ADXT_StartSj(ADXT adxt, SJ sj_stream);

#endif
