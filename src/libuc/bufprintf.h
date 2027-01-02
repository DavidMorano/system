/* bufprintf HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* subroutine to process a format-string into a buffer */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-10, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	BUFPRINTF_INCLUDE
#define	BUFPRINTF_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<stdarg.h>		/* CSTD |va_list| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int bufprintf	(char *,int,cchar *,...) noex ;
    extern int bufvprintf	(char *,int,cchar *,va_list) noex ;
EXTERNC_end


#endif /* BUFPRINTF_INCLUDE */


