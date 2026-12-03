/* pcsuucp HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* determine if a given c-string contains a mail-message header key */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-05-01, David A­D­ Morano
	This code module was completely rewritten to replace any
	original garbage that was here before.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	PCSUUCP_INCLUDE
#define	PCSUUCP_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_begin
    extern int	pcsuucp(cchar *,cchar *,int *) noex ;
EXTERNC_end


#endif /* PCSUUCP_INCLUDE */


