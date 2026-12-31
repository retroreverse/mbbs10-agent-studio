/* wgsmtree_data.h - Static lookup tables and data declarations for WGSMTREE. */
#ifndef WGSMTREE_DATA_H
#define WGSMTREE_DATA_H

#include <windows.h>
#include "gcomm.h"

typedef enum {
    MTREE_PAGE_MENU = 0,
    MTREE_PAGE_MODULE = 1,
    MTREE_PAGE_FILE = 2,
    MTREE_PAGE_CS_MODULE = 3,
    MTREE_PAGE_TERM_MODULE = 4
} MtreePageType;

typedef enum {
    MTREE_VIS_HIDE = 0,
    MTREE_VIS_DIM = 1,
    MTREE_VIS_SHOW = 2
} MtreeVisMode;

typedef struct {
    CHAR pageName[32];
    CHAR selName[64];
    CHAR desc[128];
    CHAR iconFile[32];
    INT pageType;
    INT visMode;
    BOOL launchWindows;
    INT parentIdx;
} MtreeNode;

typedef struct {
    MtreeNode *nodes;
    INT count;
    INT capacity;
} MtreeTree;

VOID wgsmtree_init_tree(MtreeTree *t);
VOID wgsmtree_free_tree(MtreeTree *t);
INT wgsmtree_add_node(MtreeTree *t, const MtreeNode *node);
INT wgsmtree_find_page(const MtreeTree *t, const CHAR *pageName);
const CHAR *wgsmtree_page_type_name(INT pageType);
const CHAR *wgsmtree_vis_mode_name(INT visMode);
BOOL wgsmtree_save_tree(const CHAR *path, const MtreeTree *t);
BOOL wgsmtree_load_tree(const CHAR *path, MtreeTree *t);

#endif /* WGSMTREE_DATA_H */
