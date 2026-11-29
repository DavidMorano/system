/* findfile HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* find a file within a given list of directories */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-10, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	FINDFILE_INCLUDE
#define	FINDFILE_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<ids.h>			/* LIBUC */
#include	<vecstr.h>		/* LIBUC */


EXTERNC_beg
    extern int	findfile(ids *,vecstr *,int,char *,cc *,int) noex ;
EXTERNC_end


#endif /* FINDFILE_INCLUDE */


