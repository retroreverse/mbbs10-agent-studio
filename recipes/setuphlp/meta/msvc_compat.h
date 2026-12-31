/* msvc_compat.h - MSVC x86 compatibility macros and intrinsic shims for deterministic builds. */
#ifndef SETUPHLP_MSVC_COMPAT_H
#define SETUPHLP_MSVC_COMPAT_H
#if defined(_MSC_VER) && !defined(__BORLANDC__)
#ifndef __import
#define __import __declspec(dllimport)
#endif
#ifndef __export
#define __export __declspec(dllexport)
#endif
#ifndef __cplusplus
#define try __try
#define finally __finally
#endif
#endif
#endif
