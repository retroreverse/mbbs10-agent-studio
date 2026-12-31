/* wgswcvod.h - Public exported API and structure declarations for WGSWCVOD. */
#ifndef WGSWCVOD_H
#define WGSWCVOD_H

#ifdef __cplusplus
extern "C" {
#endif

#define VOD_MAGIC 0x05DDF755L
#define VOD_VERSION 100

#define VOD_RET_VIDEO   1
#define VOD_RET_AUDIO   2
#define VOD_RET_EOF     3
#define VOD_RET_WAIT    4

#pragma pack(push, 1)
typedef struct _VODHEADER {
    unsigned long magic;
    unsigned short height;
    unsigned short width;
    unsigned short audioRate;
    unsigned short version;
    char sig[4];
    char reserved[20];
} VODHEADER;
#pragma pack(pop)

typedef struct _VODBLOCKHDR {
    unsigned long timestamp;
    unsigned long length;
    short type;
} VODBLOCKHDR;

void init__wgswcvod(void);
void initwc__wgswcvod(void);
int openVodRequest(const char *name, int seed);
short closeVodRequest(int handle);
int vodNextAudio(int handle, void *buf, int maxLen, int *bytesRead);
int vodNextVideo(int handle, void *buf);
short vodCloseAudio(int handle);
short vodCloseVideo(int handle);
int vodAudioWaiting(int handle);
short vodAudioOpen(int handle);
int vodFrameNumber(int handle);
int vodFrameHeight(int handle);
int vodFrameWidth(int handle);
int vodHasAudio(int handle);
int vodAudioRate(int handle);
void __videmand(void);

#ifdef __cplusplus
}
#endif

#endif
