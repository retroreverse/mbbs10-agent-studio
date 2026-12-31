/* galmsg.h - MajorBBS v10 Forums/Email subsystem (GALMSG.DLL) imported API declarations. */
#ifndef GALMSG_H
#define GALMSG_H

#ifdef __cplusplus
extern "C" {
#endif

struct message;

typedef void (*quoter_t)(struct message *msg, char *dst, unsigned int dstlen);
typedef void (*ccadder_t)(char *dst, const char *cclist, const char *hdr);

quoter_t setquoter(quoter_t fn);
ccadder_t setccadder(ccadder_t fn);

#ifdef __cplusplus
}
#endif

#endif /* GALMSG_H */
