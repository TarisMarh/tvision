/* ------------------------------------------------------------------------*/
/*                                                                         */
/*   UTIL.H                                                                */
/*                                                                         */
/*   defines various utility functions used throughout Turbo Vision        */
/*                                                                         */
/* ------------------------------------------------------------------------*/
/*
 *      Turbo Vision - Version 2.0
 *
 *      Copyright (c) 1994 by Borland International
 *      All Rights Reserved.
 *
 */

#if !defined( __UTIL_H )
#define __UTIL_H

#include <tvision/tvexport.h>

#include <stdarg.h>

constexpr int min( int a, int b )
{
    return a < b ? a : b;
}

constexpr int max( int a, int b )
{
    return a > b ? a : b;
}

#if !defined( __MINMAX_DEFINED ) // Also defined in Borland C++'s stdlib.h.
#define __MINMAX_DEFINED
template <class T>
constexpr const T& min( const T& a, const T& b )
{
    return a < b ? a : b;
}

template <class T>
constexpr const T& max( const T& a, const T& b )
{
    return a > b ? a : b;
}
#endif  // __MINMAX_DEFINED

TV_EXPORT void fexpand( char *rpath ) noexcept;
TV_EXPORT void fexpand( char *rpath, const char *relativeTo ) noexcept;

class TStringView;
TV_EXPORT char hotKey( TStringView s ) noexcept;
TV_EXPORT ushort ctrlToArrow( ushort keyCode ) noexcept;
TV_EXPORT char getAltChar( ushort keyCode ) noexcept;
TV_EXPORT ushort getAltCode( char ch ) noexcept;
TV_EXPORT char getCtrlChar( ushort keyCode ) noexcept;
TV_EXPORT ushort getCtrlCode( uchar ch ) noexcept;

struct _FAR KeyDownEvent;
TV_EXPORT TStringView hotKeyStr( TStringView s ) noexcept;
TV_EXPORT TStringView getAltCharStr( const KeyDownEvent & ) noexcept;
TV_EXPORT TStringView getCtrlCharStr( const KeyDownEvent & ) noexcept;

TV_EXPORT ushort historyCount( uchar id ) noexcept;
TV_EXPORT const char *historyStr( uchar id, int index ) noexcept;
TV_EXPORT void historyAdd( uchar id, TStringView ) noexcept;

TV_EXPORT int cstrlen( TStringView ) noexcept;
TV_EXPORT int strwidth( TStringView ) noexcept;

class _FAR TView;
TV_EXPORT void *message( TView *receiver, ushort what, ushort command, void *infoPtr );

class _FAR TPoint;
class _FAR TGroup;
class _FAR TMenu;
class _FAR TMenuItem;
TV_EXPORT ushort popupMenu(TPoint where, TMenuItem &aMenu, TGroup * = 0);

TV_EXPORT Boolean lowMemory() noexcept;

TV_EXPORT char *newStr( TStringView ) noexcept;
TV_EXPORT char *formatStr( const char _FAR *format, ... ) noexcept;
TV_EXPORT char *vFormatStr( const char _FAR *format, va_list args ) noexcept;

TV_EXPORT Boolean driveValid( char drive ) noexcept;
TV_EXPORT Boolean isDir( const char *str ) noexcept;
TV_EXPORT Boolean pathValid( const char *path ) noexcept;
TV_EXPORT Boolean validFileName( const char *fileName ) noexcept;
TV_EXPORT void getCurDir( char *dir, char drive = -1 ) noexcept;
TV_EXPORT Boolean getHomeDir( char *drive, char *dir ) noexcept;
TV_EXPORT Boolean isWild( const char *f ) noexcept;

TV_EXPORT size_t strnzcpy( char *dst, TStringView src, size_t dstSize ) noexcept;
TV_EXPORT size_t strnzcat( char *dst, TStringView src, size_t dstSize ) noexcept;

#include <tvision/compat/borland/iosfwd.h>

TV_EXPORT void printKeyCode(ostream _FAR &, ushort keyCode);
TV_EXPORT void printControlKeyState(ostream _FAR &, ushort controlKeyState);
TV_EXPORT void printEventCode(ostream _FAR &, ushort eventCode);
TV_EXPORT void printMouseButtonState(ostream _FAR &, ushort buttonState);
TV_EXPORT void printMouseWheelState(ostream _FAR &, ushort wheelState);
TV_EXPORT void printMouseEventFlags(ostream _FAR &, ushort eventFlags);

#if defined( __BORLANDC__ )

int snprintf( char _FAR *buffer, size_t size, const char _FAR *format, ... );
int vsnprintf( char _FAR *buffer, size_t size, const char _FAR *format,
               void _FAR *arglist );

#elif !defined( _WIN32 )

TV_EXPORT int stricmp( const char *s1, const char *s2 ) noexcept;
TV_EXPORT int strnicmp( const char *s1, const char *s2, size_t maxlen ) noexcept;
TV_EXPORT char *strupr(char *s) noexcept;
TV_EXPORT char *itoa( int value, char *buffer, int radix ) noexcept;
TV_EXPORT char *ltoa( long value, char *buffer, int radix ) noexcept;
TV_EXPORT char *ultoa( ulong value, char *buffer, int radix ) noexcept;

#endif // __BORLANDC__

#endif  // __UTIL_H
