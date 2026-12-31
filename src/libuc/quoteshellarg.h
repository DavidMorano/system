/* quoteshellarg HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* Make-a-Quoted c-string (from a source c-string) */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	QUOTESHELLARG_INCLUDE
#define	QUOTESHELLARG_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usysrets.h>		/* LIBU */


EXTERNC_beg
    extern int quoteshellarg(char *,int,cchar *,int,char **) noex ;
EXTERNC_end


#endif /* QUOTESHELLARG_INCLUDE */


