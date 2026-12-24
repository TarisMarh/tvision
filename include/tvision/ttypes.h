/* ------------------------------------------------------------------------*/
/*                                                                         */
/*   TTYPES.H                                                              */
/*                                                                         */
/*   provides miscellaneous types used throughout Turbo Vision             */
/*                                                                         */
/* ------------------------------------------------------------------------*/
/*
 *      Turbo Vision - Version 2.0
 *
 *      Copyright (c) 1994 by Borland International
 *      All Rights Reserved.
 *
 */

#if !defined( __TTYPES_H )
#define __TTYPES_H

#include <tvision/tvexport.h>

#if !defined(_NEAR)
#define _NEAR near
#endif

#include <tvision/compat/borland/_defs.h>

#if defined( __BORLANDC__ )
#define I   asm
#endif


#if defined( __BORLANDC__ )
enum Boolean { False, True };
#else
typedef bool Boolean;
enum { False, True };
#endif

typedef unsigned short ushort;
typedef unsigned char uchar;
typedef unsigned int uint;
typedef unsigned long ulong;

#include <stddef.h>

#if !defined( __BORLANDC__ )
#include <stdint.h>
#else
typedef char int8_t;
typedef short int16_t;
typedef long int32_t;
typedef uchar uint8_t;
typedef ushort uint16_t;
typedef ulong uint32_t;
typedef long intptr_t;
typedef ulong uintptr_t;
#endif

struct TScreenCell;
#if defined( __BORLANDC__ )
typedef uchar TColorAttr;
typedef ushort TAttrPair;
#else
struct TColorAttr;
class TAttrPair;
#endif

const char EOS = '\0';

enum StreamableInit { streamableInit };

class _FAR ipstream;
class _FAR opstream;
class _FAR TStreamable;
class _FAR TStreamableTypes;

TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, char& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, signed char& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, unsigned char& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, signed short& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, unsigned short& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, signed int& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, unsigned int& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, signed long& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, unsigned long& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, float& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, double& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, long double& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, TStreamable& );
TV_EXPORT ipstream& _Cdecl operator >> ( ipstream&, void _FAR *& );

TV_EXPORT opstream& _Cdecl operator << ( opstream&, char );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, signed char );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, unsigned char );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, signed short );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, unsigned short );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, signed int );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, unsigned int );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, signed long );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, unsigned long );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, float );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, double );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, long double );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, TStreamable& );
TV_EXPORT opstream& _Cdecl operator << ( opstream&, TStreamable _FAR * );

typedef void _FAR *TTimerId;

typedef int ccIndex;
typedef Boolean (*ccTestFunc)( void *, void * );
typedef void (*ccAppFunc)( void *, void * );

const int ccNotFound = -1;

extern TV_EXPORT const uchar specialChars[];

#if !defined ( __FLAT__ )
#define _genInt(i) __int__(i)
#endif

// Reserve future keywords
#if __cplusplus < 201103L
#define constexpr inline
#define noexcept
#define thread_local
#endif

#endif  // __TTYPES_H
