/* Profile note: as 2.9-ee-991111a (noreorder bind-retry short loops; no semid load here needs gas 2.10). */
#include "248_eecdvd.h"

typedef struct {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
} sceCdlFILE;
typedef struct {               /* _sf_data: sceCdSearchFile RPC argument (292 bytes) */
    sceCdlFILE file;           /* 0x00: result copied back to the caller */
    char name[256];            /* 0x20 */
    void *addr;                /* 0x120: EE address of this block */
} CdSearchData;

extern int _sf_bind;
extern sceSifClientData cdrdsf;
extern CdSearchData _sf_data;
extern int sfrdata[];

int sceCdSearchFile(sceCdlFILE *fp, const char *name)
{
    int i, n, ret;
    unsigned char *src, *dst;

    cmd_sem_init();
    if (ncmd_semid != PollSema(ncmd_semid))
        return 0;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1)) {
        SignalSema(ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, 0x80000597, 0) < 0) {
                if (CD_debug > 0)
                    printf("Libcdvd bind err CdSearchFile\n");
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }
            i = 0x100000;
            while (i--)
                ;
        }
    }
    for (n = 0; n < 256; n++) {
        if ((_sf_data.name[n] = name[n]) == 0)
            break;
    }
    if (n == 256)
        _sf_data.name[255] = 0;
    _sf_data.addr = &_sf_data;
    if (CD_debug > 0)
        printf("ee call cmd search %s\n", _sf_data.name);
    sceSifWriteBackDCache(&_sf_data, 292);
    if (sceSifCallRpc(&cdrdsf, 0, 0, &_sf_data, 292, sfrdata, 4, 0, 0) < 0) {
        SignalSema(ncmd_semid);
        return 0;
    }
    src = (unsigned char *)&_sf_data;
    dst = (unsigned char *)fp;
    for (i = 0; i < sizeof(sceCdlFILE); i++)
        *dst++ = *src++;
    if (CD_debug > 0)
        printf("search name %s\n", fp->name);
    if (CD_debug > 0)
        printf("search size %d\n", fp->size);
    if (CD_debug > 0)
        printf("search loc lbn %d\n", fp->lsn);
    ret = *(int *)CD_UNCACHED(sfrdata);
    SignalSema(ncmd_semid);
    return ret;
}
