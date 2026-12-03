/* usys_getnetname HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscelllaneous (XXX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	This file contains the UNIX® system types that the brain-damaged
	MacOS operating system does NOT have.  We are trying in a very
	small way to make up for some of the immense brain-damage within
	the Apple Darwin operating system.

*******************************************************************************/

#ifndef	USYSGETNETNAME_INCLUDE
#define	USYSGETNETNAME_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */

/* GETNETNAME begin */
#if	(!defined(SYSHAS_GETNETNAME)) || (SYSHAS_GETNETNAME == 0)


#ifndef	DECLARATION_GETNETNAME
#define	DECLARATION_GETNETNAME
/* 0=not-found, 1=found */
EXTERNC_begin
    extern int	getnetname(char *) noex ;
EXTERNC_end
#endif /* DECLARATION_GETNETNAME */


#endif /* (!defined(SYSHAS_GETNETNAME)) || (SYSHAS_GETNETNAME == 0) */
/* GETNETNAME end */


#endif /* USYSGETNETNAME_INCLUDE */


