/* galalias.h - MajorBBS v10 user alias service (GALALIAS.DLL) imported API declarations. */
#ifndef GALALIAS_H
#define GALALIAS_H

__declspec(dllimport) extern char *(*alsofusr)(char *userid);
__declspec(dllimport) extern char *(*usrofals)(char *alias);

#endif
