/* galfoman_gme.h -- Standalone GME forum/message-file interface for galfoman */

#ifndef GALFOMAN_GME_H
#define GALFOMAN_GME_H

#include "gcomm.h"
#include "majorbbs.h"
#include "dfaapi.h"
#include "bc5_util_gme.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GME_MAX_DAT_FILES 512

VOID gme_init_util(VOID);
VOID gme_close_util(GBOOL save);

INT gme_num_forums(VOID);
struct fordef *gme_get_fdef(USHORT forum_id);
struct fordef *gme_get_fdef_by_idx(INT idx);
USHORT gme_find_forum(const CHAR *name);

INT gme_num_datfiles(VOID);
INT gme_max_datfiles(VOID);
DFAFILE *gme_datfile(INT idx);
const CHAR *gme_email_dat(VOID);

GBOOL gme_is_dat_loaded(const CHAR *datfil);
INT gme_open_dat_file(const CHAR *datfil);
INT gme_create_dat_file(const CHAR *datfil);

INT gme_get_dyn_btrieve(const CHAR *mdf);
VOID gme_set_dyn_btrieve(const CHAR *mdf, INT val);

#ifdef __cplusplus
}
#endif

#endif /* GALFOMAN_GME_H */
