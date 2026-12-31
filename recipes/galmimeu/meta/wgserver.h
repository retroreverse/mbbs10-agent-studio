/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

short depad(char *string);         /* strip trailing blanks                */
void *alcmem(unsigned int size);
void catastro(const char *fmt, ...);
short sameas(const char *stg1, const char *stg2);
char *strrpl(char *str, char och, char nch);

#endif
