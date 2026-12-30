#ifndef GALCHDIR_H
#define GALCHDIR_H

void chdmak(void);
void chdrem(void);
char *chdpath(char *file);
char *uchdpath(int chn, char *file);
long chdroom(void);

#endif
