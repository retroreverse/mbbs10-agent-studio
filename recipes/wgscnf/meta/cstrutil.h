/* cstrutil.h - Module header declarations for WGSCNF (cstrutil.h). */
#ifndef CSTRUTIL_H
#define CSTRUTIL_H

#include <string>

void lTrim(std::string &st);
void rTrim(std::string &st);
void lrTrim(std::string &st);

BOOL IsNumber(const std::string &st);
BOOL IsHexNumber(const std::string &st);

LONG htol(const std::string &st);

int SearchNoCase(const std::string &fullText, const std::string &target);

#endif
