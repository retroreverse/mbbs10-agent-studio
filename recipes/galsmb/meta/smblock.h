#ifndef SMBLOCK_H
#define SMBLOCK_H

#include "galsmb.h"

void *smbAlloc(SMB *smb, void **pnum);
void smbFree(SMB *smb, void *num);

#endif
