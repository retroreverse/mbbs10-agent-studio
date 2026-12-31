/* bc5_util_gme.h - Borland C++ 5.0 / MSVC GME import-variable compatibility wrapper. */
#ifndef BC5_UTIL_GME_H
#define BC5_UTIL_GME_H

#if defined(__BORLANDC__)
/* GME.H puts the variable name inside the import macro argument. */
#undef IMPORT_VARIABLE
#define IMPORT_VARIABLE(declaration) extern __import declaration
#endif

#include "gme.h"

#if defined(__BORLANDC__)
#undef IMPORT_VARIABLE
#define IMPORT_VARIABLE(type) extern type __import
#endif

#endif
