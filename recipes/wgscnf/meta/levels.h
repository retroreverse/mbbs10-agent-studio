/* levels.h - Module header declarations for WGSCNF (levels.h). */
#ifndef LEVELS_H
#define LEVELS_H

#include <string>

void RegisterLevel(const char *filename, const char *levelStr, const char *desc);
std::string GetLevelDesc(const char *filename, int lvl);
BOOL IsSecretLevel(int lvl);
BOOL IsSecretLevel(const char *st);
void HideSecrets(BOOL hide);

const int AllLevels = -1;
extern int level;

#endif
