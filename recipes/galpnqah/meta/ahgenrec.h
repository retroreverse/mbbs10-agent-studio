/* ahgenrec.h - Module header declarations for GALPNQAH (ahgenrec.h). */
#ifndef AHGENREC_H
#define AHGENREC_H

#pragma pack(push, 1)
struct ahGenRec {
  char uid[30];
  char key[25];
  unsigned char pad37;
  long flags;
};
#pragma pack(pop)

#endif
