#include "zero2.h"

/* owns: sbss */

struct CD_DAT
{
    unsigned int start;
    unsigned int size;
    unsigned int cmp_size;
};

extern "C" {

char *p_fname_dat __attribute__((section(".sbss")));
char *p_filename_path __attribute__((section(".sbss")));
signed char *p_ext_lbl __attribute__((section(".sbss")));
int project_file_num __attribute__((section(".sbss")));
CD_DAT *p_cd_dat __attribute__((section(".sbss")));

extern char set_cd_dat[];
extern char title_root_path[];

char *strcpy(char *dst, const char *src);
void iopCommandRegister(int cmd, void *data, int size);
int ee_iopMain(void);
int GetFileSize(int no);

int cddatInit(char *name, char *root, char *fname_dat, char *filename_path, CD_DAT *cd_dat, signed char *ext_lbl,
              int file_num)
{
    strcpy(set_cd_dat, name);
    iopCommandRegister(3, set_cd_dat, 0x10);
    strcpy(title_root_path, root);
    p_fname_dat = fname_dat;
    p_filename_path = filename_path;
    p_ext_lbl = ext_lbl;
    p_cd_dat = cd_dat;
    project_file_num = file_num;
    ee_iopMain();
    return ee_iopMain();
}

int GetFileExtLabel(int no)
{
    return p_ext_lbl[no];
}

int GetFileNum(void)
{
    return project_file_num;
}

unsigned int GetFileStartSector(int no)
{
    return p_cd_dat[no].start >> 2;
}

int GetFileSectorSize(int no)
{
    return (GetFileSize(no) + 0x7FF) >> 11;
}

int GetFileSize(int no)
{
    return GetAlignUp(p_cd_dat[no].size, 4);
}

int GetFileCmpSize(int no)
{
    return GetAlignUp(p_cd_dat[no].cmp_size, 4);
}

unsigned int cddatIsCmpFile(int no)
{
    return p_cd_dat[no].start & 1;
}

}
