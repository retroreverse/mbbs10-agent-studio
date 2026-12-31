/* socklst.h - Module header declarations for GALTCPIP (socklst.h). */
#ifndef SOCKLST_H
#define SOCKLST_H

long slEvents(int skt);
void slTrack(int skt, int bit);
void slUntrack(int skt, int bit);

#endif
