/* sixxxxsub HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* find a substring in a c-string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-23, David A-D- Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	SIXXXXSUB_INCLUDE
#define	SIXXXXSUB_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int sibasesub(cchar *sp,int sl,cchar *ss) noex ;
    extern int sicasesub(cchar *sp,int sl,cchar *ss) noex ;
    extern int sifoldsub(cchar *sp,int sl,cchar *ss) noex ;
EXTERNC_end


#endif /* SIXXXXSUB_INCLUDE */


