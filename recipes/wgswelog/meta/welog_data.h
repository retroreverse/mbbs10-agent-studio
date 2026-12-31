/* welog_data.h - Static lookup tables and data declarations for WGSWELOG. */
#ifndef WELOG_DATA_H
#define WELOG_DATA_H

#include <windows.h>

class welogData {
  public:SYSTEMTIME st;
  char source[32];
  char msg[512];
  welogData();
  welogData(const char*src, const char*text, const SYSTEMTIME*pst);
  void formatString(char*buf, int bufsize);
};
class welogDataMon {
  public:HANDLE hFullEvent;
  HANDLE hEmptyEvent;
  HANDLE hMutex;
  HANDLE hMap;
  PSECURITY_DESCRIPTOR pSD;
  welogDataMon();
  ~welogDataMon();
  unsigned char get(welogData&data, unsigned long timeout);
  unsigned char put(welogData&data, unsigned long timeout);
};

#endif
