/* ismmclass HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* is a character int a mail-message class? */
/* version %I% last-modified %G% */


/* revision history:

	= 1996-03-01, David A­D­ Morano
	The subroutine set was written from scratch to do what the
	previous program by the same name did.

*/

/* Copyright © 1996 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Name:
	ismmclass

	Description:
	These subroutines check a character to see if it is part
	of a special character class.  See the code for details!

*******************************************************************************/

#ifndef	ISMMCLASS_INCLUDE
#define	ISMMCLASS_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


EXTERNC_beg
    extern bool	ismmclass_7bit	(int) noex ;
    extern bool	ismmclass_8bit	(int) noex ;
    extern bool	ismmclass_binary(int) noex ;
EXTERNC_end


#endif /* ISMMCLASS_INCLUDE */


