/* wgswcvod.h - Module header declarations for GALWEBV (wgswcvod.h). */
#ifndef WGSWCVOD_H
#define WGSWCVOD_H

#ifdef __cplusplus
extern "C" {
#endif

int vodAudioOpen(int handle);
int vodAudioRate(int handle);
int vodHasAudio(int handle);
int vodFrameWidth(int handle);
int vodFrameHeight(int handle);
int vodFrameNumber(int handle);
int vodAudioWaiting(int handle);
short closeVodRequest(int handle);
int openVodRequest(const char *name, int seed);
int vodNextVideo(int handle, void *buf);
void vodCloseVideo(int handle);

#ifdef __cplusplus
}
#endif

#endif
