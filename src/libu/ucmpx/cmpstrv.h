/* cmpstrv HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* c-string comparisons */
/* version %I% last-modified %G% */


/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	CMPSTRV_INCLUDE
#define	CMPSTRV_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */

#include	<cmpstrvn.h>		/* LIBU */
#include	<cmpstrvw.h>		/* LIBU */


EXTERNC_begin
extern int	cmpstrv		(cchar *,cchar *) noex ;
extern int	cmpstrvø	(cchar *,cchar *) noex ;
EXTERNC_end


#endif /* CMPSTRV_INCLUDE */


