/* usracc.h - Module header declarations for GALSUPAH (usracc.h). */
#ifndef SUP_USRACC_H
#define SUP_USRACC_H
#pragma pack(push, 1)
struct usracc {
  char userid[30];
  char password[10];
  char name[30];
  char company[30];
  char address1[30];
  char address2[30];
  char country[30];
  char phone[16];
  unsigned char system;
  unsigned char padCF;
  unsigned char flags;
  unsigned char scnwid;
  unsigned char scnhgt;
  unsigned char scnbot;
  unsigned char age;
  char sex;
  unsigned char padD6[0x4e];
  char bday[12];
};
#pragma pack(pop)
#endif
