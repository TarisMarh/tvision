/*------------------------------------------------------------*/
/* filename -       svalid.cpp                                */
/*                                                            */
/* Registeration object for the TValidator classes            */
/*------------------------------------------------------------*/
/*
 *      Turbo Vision - Version 2.0
 *
 *      Copyright (c) 1994 by Borland International
 *      All Rights Reserved.
 *
 */

#if !defined(NO_STREAMABLE)
#define Uses_TValidator
#define Uses_TFilterValidator
#define Uses_TRangeValidator
#define Uses_TPXPictureValidator
#define Uses_TLookupValidator
#define Uses_TStringLookupValidator
#define Uses_TStreamableClass

#include <tvision/tv.h>

TV_EXPORT TStreamableClass RValidator( TValidator::name,
                         TValidator::build,
                         __DELTA(TValidator)
                       );

TV_EXPORT TStreamableClass RFilterValidator( TFilterValidator::name,
                         TFilterValidator::build,
                         __DELTA(TFilterValidator)
                       );

TV_EXPORT TStreamableClass RRangeValidator( TRangeValidator::name,
                         TRangeValidator::build,
                         __DELTA(TRangeValidator)
                       );

TV_EXPORT TStreamableClass RPXPictureValidator( TPXPictureValidator::name,
                         TPXPictureValidator::build,
                         __DELTA(TPXPictureValidator)
                       );

TV_EXPORT TStreamableClass RLookupValidator( TLookupValidator::name,
                         TLookupValidator::build,
                         __DELTA(TLookupValidator)
                       );

TV_EXPORT TStreamableClass RStringLookupValidator( TStringLookupValidator::name,
                         TStringLookupValidator::build,
                         __DELTA(TStringLookupValidator)
                       );

#endif
