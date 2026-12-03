/* usys_resolvepath HEADER */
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

  	System:
	usys_linux

	Description:
	This file contains the UNIX® system types that the brain-damaged
	MacOS operating system does NOT have.  We are trying in a
	very small way to make up for some of the immense brain-damage
	within the Apple Darwin operating system.

*******************************************************************************/

#ifndef	USYSRESOLVEPATH_INCLUDE
#define	USYSRESOLVEPATH_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */

/* RESOLVEPATH begin */
#if	(!defined(SYSHAS_RESOLVEPATH)) || (SYSHAS_RESOLVEPATH == 0)


#include	<stddef.h>		/* CSTD |size_t| */
#include	<stdlib.h>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


#ifndef	DECLARATION_RESOLVEPATH
#define	DECLARATION_RESOLVEPATH
EXTERNC_begin
    extern unixret_t resolvepath(cchar *,char *,size_t) noex ;
EXTERNC_end
#endif /* DECLARATION_RESOLVEPATH */


#endif /* (!defined(SYSHAS_RESOLVEPATH)) || (SYSHAS_RESOLVEPATH == 0) */
/* RESOLVEPATH end */


#endif /* USYSRESOLVEPATH_INCLUDE */


