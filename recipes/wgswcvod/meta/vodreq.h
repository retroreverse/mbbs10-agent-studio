/* vodreq.h - Module header declarations for WGSWCVOD (vodreq.h). */
#ifndef VODREQ_H
#define VODREQ_H

#include <stddef.h>
#include "wgswcvod.h"

#define VOD_AUDIO_BUFSIZE 0x5000
#define VOD_VIDEO_SLOTS   10
#define VOD_FRAME_SIZE    0x1B64
#define VOD_FRAME_DATA    7000

#pragma pack(push, 1)
typedef struct _VODVIDEOFRAME {
    int reserved1;
    int len;
    short reserved2;
    unsigned char data[VOD_FRAME_DATA];
    short pad;
} VODVIDEOFRAME;
#pragma pack(pop)

class vodStreamInfo;
typedef vodStreamInfo VodRequest;

class vodStreamInfo {
public:
    VodRequest *next;
    char *name;
    int seed;
    int handle;
    short videoOpen;
    short audioOpen;
    int audioBytes;
    int videoFrames;
    unsigned char audioBuf[VOD_AUDIO_BUFSIZE];
    unsigned char videoFramesBuf[VOD_VIDEO_SLOTS][VOD_FRAME_SIZE];
    short hasOverflow;
    unsigned char *overflowBuf;
    int overflowCap;
    int overflowType;
    int overflowLen;
    int videoReadIdx;
    int videoWriteIdx;
    int audioReadIdx;
    int audioWriteIdx;
    int frameNumber;
    VODHEADER header;

    vodStreamInfo(const char *n, int s, int h);
    ~vodStreamInfo();

    int getAudioBytes();
    int getVideoFrames();
    void setAudioOpen(short v);
    short isAudioOpen();
    void setVideoOpen(short v);
    short isVideoOpen();
    short matchHandle(int h);
    short matchNameSeed(const char *n, int s);
    int popVideoFrame(void *buf);
    int popAudioBytes(void *buf, int maxLen);
    short pumpData();
    short appendOverflow(int type, void *data, int len);
    short consumeOverflow(int len);
    short pushAudioBytes(void *data, int len);
    short pushVideoFrames(void *frames, int count);
    int audioFreeSpace();
    int videoFreeSlots();
    int getHandle();
    int getAudioWaiting();
    int getFrameNumber();
    int getFrameHeight();
    int getFrameWidth();
    int hasAudio();
    int getAudioRate();
    int getVersion();
    const char *getName();
};

typedef char VodRequestOverflowLayout[(offsetof(VodRequest, hasOverflow) == 0x16204) ? 1 : -1];
typedef char VodRequestHeaderLayout[(offsetof(VodRequest, header) == 0x1622C) ? 1 : -1];

#endif
