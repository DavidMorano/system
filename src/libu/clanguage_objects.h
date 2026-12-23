/* clanguage_objects HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* C-language defines */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-15, David A­D­ Morano
	This module was originally written.

	= 2017-10-21, David A­D­ Morano
	Added some SEARCHER object aliases (new w/ C++17).

*/

/* Copyright © 1998,2017 David A­D­ Morano.  All rights reserved. */

#ifndef	CLANGUAGEOBJECTS_INCLUDE
#define	CLANGUAGEOBJECTS_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */


#ifdef	__cplusplus
#ifndef	searcher_default
#define	searcher_default		default_searcher
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	searcher_boyer_moore
#define	searcher_boyer_moore		boyer_moore_searcher
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	searcher_boyer_moore_horspool
#define	searcher_boyer_moore_horspool	boyer_moore_horspool_searcher
#endif
#endif /* __cplusplus */


#endif /* CLANGUAGEOBJECTS_INCLUDE */


