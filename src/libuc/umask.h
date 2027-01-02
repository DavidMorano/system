/* umask HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* UNIX® information (a cache for |umask(2)| and sisters) */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	UMASK_INCLUDE
#define	UMASK_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int umask_init() noex ;
    extern int umask_fini() noex ;
EXTERNC_end

EXTERNC_beg
    extern int umaskset(mode_t) noex ;
    extern int umaskget() noex ;
EXTERNC_end


#endif /* UMASK_INCLUDE */


