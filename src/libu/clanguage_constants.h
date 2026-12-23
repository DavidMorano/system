/* clanguage_constants HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* C-language defines */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-15, David A­D­ Morano
	This module was originally written.

	= 2011-04-14, David A­D­ Morano
	Added some REGEX constant aliases (new w/ C++11).

*/

/* Copyright © 1998,2011 David A­D­ Morano.  All rights reserved. */

#ifndef	CLANGUAGECONSTANTS_INCLUDE
#define	CLANGUAGECONSTANTS_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */


#ifdef	__cplusplus
#ifndef	type_syntax_option
#define	type_syntax_option	syntax_option_type
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	type_match_flag
#define	type_match_flag		match_flag_type
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	type_error
#define	type_error		error_type
#endif
#endif /* __cplusplus */


#endif /* CLANGUAGECONSTANTS_INCLUDE */


