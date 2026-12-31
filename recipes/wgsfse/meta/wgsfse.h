/* wgsfse.h - Public exported API and structure declarations for WGSFSE. */
#ifndef WGSFSE_H
#define WGSFSE_H

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <io.h>
#include "wgserver.h"
#include "galgsbl.h"

#define NOINL __declspec(noinline)

struct fseusr {
    int userid_hash;        /* 0x00 */
    char *tpcbuf;           /* 0x04 */
    int tpcsiz;             /* 0x08 */
    char *txtbuf;           /* 0x0C */
    int txtsiz;             /* 0x10 */
    int flags2;             /* 0x14 */
    int scnlen;             /* 0x18 */
    int pfnlvl;             /* 0x1C */
    int (*imrrou)(long);    /* 0x20 */
    char *scrptr;           /* 0x24 */
    char *curlin;           /* 0x28 */
    char *txtend;           /* 0x2C */
    char *blk_start;        /* 0x30 */
    char *blk_end;          /* 0x34 */
    char *bufend;           /* 0x38 */
    char *prm_buf;          /* 0x3C */
    int col;                /* 0x40 */
    int row;                /* 0x44 */
    int savstt;             /* 0x48 */
    int esctmr;             /* 0x4C */
    int pend_cnt;           /* 0x50 */
    int keymode;            /* 0x54 */
    int win_top;            /* 0x58 */
    int win_h;              /* 0x5C */
    int edstt;              /* 0x60 */
    int prm_pos;            /* 0x64 */
    int prm_max;            /* 0x68 */
    int timer_cnt;          /* 0x6C */
    int sav_edstt;          /* 0x70 */
    int savlen;             /* 0x74 */
    short (*dunrou)(short); /* 0x78 */
    int flags;              /* 0x7C */
    char linebuf[80];       /* 0x80 */
};                          /* 0xD0 bytes */

#endif /* WGSFSE_H */
