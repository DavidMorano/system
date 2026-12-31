/* spwdent HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* SPWD structure management */
/* version %I% last-modified %G% */


/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	SPWDENT_INCLUDE
#define	SPWDENT_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<spwd.h>		/* ?? */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */
#include	<usysrets.h>		/* LIBU */


EXTERNC_beg
    extern int spwdent_load	(SPWD *,char *,int,CSPWD *) noex ;
    extern int spwdent_parse	(SPWD *,char *,int,cchar *,int) noex ;
    extern int spwdent_size	(CSPWD *) noex ;
    extern int spwdent_format	(CSPWD *,char *,int) noex ;
EXTERNC_end


#endif /* SPWDENT_INCLUDE */


