/*
 * galgsbl.h -- GALGSBL.DLL imports for galme.dll.
 * _bturno is an imported [DATA] array and requires __declspec(dllimport).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GALGSBL_DATA
#define GALGSBL_DATA extern __declspec(dllimport)
#endif

GALGSBL_DATA char bturno[];

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
