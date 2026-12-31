/* galalias.h - MajorBBS v10 user alias service (GALALIAS.DLL) imported API declarations. */
#ifndef GALALIAS_H
#define GALALIAS_H

/* Returns the alias to show for a User-ID */
extern __declspec(dllimport) char *(*alsofusr)(char *userid);

#endif
