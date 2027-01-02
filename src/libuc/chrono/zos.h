/* zos HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* time-zone offset string management */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	ZOS_INCLUDE
#define	ZOS_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int zos_set	(char *,int,int) noex ;
    extern int zos_get	(cchar *,int,int *) noex ;
EXTERNC_end


#endif /* XOS_INCLUDE */


