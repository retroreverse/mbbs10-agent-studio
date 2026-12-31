/* ttivid.h - Module header declarations for GALWEBV (ttivid.h). */
#ifndef TTIVID_H
#define TTIVID_H

#ifdef __cplusplus
extern "C" {
#endif

extern __declspec(dllimport) void (*vidWebCallBack)(int caster, int msg, char *str);
extern __declspec(dllimport) void *vodmsg;

int vodHasDesc(const char *name);
int vodGetDesc(const char *name, char *buf, int maxsiz);
short vidGetBroadcasterType(int caster, char *buf, int maxsiz);
int vidGetBroadcasterWidth(int caster);
int vidGetBroadcasterHeight(int caster);
int vidAudioAvailable(int caster);
void vidChatClear(int caster);
int vidSysopInformation(int caster, char *buf, int maxsiz);
long vidUserShowCost(const char *userid);
int vidReceiving(int caster, const char *userid);
void vidListOff(int usrnum);
void vidListOn(int usrnum, const char *bctype, const char *listname);
void vidVideoOff(int caster);
int vidBroadcastingAudio(int caster);
const char *vidWebReceive(int a, int caster, const char *uid, int nonPrimary, int b);
int vidTalking(int caster, const char *userid, const char *text);
int vidGetPicture(int caster, void *buf);
int vidGetFrameNumber(int caster);
const char *vidGetBroadcasters(int usrnum);

#ifdef __cplusplus
}
#endif

#endif
