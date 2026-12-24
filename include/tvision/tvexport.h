/* ------------------------------------------------------------------------*/
/*                                                                         */
/*   TVEXPORT.H                                                            */
/*                                                                         */
/*   Symbol visibility macros for building Turbo Vision as a shared        */
/*   library (DLL) on Windows.                                             */
/*                                                                         */
/* ------------------------------------------------------------------------*/

#if !defined( __TVEXPORT_H )
#define __TVEXPORT_H

#if defined( _WIN32 ) && !defined( __BORLANDC__ ) && defined( TVISION_SHARED )
#  if defined( TVISION_EXPORTS )
#    define TV_EXPORT __declspec(dllexport)
#  else
#    define TV_EXPORT __declspec(dllimport)
#  endif
#else
#  define TV_EXPORT
#endif

#endif  // __TVEXPORT_H
