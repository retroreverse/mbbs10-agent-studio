/* fileutil.h - Module header declarations for WGSCNF (fileutil.h). */
#ifndef FILEUTIL_H
#define FILEUTIL_H

#include <string>

BOOL FileExists(const std::string &fn);
BOOL DirExists(const std::string &fn);
BOOL ExecutableExists(const std::string &fn);
BOOL which(const std::string &cmdLine,
           std::string &cmdPath,
           std::string &cmdRoot,
           std::string &cmdExt);

#endif
