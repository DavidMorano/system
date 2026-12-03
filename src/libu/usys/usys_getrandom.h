/* usys_getrandom HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* miscelllaneous (XXX) operating system support */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	This file contains the UNIX® system types that the brain-damaged
	MacOS operating system does NOT have.  We are trying in a very
	small way to make up for some of the immense brain-damage within
	the Apple Darwin operating system.

*******************************************************************************/

#ifndef	USYSGETRANDOM_INCLUDE
#define	USYSGETRANDOM_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */

/* GETRANDOM begin */
#if	(!defined(SYSHAS_GETRANDOM)) || (SYSHAS_GETRANDOM == 0)


#include	<sys/random.h>		/* POSIX® |getentropy(2)| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */

enum grnds {
    grnd_nonblock,
    grnd_random,
    grnd_insecure,
    grnd_overlast
} ; /* end enum (grnds) */

#define GRND_NONBLOCK	(1 << grnd_nonblock)	/* do not block open */
#define GRND_RANDOM	(1 << grnd_random)	/* use '/dev/random' */
#define GRND_INSECURE	(1 << grnd_insecure)	/* quality can be compromised */

#ifndef	DECLARATION_GETRANDOM
#define	DECLARATION_GETRANDOM
EXTERNC_begin
    extern unixret_t	getrandom(void *,size_t,uint) noex ;
EXTERNC_end
#endif /* DECLARATION_GETRANDOM */


#endif /* (!defined(SYSHAS_GETRANDOM)) || (SYSHAS_GETRANDOM == 0) */
/* GETRANDOM end */


#endif /* USYSGETRANDOM_INCLUDE */


